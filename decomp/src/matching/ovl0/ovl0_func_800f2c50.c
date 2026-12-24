/* @rodata_f32 0x40f00000=ovl0_D_8009a7f0 */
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
extern f32 ovl0_func_800b8fc8();
extern s32 ovl0_func_800b90fc();
extern s32 ovl0_func_800b95b8(f32);
extern void ovl0_func_800f34ac();
extern void ovl0_func_800f34f4();
extern s32 ovl0_D_800fd280;
extern s32 ovl0_D_800fd284;
extern s32 ovl0_D_800fd288;
extern s32 ovl0_D_800fd28c;
extern s32 ovl0_D_800fd290;
extern s32 ovl0_D_800fd294;
extern s32 ovl0_D_800fd298;
s32 ovl0_func_800f2c50(void) {
    ovl0_D_800fd280 = 0;
    ovl0_D_800fd284 = 0;
    ovl0_D_800fd288 = 0;
    ovl0_D_800fd28c = 0;
    ovl0_D_800fd290 = 0;
    ovl0_D_800fd294 = 0;
    ovl0_D_800fd298 = 0;
    ovl0_func_800b8e0c(0x61, 1);
    ovl0_func_800b8e0c(0x62, 1);
    ovl0_func_800b8e0c(5, 1);
    ovl0_func_800b90fc(&ovl0_func_800f34f4, 0, 0, 1, 0x15);
    ovl0_func_800b90fc(&ovl0_func_800f34ac, 0, 0, 0x14, 1);
    ovl0_func_800b95b8(7.5f);
    ovl0_func_800b8e0c(0x3C, 1);
    ovl0_func_800b8fc8(2, 0);
    ovl0_func_800b8f2c(1, 1);
    ovl0_func_800b8f2c(1, 2);
    ovl0_func_800b8f2c(1, 3);
    ovl0_func_800b8f2c(1, 4);
    return 0;
}
