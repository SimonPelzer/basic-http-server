#ifndef HTTPFILE_H
#define HTTPFILE_H

#define DOC_ROOT_DEF "../default"
#define DOC_ROOT_INT "../intern"
#define DOC_ROOT_EXT "../extern"

#include "../httplib.h"
#include "../request/request.h"
#include "../response/response.h"

/**
 * @brief Kombiniert den DOC_ROOT mit dem gegebenen Ressourcenpfad zu einem neuen,
 * null-terminierten C-String.
 *
 * Der Aufrufer ist verantwortlich für das Freigeben des zurückgegebenen Strings
 * mittels free().
 *
 * @param resource_path_struct Ein Zeiger auf eine string-Struktur, die den
 * Ressourcenpfad enthält (nicht null-terminiert).
 * @return Ein Zeiger auf den neu erstellten, null-terminierten Pfad-String
 * oder NULL im Fehlerfall (z.B. Speicherallokierungsfehler).
 */
char* join_path(struct request *req);

/**
 * @brief Lädt den Inhalt einer Datei in die Response-Struktur.
 *
 * Versucht, die Datei unter dem angegebenen Pfad zu öffnen und zu lesen.
 * Setzt bei Erfolg res->body, res->body->len und res->content_length.
 * Setzt bei Fehlern (Datei nicht gefunden, keine Berechtigung, Lesefehler etc.)
 * das entsprechende Statusfeld in der Response-Struktur.
 * Die Datei wird nach dem Lesen/Fehlerversuch geschlossen.
 * @param path Der Pfad zur zu ladenden Datei (null-terminierter C-String).
 * @param res Zeiger auf die Response-Struktur, die befüllt wird.
 * @return 1 bei Erfolg, 0 bei Fehlern.
 */
int load_file(char *path, struct response *res);

/**
 * @brief Bestimmt den Content-Type basierend auf der Dateiendung der Ressource.
 *
 * Analysiert die Ressource im Request und setzt das Feld res->content_type
 * auf einen passenden MIME-Typ (z.B. "text/html", "image/png").
 * Standardmäßig wird "application/octet-stream" verwendet, wenn die Endung
 * unbekannt ist oder keine Endung vorhanden ist.
 * @param req Zeiger auf die Request-Struktur, die die Ressource enthält.
 * @param res Zeiger auf die Response-Struktur, deren content_type-Feld gesetzt wird.
 */
void get_contenttype(struct request *req, struct response *res);

#endif