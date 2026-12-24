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

void func_8001863c(f32 *q, f32 *m) {
    f32 s = 2.0f / ((q[1] * q[1]) + (q[2] * q[2]) + (q[3] * q[3]) + (q[0] * q[0]));
    f32 xs = q[1] * s;
    f32 ys = q[2] * s;
    f32 zs = q[3] * s;
    f32 wx = q[0] * xs;
    f32 wy = q[0] * ys;
    f32 wz = q[0] * zs;
    f32 xx = q[1] * xs;
    f32 xy = q[1] * ys;
    f32 xz = q[1] * zs;
    f32 yy = q[2] * ys;
    f32 zz = q[3] * zs;
    f32 yz = q[2] * zs;
    m[0] = 1.0f - (yy + zz);
    m[3] = xy + wz;
    m[6] = xz - wy;
    m[1] = xy - wz;
    m[4] = 1.0f - (xx + zz);
    m[7] = yz + wx;
    m[2] = xz + wy;
    m[5] = yz - wx;
    m[8] = 1.0f - (xx + yy);
    m[9] = m[10] = m[11] = 0.0f;
}
