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

extern u8 func_8006385c(s32);

s32 ovl1_func_800bd5dc(void) {
    s32 ret;
    u8 ok = func_8006385c(0x26);
    ret = 4;
    if (ok) {
        ret = 5;
    }
    return ret;
}
