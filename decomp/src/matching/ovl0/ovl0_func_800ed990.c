/* @rodata_f32 0x3f400000=ovl0_D_8009a344 */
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

extern f32 ovl0_func_800e0c70(f32);
extern u8 ovl0_D_800fe5e0;
extern s32 ovl0_D_800fe610;
s32 ovl0_func_800ed990(void) {
    if (ovl0_D_800fe610 == 1) {
        ovl0_func_800e0c70(0.75f);
        ovl0_D_800fe5e0 += 1;
    }
    return 1;
}
