/* @rodata_f32 0x40f00000=ovl0_D_8009ab10 */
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

extern s32 ovl0_func_800b8e0c();
extern s32 ovl0_func_800b8f14();
extern s32 ovl0_func_800b8f2c();
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern void ovl0_func_800f86f8();
extern void ovl0_func_800f8730();
extern void ovl0_func_800f8768();
extern s32 ovl0_D_800fece0;
extern s32 ovl0_D_800fece4;
extern s32 ovl0_D_800fece8;
extern s32 ovl0_D_800fecec;
extern f32 ovl0_D_800fecf0;
extern s32 ovl0_D_800fecf4;
extern s32 ovl0_D_800fecf8;
extern s32 ovl0_D_800fecfc;
extern s32 ovl0_D_800fed00;
extern s32 ovl0_D_800fed04;
extern s32 ovl0_D_800fed08;
extern s32 ovl0_D_800fed0c;
extern s32 ovl0_D_800fed10;
extern s32 ovl0_D_800fed14;
extern s32 ovl0_D_800fed18;
extern s32 ovl0_D_800fed1c;
extern s32 ovl0_D_800fed20;
extern s32 ovl0_D_800fed24;
s32 ovl0_func_800f7d90(void) {
    ovl0_D_800fecf4 = 0;
    ovl0_D_800fecf8 = 0;
    ovl0_D_800fecfc = 0;
    ovl0_D_800fed00 = 0;
    ovl0_D_800fed04 = 0;
    ovl0_D_800fed08 = 0;
    ovl0_D_800fed0c = 0;
    ovl0_D_800fed10 = 0;
    ovl0_D_800fed14 = 0;
    ovl0_D_800fed18 = 0;
    ovl0_D_800fed1c = 0;
    ovl0_D_800fed20 = 0;
    ovl0_D_800fed24 = 0;
    ovl0_D_800fece0 = 0;
    ovl0_D_800fece4 = 0;
    ovl0_D_800fece8 = 3;
    ovl0_D_800fecec = 3;
    ovl0_D_800fecf0 = 0.0f;
    ovl0_func_800b8f2c(1, 2);
    ovl0_func_800b8f14(0, 0);
    ovl0_func_800b8f14(1, 0);
    ovl0_func_800b8e0c(0xC, 1);
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b90fc(&ovl0_func_800f86f8, 0x37, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f8730, 0, 0, 0xB, 4);
    ovl0_func_800b90fc(&ovl0_func_800f8768, 0x5C, 1, 0, 0);
    return 0;
}
