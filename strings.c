
#include <unistd.h>
#include "verna.c"


typedef struct string {
    size_t length;
    char* v;
} string;

string S(char* c_string) {
    size_t length = 0;
    while (c_string[length])
        ++length;
    string str = { 0 };
    str.v = c_string;
    str.length = length;
    return str;
}

char* s(arena ar, string str) {
    char* c_str = verna_allocate(&ar, str.length + 1);
    if (c_str != 0)
    {
        memcpy(c_str, str.v, str.length + 1);
        c_str[str.length] = 0;
        return c_str;
    }
    else assert(false);
}

void vstd_print(string str) { write(1, str.v, str.length); }
