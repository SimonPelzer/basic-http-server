#include "httpfile.h"

#include <string.h>
#include <stdio.h>

#include <errno.h>
#include <sys/stat.h>


char *join_path(struct request *req) {
    if (req->resource == NULL || req->resource->str == NULL) {
        // Ungültige Eingabe direkt behandeln oder Fehler signalisieren
        return NULL;
    }
    const char *doc_root_str;
    if (string_compare_len(req->host, "extern", 6) == 0) {
        doc_root_str = DOC_ROOT_EXT;
    } else if (string_compare_len(req->host, "intern", 6) == 0) {
        doc_root_str = DOC_ROOT_INT;
    } else {
        doc_root_str = DOC_ROOT_DEF;
    }
    size_t doc_root_len = strlen(doc_root_str);
    size_t resource_len = req->resource->len;

    // Gesamtlänge für den neuen String berechnen: DOC_ROOT + Ressource + Null-Terminator
    size_t total_path_len = doc_root_len + resource_len;
    char *full_path = (char *) malloc(total_path_len + 1); // +1 für den Null-Terminator

    if (full_path == NULL) {
        perror("Fehler bei der Speicherallokierung in join_path");
        return NULL; // Fehler bei der Speicherallokierung
    }

    // DOC_ROOT in den neuen String kopieren
    memcpy(full_path, doc_root_str, doc_root_len);

    // Ressourcenpfad direkt nach DOC_ROOT kopieren
    // resource_path_struct->str ist nicht null-terminiert, daher memcpy verwenden
    memcpy(full_path + doc_root_len, req->resource->str, resource_len);

    // Den neuen String null-terminieren
    full_path[total_path_len] = '\0';

    return full_path;
}

int load_file(char *path, struct response *res) {

    // Prüfen, ob der Pfad ein Verzeichnis ist.
    struct stat path_stat;
    if (stat(path, &path_stat) == 0) {
        if (S_ISDIR(path_stat.st_mode)) {
            // Es ist ein Verzeichnis. Direkten Zugriff verbieten.
            res->status = cpy_str(HTTP_FORBIDDEN, strlen(HTTP_FORBIDDEN));
            return 0;
        }
    }

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        // fopen ist fehlgeschlagen, prüfe errno, um den Grund zu ermitteln
        if (errno == ENOENT || errno == ENOTDIR) {
            // Datei nicht gefunden oder ein Teil des Pfades ist kein Verzeichnis
            res->status = cpy_str(HTTP_NOT_FOUND, strlen(HTTP_NOT_FOUND));
        } else if (errno == EACCES) {
            // Zugriff verweigert (fehlende Leseberechtigung)
            res->status = cpy_str(HTTP_FORBIDDEN, strlen(HTTP_FORBIDDEN));
        } else {
            // Andere Fehler (z.B. zu viele offene Dateien, Systemressourcen niedrig etc.)
            fprintf(stderr, "Fehler beim Öffnen der Datei '%s': %s (errno: %d)\n", path, strerror(errno), errno);
            res->status = cpy_str(HTTP_INTERNAL_SERVER_ERROR, strlen(HTTP_INTERNAL_SERVER_ERROR));
        }
        return 0;
    }

    fseek(file, 0, SEEK_END);
    size_t len = ftell(file);

    res->body = calloc(1, sizeof(string));
    res->body->len = len;
    res->content_length = len;
    res->body->str = calloc(res->body->len, sizeof(char));
    fseek(file, 0, SEEK_SET);
    fread(res->body->str, 1, len, file);
    return 1;
}

void get_contenttype(struct request *req, struct response *res) {

    size_t dot_index = find_char_in_string(req->resource, '.', 0);
    if (dot_index == (size_t) -1 || dot_index + 1 >= req->resource->len) {
        res->content_type = cpy_str("application/octet-stream", strlen("application/octet-stream"));
        return;
    }
    // Länge des Suffixes ab dot_index + 1 berechnen
    size_t suffix_len = req->resource->len - (dot_index + 1);
    const char *suffix = req->resource->str + dot_index + 1;
    // Vergleiche für bekannte Endungen und auf Länge prüfen
    if (suffix_len == 4 && strncasecmp_custom(suffix, "html", 4) == 0) {
        res->content_type = cpy_str("text/html", strlen("text/html"));
    } else if (suffix_len == 3 && strncasecmp_custom(suffix, "png", 3) == 0) {
        res->content_type = cpy_str("image/png", strlen("image/png"));
    } else if ((suffix_len == 3 && strncasecmp_custom(suffix, "jpg", 3) == 0) ||
               (suffix_len == 4 && strncasecmp_custom(suffix, "jpeg", 4) == 0)) {
        res->content_type = cpy_str("image/jpeg", strlen("image/jpeg"));
    } else if ((suffix_len == 2 && strncasecmp_custom(suffix, "js", 2) == 0)) {
        res->content_type = cpy_str("application/javascript", strlen("application/javascript"));
    } else {
        res->content_type = cpy_str("application/octet-stream", strlen("application/octet-stream"));
    }
}
