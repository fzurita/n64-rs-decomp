/* @rodata_f32 0x4b189680=ovl0_D_800979e0 */
#include "f5_fpu_intrinsics.h"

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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad0[6];
    u16 idx;
} ObjRef;

extern Vec3f *func_8003752c(u16);
extern ObjRef *func_8003eed8(void *);
extern s32 func_800613c4(s32);

f32 ovl0_func_800b916c(void *arg0) {
    ObjRef *p;
    Vec3f *a;
    Vec3f *b;
    Vec3f d;

    p = func_8003eed8(arg0);
    if (p != NULL && p->idx != 0xFFFF) {
        a = func_8003752c(p->idx);
        b = func_8003752c((u16)func_800613c4(0));
        d.x = a->x - b->x;
        d.y = a->y - b->y;
        d.z = a->z - b->z;
        return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    }
    return 10000000.0f;
}
