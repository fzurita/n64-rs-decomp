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

extern f32 func_8002bad0(f32);
f32 func_800188a4(void *arg0) {
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f4;

    temp_f0 = (*(f32 *)(arg0));
    temp_f4 = (*(f32 *)((s8 *)(arg0) + (4)));
    temp_f2 = (*(f32 *)((s8 *)(arg0) + (8)));
    return sqrtf((temp_f0 * temp_f0) + (temp_f4 * temp_f4) + (temp_f2 * temp_f2));
}
