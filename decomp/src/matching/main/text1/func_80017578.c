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

extern f32 func_80016ce0(f32);
extern f32 __sinf(f32);
void func_80017578(f32 *q0, f32 *q1, f32 t, f32 *out) {
    f64 cosom = q0[1] * q1[1] + q0[2] * q1[2] + q0[3] * q1[3] + q0[0] * q1[0];
    f64 sclp, sclq;
    if ((1.0 + cosom) > 0.00001f) {
        if ((1.0 - cosom) > 0.00001f) {
            f64 omega = 1.5707963705062866f - func_80016ce0((f32)cosom);
            f64 sinom = sqrtf(1.0f - (f32)(cosom * cosom));
            sclp = __sinf((f32)((1.0f - t) * omega)) / sinom;
            sclq = __sinf((f32)(t * omega)) / sinom;
        } else {
            sclp = 1.0f - t;
            sclq = t;
        }
        out[1] = sclp * q0[1] + sclq * q1[1];
        out[2] = sclp * q0[2] + sclq * q1[2];
        out[3] = sclp * q0[3] + sclq * q1[3];
        out[0] = sclp * q0[0] + sclq * q1[0];
    } else {
        out[1] = -q0[2];
        out[2] = q0[1];
        out[3] = -q0[0];
        out[0] = q0[3];
        sclp = __sinf((1.0f - t) * 1.5707963705062866f);
        sclq = __sinf(t * 1.5707963705062866f);
        out[1] = sclp * q0[1] + sclq * out[1];
        out[2] = sclp * q0[2] + sclq * out[2];
        out[3] = sclp * q0[3] + sclq * out[3];
    }
}
