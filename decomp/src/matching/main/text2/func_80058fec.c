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

typedef struct { void *arr; s16 count; s16 cap; } Pool_80058fec;
extern void *func_800020c0(u32, s32);
Pool_80058fec *func_80058fec(s16 arg0) {
    Pool_80058fec *p = func_800020c0(8, 0);
    p->arr = func_800020c0((u16)arg0 * 8, 0);
    p->count = 0;
    p->cap = arg0;
    return p;
}
