#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define true 1;
#define false 0;

#define ARENA_DEBUGGING 1

typedef struct arena {
    void* base;
    int offset;
    int capacity;
#ifdef ARENA_DEBUGGING
    int* guard_indexes;
#endif
} arena;

/* TODO:
- get rid of stdlib dependency
- make a mode that will write magic values to check for overwrites and a function that when called will check if any have been touched.
*/
 

#define ARENA_OVERALLOCATION 16

// will return a zero-capacity arena when asking for too much memory
arena arena_create(int capacity)
{
    arena arena = { 0 };
#ifdef ARENA_DEBUGGING
    arena.guard_indexes = malloc(capacity * sizeof(int));
    memset(arena.guard_indexes, 0x00, capacity * sizeof(int)); // zero value means it's an unused index
    if (arena.guard_indexes == 0)
    {
        printf("Cant allocate enough space for guard values in arena");
        exit(1);
    }
    capacity += (capacity * sizeof(int)) + (2 * ARENA_OVERALLOCATION);
    arena.base = malloc(capacity);
#endif
    memset(arena.base, 0xcd, capacity);
    if (arena.base != 0)
    {
        arena.capacity = capacity;
    }
#ifdef ARENA_DEBUGGING
    arena.base = (char*) arena.base + ARENA_OVERALLOCATION;
#endif
    return arena;
}

// When cant allocate enough memory, will return nullpointer
void* arena_allocate(arena* arena, int bytes)
{
    if ((bytes + arena->offset) <= arena->capacity)
    {
#ifdef ARENA_DEBUGGING
        void* final = (char*) arena->base + arena->offset + sizeof(int);
        int* guard = arena->guard_indexes;
        while (*guard) // find first unused guard index
        {
            guard++;
        }
        *guard = arena->offset;
        *(unsigned int*) ((char*) arena->base + arena->offset) = 0xcdcdcdcd;
        arena->offset += bytes + sizeof(int);
#else
        void* final = (char*) arena->base + arena->offset;
        arena->offset += bytes;
#endif
        return final;
    }
    return 0;
}

#define arena_validate_overruns(arena) _arena_validate_overruns((arena), __LINE__, __FILE__)

void _arena_validate_overruns(arena* arena, long int line, char* file)
{
    //todo:
    // - check overallocation guards
    // - loop through all guard indexes and check them
    char* allocation_start = (char*)arena->base - ARENA_OVERALLOCATION;
    for (int i = -ARENA_OVERALLOCATION; i < 0; i++)
    {
        if (((unsigned char*) arena->base)[i] != 0xcd)
        {
            printf(" BEGINNING OF AN ARENA HAS BEEN OVERRUN (at %s line %d)\n", file, line);
            fflush(stdout);
        }
        allocation_start++;
    }
}
