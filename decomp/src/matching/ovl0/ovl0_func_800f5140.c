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
extern s32 ovl0_func_800b9130(void *, f32);
extern f32 ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800f5554();
extern s32 ovl0_func_800f5570();
extern s32 ovl0_func_800f55c0();
extern void ovl0_func_800f5610();
extern void ovl0_func_800f5630();
extern void ovl0_func_800f5650();
extern void ovl0_func_800f5670(void);
extern s32 ovl0_func_800f577c(void);
extern void ovl0_func_800f57b0();
extern void ovl0_func_800f57d0();
extern s32 ovl0_func_800f5800();
extern s32 ovl0_D_800fec50;
extern s32 ovl0_D_800fec54;
extern s32 ovl0_D_800fec58;
extern s32 ovl0_D_800fec5c;
extern s32 ovl0_D_800fec60;
extern s32 ovl0_D_800fec64;
extern s32 ovl0_D_800fec68;
extern s32 ovl0_D_800fec6c;
s32 ovl0_func_800f5140(void) {
    ovl0_D_800fec50 = 0;
    ovl0_D_800fec54 = 0;
    ovl0_D_800fec58 = 0;
    ovl0_D_800fec5c = 0;
    ovl0_D_800fec60 = 0;
    ovl0_D_800fec64 = 0;
    ovl0_D_800fec68 = 0;
    ovl0_D_800fec6c = 0;
    ovl0_func_800b90fc(&ovl0_func_800f5554, 0xA, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5650, 0x1E, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f57d0, 2, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5670, 0xC, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f5570, 0, 0, 0xF, 1);
    ovl0_func_800b90fc(&ovl0_func_800f55c0, 0, 0, 0xF, 2);
    ovl0_func_800b90fc(&ovl0_func_800f5610, 0, 0, 0xF, 3);
    ovl0_func_800b90fc(&ovl0_func_800f5630, 0, 0, 0x1D, 2);
    ovl0_func_800b90fc(&ovl0_func_800f577c, 3, 1, 0, 0);
    ovl0_func_800b90fc(&ovl0_func_800f57b0, 4, 1, 0, 0);
    ovl0_func_800b9130(&ovl0_func_800f5800, 7.0f);
    ovl0_func_800b95e8(0x2A2, 2.0f);
    return 0;
}
