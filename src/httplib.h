#ifndef ECHO_SERVER_HTTPLIB_H
#define ECHO_SERVER_HTTPLIB_H
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct string {
    size_t len;
    char* str;
};
typedef struct string string;

size_t find_char_in_string(const string *s, char c, size_t start_pos);
string* str_cat(string* dest, const char* src, size_t len);
string* _new_string();
void print_string(string* str);
string* cpy_str(const char* src, size_t len);
void free_str(string* str);
size_t get_length(string* str);
char* get_char_str(string* str);
string* toLower(string* str);
string* sizeT_toString(size_t num, size_t len);
size_t digit_count(size_t num);
int string_compare_len(const struct string* s, const char* cstr, size_t cstr_len);
int strncasecmp_custom(const char *s1, const char *s2, size_t n);
char* string_to_cstr(string* s);



#endif //ECHO_SERVER_HTTPLIB_H
