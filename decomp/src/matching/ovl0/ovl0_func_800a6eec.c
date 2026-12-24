/* @rodata_f32 0x3f733333=ovl0_D_800969a8 */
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

extern s32 ovl0_D_800fd870[];
extern f32 ovl0_D_800fd880[];
s32 ovl0_func_800a6eec(s32 arg0) {
    u8 idx = arg0;
    s32 var_a1 = 0;
    if (ovl0_D_800fd870[idx] != 1 || !(ovl0_D_800fd880[idx] > 0.95f)) {
        var_a1 = 1;
    }
    return var_a1;
}
