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
extern f32 ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800f3698();
extern void ovl0_func_800f36b8(void);
extern void ovl0_func_800f36f4();
extern void ovl0_func_800f3714();
extern void ovl0_func_800f3734();
extern void ovl0_func_800f3758();
extern void ovl0_func_800f3778();
extern s32 ovl0_D_800fd2a0;
extern s32 ovl0_D_800fec30;
extern s32 ovl0_D_800fec34;
s32 ovl0_func_800f3560(void) {
    ovl0_D_800fec30 = 0;
    ovl0_D_800fec34 = 0;
    ovl0_D_800fd2a0 = 1;
    ovl0_func_800b95e8(0x2F, 2.0f);
    ovl0_func_800b95e8(0x100, 0.0f);
    ovl0_func_800b90fc(&ovl0_func_800f3698, 0, 0, 0xD, 2);
    ovl0_func_800b90fc(&ovl0_func_800f3758, 0, 0, 0xD, 3);
    ovl0_func_800b90fc(&ovl0_func_800f36b8, 7, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f36f4, 0, 0, 0xA, 1);
    ovl0_func_800b90fc(&ovl0_func_800f3714, 0, 0, 0x32, 1);
    ovl0_func_800b90fc(&ovl0_func_800f3734, 5, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f3778, 0xE, 1, 0, 0);
    ovl0_D_800fec30 = 0;
    ovl0_D_800fec34 = 0;
    return 0;
}
