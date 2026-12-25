#include "types.h"

extern void *heap_sized_zero_alloc_with_flag_fallback();
extern void heap_free_forward_arg_thunk(void *);

const char *zlibVersion(void) {
    return "f5";
}

void *zcalloc(void *opaque, unsigned int items, unsigned int size) {
    return heap_sized_zero_alloc_with_flag_fallback(items, size);
}

void zcfree(void *opaque, void *ptr) {
    heap_free_forward_arg_thunk(ptr);
    return;
}
