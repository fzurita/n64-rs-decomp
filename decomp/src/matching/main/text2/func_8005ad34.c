/* @rodata_f32 0x3f800000=D_80033048,D_80033050 0x3f000000=D_8003304c */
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

f32 func_8005ad34(f32 arg0) {
    if (arg0 < 0.0f) {
        arg0 = 0.0f;
    } else if (arg0 > 1.0f) {
        arg0 = 1.0f;
    }
    if (!(arg0 <= 0.5f)) {
        f32 t = 1.0f - arg0;
        return 1.0f - (2.0f * t * t);
    }
    return 2.0f * arg0 * arg0;
}
