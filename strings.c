
#include <stddef.h>
#include <unistd.h>

typedef struct {
    size_t length;
    char* v;
} string;

string S(char* c_string) {
    size_t length = 0;
    while (c_string[length])
        ++length;
    string str = {};
    str.v = c_string;
    str.length = length;
    return str;
}

void vstd_print_stdout_unsafe(string str) { write(1, str.v, str.length); }

int main() {
    vstd_print_stdout_unsafe(S("Look ma it's a DIY print function!\n"));
    vstd_print_stdout_unsafe(S("\n"));
    vstd_print_stdout_unsafe(S("and it actually works.. wow\n"));
    return 0;
}
