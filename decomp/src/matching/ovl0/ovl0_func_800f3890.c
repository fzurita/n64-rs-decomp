/* @rodata_f32 0x40f00000=ovl0_D_8009a850 */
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
extern s32 ovl0_func_800b8f2c();
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern void ovl0_func_800f428c();
extern void ovl0_func_800f42ac();
extern void ovl0_func_800f42cc();
extern void ovl0_func_800f42ec();
extern void ovl0_func_800f430c();
extern void ovl0_func_800f432c();
extern void ovl0_func_800f434c();
extern void ovl0_func_800f436c();
extern void ovl0_func_800f43b0();
extern void ovl0_func_800f43f4();
extern void ovl0_func_800f4438();
extern void ovl0_func_800f4470();
extern void ovl0_func_800f44b4();
extern void ovl0_func_800f44f8();
extern void ovl0_func_800f455c();
extern void ovl0_func_800f45c0();
extern s32 ovl0_D_800fd2b4;
extern s32 ovl0_D_800fd2b8;
extern s32 ovl0_D_800fd2bc;
s32 ovl0_func_800f3890(void) {
    ovl0_D_800fd2b4 = 0;
    ovl0_D_800fd2b8 = 0;
    ovl0_D_800fd2bc = 0;
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b8e0c(0x20, 1);
    ovl0_func_800b90fc(&ovl0_func_800f428c, 0, 0, 0x3D, 1);
    ovl0_func_800b90fc(&ovl0_func_800f42ac, 4, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f42cc, 5, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f42ec, 6, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f430c, 0x40, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f432c, 0x41, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f434c, 0x42, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f436c, 1, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f43b0, 2, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f43f4, 3, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f4438, 0x3D, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f4470, 0x3E, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f44b4, 0x3F, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f44f8, 0, 0, 0xB, 4);
    ovl0_func_800b90fc(&ovl0_func_800f455c, 0, 0, 0xC, 4);
    ovl0_func_800b90fc(&ovl0_func_800f45c0, 0, 0, 0xD, 4);
    ovl0_func_800b8f2c(1, 3);
    return 0;
}
