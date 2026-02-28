#include <assert.h>
#include "httplib.h"
#include <ctype.h>


size_t find_char_in_string(const string *s, char c, size_t start_pos) {
    if (s == NULL || s->str == NULL || start_pos >= s->len) {
        return (s != NULL) ? s->len : 0;
    }
    for (size_t i = start_pos; i < s->len; ++i) {
        if (s->str[i] == c) {
            return i;
        }
    }
    return s->len; // Nicht gefunden
}

/**
 * Hängt einen String src mit der Länge len an einen bestehenden String dest an.
 *
 * @param dest An diesen String wird angehängt.
 * @param src Dieser String wird an dest angehängt.
 * @param len Die Länge von src.
 * @return string* Die konkatenierten Strings dest und src.
 */
string* str_cat(string* dest, const char* src, size_t len) {
    if (dest == NULL|| dest->len == 0) { //Fehlerfall, falls realloc die Pointer zu einem Nullzeiger macht
        printf("Zeiger ist Null oder übergebene Struktur ist leer");
        return NULL;
    }

    dest->str = realloc(dest->str, dest->len + len); //Reallozierung des Speicherplatz des übergebenen Pointers + Länge des neuen Pointers
    if (dest->str == NULL) { //Fehlerfall, falls realloc die Pointer zu einem Nullzeiger macht
        printf("Zeiger ist Null");
        return NULL;
    }


    memcpy(dest->str+dest->len, src, len);
    dest->len += len; //Längen der beiden zusammenfassen
    return dest;
}


/**
 * Erstellt einen neuen leeren String und gibt das Ergebnis zurück.
 * Im Fehlerfall (z. B. kein Speicher verfügbar), wird das Programm
 * beendet.
 *
 * Dies ist eine "interne" Funktion, die nur innerhalb der HTTPLib
 * aufgerufen werden sollte.
 *
 * @return string* Der neue leere String.
 */
string* _new_string() {
    string* str = calloc(sizeof(string), 1);
    if(str == NULL) {
        exit(2);
    }

    str->str = calloc(1, 1);
    if(str->str == NULL) {
        exit(3);
    }

    str->str[0] = '\0';

    str->len = 0;

    return str;
}

/**
 * Gibt einen String auf stdout aus.
 *
 * @param str Der auszugebende String.
 */
void print_string(string* str) {
    for(int i=0; i < str->len; i++) {
        putchar(str->str[i]);
    }
}

/**
 * Wandelt einen char-String src mit einer Länge len um
 * in einen String vom Typ *string. Im Fehlerfall wird das
 * Programm beendet.
 *
 * @param src Der Quell-String.
 * @param len Die Länge des Quell-Strings.
 * @return string* Ein Zeiger auf den neu erzeugten string.
 */
string* cpy_str(const char* src, size_t len) {

    assert(src != NULL);

    string* dest = calloc(sizeof(string), 1);
    if(dest == NULL) {
        exit(2);
    }

    dest->str = calloc(1, len);
    if(dest->str == NULL) {
        exit(3);
    }
    memcpy(dest->str, src, len);
    dest->len = len;

    return dest;
}

/**
 * Gibt den String str frei.
 *
 * @param str Der freizugebende String.
 */
void free_str(string* str) {
    if(str != NULL) {
        if(str->str != NULL) {
            free(str->str);
        }
        free(str);
    }
}

/**
 * Gibt die Länge des Strings str zurück.
 *
 * @param str Der String.
 * @return size_t Die Länge des Strings.
 */
size_t get_length(string* str) {
    assert(str != NULL);
    return str->len;
}

/**
 * Gibt einen Zeiger auf das char-Array des Strings str zurück.
 * Achtung, dieses char-Array ist nicht "null-terminiert"!
 *
 * @param str Der String.
 * @return char* Der Zeiger auf das char-Arrrays des String.
 */
char* get_char_str(string* str) {
    assert(str != NULL);
    return str->str;
}

/**
 * Alloziiert Speicher für einen neuen String, der eine Kopie des übergebenen Strings ist nur, dass der neue String nur
 * Kleinbuchstaben enthält. Wichtig: Der Speicherplatz wird nachher nicht wieder freigegeben, muss also vom Caller
 * wieder mit free_str freigegeben werden
 *
 * @param str der übergebene String der in Kleinbuchstaben übersetzt werden soll
 * @return gibt ein den alten String als Neuen in Kleinuchstaben zurück
 */
string* toLower(string* str) {
    int i=0;
    assert(str != NULL);
    assert(str->str != NULL);

    string* new = calloc(1, sizeof(string));
    if(new == NULL) {
        exit(-1);
    }
    new->str = calloc(str->len, 1);
    if(new->str == NULL) {
        exit(-1);
    }
    for(i = 0; i < str->len; i++) {
        new->str[i] = (char)tolower(str->str[i]);
    }
    new->len = str->len;
    return new;
}

/**
 * Wandelt eine sizeT Zahl um in einen string, wichtig die Funktion sollte nachher wieder freigegeben werden
 * @param num die Zahl die konvertiert werden soll
 * @param len die Länge der Zahl/Anzahl an Digits
 * @return gibt ein String zurück mit der Anzahl an Digits als len und die Zahl als char*
 */
string* sizeT_toString(size_t num, size_t len) {
    size_t size = len;
    assert(len > 0);
    string* str = calloc(sizeof(string), 1);
    str->len = len;
    str->str = calloc(len, sizeof(char));
    for (; size > 0; size--) {
        str->str[size - 1] = num % 10 + '0';
        num /= 10;
    }
    return str;

}

/**
 *
 * @param num Zahl von der die Digits gezählt werden solleb
 * @return Anzahl an Ziffern
 */
size_t digit_count(size_t num) {
    size_t count = 0;
    do {
        count++;
        num /= 10;
    } while (num != 0);
    return count;
}

/**
 * @brief Vergleicht einen `string`-Struct mit einem null-terminierten C-String bis zu einer angegebenen Länge.
 *
 * @param s Ein Zeiger auf das `string`-Struct.
 * @param cstr Ein Zeiger auf den null-terminierten C-String.
 * @param cstr_len Die Länge des C-Strings, die verglichen werden soll.
 * @return Ein negativer Wert, wenn `s` lexikografisch kleiner ist, 0, wenn sie gleich sind,
 *         oder ein positiver Wert, wenn `s` lexikografisch größer ist.
 */
int string_compare_len(const struct string* s, const char* cstr, size_t cstr_len) {
    if (!s || !cstr) {
        if (s == NULL && cstr == NULL) return 0;
        return s == NULL ? -1 : 1;
    }
    size_t min_len = (s->len < cstr_len) ? s->len : cstr_len;
    int cmp = memcmp(s->str, cstr, min_len);
    if (cmp != 0) {
        return cmp;
    }
    // If prefixes are equal, shorter string is lex less
    if (s->len < cstr_len) return -1;
    if (s->len > cstr_len) return +1;
    return 0;
}

/**
 * Überprüft unabhängig von Groß- und Kleinschreibung ob zwei char* bis zu einer gegebenen Länge gleich sind
 * @param s1 erster zu vergleichender char*
 * @param s2 zweiter zu vergleichender char*
 * @param n wie viele Zeichen verglichen werden
 * @return gibt 1 zurück wenn ungleich und null wenn die char* gleich sind.
 */
int strncasecmp_custom(const char *s1, const char *s2, size_t n) {
    for (size_t i = 0; i < n; i++) {
        char c1 = s1[i];
        char c2 = s2[i];
        if (c1 >= 'A' && c1 <= 'Z') c1 += 'a' - 'A';
        if (c2 >= 'A' && c2 <= 'Z') c2 += 'a' - 'A';
        if (c1 != c2) {
            return 1;
        }
    }
    return 0;
}


/**
 * @brief Erstellt eine null-terminierte C-String-Kopie des Inhalts eines string-Structs.
 *
 * Der zurückgegebene String muss vom Aufrufer mit free() freigegeben werden.
 * @param s Ein Zeiger auf das string-Struct, dessen Inhalt kopiert werden soll.
 * @return Ein Zeiger auf den neu allokierten, null-terminierten C-String oder NULL,
 * wenn das Eingabe-Struct/dessen Inhalt NULL ist oder die Speicherallokierung fehlschlägt.
 */
char* string_to_cstr(string* s) {
    if (s == NULL || s->str == NULL) {
        return NULL;
    }

    char* c_str = (char*)malloc(s->len + 1);
    if (c_str == NULL) {
        perror("Fehler bei der Speicherallokierung in string_to_cstr");
        return NULL; // Speicherallokierung fehlgeschlagen
    }

    memcpy(c_str, s->str, s->len);

    c_str[s->len] = '\0';

    return c_str;
}





