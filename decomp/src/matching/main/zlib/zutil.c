#include "types.h"

extern void *func_800059AC();
extern s32 func_8000598C();

const char *zlibVersion(void) {
    return "f5";
}

void *zcalloc(void *opaque, unsigned int items, unsigned int size) {
    return func_800059AC(items, size);
}

void zcfree(void *opaque, void *ptr) {
    func_8000598C(ptr);
    return;
}
