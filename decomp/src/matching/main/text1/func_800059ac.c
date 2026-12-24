typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern void *func_800020c0(s32, s32);
extern void func_80007ff0(void *, s32, s32);

static __inline__ void *alloc_fallback(s32 sz) {
    void *p = func_800020c0(sz, 4);
    if (p == NULL) {
        p = func_800020c0(sz, 8);
    }
    return p;
}

void *func_800059AC(s32 arg0, s32 arg1) {
    s32 size = arg0 * arg1;
    void *p = alloc_fallback(size);
    if (p != NULL) {
        func_80007ff0(p, 0, size);
    }
    return p;
}
