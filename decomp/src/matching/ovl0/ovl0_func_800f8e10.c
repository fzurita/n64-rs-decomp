/* @rodata_f32 0x40f00000=ovl0_D_8009ac34 */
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

extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern void ovl0_func_800f8f28();
extern void ovl0_func_800f8f44();
extern s32 ovl0_D_800fed40;
s32 ovl0_func_800f8e10(void) {
    ovl0_D_800fed40 = 0;
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b90fc(&ovl0_func_800f8f28, 0, 0, 0x32, 1);
    ovl0_func_800b90fc(&ovl0_func_800f8f44, 0, 0, 0x64, 1);
    return 0;
}
