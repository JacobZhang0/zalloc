#include <stdlib.h>

void *arena_init(size_t size);
void arena_destroy(void);
void *my_malloc(size_t size);
void my_free(void *ptr);