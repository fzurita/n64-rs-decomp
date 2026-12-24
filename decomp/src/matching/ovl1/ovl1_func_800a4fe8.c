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

extern s32 func_80007358();
extern s32 func_800074cc();
extern s32 ovl1_func_800a4780();
extern s32 ovl1_D_800bdb94;
extern s32 ovl1_D_800bdb98;
void ovl1_func_800a4fe8(u8 arg0) {
    s32 temp_v0;

    ovl1_D_800bdb94 = 1;
    temp_v0 = func_80007358(8, 0x800, arg0, &ovl1_func_800a4780);
    ovl1_D_800bdb98 = temp_v0;
    func_800074cc(temp_v0);
}
