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

void func_80017e0c(f32 *m) {
    m[0] = m[4] = m[8] = 1.0f;
    m[6] = m[7] = m[11] = m[3] = m[5] = m[10] = m[1] = m[2] = m[9] = 0.0f;
}
