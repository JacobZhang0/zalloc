#include "../include/zalloc.h"
#include <assert.h>

int main(void)
{
    void *arena = arena_init(1024);
    assert(arena != NULL);
    arena_destroy();
    return 0;
}