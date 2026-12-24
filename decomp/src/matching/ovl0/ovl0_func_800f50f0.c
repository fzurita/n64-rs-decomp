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
extern s32 ovl0_D_800fec44;
s32 ovl0_func_800f50f0(void) {
    ovl0_D_800fec44 = ovl0_func_800b8ee8(0x1B) + ovl0_func_800b8ee8(0x1C);
    ovl0_func_800b907c(0x64 - ovl0_D_800fec44);
    return 0;
}
