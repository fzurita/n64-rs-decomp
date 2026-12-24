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

extern s32 func_8006e8a4(u8);
extern u8 D_80121726;
s32 func_8006ea70(u8 arg0) {
    s32 res;
    if (D_80121726 != 0) {
        res = 0;
    } else {
        res = func_8006e8a4(arg0);
    }
    return res;
}
