#ifndef IMPL_VERNAS
#define IMPL_VERNAS

/* Verna: eg Vivian's arenas.
 memory layout in debug mode:
                                                          (from base)
         base            base+overalloc                      offset         overalloc+capacity   overalloc*2+capacity
           |------------------|--------------------------------|--------------------|----------------------|
           |                  |alloc| |allecated| |a| |alloca| |                    |                      |
           --------------------------|-----------|---|--------|---------------------------------------------
                                   guard      guard guard   guard
*/


#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <stdint.h>

#define true 1
#define false 0
#define bool8 uint8_t
#define local static
#define persistent static

typedef struct arena {
    void*  base;
    int*   guard_indexes;
    int    offset;
    int    capacity;
} arena;

/* TODO:
- get rid of stdlib, instead allocate everything in pages
- make a mode that will write magic values to check for overwrites and a function that when called will check if any have been touched.
*/

#define VERNA_OVERALLOCATION 64
#define VERNA_GUARD_SIZE 4

arena _create_main_arena(arena arena, int capacity)
{
    int real_size = capacity + (capacity * VERNA_GUARD_SIZE) + (2 * VERNA_OVERALLOCATION);
    arena.base = malloc(real_size);
    if (arena.base == 0)
    {
        printf("Cant allocate arena\n");
        fflush(stdout);
        assert(false);
    }
    memset(arena.base, 0xcd, real_size);
    if (arena.base != 0)
    {
        arena.capacity = capacity;
    }
    return arena;
}
// will return a zero-capacity arena when asking for too much memory
arena verna_create(int capacity)
{
    arena arena = { 0 };
    return _create_main_arena(arena, capacity);
}

arena verna_create_guards(int capacity)
{
    arena arena = { 0 };
    int guard_index_buffer_size = capacity * sizeof(int);
    arena.guard_indexes = malloc(guard_index_buffer_size);
    if (arena.guard_indexes == 0)
    {
        printf("Cant allocate enough space for guard values in arena\n");
        fflush(stdout);
        assert(false);
    }
    memset(arena.guard_indexes, 0x00, guard_index_buffer_size); // zero value means it's an unused index
    arena.offset = VERNA_OVERALLOCATION;
    return _create_main_arena(arena, capacity);
}

// When cant allocate enough memory, will return nullpointer
void* verna_allocate(arena* arena, int bytes)
{
    // TODO: make the allocation work with non-guard values with the same 
    // code path as without
    if ((bytes + arena->offset) <= (arena->capacity + VERNA_OVERALLOCATION))
    {
        void* final = (char*) arena->base + arena->offset;
        if (arena->guard_indexes != 0) // if guards are enabled
        {
            int* guard = arena->guard_indexes;
            // find first unused guard index
            while (*guard)
            {
                guard++;
            }
            *guard = arena->offset - VERNA_GUARD_SIZE;
        }
        arena->offset += bytes + VERNA_GUARD_SIZE;
        return final;
    }
    return 0;
}

void verna_free(arena* arena)
{
    if ((arena->base == 0) || (arena->capacity == 0))
    {
        assert(false);
    }
    free(arena->base);
#if VERNA_DEBUGGING
    free(arena->guard_indexes);
#endif // VERNA_DEBUGGING
    arena->base = 0;
    arena->capacity = 0;
}

#define verna_validate_overruns(arena) _verna_validate_overruns((arena), __LINE__, __FILE__)

void _verna_validate_overruns(arena* arena, long int line, char* file)
{
    if (arena->guard_indexes)
    {
        bool8 values_have_been_overrun = false;
        // check over written guards in front of arena
        for (int i = 0; i < VERNA_OVERALLOCATION; i++)
        {
            if (((unsigned char*) arena->base)[i] != 0xcd)
            {
                printf("\n BEGINNING OF AN ARENA HAS BEEN OVERRUN (%s:%ld)\n", file, line);
                values_have_been_overrun = true;
            }
        }

        // loop through all guard indexes and check them
        int* guard = arena->guard_indexes;
        for (int i = 0; *guard; i++)
        {
            // TODO: currently only checks first byte of the gurad value, check all of the bytes!
            if (((unsigned char*)arena->base)[*guard] != 0xcd)
            {
                printf("\n GUARD VALUE BETWEEN ALLOCATIONS NR %d AND %d HAS BEEN OVERRUN (%s:%ld)\n", i, i+1, file, line);
                values_have_been_overrun = true;
            }
            guard++;
        }
        // check over written guards after the end of the arena
        for (int i = 0; i < VERNA_OVERALLOCATION; i++)
        {
            if (((unsigned char*) arena->base + arena->capacity + (arena->capacity * sizeof(int)))[i] != 0xcd)
            {
                printf("\n END OF AN ARENA HAS BEEN OVERRUN (%s:%ld)\n", file, line);
                values_have_been_overrun = true;
            }
        }

        // check yet-to-be-allocated space to see if it's been writen into
        for (unsigned int i = (arena->offset - sizeof(int)); i < (arena->capacity + (arena->capacity * sizeof(int))); i++)
        {
            if (((unsigned char*) arena->base)[i] != 0xcd)
            {
                printf("\n UNALLOCATED ARENA SPACE HAS BEEN OVERRUN (%s:%ld)\n", file, line);
                values_have_been_overrun = true;
            }
        }

        if (values_have_been_overrun)
        {
            fflush(stdout);
            assert(false);
        }
    }
}


#endif // IMPL_VERNAS 
