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

s32 ovl2_func_800a026c(u8 *arg0, u8 *arg1, u32 arg2) {
    u16 i;

    for (i = 0; i < arg2; i++) {
        if (arg0[i] != arg1[i]) {
            return 1;
        }
    }
    return 0;
}
