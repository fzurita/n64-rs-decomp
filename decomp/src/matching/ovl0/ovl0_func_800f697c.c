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
extern void ovl0_func_800f6ab8();
extern void ovl0_func_800f6ad4();
extern void ovl0_func_800f6af0();
extern void ovl0_func_800f6b0c();
extern s32 ovl0_func_800f6b5c();
extern s32 ovl0_D_800feca0;
extern s32 ovl0_D_800feca4;
extern s32 ovl0_D_800feca8;
extern s32 ovl0_D_800fecac;
extern s32 ovl0_D_800fecb0;
extern s32 ovl0_D_800fecb4;
extern f32 ovl0_D_800fecb8;
s32 ovl0_func_800f697c(void) {
    ovl0_D_800feca0 = 0;
    ovl0_D_800feca4 = 0;
    ovl0_D_800feca8 = 0;
    ovl0_D_800fecac = 0;
    ovl0_D_800fecb0 = 0;
    ovl0_D_800fecb4 = 0;
    ovl0_D_800fecb8 = 0.0f;
    ovl0_func_800b90fc(&ovl0_func_800f6ab8, 0xA, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f6ad4, 0xC, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f6af0, 0xE, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f6b0c, 0, 0, 5, 2);
    ovl0_func_800b8f2c(1, 1);
    ovl0_func_800f6b5c();
    return 0;
}
