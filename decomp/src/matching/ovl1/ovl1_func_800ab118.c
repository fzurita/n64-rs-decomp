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

u8 ovl1_func_800ab118(u8 *arg0) {
    u8 i;
    u8 acc = 0;

    for (i = 0; i < 19; i++) {
        if (arg0[i] != 0) {
            acc += 1 << (arg0[i] - 1);
        }
    }
    acc >>= 2;
    if (acc >= 16) {
        acc = 15;
    }
    return acc;
}
