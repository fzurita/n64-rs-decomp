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

u8 ovl2_func_8009f908(u8 arg0, u8 arg1) {
    u8 ret = 0;

    if (arg1 == 0) {
        ret = 1;
    }
    if (arg1 == 1) {
        ret = 1;
    }
    if (arg0 >= 16) {
        ret = 0;
    }
    if (arg0 == 3 && arg1 == 2) {
        ret = 1;
    }
    if (arg0 == 19 && arg1 == 2) {
        ret = 1;
    }
    return ret;
}
