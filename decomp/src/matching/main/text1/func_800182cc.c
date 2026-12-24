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
#define INV_SQRT2_F 0.7071067690849304f
#define DEG2RAD_F 0.01745329238474369f

/* @rodata_f32 0x3c0efa35=D_800008fc */
extern f32 __sinf(f32);
extern f32 __cosf(f32);
void func_800182cc(f32 *q, u8 axis_idx, f32 deg) {
    f32 z = 0.0f;
    f32 half;
    q[3] = z;
    q[2] = z;
    q[1] = z;
    half = deg * 0.008726646f;
    switch (axis_idx) {
    case 0: q[1] = 1.0f; break;
    case 1: q[2] = 1.0f; break;
    case 2: q[3] = 1.0f; break;
    case 3: q[1] = -1.0f; break;
    case 4: q[2] = -1.0f; break;
    case 5: q[3] = -1.0f; break;
    }
    q[0] = __cosf(half);
    half = __sinf(half);
    q[1] *= half;
    q[2] *= half;
    q[3] *= half;
}
