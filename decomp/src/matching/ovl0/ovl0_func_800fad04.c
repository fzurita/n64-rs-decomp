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
extern f32 ovl0_func_800b95e8();
extern void ovl0_func_800fadf8();
extern s32 ovl0_func_800faed4();
extern void ovl0_func_800faf74();
extern void ovl0_func_800fafa0();
extern s32 ovl0_func_800fafcc();
extern s32 ovl0_D_800fedd0;
extern s32 ovl0_D_800fedd4;
extern s32 ovl0_D_800fedd8;
extern s32 ovl0_D_800feddc;
s32 ovl0_func_800fad04(void) {
    ovl0_D_800fedd4 = 0;
    ovl0_D_800fedd8 = 0;
    ovl0_D_800feddc = 0;
    ovl0_D_800fedd0 = 0;
    ovl0_func_800b90fc(&ovl0_func_800fadf8, 0, 0, 2, 3);
    ovl0_func_800b90fc(&ovl0_func_800faf74, 0, 0, 3, 4);
    ovl0_func_800b90fc(&ovl0_func_800faed4, 0, 0, 3, 6);
    ovl0_func_800b90fc(&ovl0_func_800fafcc, 6, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800fafa0, 0, 0, 4, 4);
    ovl0_func_800b95e8(0x2BC, 0);
    return 0;
}
