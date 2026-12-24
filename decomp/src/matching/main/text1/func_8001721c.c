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
#define INV_SQRT2_F 0.7071067690849304f

void func_8001721c(f32 *q, f32 *v, f32 *out) {
    f32 tmp[4];
    tmp[0] = -(q[1] * v[0] + q[2] * v[1] + q[3] * v[2]);
    tmp[1] = q[0] * v[0] + q[2] * v[2] - q[3] * v[1];
    tmp[2] = q[0] * v[1] + q[3] * v[0] - q[1] * v[2];
    tmp[3] = q[0] * v[2] + q[1] * v[1] - q[2] * v[0];
    out[0] = q[0] * tmp[1] - tmp[0] * q[1] + tmp[3] * q[2] - tmp[2] * q[3];
    out[1] = q[0] * tmp[2] - tmp[0] * q[2] + tmp[1] * q[3] - tmp[3] * q[1];
    out[2] = q[0] * tmp[3] - tmp[0] * q[3] + tmp[2] * q[1] - tmp[1] * q[2];
}
