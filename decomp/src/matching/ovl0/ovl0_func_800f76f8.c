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

extern s32 ovl0_func_800b8ee8(s32);
extern s32 ovl0_func_800b907c(s32);
extern s32 ovl0_D_800fecd0;
s32 ovl0_func_800f76f8(void) {
    ovl0_D_800fecd0 = ovl0_func_800b8ee8(0x25) + ovl0_func_800b8ee8(0x26);
    ovl0_func_800b907c(0x26 - ovl0_D_800fecd0);
    return 0;
}
