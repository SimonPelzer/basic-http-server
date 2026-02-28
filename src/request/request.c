#include "request.h"


int validate_request(string *first_line_str, string *full_request) {
    if (first_line_str == NULL || first_line_str->str == NULL || full_request == NULL || full_request->str == NULL ||
        full_request->len == 0 || first_line_str->len == 0) {
        return 0;
    }



    // Prüfen, ob alle Zeichen ASCII sind
    for (int i = 0; i < full_request->len; i++) {
        if (!isascii(full_request->str[i])) {
            return 0;
        }
    }

    const char *terminator = "\r\n\r\n";
    size_t terminator_len = 4;
    char *terminator_pos = NULL;

    // Suchen nach dem ersten Vorkommen von \r\n\r\n
    if (full_request->len >= terminator_len) {
        for (size_t i = 0; i <= full_request->len - terminator_len; ++i) {
            if (memcmp(full_request->str + i, terminator, terminator_len) == 0) {
                terminator_pos = full_request->str + i;
                break;
            }
        }
    }

    if (terminator_pos == NULL) {
        // Kein \r\n\r\n gefunden, Anfrage ist ungültig.
        return 0;
    }

    // Prüfen, ob nach dem ersten \r\n\r\n weitere Daten folgen.
    size_t terminator_end_index = (terminator_pos - full_request->str) + terminator_len;

    if (terminator_end_index < full_request->len) {
        // Es gibt Daten nach dem Ende der Header. Deswegen reallozieren wir den Speicher vom Request und ignorieren den Body.
        char *new_ptr = realloc(full_request->str, terminator_end_index);
        if (new_ptr == NULL) {
            // realloc ist fehlgeschlagen; ursprünglicher Speicher ist noch gültig
            perror("realloc failed");
            exit(EXIT_FAILURE);
        }

        full_request->str = new_ptr;
        full_request->len = terminator_end_index;



    }

    // Prüfen auf genau zwei Leerzeichen in der ersten Zeile
    unsigned int space_count = 0;
    for (unsigned int i = 0; i < first_line_str->len; i++) {
        if (first_line_str->str[i] == ' ') {
            space_count++;
        }
    }

    if (space_count != 2) {
        return 0;
    }

    // Keine führenden oder nachfolgenden Leerzeichen in der ersten Zeile
    if (first_line_str->str[0] == ' ' || first_line_str->str[first_line_str->len - 1] == ' ') {
        return 0;
    }

    // Keine zwei aufeinanderfolgenden Leerzeichen oder Schrägstriche
    for (unsigned int i = 0; i < first_line_str->len - 1; i++) {
        if (first_line_str->str[i] == ' ' && first_line_str->str[i + 1] == ' ') {
            return 0;
        }
        if (first_line_str->str[i] == '/' && first_line_str->str[i + 1] == '/') {
            return 0;
        }
    }
    return 1;
}

string *extract_first_http_line(const string *full_request_str) {
    if (full_request_str == NULL || full_request_str->str == NULL) {
        return NULL;
    }

    size_t end_of_first_line_lf_pos = find_char_in_string(full_request_str, '\n', 0);
    size_t first_line_length;

    if (end_of_first_line_lf_pos == full_request_str->len) {
        // Kein '\n' gefunden, die gesamte Eingabe wird als eine Zeile betrachtet
        first_line_length = full_request_str->len;
    } else {
        // '\n' gefunden, dies ist das Ende der logischen Zeile (oder kurz danach)
        first_line_length = end_of_first_line_lf_pos;
    }

    // Überprüfen auf ein vorangehendes '\r'
    if (first_line_length > 0 && full_request_str->str[first_line_length - 1] == '\r') {
        first_line_length--;
    }

    string *first_line_str = cpy_str(full_request_str->str, first_line_length);

    return first_line_str;
}


//
// Funktionen zum Parsen der dynamischen Werte (Methode, Ressource etc.)
//

int parse_request_method(string *request_line, struct request *req) {
    if (request_line == NULL || request_line->str == NULL || request_line->len == 0 || req == NULL) {
        return 0; // Ungültige Eingabe

    }

    // 1. Finde das erste Leerzeichen
    size_t first_space_pos = find_char_in_string(request_line, ' ', 0);

    // Prüfe auf gültiges Format (Leerzeichen muss existieren und Methode darf nicht leer sein)
    if (first_space_pos == 0 || first_space_pos == request_line->len) {
        // Kein Leerzeichen gefunden oder Methode ist leer (Leerzeichen am Anfang)
        // oder der String besteht nur aus der Methode ohne Leerzeichen dahinter (ungültige HTTP-Request-Zeile)
        if (req->method != NULL) {
            free_str(req->method);
        }
        req->method = NULL;
        return 0;
    }

    // 2. Bestimme Länge und Zeiger auf den extrahierten Methoden-Token
    size_t method_len = first_space_pos;
    char *method_ptr = request_line->str; // Methode beginnt am Anfang des request_line

    // 3. Alten Wert von req->method freigeben, falls vorhanden
    if (req->method != NULL) {
        free_str(req->method);
        req->method = NULL;
    }

    // 4. Methode exakt so kopieren, wie sie im Request steht
    req->method = cpy_str(method_ptr, method_len);

    return 1; // Erfolg
}

int parse_request_ressource(string *request_line, struct request *req) {
    if (request_line == NULL || request_line->str == NULL || request_line->len == 0) {
        return 0;
    }

    char *line_data = request_line->str;
    size_t line_len = request_line->len;

    // 1. Finde das erste Leerzeichen
    size_t first_space_pos = find_char_in_string(request_line, ' ', 0);
    if (first_space_pos == line_len || first_space_pos + 1 >= line_len) {
        return 0; // Ungültiges Format
    }

    // 2. Finde das zweite Leerzeichen (oder Zeilenende)
    size_t resource_start_pos = first_space_pos + 1;
    size_t resource_end_pos = find_char_in_string(request_line, ' ', resource_start_pos);

    // Wenn kein zweites Leerzeichen -> bis \r oder Ende
    if (resource_end_pos == line_len) {
        resource_end_pos = find_char_in_string(request_line, '\r', resource_start_pos);
        if (resource_end_pos == line_len) {
            resource_end_pos = line_len; // Bis zum Ende des Originalstrings
        }
    }

    // 3. Berechne die Länge der Ressource
    if (resource_end_pos <= resource_start_pos) {
        return 0; // Ressource leer oder ungültig
    }
    size_t resource_len = resource_end_pos - resource_start_pos;

    req->resource = cpy_str(line_data + resource_start_pos, resource_len);
    return 1;
}

int parse_request_protocol(string *request_line, struct request *req) {
    if (request_line == NULL || request_line->str == NULL || request_line->len == 0) {
        return 0;
    }

    char *line_data = request_line->str;
    size_t line_len = request_line->len;

    // 1. Finde das erste Leerzeichen
    size_t first_space_pos = find_char_in_string(request_line, ' ', 0);
    if (first_space_pos == line_len || first_space_pos + 1 >= line_len) {
        return 0; // Ungültiges Format
    }

    // 2. Finde das zweite Leerzeichen (Start des Protokolls ist danach)
    size_t second_space_pos = find_char_in_string(request_line, ' ', first_space_pos + 1);
    if (second_space_pos == line_len || // Kein zweites Leerzeichen
        second_space_pos + 1 >= line_len) {
        return 0; // Ungültiges Format für HTTP/1.x
    }

    // Start des Protokolls ist das Zeichen *nach* dem zweiten Leerzeichen
    size_t protocol_start_pos = second_space_pos + 1;

    // 3. Finde das Ende des Protokolls (normalerweise vor '\r')
    size_t protocol_end_pos = find_char_in_string(request_line, '\r', protocol_start_pos);

    // Wenn kein '\r' gefunden wird, nehmen wir das Ende des Strings an
    if (protocol_end_pos == line_len) {
        protocol_end_pos = line_len;
    }

    // 4. Berechne die Länge des Protokolls
    if (protocol_end_pos <= protocol_start_pos) {
        return 0; // Protokoll wäre leer oder ungültig

    }
    size_t protocol_len = protocol_end_pos - protocol_start_pos;


    req->protocol = cpy_str(line_data + protocol_start_pos, protocol_len);
    return 1;
}

void parse_request_host(string *full_request_str, struct request *req) {
    if (full_request_str == NULL || full_request_str->str == NULL || req == NULL) {
        return;
    }

    // Sicherstellen, dass req->host sauber ist, falls es bereits (fälschlicherweise) gesetzt wurde
    if (req->host != NULL) {
        free_str(req->host);
        req->host = NULL;
    }

    const char *current_char_ptr = full_request_str->str;
    const char *request_end_ptr = full_request_str->str + full_request_str->len;
    const char *host_keyword = "Host:";
    size_t host_keyword_len = strlen(host_keyword);

    while (current_char_ptr < request_end_ptr) {
        const char *line_start_ptr = current_char_ptr;
        const char *line_end_ptr = current_char_ptr;

        // Finde das Ende der aktuellen Zeile ( suche nach '\n')
        while (line_end_ptr < request_end_ptr && *line_end_ptr != '\n') {
            line_end_ptr++;
        }

        // Setze current_char_ptr auf den Anfang der nächsten Zeile für die nächste Iteration
        if (line_end_ptr < request_end_ptr) {
            current_char_ptr = line_end_ptr + 1; // Gehe zum Zeichen nach '\n'
        } else {
            current_char_ptr = request_end_ptr; // Ende des Requests erreicht
        }

        size_t current_line_len = line_end_ptr - line_start_ptr;

        // Entferne ein eventuelles '\r' am Zeilenende
        if (current_line_len > 0 && *(line_start_ptr + current_line_len - 1) == '\r') {
            current_line_len--;
        }

        // Prüfe, ob die Zeile mit "Host:" beginnt (case-insensitiv)
        if (current_line_len > host_keyword_len && strncasecmp_custom(line_start_ptr, host_keyword, host_keyword_len) ==
                                                   0) {
            const char *value_ptr = line_start_ptr + host_keyword_len;
            size_t value_len = current_line_len - host_keyword_len;

            // 1. Führende Leerzeichen überspringen
            while (value_len > 0 && isspace((unsigned char) *value_ptr)) {
                value_ptr++;
                value_len--;
            }

            // 2. Nachfolgende Leerzeichen entfernen (durch Anpassen der Länge)
            while (value_len > 0 && isspace((unsigned char) *(value_ptr + value_len - 1))) {
                value_len--;
            }

            if (value_len == 0) {
                // Host-Wert ist leer oder bestand nur aus Leerzeichen
                // req->host bleibt NULL, wie initialisiert
                return;
            }

            // Temporären Puffer für den Host-Wert erstellen, um den Port zu entfernen (falls vorhanden)
            char *temp_host_buffer = (char *) malloc(value_len + 1);
            if (temp_host_buffer == NULL) {
                return;

            }
            memcpy(temp_host_buffer, value_ptr, value_len);
            temp_host_buffer[value_len] = '\0'; // Null-terminieren für C-String-Funktionen

            char *host_to_store_ptr = temp_host_buffer;
            size_t host_len_to_store = value_len;

            // 3. Port entfernen
            char *last_colon = NULL;
            // Suche den letzten Doppelpunkt, um Fälle wie IPv6-Adressen besser zu handhaben.
            for (size_t i = 0; i < host_len_to_store; ++i) {
                if (host_to_store_ptr[i] == ':') {
                    last_colon = host_to_store_ptr + i;
                }
            }

            if (last_colon != NULL) {
                // Überprüfe, ob der Doppelpunkt Teil eines Ports ist
                char *potential_port_start = last_colon + 1;
                int port_is_valid_format = 0;

                if (potential_port_start < host_to_store_ptr + host_len_to_store) {
                    // Gibt es Zeichen nach dem ':'?
                    port_is_valid_format = 1; // Annahme: ist ein Port
                    for (char *p_char = potential_port_start; p_char < host_to_store_ptr + host_len_to_store; ++
                            p_char) {
                        if (!isdigit((unsigned char) *p_char)) {
                            port_is_valid_format = 0; // Kein reiner Zahlen-Port
                            break;
                        }
                    }
                }

                if (port_is_valid_format) {
                    // Spezifische Prüfung für IPv6-Adressen in eckigen Klammern: Host: [::1]:8080
                    // Der Doppelpunkt für den Port muss *nach* der schließenden Klammer sein.
                    if (host_to_store_ptr[0] == '[') {
                        char *closing_bracket = strchr(host_to_store_ptr, ']');
                        // strchr sucht nach dem ersten Vorkommen
                        if (closing_bracket == NULL || last_colon < closing_bracket) {
                            // Doppelpunkt ist innerhalb der Klammer oder schließende Klammer fehlt -> kein Port hier abschneiden
                            port_is_valid_format = 0;
                        }
                    }

                    if (port_is_valid_format) {
                        host_len_to_store = last_colon - host_to_store_ptr; // Länge bis zum Doppelpunkt
                        temp_host_buffer[host_len_to_store] = '\0'; // Sicherstellen, dass es für cpy_str korrekt ist
                    }
                }
            }

            if (host_len_to_store > 0) {
                req->host = cpy_str(host_to_store_ptr, host_len_to_store);
            }

            free(temp_host_buffer); // Temporären Puffer freigeben
            // Host-Header gefunden und verarbeitet, Funktion beenden.
            return;
        }
    }
    // Kein Host-Header gefunden oder Host-Wert war leer, req->host bleibt NULL.
}

void parse_request_authorization(string *full_request_str, struct request *req) {
    if (full_request_str == NULL || full_request_str->str == NULL || req == NULL) {
        return;
    }

    // Sicherstellen, dass req->authorization sauber ist, falls es bereits (fälschlicherweise) gesetzt wurde
    if (req->authorization != NULL) {
        free_str(req->authorization);
    }

    const char *current_char_ptr = full_request_str->str;
    const char *request_end_ptr = full_request_str->str + full_request_str->len;
    const char *authorization_keyword = "Authorization:";
    size_t authorization_keyword_len = strlen(authorization_keyword);

    while (current_char_ptr < request_end_ptr) {
        const char *line_start_ptr = current_char_ptr;
        const char *line_end_ptr = current_char_ptr;

        // Finde das Ende der aktuellen Zeile ( suche nach '\n')
        while (line_end_ptr < request_end_ptr && *line_end_ptr != '\n') {
            line_end_ptr++;
        }

        // Setze current_char_ptr auf den Anfang der nächsten Zeile für die nächste Iteration
        if (line_end_ptr < request_end_ptr) {
            current_char_ptr = line_end_ptr + 1; // Gehe zum Zeichen nach '\n'
        } else {
            current_char_ptr = request_end_ptr; // Ende des Requests erreicht
        }

        size_t current_line_len = line_end_ptr - line_start_ptr;

        // Entferne ein eventuelles '\r' am Zeilenende
        if (current_line_len > 0 && *(line_start_ptr + current_line_len - 1) == '\r') {
            current_line_len--;
        }

        // Prüfe, ob die Zeile mit "Authorization:" beginnt (case-insensitiv)
        if (current_line_len > authorization_keyword_len &&
            strncasecmp_custom(line_start_ptr, authorization_keyword, authorization_keyword_len) == 0) {
            const char *value_ptr = line_start_ptr + authorization_keyword_len;
            size_t value_len = current_line_len - authorization_keyword_len;
            size_t space_counter = 0;


            if (value_len > 0) {
                const char *prefix = " Basic ";
                size_t prefix_len = strlen(prefix);

                // Prüfe, ob der Wert mit "Basic " beginnt (case-insensitiv)
                if (value_len > prefix_len &&
                    strncasecmp_custom(value_ptr, prefix, prefix_len) == 0) {
                    // Entferne das Präfix " Basic "
                    value_ptr += prefix_len;
                    value_len -= prefix_len;

                    // Führende Leerzeichen nach "Basic" erneut entfernen
                    if (value_ptr[0] == ' ' || value_ptr[value_len - 1] == ' ') {
                        req->is_valid = 0;
                    }
                    free_str(req->authorization); // Gibt Speicher nur frei, wenn es bereits gesetzt war
                    req->authorization = cpy_str(value_ptr, value_len);
                } else {
                    req->is_valid = 0;
                }
            }
        }
    }
}

void resource_decode_struct(const struct string *input, struct string *output) {
    if (!input || !output) return;
    // Allocate or resize output buffer to input length (max needed)
    char *buf = realloc(output->str, input->len);
    if (!buf) {
        // Allocation failure: leave output unchanged
        return;
    }
    output->str = buf;
    size_t i = 0; // read index
    size_t j = 0; // write index (never exceed input->len)
    while (i < input->len) {
        if (input->str[i] == '%') {
            if (i + 2 < input->len &&
                isxdigit(input->str[i + 1]) &&
                isxdigit(input->str[i + 2])) {
                // Decode hex number
                char hex[3] = {input->str[i + 1], input->str[i + 2], '\0'};
                char decoded_char = (char) strtol(hex, NULL, 16);
                output->str[j++] = decoded_char; // Write decoded character
                i += 3; // Move past the %XX
            } else {
                // Invalid % encoding, copy literally
                output->str[j++] = input->str[i++];
            }
        } else if (input->str[i] == '+') {
            // '+' maps to space
            output->str[j++] = ' ';
            i++;
        } else {
            output->str[j++] = input->str[i++]; // Copy regular character
        }
    }
    output->len = j; // Set the length of the output string
    // Clear any leftover bytes beyond j to avoid garbage
    for (size_t k = j; k < input->len; k++) {
        output->str[k] = 0; // Optional: clear remaining buffer
    }
}


void free_request(struct request *req) {
    if (req == NULL) {
        return;
    }
    free_str(req->method);
    free_str(req->protocol);
    free_str(req->resource);
    free_str(req->host);
    if (req->authorization != NULL) {
        free_str(req->authorization);
    }
    free(req);
}


// request parsen und request-struct befüllen
struct request *parse_request(string *request) {
    // Erstellen eines leeren request-Structs
    struct request *req_str = calloc(1, sizeof(struct request));
    req_str->is_valid = 1;

    string *first_line_str = extract_first_http_line(request);

    if (!validate_request(first_line_str, request)) {
        free_str(first_line_str);
        req_str->is_valid = 0;
        return req_str;
    }

    // 1. HTTP-Methode parsen
    if (!parse_request_method(first_line_str, req_str)) {
        free_str(req_str->method);
        req_str->method = NULL;
        req_str->is_valid = 0;
    }

    //  2. Ressource parsen
    if (!parse_request_ressource(first_line_str, req_str)) {
        free_str(req_str->resource);
        req_str->resource = NULL;
        req_str->is_valid = 0;
    }

    // 3. Protokoll parsen
    if (!parse_request_protocol(first_line_str, req_str)) {
        free_str(req_str->protocol);
        req_str->protocol = NULL;
        req_str->is_valid = 0;
    }

    free_str(first_line_str);

    // 4. Host parsen
    parse_request_host(request, req_str);

    //5. Authorization parsen
    parse_request_authorization(request, req_str);

    //6. Ressource encoden
    if (req_str->resource != NULL) {
        string *resource = cpy_str(req_str->resource->str, req_str->resource->len);
        resource_decode_struct(resource, req_str->resource);
        free_str(resource);
    }
    return req_str;
}
