/* @rodata_f32 0x40f00000=ovl0_D_8009ab90 */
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
extern void ovl0_func_800f8b70();
extern void ovl0_func_800f8bb4();
extern void ovl0_func_800f8be4();
extern void ovl0_func_800f8c60();
extern void ovl0_func_800f8cb8();
extern void ovl0_func_800f8d14();
extern void ovl0_func_800f8d4c();
extern void ovl0_func_800f8d80();
extern void ovl0_func_800f8db8();
extern f32 ovl0_D_800fed30;
extern s32 ovl0_D_800fed34;
extern s32 ovl0_D_800fed38;
s32 ovl0_func_800f87e0(void) {
    ovl0_D_800fed30 = 0.0f;
    ovl0_D_800fed34 = 0;
    ovl0_D_800fed38 = 1;
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b90fc(&ovl0_func_800f8b70, 0xB, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8bb4, 0, 0, 0xA, 2);
    ovl0_func_800b90fc(&ovl0_func_800f8be4, 0x3D, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8d4c, 0x61, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8d14, 0xC, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8cb8, 0, 0, 0x20, 1);
    ovl0_func_800b90fc(&ovl0_func_800f8c60, 0, 0, 0x28, 3);
    ovl0_func_800b90fc(&ovl0_func_800f8d80, 0x4D, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8db8, 0x5C, 1, 0, 0);
    return 0;
}
