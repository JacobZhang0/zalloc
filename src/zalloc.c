#include <sys/mman.h>
#include <stdlib.h>
#include <stdio.h>
#include "../include/zalloc.h"

static void *arena_start = NULL;
static size_t arena_size = 0;

void *arena_init(size_t size);
void arena_destroy(void);

void *arena_init(size_t size)
{   
    void *arena = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (arena == MAP_FAILED) {
        return NULL;
    }
    arena_start = arena;
    arena_size = size;
    return arena;
}

void arena_destroy(void)
{
    if (munmap(arena_start, arena_size) == -1) {
        perror("munmap failed");
    }
    else {
        arena_start = NULL;
        arena_size = 0;
    }
}