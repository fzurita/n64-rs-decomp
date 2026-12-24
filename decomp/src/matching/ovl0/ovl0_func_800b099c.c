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

s32 ovl0_func_800b099c(u16 arg0) {
    s32 i;
    if (arg0 & 0xFF) {
        i = 0;
        while (!(arg0 & 1)) {
            arg0 >>= 1;
            i++;
        }
    } else {
        i = 15;
        while (!(arg0 & 0x8000)) {
            arg0 <<= 1;
            i--;
        }
    }
    return i;
}
