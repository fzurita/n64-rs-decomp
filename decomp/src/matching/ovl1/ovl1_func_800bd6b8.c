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

s32 ovl1_func_800bd6b8(u8 arg0) {
    switch (arg0) {
    case 0:
        return 0;
    case 5:
        return 1;
    case 10:
        return 2;
    case 15:
        return 3;
    default:
        return 0xFF;
    }
}
