
//#define VERNA_DEBUGGING 1
#include "verna_1.c"

void main(void)
{
    printf("allocation (5th is overallocated): ");
    fflush(stdout);
    arena test_arena = verna_create(40);
    void* _1 = verna_allocate(&test_arena, 10);
    void* _2 = verna_allocate(&test_arena, 10);
    void* _3 = verna_allocate(&test_arena, 10);
    void* _4 = verna_allocate(&test_arena, 10);
    void* _5 = verna_allocate(&test_arena, 1);
    if (_1 != 0) printf("1");
    else printf("X");
    if (_2 != 0) printf("2");
    else printf("X");
    if (_3 != 0) printf("3");
    else printf("X");
    if (_4 != 0) printf("4");
    else printf("X");
    if (_5 == 0) printf("5");
    else printf("X");
    printf("\n");
    fflush(stdout);

    printf("alloc after free: ");
    fflush(stdout);
    verna_free(&test_arena);
    void* _6 = verna_allocate(&test_arena, 1);
    if (_6 == 0)
    {
        printf("works\n");
    }
    else
    {
        printf("BROKE\n");
    }
}
