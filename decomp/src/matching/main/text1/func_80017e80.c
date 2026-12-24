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
#include "f5_fpu_intrinsics.h"
#define DEG2RAD_F 0.01745329238474369f

extern void func_80013c14(void *, void *, void *);
void func_80017e80(f32 *dst, f32 sx, f32 sy, f32 sz) {
    f32 m[12];
    m[0] = sx;
    m[4] = sy;
    m[8] = sz;
    m[6] = m[7] = m[11] = m[3] = m[5] = m[10] = m[1] = m[2] = m[9] = 0.0f;
    func_80013c14(m, dst, dst);
}
