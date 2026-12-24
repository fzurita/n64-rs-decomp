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
extern void ovl0_func_800f9f78();
extern void ovl0_func_800f9fa0();
extern void ovl0_func_800f9fc8();
extern void ovl0_func_800f9fe4();
extern void ovl0_func_800fa01c();
extern void ovl0_func_800fa038();
extern void ovl0_func_800fa058();
extern s32 ovl0_func_800fa078();
extern s32 ovl0_D_800fed90;
extern f32 ovl0_D_800fed94;
extern s32 ovl0_D_800fed98;
extern s32 ovl0_D_800fed9c;
extern s32 ovl0_D_800feda0;
s32 ovl0_func_800f9aa0(void) {
    ovl0_D_800fed98 = 0;
    ovl0_D_800fed9c = 0;
    ovl0_D_800feda0 = 0;
    ovl0_D_800fed90 = 0;
    ovl0_D_800fed94 = 0.0f;
    ovl0_func_800b90fc(&ovl0_func_800f9f78, 0, 0, 2, 1);
    ovl0_func_800b90fc(&ovl0_func_800f9fa0, 0, 0, 2, 2);
    ovl0_func_800b90fc(&ovl0_func_800f9fc8, 0, 0, 3, 5);
    ovl0_func_800b90fc(&ovl0_func_800f9fe4, 0x12, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fa01c, 0, 0, 1, 8);
    ovl0_func_800b90fc(&ovl0_func_800fa038, 0, 0, 1, 5);
    ovl0_func_800b90fc(&ovl0_func_800fa058, 0, 0, 1, 2);
    ovl0_func_800b90fc(&ovl0_func_800fa078, 0, 0, 0x78, 1);
    ovl0_func_800b90fc(&ovl0_func_800fa078, 0, 0, 0x79, 1);
    ovl0_func_800b90fc(&ovl0_func_800fa078, 0, 0, 0x7A, 1);
    return 0;
}
