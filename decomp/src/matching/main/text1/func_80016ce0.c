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

f32 func_80016ce0(f32 x) {
    f32 orig;
    u8 is_in_range;
    if (x > 0.999999f) {
        return HALF_PI_F;
    }
    if (x < -0.999999f) {
        return -HALF_PI_F;
    }
    is_in_range = (x < INV_SQRT2_F) && (x > -INV_SQRT2_F);
    if (!is_in_range) {
        orig = x;
        if (x < 0.0f) {
            if (orig >= 0.0f) x = 0.0f;
            x = -sqrtf(1.0f - (orig * orig));
        } else {
            if (orig < -0.999999f) x = 0.0f;
            x = sqrtf(1.0f - (orig * orig));
        }
    }
    if (!(x < 0.001f && x > -0.001f)) {
        f32 x2 = x * x;
        f32 x3 = x * x2;
        f32 x5 = x3 * x2;
        f32 x7 = x5 * x2;
        f32 x9 = x7 * x2;
        x = x + x3 * 0.16666667f + x5 * 0.075f + x7 * 0.04464286f + x9 * 0.047446f;
    }
    if (!is_in_range) {
        if (orig < 0.0f) {
            return -HALF_PI_F - x;
        }
        return HALF_PI_F - x;
    }
    return x;
}
