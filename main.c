
#include <stddef.h>
#include <unistd.h>

#include "arenas.c"

typedef struct {
    size_t length;
    char* v;
} string;

string S(char* c_string)
{
    size_t length = 0;
    while (c_string[length])
        ++length;
    string str = {};
    str.v = c_string;
    str.length = length;
    return str;
}

void vstd_print_stdout_unsafe(string str)
{
    write(1, str.v, str.length);
}

int main()
{
    //vstd_print_stdout_unsafe(S("Look ma it's a DIY print function!\n"));
    //vstd_print_stdout_unsafe(S("\n"));
    //vstd_print_stdout_unsafe(S("and it actually works.. wow\n"));

    arena arena = arena_create(128);
    int* alloc1 = arena_allocate(&arena, sizeof(int));
    int* alloc2 = arena_allocate(&arena, 4*sizeof(int));
    *alloc1 = 0b01010101010101010101010101010101;
    alloc2[0] = 1;
    alloc2[1] = 1;
    alloc2[2] = 1;
    alloc2[3] = 1;
    arena_validate_overruns(&arena);
    alloc2[4] = 1; // out of bounds write
    printf("memory printout: ");
    for (int i = 0; i < 64+32; i++)
    {
        if ((i % 4) == 0)
        {
            printf(" ");
        }
        if ((i % (8*4)) == 0)
        {
            printf("\n");
        }
        printf("%c", ((char*)arena.base)[i-16]);
    }

    return 0;
}
