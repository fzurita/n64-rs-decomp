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

u8 func_80007fd0(u8 arg0) {
    if (arg0 >= 'A' && arg0 <= 'Z') {
        arg0 += 0x20;
    }
    return arg0;
}
