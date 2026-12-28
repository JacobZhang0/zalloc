#include <sys/mman.h>
#include <stdio.h>
#include "../include/zalloc.h"

typedef struct BlockHeader {
    size_t size;
    struct BlockHeader *next;
} BlockHeader;

static void *arena_start = NULL;
static size_t arena_size = 0;
static BlockHeader *freelist = NULL;

void *arena_init(size_t size)
{
    if (arena_start != NULL) {
        return NULL;
    }
    size_t valid_size = size;
    if (valid_size < sizeof(BlockHeader)) {
        return NULL;
    }
    if (valid_size % 16 != 0) {
        valid_size = valid_size - (valid_size % 16);
    }
    void *arena = mmap(NULL, valid_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (arena == MAP_FAILED) {
        return NULL;
    }
    arena_start = arena;
    arena_size = valid_size;
    BlockHeader *header = arena_start;
    header->size = arena_size;
    header->next = NULL;
    freelist = header;
    return arena;
}

void arena_destroy(void)
{
    if (arena_start == NULL) {
        return;
    }
    else if (munmap(arena_start, arena_size) == -1) {
        perror("munmap failed");
    }
    else {
        arena_start = NULL;
        arena_size = 0;
        freelist = NULL;
    }
}