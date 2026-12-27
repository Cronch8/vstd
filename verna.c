// Verna: eg Vivian's arenas

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <sys/mman.h>

#define true 1
#define false 0

//#define VERNA_DEBUGGING 1

typedef struct arena {
    void* base;
    int   offset;
    int   capacity;
#ifdef VERNA_DEBUGGING
    int*  guard_indexes;
#endif
} arena;

/* TODO:
- get rid of stdlib, instead allocate everything in pages
- make a mode that will write magic values to check for overwrites and a function that when called will check if any have been touched.
*/
 

#define VERNA_OVERALLOCATION 64

static inline int _arena_calculate_allocation_size(int capacity)
{
#ifdef VERNA_DEBUGGING
    return capacity + (capacity * sizeof(int)) + (2 * VERNA_OVERALLOCATION);
#else
    return capacity;
#endif
}

// will return a zero-capacity arena when asking for too much memory
arena verna_arena_create(int capacity)
{
    arena arena = { 0 };
#ifdef VERNA_DEBUGGING
    //int rounded_size = (capacity * sizeof(int)) + ((capacity * sizeof(int)) % 4096);
    //arena.guard_indexes = mmap(0, 
    arena.guard_indexes = malloc(capacity * sizeof(int));
    memset(arena.guard_indexes, 0x00, capacity * sizeof(int)); // zero value means it's an unused index
    if (arena.guard_indexes == 0)
    {
        printf("Cant allocate enough space for guard values in arena");
        assert(false);
    }
#endif
    arena.base = malloc(_arena_calculate_allocation_size(capacity));
    memset(arena.base, 0xcd, _arena_calculate_allocation_size(capacity));
    if (arena.base != 0)
    {
        arena.capacity = capacity;
    }
#ifdef VERNA_DEBUGGING
    arena.base = (char*) arena.base + VERNA_OVERALLOCATION;
#endif
    return arena;
}

// When cant allocate enough memory, will return nullpointer
void* verna_arena_allocate(arena* arena, int bytes)
{
    if ((bytes + arena->offset) <= arena->capacity)
    {
#ifdef VERNA_DEBUGGING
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

#ifdef VERNA_DEBUGGING
#define verna_arena_validate_overruns(arena) _arena_validate_overruns((arena), __LINE__, __FILE__)

void _verna_arena_validate_overruns(arena* arena, long int line, char* file)
{
    // check overallocation guards in front of arena
    for (int i = -VERNA_OVERALLOCATION; i < 0; i++)
    {
        if (((unsigned char*) arena->base)[i] != 0xcd)
        {
            printf("\n BEGINNING OF AN ARENA HAS BEEN OVERRUN (%s:%ld)\n", file, line);
            fflush(stdout);
            break;
        }
    }
    // check overallocation guards in after of arena
    for (int i = 0; i < VERNA_OVERALLOCATION; i++)
    {
        if (((unsigned char*) arena->base + arena->capacity + (arena->capacity * sizeof(int)))[i] != 0xcd)
        {
            printf("\n END OF AN ARENA HAS BEEN OVERRUN (%s:%ld)\n", file, line);
            fflush(stdout);
            break;
        }
    }

    // loop through all guard indexes and check them
    int* guard = arena->guard_indexes;
    for (int i = 0; *guard; i++)
    {
        if (((unsigned char*)arena->base)[*guard] != 0xcd)
        {
            printf("\n GUARD VALUE BETWEEN ALLOCATIONS NR %d AND %d HAS BEEN OVERWRITTEN (%s:%ld)\n", i, i+1, file, line);
            fflush(stdout);
            break;
        }
        guard++;
    }

    
    // check free slots before the overallocation and still yet-to-be-allocated space to see if it's been overwritten
    for (int i = (arena->offset - sizeof(int)); i < (arena->capacity + (arena->capacity * sizeof(int))); i++)
    {
        if (((unsigned char*) arena->base)[i] != 0xcd)
        {
            printf("\n GUARD VALUES BETWEEN LAST ALLOCATED CHUNK AND ARENA END WERE OVERWRITTEN (%s:%ld)\n", file, line);
            fflush(stdout);
            break;
        }
    }

}
#else
#define verna_arena_validate_overruns(arena) 
#endif // VERNA_DEBUGGING


