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

extern void func_80013f98(f32 *, f32 *, f32 *);
void func_8001853c(f32 *a, f32 *b, f32 *out) {
    f32 cr[3];
    f32 *va = &a[1];
    f32 *vb = &b[1];
    f32 dot = va[0] * vb[0] + va[1] * vb[1] + va[2] * vb[2];
    out[0] = a[0] * b[0] - dot;
    func_80013f98(cr, va, vb);
    out[1] = a[0] * b[1] + b[0] * a[1] + cr[0];
    out[2] = a[0] * b[2] + b[0] * a[2] + cr[1];
    out[3] = a[0] * b[3] + b[0] * a[3] + cr[2];
}
