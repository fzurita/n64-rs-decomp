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

extern f32 func_8006ebb8(u8);
extern u8 D_80121726;
f32 func_8006eb50(u8 arg0) {
    f32 res;
    if (D_80121726 != 0) {
        res = 0.0f;
    } else {
        res = func_8006ebb8(arg0);
    }
    return res;
}
