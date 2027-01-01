#include "../include/zalloc.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    void *arena = arena_init(1024);
    void *ptr = my_malloc(64);
    void *ptr2 = my_malloc(128);
    void *ptr3 = my_malloc(16);
    my_free(ptr2);
    void *ptr4 = my_malloc(64);
    assert(ptr2 == ptr4);
    my_free(NULL);

    return 0;
}