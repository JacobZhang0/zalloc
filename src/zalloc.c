#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <stdio.h>
#include "../include/zalloc.h"
#include <stdbool.h>

typedef struct BlockHeader {
    size_t size;
    struct BlockHeader *next;
} BlockHeader;

static void *arena_start = NULL;
static size_t arena_size = 0;
static BlockHeader *freelist = NULL;

static size_t align_size(size_t size);
static bool min_valid_block_size(size_t valid_size);
static BlockHeader **find_first_fit(size_t size);
static bool split_block(BlockHeader **link, size_t size);

void *arena_init(size_t size)
{
    if (arena_start != NULL) {
        return NULL;
    }
    size_t valid_size = align_size(size);
    if (valid_size == 0 || !min_valid_block_size(valid_size)) {
        return NULL;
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

// Makes this a multiple of 16 bytes
static size_t align_size(size_t size)
{
    if (size == 0) {
        return 0;
    }

    size_t remainder = size % 16;
    if (remainder != 0) {
        size_t padding = 16 - remainder;
        if (size > SIZE_MAX - padding) { // Avoid overflow
            return 0;
        }

        size += padding;
    }
    return size;
}

static bool min_valid_block_size(size_t size)
{
    return size >= sizeof(BlockHeader);
}

static bool min_splittable_block_size(size_t size)
{
    return size >= sizeof(BlockHeader) + 16;
}

static BlockHeader **find_first_fit(size_t size)
{
    BlockHeader **link = &freelist;
    while (*link != NULL) {
        if ((*link)->size >= size) {
            return link;
        }
        link = &(*link)->next; // address of the next pointer
    }
    return NULL;
}

static bool split_block(BlockHeader **link, size_t size)
{

    BlockHeader *block = *link;

    size_t original_size = block->size;
    size_t new_size = original_size - size;

    if (!min_splittable_block_size(new_size)) {
        return false;
    }

    BlockHeader *new_block = (BlockHeader *)((char*) block + size);
    new_block->size = new_size;
    new_block->next = block->next; // store next block (untouched)

    *link = new_block; // replace block with new split block
    block->size = size;
    return true;
}

void *my_malloc(size_t size)
{
    if (size == 0) {
        return NULL;
    }
    if (arena_start == NULL) {
        return NULL;
    }
    size_t valid_size = align_size(size) + sizeof(BlockHeader);
    if (valid_size < size || valid_size == sizeof(BlockHeader)) {
        return NULL;
    }
    BlockHeader **link = find_first_fit(valid_size);
    if (link == NULL) {
        return NULL;
    }
    BlockHeader *block = *link;
    if (split_block(link, valid_size) == false) {
        *link = block->next;
    }
    return (char*)block + sizeof(BlockHeader);
}

void my_free(void *ptr) 
{
    if (ptr == NULL) {
        return;
    }
    BlockHeader *block = (BlockHeader*) ((char*) ptr - sizeof(BlockHeader));

    BlockHeader **link = &freelist;
    BlockHeader *prev = NULL;

    // sort our freelist and (uintptr_t) for portability reasons
    while (*link != NULL && (uintptr_t)block > (uintptr_t)*link) {
        prev = *link;
        link = &(*link)->next;
    }
    block->next = *link;
    *link = block;

    // check is merging is possible and do it
    if (block->next != NULL && (char*) block + block->size == (char*) block->next) {
        block->size += block->next->size;
        block->next = block->next->next;
    }

    // check merge for previous
    if (prev != NULL && (char*) prev + prev->size == (char*) *link) {
        prev->size += (*link)->size;
        prev->next = (*link)->next;
    }

}