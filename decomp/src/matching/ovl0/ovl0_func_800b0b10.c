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

extern s32 ovl0_D_800fb6d0;
extern s32 ovl0_D_800fd890;
f32 ovl0_func_800b0b10(f32 arg0) {
    f32 var_f0;

    var_f0 = arg0;
    if (ovl0_D_800fb6d0 < 0x384) {
        var_f0 = (*(f32 *)(((ovl0_D_800fb6d0 * 8) + ovl0_D_800fd890)));
    }
    return var_f0;
}
