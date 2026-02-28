#ifndef REQUEST_H
#define REQUEST_H

#include "../httplib.h" // Stellt 'string', 'cpy_str', 'free_str', 'find_char_in_string' etc. bereit
#include <ctype.h>     // Für tolower, isxdigit

// Struktur zur Speicherung der geparsten Request-Informationen
struct request {
    string *method;
    string *resource;
    string *protocol;
    string *host;
    string *authorization;
    size_t is_valid;
};

typedef struct request request;



/**
 * @brief Extrahiert die erste logische Zeile (bis CRLF oder LF) aus einem HTTP-Request-String.
 *
 * Die erste Zeile wird als neuer 'string'-Typ zurückgegeben. Der Aufrufer ist
 * für das Freigeben dieses neuen Strings mittels free_str() verantwortlich.
 *
 * @param full_request_str Der vollständige HTTP-Request als string-Struktur.
 * @return Ein neuer string, der die erste Zeile enthält, oder NULL bei Fehlern
 * (z.B. ungültige Eingabe, Speicherallokierungsfehler).
 */
string *extract_first_http_line(const string *full_request_str);

/**
 * @brief Überprüft grundlegend, ob der Request-String für das Parsen gültig ist.
 *
 * Falls Methode, Ressource oder Protokoll leer sind, oder es generell nicht genau zwei Leerzeichen gibt, wird 0 zurückgegeben und die req_str bleibt mit NULL initialisiert.
 * response.c kümmert sich dann um das error_handling.
 *
 * @param first_line_str Zeiger auf die erste Zeile der HTTP-Anfrage.
 * @return 1, wenn der String für das Parsen grundsätzlich geeignet ist, sonst 0.
 */
int validate_request(string *first_line_str, string *full_request);

/**
 * @brief Extrahiert die HTTP-Methode aus der Request-Zeile.
 *
 * Liest das erste Wort bis zum Leerzeichen. "GET" und "POST" werden
 * kanonisiert, andere Methoden werden direkt übernommen.
 * Der Speicher für req->method wird ggf. neu allokiert.
 * @param request_line Der string* mit der Request-Zeile.
 * @param req Das request-Struct, dessen `method`-Feld befüllt wird.
 * @return 1 bei Erfolg, 0 bei Fehlern.
 */
int parse_request_method(string *request_line, struct request *req);

/**
 * @brief Parst die Ressource (z.B. /index.html) aus der Request-Zeile.
 *
 * Extrahiert den Teil zwischen dem ersten und zweiten Leerzeichen oder bis zum Zeilenende.
 * Der Speicher für req->resource wird ggf. neu allokiert.
 * @param request_line Zeiger auf den String, der die erste Zeile der Anfrage enthält.
 * @param req Das request-Struct, dessen `resource`-Feld befüllt wird.
 * @return 1 bei Erfolg, 0 bei Fehlern.
 */
int parse_request_ressource(string *request_line, struct request *req);

/**
 * @brief Parst das HTTP-Protokoll (z.B. HTTP/1.1) aus der Request-Zeile.
 *
 * Extrahiert den Teil nach dem zweiten Leerzeichen bis zum Zeilenende.
 * Der Speicher für req->protocol wird ggf. neu allokiert.
 * @param request_line Zeiger auf den String, der die erste Zeile der Anfrage enthält.
 * @param req Das request-Struct, dessen `protocol`-Feld befüllt wird.
 * @return 1 bei Erfolg, 0 bei Fehlern.
 */
int parse_request_protocol(string *request_line, struct request *req);

/**
 * @brief Parst den Host-Header aus einer vollständigen HTTP-Anfrage.
 *
 * Sucht nach dem "Host:"-Header in der Anfrage und extrahiert den Hostnamen.
 * Entfernt dabei optional vorhandene Ports und speichert den Host im `req`-Struct.
 *
 * @param full_request_str Zeiger auf den String, der die vollständige HTTP-Anfrage enthält.
 * @param req Zeiger auf die `request`-Struktur, in der der Host gespeichert wird.
 */
void parse_request_host(string *full_request_str, struct request *req);

/**
 * @brief Parst den Authorization-Header aus einer vollständigen HTTP-Anfrage.
 *
 * Sucht nach dem "Authorization:"-Header (case-insensitiv) in der
 * vollständigen HTTP-Anfrage. Wenn der Header gefunden wird und mit "Basic "
 * (case-insensitiv) beginnt, wird der nachfolgende Base64-kodierte Teil
 * extrahiert und in `req->authorization` gespeichert. Führende und
 * nachfolgende Leerzeichen um den Base64-Teil und nach "Basic " werden
 * entfernt. Wenn der Header nicht gefunden wird oder das Format ungültig ist,
 * bleibt `req->authorization` NULL oder unverändert.
 * Bei mehreren Doppelpunkten wird am ersten getrennt, der Nutzername darf also keine ':' enthalten
 *
 * @param full_request_str Zeiger auf den String, der die vollständige HTTP-Anfrage enthält.
 * @param req Zeiger auf die `request`-Struktur, deren `authorization`-Feld befüllt wird.
 */
void parse_request_authorization(string *full_r, struct request *req);

/**
 * @brief Dekodiert Prozent-kodierte Zeichen ('%XX') und '+' (zu Leerzeichen) in einem String-Struct.
 *
 * Das Ergebnis wird in das `output`-Struct geschrieben. Der Puffer `output->str`
 * wird ggf. mit `realloc` angepasst. `output->len` wird aktualisiert.
 * @param input Zeiger auf das Eingabe-String-Struct (Prozent-kodiert).
 * @param output Zeiger auf das Ausgabe-String-Struct (dekodiert).
 */
void resource_decode_struct(const struct string *input, struct string *output);

/**
 * @brief Gibt den Speicher einer `request`-Struktur und ihrer Member frei.
 * @param req Zeiger auf die `request`-Struktur, die freigegeben werden soll.
 */
void free_request(request *req);

/**
 * @brief Parst eine vollständige HTTP-Anfrage und erstellt eine `request`-Struktur.
 *
 * Zerlegt die erste Zeile des Requests in Methode, Ressource und Protokoll.
 * Dekodiert die Ressource.
 * @param request_raw Zeiger auf den String, der die rohe HTTP-Anfrage (erste Zeile) enthält.
 * @return Zeiger auf die neu erstellte `request`-Struktur oder NULL bei Fehlern.
 */
request *parse_request(string *request_raw);

#endif //REQUEST_H
