#include "../include/zalloc.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    assert(my_malloc(16) == NULL);
    void *arena = arena_init(1024);
    assert(arena_init(1024) == NULL);
    assert(my_malloc(SIZE_MAX) == NULL);
    assert(arena != NULL);

    void *ptr = my_malloc(16);
    assert((uintptr_t) ptr % 16 == 0);

    void *ptr2 = my_malloc(64);
    assert(ptr2 != NULL);
    assert(ptr2 != ptr);

    void *ptr3 = my_malloc(64);
    assert(ptr3 != NULL);

    assert((uintptr_t)ptr2 + 64 <= (uintptr_t)ptr3 || (uintptr_t)ptr3 + 64 <= (uintptr_t)ptr2);

    fprintf(stderr, "ptr = %p\n", ptr);
    fprintf(stderr, "ptr2 = %p\n", ptr2);

    assert((uintptr_t)ptr + 16 <= (uintptr_t)ptr2 || (uintptr_t)ptr2 + 64 <= (uintptr_t) ptr);

    size_t count = 0;
    while (my_malloc(64) != NULL) {
        count++;
    }
    assert(count > 0);
    assert(my_malloc(64) == NULL);
    assert(my_malloc(0) == NULL);
    arena_destroy();

    assert(arena_init(1024) != NULL);
    assert(my_malloc(64) != NULL);

    arena_destroy();
    return 0;
}