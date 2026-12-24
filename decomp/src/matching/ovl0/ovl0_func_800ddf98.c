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

extern s32 func_80076c70();
extern s32 ovl0_func_800d1598();
extern s32 ovl0_func_800dd438();
extern s32 ovl0_D_800fdcc0;
extern s32 ovl0_D_800fdcc4;
void ovl0_func_800ddf98(void) {
    ovl0_D_800fdcc0 = 0;
    ovl0_D_800fdcc4 = 0;
    ovl0_D_800fdcc0 = 0;
    ovl0_func_800d1598();
    ovl0_func_800dd438();
    func_80076c70();
}
