
#include <stddef.h>
#include <unistd.h>

#include "verna.c"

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

    arena arena = verna_arena_create(128);
    int* alloc1 = verna_arena_allocate(&arena, sizeof(int));
    int* alloc2 = verna_arena_allocate(&arena, 4*sizeof(int));
    *alloc1 = 0b01010101010101010101010101010101;
    alloc1[0]  = 42; printf("0"); fflush(stdout);
    alloc1[-1]  = 42; printf("-1"); fflush(stdout);
    alloc1[-2]  = 42; printf("-2"); fflush(stdout);
    alloc1[-3]  = 42; printf("-3"); fflush(stdout);
    alloc1[-4]  = 42; printf("-4"); fflush(stdout);
    alloc1[-5]  = 42;printf("-5"); fflush(stdout);
    alloc1[-6]  = 42;printf("-6"); fflush(stdout);
    alloc1[-7]  = 42;printf("-7"); fflush(stdout);
    alloc1[-8]  = 42;printf("-8"); fflush(stdout);
    alloc1[-9]  = 42;printf("-9"); fflush(stdout);
    alloc1[-10] = 42;printf("-10"); fflush(stdout);
    alloc1[-11] = 42;printf("-11"); fflush(stdout);
    alloc1[-12] = 42;printf("-12"); fflush(stdout);
    alloc1[-13] = 42;printf("-13"); fflush(stdout);
    alloc1[-14] = 42;printf("-14"); fflush(stdout);
    alloc1[-15] = 42;printf("-15"); fflush(stdout);
    alloc1[-16] = 42;printf("-16"); fflush(stdout);
    alloc1[-17] = 42;printf("-17"); fflush(stdout);
    alloc1[-18] = 42;printf("-18"); fflush(stdout);
    alloc1[-19] = 42;printf("-19"); fflush(stdout);
    alloc1[-20] = 42;printf("-20"); fflush(stdout);
    alloc1[-21] = 42;printf("-21"); fflush(stdout);
    alloc1[-22] = 42;printf("-22"); fflush(stdout);
    alloc1[-23] = 42;printf("-23"); fflush(stdout);
    alloc1[-24] = 42;printf("-24"); fflush(stdout);
    alloc1[-25] = 42;printf("-25"); fflush(stdout);
    alloc1[-26] = 42;printf("-26"); fflush(stdout);
    alloc1[-27] = 42;printf("-27"); fflush(stdout);
    alloc1[-28] = 42;printf("-28"); fflush(stdout);
    alloc1[-29] = 42;printf("-29"); fflush(stdout);
    alloc1[-30] = 42;printf("-30"); fflush(stdout);
    alloc1[-31] = 42;printf("-31"); fflush(stdout);
    alloc1[-32] = 42;printf("-32"); fflush(stdout);
    alloc1[-33] = 42;printf("-33"); fflush(stdout);
    alloc1[-34] = 42;printf("-34"); fflush(stdout);
    alloc1[-35] = 42;printf("-35"); fflush(stdout);
    alloc1[-36] = 42;printf("-36"); fflush(stdout);
    alloc1[-37] = 42;printf("-37"); fflush(stdout);
    verna_arena_validate_overruns(&arena);
    //alloc1[950] = 42; // this should segfault but doesnt?
    //for (int i = 0;i < 200;i++)
    //{
    //    printf("i: %d", i);
    //    fflush(stdout);
    //    alloc1[i] = 42;
    //    arena_validate_overruns(&arena);
    //}
    alloc2[0] = 1;
    alloc2[1] = 1;
    alloc2[2] = 1;
    alloc2[3] = 1;
    verna_arena_validate_overruns(&arena);
    alloc2[4] = 1; // out of bounds write
    printf("memory printout: ");
    for (int i = 0; i < 64+32; i++)
    {
        if ((i % 4) == 0)
        {
            printf(" ");
        }
        if ((i % (4*4)) == 0)
        {
            printf("\n");
        }
        printf("%c", ((char*)arena.base)[i-16]);
    }

    return 0;
}
