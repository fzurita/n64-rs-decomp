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

extern u8 D_8012b530;
extern s16 (*D_8012b538)(s16);
s16 func_80079fbc(s16 arg0) {
    s16 res;
    if (D_8012b530 & 8) {
        res = D_8012b538(arg0);
    } else {
        res = 0;
    }
    return res;
}
