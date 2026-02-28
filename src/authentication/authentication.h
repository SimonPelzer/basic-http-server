//
// Created by simon on 5/27/25.
//

#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H

#include "../request/request.h"
#include "../response/response.h"
#include "../httplib.h"

#define UD_VALID 1
#define UD_INVALID 0

struct userdata {
    string *username;
    string *password;
    string *password_enc;
};
typedef struct userdata userdata;


/**
 * @brief Decoded und parst Benutzername und Passwort, um sie dann in die Nutzerdaten Struktur zu schreiben
 *
 * @param enc_data Zeiger auf den base64-String vom Authentication-Header
 * @param ud Zeigenr auf den zu befüllenden Nutzerdaten-String
 */
void parse_userdata(string *enc_data, userdata *ud);

/**
 * @brief Gibt die Benutzerdaten aus.
 * Diese Funktion dient zu Debugging-Zwecken und gibt die in der userdata-Struktur
 * gespeicherten Informationen auf der Konsole aus.
 * @param ud Ein Zeiger auf die userdata-Struktur.
 */
void print_userdata(userdata *ud);

/**
 * @brief Erstellt einen Hash des Passworts.
 * Diese Funktion nimmt das Klartext-Passwort aus der userdata-Struktur,
 * generiert einen sicheren Hash und speichert ihn zurück in die Struktur.
 * @param ud Ein Zeiger auf die userdata-Struktur, die das Passwort enthält.
 * @return 1 bei Erfolg, ansonsten 0.
 */
int create_password_hash(userdata *ud);

/**
 * @brief Überprüft die Anmeldeinformationen.
 * Vergleicht das vom Benutzer eingegebene Passwort mit dem gespeicherten Hash,
 * um die Authentizität zu überprüfen.
 * @param ud Ein Zeiger auf die userdata-Struktur, die die zu überprüfenden
 * Anmeldeinformationen enthält.
 * @return 1 bei erfolgreicher Überprüfung, ansonsten 0.
 */
int verify_credentials(userdata *ud);

/**
 * @brief Gibt den für userdata zugewiesenen Speicher frei.
 * Gibt alle dynamisch zugewiesenen Felder innerhalb der userdata-Struktur
 * und anschließend die Struktur selbst frei.
 * @param ud Ein Zeiger auf die userdata-Struktur, die freigegeben werden soll.
 */
void free_userdata(userdata *ud);

/**
 * @brief Überprüft die Nutzerdaten aus einer HTTP-Anfrage.
 * Extrahiert die Authentifizierungsdaten aus der HTTP-Anfrage,
 * überprüft sie und gibt einen entsprechenden HTTP-Statuscode zurück.
 * @param req Ein Zeiger auf die request-Struktur, die die Anfrageinformationen enthält.
 * @return 1 bei Erfolg, sonst 0.
 */
int check_password(struct request *req);

#endif //AUTHENTICATION_H