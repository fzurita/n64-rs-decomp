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

extern f32 func_80016ce0(f32);
extern f64 fabs(f64);
f32 func_80016e8c(f32 x, f32 y) {
    f32 len = (x * x) + (y * y);
    f32 out;
    if (len > 0.0f) {
        f32 ny;
        len = sqrtf(len);
        ny = y / len;
        len = x / len;
        if (fabs((f64)len) < fabs((f64)ny)) {
            if (len >= 0.0f) {
                if (ny >= 0.0f) {
                    return func_80016ce0(len);
                }
                out = PI_F - func_80016ce0(len);
            } else if (ny >= 0.0f) {
                out = TWO_PI_F - func_80016ce0(-len);
            } else {
                out = func_80016ce0(-len) + PI_F;
            }
        } else if (len >= 0.0f) {
            if (ny >= 0.0f) {
                out = HALF_PI_F - func_80016ce0(ny);
            } else {
                out = func_80016ce0(-ny) + HALF_PI_F;
            }
        } else if (ny >= 0.0f) {
            out = func_80016ce0(ny) + 4.712389f;
        } else {
            out = 4.712389f - func_80016ce0(-ny);
        }
    } else {
        out = 0.0f;
    }
    return out;
}
