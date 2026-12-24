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

extern s32 func_80078334();
extern s32 func_80079bc8();
extern s32 ovl1_func_8009f5b8();
extern s32 ovl1_D_800bd8d4;
extern s32 ovl1_D_800beddc;
extern u8 ovl1_D_800bede0;
void ovl1_func_8009fbd0(u8 arg0, u8 arg1) {
    ovl1_D_800beddc = func_80078334(2, ovl1_func_8009f5b8(arg0, arg1), 0x10, 1, -0x100, 0x97);
    func_80079bc8(2, 1, &ovl1_D_800bd8d4);
    func_80079bc8(2, 2, &ovl1_D_800bd8d4);
    ovl1_D_800bede0 = arg1;
}
