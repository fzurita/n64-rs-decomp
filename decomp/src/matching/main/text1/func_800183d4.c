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
#define HALF_PI_F 1.5707963705062866f
#define PI_F 3.1415927410125732f
#define TWO_PI_F 6.2831854820251465f

extern f32 __cosf(f32);
extern f32 __sinf(f32);
void func_800183d4(f32 *q, f32 *axis, f32 angle) {
    f32 half = angle * 0.008726646f;
    f32 len = sqrtf(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
    if (half != 0.0f && len != 0.0f) {
        q[0] = __cosf(half);
        half = __sinf(half) / len;
        q[1] = axis[0] * half;
        q[2] = axis[1] * half;
        q[3] = axis[2] * half;
    } else {
        q[0] = 1.0f;
        q[1] = q[2] = q[3] = 0.0f;
    }
}
