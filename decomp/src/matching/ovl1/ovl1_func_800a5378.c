/* @rodata_f32 0x3f800000=ovl1_D_80096d7c 0x437f0000=ovl1_D_80096d80 */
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

extern s32 ovl1_D_800bdb9c;
f32 ovl1_func_800a5378(void) {
    f32 var_f4;

    var_f4 = 1.0f;
    if (ovl1_D_800bdb9c != 0) {
        var_f4 = 1.0f - ((f32) (s32) (*(u8 *)((s8 *)((*(s32 **)((s8 *)(ovl1_D_800bdb9c) + (0xC)))) + (0x2F))) / 255.0f);
    }
    return var_f4;
}
