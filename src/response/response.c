#include "response.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <limits.h>


int validate_response(struct request *req, struct response *res) {
    char *DocRoot;

    // Wenn debug, validation überspringen
    if (string_compare_len(req->resource, "/debug", 6) == 0) {
        return 1;
    }

    // 1. Methodenprüfung
    if (string_compare_len(req->method, "GET", 3) != 0) {
        res->status = cpy_str(HTTP_NOT_IMPLEMENTED, strlen(HTTP_NOT_IMPLEMENTED));
        return 0;
    }

    // Ressource beginnt mit Slash
    if (req->resource->str[0] != '/') {
        res->status = cpy_str(HTTP_BAD_REQUEST, strlen(HTTP_BAD_REQUEST));
        return 0;
    }

    //Prüfung Protokoll
    if (req->protocol == NULL || req->protocol->str == NULL || get_length(req->protocol) == 0) {
        res->status = cpy_str(HTTP_BAD_REQUEST, strlen(HTTP_BAD_REQUEST));
        return 0;
    }

    if (string_compare_len(req->protocol, "HTTP/1.1", 8) != 0) {
        res->status = cpy_str(HTTP_VERSION_NOT_SUPPORTED, strlen(HTTP_VERSION_NOT_SUPPORTED));
        return 0;
    }

    // 2. Längenprüfung der Ressource
    if (req->resource->len > MAX_RESOURCE_LENGTH) {
        res->status = cpy_str(HTTP_REQUEST_URI_TOO_LONG, strlen(HTTP_REQUEST_URI_TOO_LONG));
        return 0;
    }

    //Prüfung welches der DocumentRoots gerufen wird
    if (string_compare_len(req->host, "intern", 6) == 0) {
        DocRoot = DOC_ROOT_INT;
    } else if (string_compare_len(req->host, "extern", 6) == 0) {
        DocRoot = DOC_ROOT_EXT;
    } else {
        DocRoot = DOC_ROOT_DEF;
    }

    char *path = join_path(req);
    if (path == NULL) { // Fehler beim Erstellen des Pfades in join_path
        if (res->status) free_str(res->status);
        res->status = cpy_str(HTTP_INTERNAL_SERVER_ERROR, strlen(HTTP_INTERNAL_SERVER_ERROR));
        return 0;
    }

    char *ptr = realpath(path, NULL);
    char *doc_root = realpath(DocRoot, NULL);
    if (doc_root == NULL) {
        res->status = cpy_str(HTTP_NOT_FOUND, strlen(HTTP_NOT_FOUND));
        free(path);
        free(ptr);
        free(doc_root);
        return 0;
    }
    if (ptr == NULL) {
        // Der Pfad existiert nicht
        char *old = calloc(1, PATH_MAX);
        char *rc = realpath(path, old);
        if (rc != NULL) {
            printf("Error: \n");
            exit(1);
        }

        if (strncmp(doc_root, old, strlen(doc_root)) == 0) {
            //     //DocRoot | existiert nicht = 404
            free(old);
            free(rc);
            free(path);
            free(doc_root);
            res->status = cpy_str(HTTP_NOT_FOUND, strlen(HTTP_NOT_FOUND));
            return 0;
        } else {
            // Nicht im DocRoot | existiert nicht = 403
            free(old);
            free(rc);
            free(path);
            free(doc_root);

            res->status = cpy_str(HTTP_FORBIDDEN, strlen(HTTP_FORBIDDEN));
            return 0;
        }
    } else {
        // Der Pfad existiert, aber liegt er im DocRoot?
        if (!strstr(ptr, doc_root)) {

            //Nicht im DocRoot | existiert = 403
            res->status = cpy_str(HTTP_FORBIDDEN, strlen(HTTP_FORBIDDEN));
            free(path);
            free(ptr);
            free(doc_root);
            return 0;
        }
    }
    //DocRoot | existiert = 200;
    free(doc_root);
    free(path);
    free(ptr);
    return 1;
}


char *create_body_debug(struct request *req) {
    // --- 1. Eingabeprüfung ---
    if (req == NULL || req->method == NULL || req->resource == NULL || req->protocol == NULL ||
        req->method->str == NULL || req->resource->str == NULL || req->protocol->str == NULL) {
        fprintf(stderr, "Fehler (create_body): Unvollständige oder ungültige Request-Struktur übergeben.\n");
    }


    // --- 2. Statische HTML-Teile definieren ---
    const char *html_start = "<!DOCTYPE html>\n<html>\n<head>\n<title>Request Details</title>\n</head>\n<body>\n";
    const char *h1_start = "  <h1>Request Details</h1>\n";
    const char *method_p_start = "  <p><strong>Method:</strong> ";
    const char *method_p_end = "</p>\n";
    const char *resource_p_start = "  <p><strong>Resource:</strong> ";
    const char *resource_p_end = "</p>\n";
    const char *protocol_p_start = "  <p><strong>Protocol:</strong> ";
    const char *protocol_p_end = "</p>\n";
    const char *html_end = "</body>\n</html>";

    // --- 3. Längen und Zeiger der dynamischen Request-Daten holen ---

    // Methode
    size_t method_len;
    char *method_str;
    if (req->method == NULL) {
        method_len = 0;
        method_str = "";
    } else {
        method_len = get_length(req->method);
        method_str = get_char_str(req->method);
    }

    // Ressource
    size_t resource_len;
    char *resource_str;
    if (req->resource == NULL) {
        resource_len = 0;
        resource_str = "";
    } else {
        resource_len = get_length(req->resource);
        resource_str = get_char_str(req->resource);
    }

    // Protocol
    size_t protocol_len;
    char *protocol_str;
    if (req->protocol == NULL) {
        protocol_len = 0;
        protocol_str = "";
    } else {
        protocol_len = get_length(req->protocol);
        protocol_str = get_char_str(req->protocol);
    }


    // --- 4. Gesamtlänge des resultierenden Strings berechnen ---
    // Summe der Längen aller statischen Teile (via strlen) und dynamischen Teile.
    size_t total_len = strlen(html_start) +
                       strlen(h1_start) +
                       strlen(method_p_start) + method_len + strlen(method_p_end) +
                       strlen(resource_p_start) + resource_len + strlen(resource_p_end) +
                       strlen(protocol_p_start) + protocol_len + strlen(protocol_p_end) +
                       strlen(html_end) +
                       1; // Wichtig: +1 für den Null-Terminator '\0' am Ende!

    // --- 5. Speicher für den Body allokieren ---
    char *body_buffer = (char *) malloc(total_len);
    if (body_buffer == NULL) {
        perror("Fehler (create_body): malloc für body_buffer fehlgeschlagen");
        return NULL;
    }

    // --- 6. HTML-String Stück für Stück zusammensetzen ---
    // current_pos hält die aktuelle Schreibposition im Puffer.
    char *current_pos = body_buffer;

    memcpy(current_pos, html_start, strlen(html_start));
    current_pos += strlen(html_start); // Zeiger zur nächsten Position weiterschieben

    memcpy(current_pos, h1_start, strlen(h1_start));
    current_pos += strlen(h1_start);

    // Methode einfügen
    memcpy(current_pos, method_p_start, strlen(method_p_start));
    current_pos += strlen(method_p_start);
    memcpy(current_pos, method_str, method_len); // Dynamischer Teil
    current_pos += method_len;
    memcpy(current_pos, method_p_end, strlen(method_p_end));
    current_pos += strlen(method_p_end);

    // Ressource einfügen
    memcpy(current_pos, resource_p_start, strlen(resource_p_start));
    current_pos += strlen(resource_p_start);
    memcpy(current_pos, resource_str, resource_len); // Dynamischer Teil
    current_pos += resource_len;
    memcpy(current_pos, resource_p_end, strlen(resource_p_end));
    current_pos += strlen(resource_p_end);

    // Protokoll einfügen
    memcpy(current_pos, protocol_p_start, strlen(protocol_p_start));
    current_pos += strlen(protocol_p_start);
    memcpy(current_pos, protocol_str, protocol_len); // Dynamischer Teil
    current_pos += protocol_len;
    memcpy(current_pos, protocol_p_end, strlen(protocol_p_end));
    current_pos += strlen(protocol_p_end);

    // HTML-Ende anfügen
    memcpy(current_pos, html_end, strlen(html_end));
    current_pos += strlen(html_end);

    // --- 7. Null-Terminator setzen ---
    // Sicherstellen, dass der String korrekt terminiert ist.
    *current_pos = '\0';

    // --- 8. Zeiger auf den Anfang des erstellten Bodys zurückgeben ---
    return body_buffer;
}

/**
 * @brief Erstellt einen HTML-Body für eine Fehlerantwort direkt als string*
 * unter Verwendung der httplib-Funktionen.
 *
 * Liest den Status-String aus `res->status`, identifiziert den Fehlercode
 * und erstellt `res->body` als neuen string*, der eine einfache HTML-Seite
 * mit der Fehlermeldung enthält. Nutzt `cpy_str` für den Anfang und
 * `str_cat` für die restlichen Teile.
 * Der vorherige Inhalt von `res->body` wird freigegeben.
 *
 * @param req Ein Zeiger auf die request-Struktur (momentan nicht verwendet).
 * @param res Ein Zeiger auf die response-Struktur. `res->status` muss gesetzt sein.
 * Der Inhalt von `res->body` wird überschrieben.
 * @return 1 bei Erfolg (Body wurde erfolgreich erstellt und gesetzt),
 * 0 bei Fehlern (ungültige Eingabe, unbekannter Statuscode,
 * Fehler bei cpy_str oder str_cat).
 */
int create_error_body(struct response *res) {
    // --- 1. Eingabeprüfung ---
    if (res == NULL || res->status == NULL || res->status->str == NULL) {
        fprintf(stderr, "Fehler (create_error_body): Ungültige Response-Struktur oder Status.\n");
        return 0;
    }
    char *status_str = get_char_str(res->status);
    size_t status_len = get_length(res->status);
    if (status_len < 3) {
        fprintf(stderr, "Fehler (create_error_body): Status-String zu kurz.\n");
        return 0;
    }

    // --- 2. Fehlerdetails basierend auf Statuscode auswählen ---
    const char *error_detail_message = "An unexpected error occurred.";
    // Logik zum Setzen von error_detail_message basierend auf strncmp
    if (strncmp(status_str, "404", 3) == 0) {
        error_detail_message = "The requested resource could not be found on this server.";
    } else if (strncmp(status_str, "400", 3) == 0) {
        error_detail_message = "The server could not understand the request due to invalid syntax.";
    } else if (strncmp(status_str, "401", 3) == 0) {
        error_detail_message = "You need to authenticate to open the file";
    } else if (strncmp(status_str, "403", 3) == 0) {
        error_detail_message = "You do not have permission to access the requested resource.";
    } else if (strncmp(status_str, "414", 3) == 0) {
        error_detail_message = "The request URI is too long for the server to process.";
    } else if (strncmp(status_str, "500", 3) == 0) {
        error_detail_message = "The server encountered an internal error and was unable to complete your request.";
    } else if (strncmp(status_str, "501", 3) == 0) {
        error_detail_message = "The server does not support the functionality required to fulfill the request.";
    } else if (strncmp(status_str, "503", 3) == 0) {
        error_detail_message = "The server does not support the protocol version.";
    } else {
        fprintf(stderr, "Fehler (create_error_body): Status '%.*s' ist kein unterstützter Fehlercode.\n",
                (int) status_len, status_str);
        return 0; // Nur unterstützte Fehlercodes behandeln
    }
    size_t detail_len = strlen(error_detail_message); // Länge der Detailnachricht

    // --- 3. HTML-Body als string* mit httplib-Funktionen erstellen ---
    // Statische HTML-Teile definieren
    const char *tpl_start = "<!DOCTYPE html>\n<html>\n<head><title>";
    const char *tpl_title_h1 = "</title></head>\n<body><h1>";
    const char *tpl_h1_p = "</h1>\n<p>";
    const char *tpl_end = "</p>\n</body>\n</html>";

    string *html_body_str = NULL; // Wichtig: Initialisieren für Fehlerbehandlung

    // a) Ersten Teil mit cpy_str erstellen
    html_body_str = cpy_str(tpl_start, strlen(tpl_start));

    // b) Restliche Teile mit str_cat anhängen
    str_cat(html_body_str, status_str, status_len);
    str_cat(html_body_str, tpl_title_h1, strlen(tpl_title_h1));
    str_cat(html_body_str, status_str, status_len);
    str_cat(html_body_str, tpl_h1_p, strlen(tpl_h1_p));
    str_cat(html_body_str, error_detail_message, detail_len);
    str_cat(html_body_str, tpl_end, strlen(tpl_end));

    // --- 4. Alten Body freigeben und neuen zuweisen ---
    if (res->body != NULL) {
        free_str(res->body);
    }

    res->body = html_body_str;

    return 1;
}


string *build_response(struct response *res) {
    // --- 1. Eingabeprüfung ---
    if (res == NULL || res->status == NULL || res->content_type == NULL || res->body == NULL ||
        res->status->str == NULL || res->content_type->str == NULL || res->body->str == NULL) {
        fprintf(stderr, "Fehler (build_response): Unvollständige oder ungültige Response-Struktur übergeben.\n");
        return NULL;
    }

    // --- 2. Statuszeile bauen ---
    const char *http_version = "HTTP/1.1 ";
    const char *crlf = "\r\n"; // Carriage Return + Line Feed

    // 3. Ersten String "HTTP/1.1" mit cpy_str erstellen
    string *response_str = cpy_str(http_version, strlen(http_version));

    if (response_str->str == NULL) {
        fprintf(stderr, "Fehler (build_response): cpy_str fehlgeschlagen, räume auf.\n");
    }

    // Status-String (z.B. "200 OK")
    if (str_cat(response_str, get_char_str(res->status), get_length(res->status)) == NULL) goto error_cleanup;
    // Füge CRLF hinzu
    if (str_cat(response_str, crlf, strlen(crlf)) == NULL) goto error_cleanup;

    // --- 4. Header bauen ---

    // Content-Type Header
    const char *ct_header = "Content-Type: ";
    if (str_cat(response_str, ct_header, strlen(ct_header)) == NULL) goto error_cleanup;
    if (str_cat(response_str, get_char_str(res->content_type), get_length(res->content_type)) == NULL)
        goto
                error_cleanup;
    if (str_cat(response_str, crlf, strlen(crlf)) == NULL) goto error_cleanup;

    // Content-Length Header
    const char *cl_header = "Content-Length: ";
    char len_buffer[32];
    // Konvertiere size_t zu einem String. ggf. ist snprintf nicht gut aufgrund Null-Byte.
    int len_chars = snprintf(len_buffer, sizeof(len_buffer), "%zu", res->content_length);
    if (len_chars < 0 || len_chars >= sizeof(len_buffer)) {
        fprintf(stderr, "Fehler (build_response): snprintf für Content-Length fehlgeschlagen.\n");
        goto error_cleanup;
    }
    // Füge "Content-Length: " hinzu
    if (str_cat(response_str, cl_header, strlen(cl_header)) == NULL) goto error_cleanup;
    // Füge die Längen-Zahl als String hinzu
    if (str_cat(response_str, len_buffer, (size_t) len_chars) == NULL) goto error_cleanup;
    // Füge CRLF hinzu
    if (str_cat(response_str, crlf, strlen(crlf)) == NULL) goto error_cleanup;

    // WWW-Authenticate Header hinzufügen, falls gesetzt
    if (res->status->len <= strlen(HTTP_UNAUTHORIZED)) {
        if (string_compare_len(res->status, HTTP_UNAUTHORIZED, res->status->len) == 0) {
            const char *www_auth_header_name = "WWW-Authenticate: Basic realm=\"Interner Bereich\"";
            if (str_cat(response_str, www_auth_header_name, strlen(www_auth_header_name)) == NULL) goto error_cleanup;
            if (str_cat(response_str, crlf, strlen(crlf)) == NULL) goto error_cleanup;
        }
    }

    // Connection Header (close fürs erste statisch)
    const char *conn_header = "Connection: close";
    if (str_cat(response_str, conn_header, strlen(conn_header)) == NULL) goto error_cleanup;
    if (str_cat(response_str, crlf, strlen(crlf)) == NULL) goto error_cleanup;

    // --- 5. Leerzeile hinzufügen (trennt Header vom Body) ---
    if (str_cat(response_str, crlf, strlen(crlf)) == NULL) goto error_cleanup;

    // --- 6. Body hinzufügen ---
    // Nur anhängen, wenn der Body tatsächlich Inhalt hat.
    if (get_length(res->body) > 0) {
        if (str_cat(response_str, get_char_str(res->body), get_length(res->body)) == NULL) goto error_cleanup;
    }

    // --- 7. Erfolgreich zusammengebauten String zurückgeben ---
    return response_str;

    // --- Fehlerbehandlung ---
    error_cleanup:
    fprintf(stderr, "Fehler (build_response): str_cat fehlgeschlagen, räume auf.\n");
    free_str(response_str); // Wichtig: Aufräumen!
    return NULL;
} /**/


//
// Set-Funktionen
//


void set_body(char *response_body, struct response *res) {
    if (response_body == NULL || res == NULL) {
        exit(2);
    }
    res->body = cpy_str(response_body, strlen(response_body));
}

void set_content_length(struct response *res) {
    if (res == NULL) {
        exit(2);
    }
    if (res->body == NULL) {
        res->content_length = 0;
        return;
    }
    res->content_length = res->body->len;
}


void free_response(struct response *res) {
    if (res == NULL) {
        exit(2);
    }
    free_str(res->status);
    free_str(res->content_type);
    free_str(res->body);
    free(res);
}


string *create_error_response(struct response *res) {
    if (res != NULL) {
        create_error_body(res);
        res->content_type = cpy_str("text/html", strlen("text/html"));
        set_content_length(res);
        return build_response(res);
    } else return NULL;
}


string *create_response(struct request *req) {
    // res erstellen
    struct response *res = calloc(1, sizeof(struct response));
    if (res == NULL) {
        exit(2);
    }

    // Falls /debug
    if (string_compare_len(req->resource, "/debug", 6) == 0) {
        res->status = cpy_str(HTTP_OK, strlen(HTTP_OK));
        char *body = create_body_debug(req);
        set_body(body, res);
        free(body);
        set_content_length(res);
        res->content_type = cpy_str("text/html", strlen("text/html"));
        string *final_response = build_response(res);
        free_response(res);
        return final_response;
    }

    // Falls request ungültig validiert wurde, Fehlermeldung setzen
    if (!req->is_valid) {
        res->status = cpy_str(HTTP_BAD_REQUEST, strlen(HTTP_BAD_REQUEST));
        string *final_response = create_error_response(res);
        free_response(res);
        return final_response;
    }

    if (string_compare_len(req->host, "intern", 6) == 0) {
        if (req->authorization != NULL) {
            if (check_password(req)) {
                // Zugangsdaten korrekt -> Host auf intern setzen
                if (req->host != NULL) free_str(req->host);
                req->host = cpy_str("intern", 6);
            } else {
                // Zugangsdaten falsch -> 401 Status setzen und Errorbody ausgeben
                if (res->status != NULL) free_str(res->status);
                res->status = cpy_str(HTTP_UNAUTHORIZED, strlen(HTTP_UNAUTHORIZED));
                string *final_response = create_error_response(res);
                free_response(res);
                return final_response;
            }
        } else {
            // Kein Authorization Header, aber intern angefragt -> 401 zurücksenden
            res->status = cpy_str(HTTP_UNAUTHORIZED, strlen(HTTP_UNAUTHORIZED));
            string *final_response = create_error_response(res);
            free_response(res);
            return final_response;
        }
    }

    // Validierung der Anfrage (403, 404, NULL-Werte, etc.)
    if (!validate_response(req, res)) {
        string *final_response = create_error_response(res);
        free_response(res);
        return final_response;
    }

    // Falls "/", umformen zu "/index.html"
    if (req->resource->len == 1 && req->resource->str[0] == '/') {
        free_str(req->resource);
        req->resource = cpy_str("/index.html", 11);
    }

    // Pfad für load_file vorbereiten
    char *path = join_path(req);
    if (path == NULL) {
        res->status = cpy_str(HTTP_BAD_REQUEST, strlen(HTTP_BAD_REQUEST));
        string *final_response = create_error_response(res);
        free_response(res);
        free(path);
        return final_response;
    }

    // dynamische Ressource
    if (!load_file(path, res)) {
        string *final_response = create_error_response(res);
        free_response(res);
        free(path);
        return final_response;
    }
    get_contenttype(req, res);

    res->status = cpy_str(HTTP_OK, strlen(HTTP_OK)); // Alles passt, Status auf OK setzen
    string *final_response = build_response(res);

    // Cleanup
    free_response(res);
    free(path);

    return final_response;
}
