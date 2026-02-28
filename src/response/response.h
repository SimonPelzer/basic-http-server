#ifndef RESPONSE_H
#define RESPONSE_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../httplib.h"
#include "../request/request.h"
#include "../httpfile/httpfile.h"
#include "../authentication/authentication.h"

#define HTTP_OK "200 OK"
#define HTTP_BAD_REQUEST "400 Bad Request"
#define HTTP_UNAUTHORIZED "401 Unauthorized"
#define HTTP_FORBIDDEN "403 Forbidden"
#define HTTP_NOT_FOUND "404 Not Found"
#define HTTP_REQUEST_URI_TOO_LONG "414 URI Too Long"
#define HTTP_INTERNAL_SERVER_ERROR "500 Internal Server Error"
#define HTTP_NOT_IMPLEMENTED "501 Not Implemented"
#define HTTP_VERSION_NOT_SUPPORTED "503 HTTP Version Not Supported"

#define MAX_RESOURCE_LENGTH 300

struct response {
    string* status;
    string* content_type;
    string* body;
    size_t content_length;
};
typedef struct response response;


/**
 * @brief Validiert die eingehende Anfrage auf grundlegende Korrektheit und Sicherheitsaspekte.
 *
 * Überprüft Methode, URI-Länge und versucht einfache Path-Traversal-Angriffe zu erkennen.
 * Setzt bei Fehlern das Status-Feld in der Response-Struktur.
 * @param req Zeiger auf die zu validierende Request-Struktur.
 * @param res Zeiger auf die Response-Struktur, deren Status-Feld im Fehlerfall gesetzt wird.
 * @return 1 wenn die Anfrage valide ist, andernfalls 0.
 */
int validate_response(struct request *req, struct response *res); // NEU HINZUGEFÜGT

/**
 * @brief Erstellt den HTML-Body für die Debug-Ansicht basierend auf der Request-Struktur.
 * @param req Die Request-Struktur, die die benötigten Daten enthält.
 * @return Ein Zeiger auf den erstellten HTML-Body (muss vom Aufrufer freigegeben werden).
 */
char* create_body_debug(struct request* req);

/**
 * @brief Erstellt den HTML-Body für eine Fehlerantwort.
 *
 * Liest den Status aus res->status und generiert eine passende HTML-Fehlerseite,
 * die in res->body gespeichert wird.
 * @param res Zeiger auf die Response-Struktur, deren res->status gelesen und res->body gesetzt wird.
 * @return 1 bei Erfolg, 0 bei Fehlern.
 */
int create_error_body(struct response *res); // Kommentar leicht angepasst für Klarheit

/**
 * @brief Baut die vollständige HTTP-Response als String basierend auf der Response-Struktur.
 * @param res Die Response-Struktur, die die Daten für die HTTP-Antwort enthält.
 * @return Ein Zeiger auf den erstellten Response-String (muss vom Aufrufer freigegeben werden).
 */
string* build_response(struct response* res);

/**
 * @brief Setzt den Content-Type der Response (aktuell nicht vollständig implementiert).
 * @param res Die Response-Struktur, deren Content-Type gesetzt werden soll.
 */
void set_content_type(struct response* res); // Kommentar präzisiert basierend auf Implementierung

/**
 * @brief Setzt den Body der Response auf den übergebenen String.
 *
 * Der Inhalt von response_body wird in res->body kopiert.
 * @param response_body Der Body-Inhalt als C-String.
 * @param res Die Response-Struktur, deren Body gesetzt werden soll.
 */
void set_body(char* response_body, struct response* res);

/**
 * @brief Berechnet und setzt die Content-Length der Response basierend auf der Länge des Bodys.
 * @param res Die Response-Struktur, deren Content-Length gesetzt werden soll.
 */
void set_content_length(struct response* res);

/**
 * @brief Erstellt eine leere Response-Struktur und initialisiert ihre Felder.
 * ACHTUNG: Diese Funktion ist in der .h deklariert, aber nicht in der response.c implementiert!
 * @return Ein Zeiger auf die erstellte Response-Struktur (muss vom Aufrufer freigegeben werden).
 */
struct response* create_empty_response();

/**
 * @brief Gibt den Speicher der übergebenen Response-Struktur und ihrer Member frei.
 * @param res Die Response-Struktur, die freigegeben werden soll.
 */
void free_response(struct response* res);

/**
 * @brief Erstellt eine vollständige HTTP-Fehler-Response basierend auf dem Status in res.
 * @param res Zeiger auf die Response-Struktur (deren Status bereits gesetzt sein sollte).
 * @return Ein Zeiger auf den erstellten Response-String (muss vom Aufrufer freigegeben werden).
 */
string* create_error_response(struct response *res); // Kommentar hinzugefügt

/**
 * @brief Erstellt eine vollständige HTTP-Response basierend auf der übergebenen Request-Struktur.
 * @param req Die Request-Struktur, die die Daten für die Response enthält.
 * @return Ein Zeiger auf den erstellten Response-String (muss vom Aufrufer freigegeben werden).
 */
string* create_response(struct request* req);

#endif