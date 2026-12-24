/* @rodata_f32 0x40f00000=ovl0_D_8009aad0 */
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

extern s32 ovl0_func_800b8f2c();
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern void ovl0_func_800f6ef4();
extern void ovl0_func_800f6f8c();
extern void ovl0_func_800f6fb8();
extern void ovl0_func_800f708c();
extern void ovl0_func_800f711c();
extern void ovl0_func_800f715c();
extern void ovl0_func_800f719c();
extern void ovl0_func_800f71d0();
extern void ovl0_func_800f71f0();
extern s32 ovl0_func_800f7224();
extern void ovl0_func_800f7250();
extern void ovl0_func_800f727c();
extern void ovl0_func_800f7380();
extern void ovl0_func_800f7490();
extern void ovl0_func_800f75a0();
extern void ovl0_func_800f76b0();
extern void ovl0_func_800f76d0();
extern s32 ovl0_D_800fecc0;
extern s32 ovl0_D_800fecc4;
extern s32 ovl0_D_800fecc8;
extern s32 ovl0_D_800feccc;
extern s32 ovl0_D_800fecd0;
s32 ovl0_func_800f6b70(void) {
    ovl0_D_800fecc0 = 0;
    ovl0_D_800fecc4 = 0;
    ovl0_D_800fecc8 = 0;
    ovl0_D_800feccc = 0;
    ovl0_D_800fecd0 = 0;
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b90fc(&ovl0_func_800f6ef4, 0, 0, 1, 1);
    ovl0_func_800b90fc(&ovl0_func_800f6f8c, 0, 0, 2, 1);
    ovl0_func_800b90fc(&ovl0_func_800f6fb8, 0, 0, 3, 1);
    ovl0_func_800b90fc(&ovl0_func_800f708c, 0, 0, 4, 1);
    ovl0_func_800b90fc(&ovl0_func_800f711c, 7, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f715c, 8, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f719c, 9, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f71d0, 0xA, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f71f0, 0xB, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f7250, 0, 0, 8, 1);
    ovl0_func_800b90fc(&ovl0_func_800f7224, 0, 0, 7, 3);
    ovl0_func_800b90fc(&ovl0_func_800f727c, 0, 0, 7, 3);
    ovl0_func_800b90fc(&ovl0_func_800f7380, 0, 0, 0x20, 1);
    ovl0_func_800b90fc(&ovl0_func_800f7490, 0, 0, 0xB, 3);
    ovl0_func_800b90fc(&ovl0_func_800f75a0, 0, 0, 0xE, 3);
    ovl0_func_800b90fc(&ovl0_func_800f76b0, 0x23, 1, 0, 0);
    ovl0_func_800b8f2c(1, 2);
    ovl0_func_800b90fc(&ovl0_func_800f76d0, 2, 1, 0, 0);
    return 0;
}
