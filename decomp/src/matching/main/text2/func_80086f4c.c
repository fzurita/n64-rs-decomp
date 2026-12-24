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

extern s32 D_80095670;
s32 func_80086f4c(void) {
    s32 temp_lo;

    temp_lo = D_80095670 * 0xA8351D63;
    D_80095670 = temp_lo;
    return ((u32) temp_lo >> 6) & 0xFFFF;
}
