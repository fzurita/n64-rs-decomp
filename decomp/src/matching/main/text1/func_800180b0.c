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

void func_800180b0(f32 *m, f32 x, f32 y, f32 z) {
    m[9] = x;
    m[10] = y;
    m[11] = z;
    m[0] = m[4] = m[8] = 1.0f;
    m[6] = m[7] = m[3] = m[5] = m[1] = m[2] = 0.0f;
}
