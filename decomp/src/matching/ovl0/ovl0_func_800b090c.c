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

extern void ovl0_func_800b04b8(s32);
extern u16 *ovl0_D_800fb6c0[];
extern u16 ovl0_D_800fda08[][18];
extern u16 ovl0_D_800fdb98[];
void ovl0_func_800b090c(s32 arg0, s32 arg1) {
    s32 i;
    u16 *src;
    ovl0_D_800fdb98[arg0] = 0;
    ovl0_func_800b04b8(arg0);
    src = ovl0_D_800fb6c0[arg1];
    for (i = 0; i < 18; i++) {
        ovl0_D_800fda08[arg0][i] = src[i];
    }
}
