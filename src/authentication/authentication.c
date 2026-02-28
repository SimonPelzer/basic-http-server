#include "authentication.h"

#include "../base64/base64.h"
#include <stdio.h>
#include <string.h>
#include <openssl/sha.h>

#define HTPASSWD_FILE "../htpasswd/htpasswd"
#define HTPASSWD_LINE_BUFFER_SIZE 256
#define SHA1_PREFIX "{SHA}"
#define SHA1_PREFIX_LEN (sizeof(SHA1_PREFIX)-1) // Das Nullbyte muss abgezogen werden bei sizeof

void parse_userdata(string *enc_login, userdata *ud) {
    if (ud == NULL) return;

    // 1. Login decoden
    string *login_dec;

    size_t login_dec_len;
    unsigned char *login_temp;

    login_temp = base64_decode(enc_login->str, enc_login->len, &login_dec_len); // TODO Fehlerbehandlung bei NULL
    if (login_temp == NULL) return;
    login_dec = cpy_str((const char *) login_temp, login_dec_len);

    free(login_temp);

    // 2. Login in ud-Struktur schreiben
    // Finde die Position des Doppelpunkts ':'
    size_t colon_pos = find_char_in_string(login_dec, ':', 0);

    // Überprüfen, ob ein Doppelpunkt gefunden wurde
    if (colon_pos < login_dec->len) {
        // Extrahiere den Benutzernamen (Teil vor dem Doppelpunkt)
        ud->username = cpy_str(login_dec->str, colon_pos);

        // Extrahiere das Passwort (Teil nach dem Doppelpunkt)
        size_t password_start = colon_pos + 1;
        size_t password_len = login_dec->len - password_start;

        // Nur wenn das Passwort nicht leer ist
        if (password_len > 0) {
            ud->password = cpy_str(login_dec->str + password_start, password_len);
        }
    }

    // Gib den temporären, dekodierten String frei
    free_str(login_dec);
}

void print_userdata(userdata *ud) {
    printf("Benutzer:");
    print_string(ud->username);
    printf("\n");
    printf("Passwort:");
    print_string(ud->password);
    printf("\n\n");
}

int create_password_hash(userdata *ud) {
    if (ud == NULL || ud->password == NULL || ud->password->str == NULL || ud->password->len == 0) {
        fprintf(stderr, "Kein Passwort zum Hashen vorhanden.\n");
        return 0;
    }

    // --- 1. SHA-1 Hashing des Passworts ---
    unsigned char sha1_digest[SHA_DIGEST_LENGTH]; // SHA_DIGEST_LENGTH ist 20 Bytes für SHA-1
    SHA_CTX sha_context;

    // Initialisiere den SHA-1 Kontext
    if (!SHA1_Init(&sha_context)) {
        fprintf(stderr, "Fehler bei der Initialisierung des SHA-1-Kontexts.\n");
        return 0;
    }

    // Übergebe das Passwort dem SHA-1 Kontext
    // ud->password->str ist nicht notwendigerweise null-terminiert, daher ud->password->len verwenden
    if (!SHA1_Update(&sha_context, (const unsigned char *) ud->password->str, ud->password->len)) {
        fprintf(stderr, "Fehler beim Update des SHA-1-Kontexts.\n");
        return 0;
    }

    // Finalisiere den Hash und speichere ihn in sha1_digest
    if (!SHA1_Final(sha1_digest, &sha_context)) {
        fprintf(stderr, "Fehler beim Finalisieren des SHA-1-Hashs.\n");
        return 0;
    }

    // --- 2. Base64-Kodierung des SHA-1-Hashs ---
    size_t base64_output_len;
    // base64_encode erwartet unsigned char* als Eingabe und liefert einen char* (null-terminiert)
    char *encoded_hash_c_str = base64_encode(sha1_digest, SHA_DIGEST_LENGTH, &base64_output_len);

    if (encoded_hash_c_str == NULL) {
        fprintf(stderr, "Fehler bei der Base64-Kodierung des SHA-1-Hashs.\n");
        return 0;
    }

    // Konvertiere den C-String (char*) in einen httplib-string
    ud->password_enc = cpy_str(encoded_hash_c_str, base64_output_len);

    // Gib den von base64_encode allokierten C-String frei
    free(encoded_hash_c_str);

    if (ud->password_enc == NULL) {
        fprintf(stderr, "Fehler beim Kopieren des Base64-kodierten Hashs in die httplib-String-Struktur.\n");
        return 0;
    }

    return 1;
}

int verify_credentials(userdata *ud) {
    FILE *fp = fopen(HTPASSWD_FILE, "r");
    if (fp == NULL) {
        perror("Fehler beim Öffnen von htpasswd");
        return 0;
    }

    char line_buffer[HTPASSWD_LINE_BUFFER_SIZE];

    // Zeilenumbruchzeichen am Ende der Zeile, falls vorhanden
    while (fgets(line_buffer, sizeof(line_buffer), fp) != NULL) {
        // Entferne Zeilenumbruchzeichen am Ende der Zeile, falls vorhanden
        char *newline_char = strchr(line_buffer, '\n');
        if (newline_char) *newline_char = '\0';
        newline_char = strchr(line_buffer, '\r'); // Auch für Windows-Zeilenenden
        if (newline_char) *newline_char = '\0';

        // Finde den ersten Doppelpunkt, der Benutzername und Passwort-Teil trennt
        char *colon_ptr = strchr(line_buffer, ':');
        if (colon_ptr == NULL) { // Kein Doppelpunkt oder Benutzername ist leer
            continue; // Ungültige Zeile, überspringen
        }

        // Extrahiere den Benutzernamen aus der Datei-Zeile
        size_t file_username_len = colon_ptr - line_buffer;
        if (string_compare_len(ud->username, line_buffer, file_username_len) == 0) {
            // Benutzernamen stimmen überein, jetzt den Passwort-Hash prüfen

            char *file_hash_part_start = colon_ptr + 1;
            size_t file_hash_part_len = strlen(file_hash_part_start);

            // Überspringe das {SHA1}
            file_hash_part_start += SHA1_PREFIX_LEN;
            file_hash_part_len -= SHA1_PREFIX_LEN;

            if (string_compare_len(ud->password_enc, file_hash_part_start, file_hash_part_len) == 0) {
                return 1;
            }
        }

    }
    fclose(fp);
    return 0; // Keine Übreeinstimmung
}


void free_userdata(userdata *ud) {
    if (ud == NULL) {
        return;
    }
    free_str(ud->username);
    free_str(ud->password);
    free_str(ud->password_enc);
    free(ud);
}


int check_password(struct request *req) {
    userdata *ud = calloc(1, sizeof(struct userdata));
    if (ud == NULL) exit(2);

    parse_userdata(req->authorization, ud);
    // Wenn Username oder Passwort nach dem Parsen NULL sind, sind die Daten ungültig.
    if (ud->username == NULL || ud->username->str == NULL || ud->username->len == 0 ||
        ud->password == NULL || ud->password->str == NULL) {
        free_userdata(ud);
        return UD_INVALID;
    }

    print_userdata(ud);

    if (!create_password_hash(ud)) {
        free_userdata(ud);
        return UD_INVALID;
    }

    if (!verify_credentials(ud)) {
        free_userdata(ud);
        return UD_INVALID;
    }

    free_userdata(ud);

    return UD_VALID;
}


