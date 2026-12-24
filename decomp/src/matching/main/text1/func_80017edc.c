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

extern f32 __sinf(f32);
extern f32 __cosf(f32);
extern void func_80013c14(void *, void *, void *);
void func_80017edc(f32 *dst, f32 deg) {
    f32 m[12];
    f32 rad = deg * DEG2RAD_F;
    f32 s = __sinf(rad);
    f32 c = __cosf(rad);
    m[4] = c;
    m[5] = -s;
    m[7] = s;
    m[8] = c;
    m[0] = 1.0f;
    m[3] = m[6] = m[10] = m[11] = m[1] = m[2] = m[9] = 0.0f;
    func_80013c14(m, dst, dst);
}
