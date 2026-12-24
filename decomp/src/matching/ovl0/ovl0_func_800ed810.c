/* @rodata_f32 0x40e00000=ovl0_D_8009a338 0x3f800000=ovl0_D_8009a33c */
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

extern s32 func_80035cac(u16, s32, s32);
extern void func_8005c270(void);
extern s32 func_8005c3e0(void);
extern u16 func_800613c4(u8);
extern void ovl0_func_800b5878(void);
extern s32 ovl0_func_800b8bb8(void);
extern void ovl0_func_800de89c(void);
extern s32 ovl0_func_800e1674(void);
extern f32 ovl0_D_800fe5dc;
extern u8 ovl0_D_800fe5e0;
extern u8 ovl0_D_800fe608;
extern s32 ovl0_D_800fe610;
void ovl0_func_800ed810(f32 arg0) {
    ovl0_D_800fe5dc += arg0;
    if (ovl0_D_800fe5e0 == 0) {
        if (ovl0_D_800fe5dc > 7.0f) { ovl0_D_800fe5e0 = 1; return; }
    }
    if (ovl0_D_800fe5e0 == 1) {
        func_80035cac(func_800613c4(ovl0_D_800fe608), 0xC, 0);
        ovl0_D_800fe5dc = 0.0f;
        ovl0_D_800fe5e0 = 2;
    } else if (ovl0_D_800fe5e0 == 2) {
        if (ovl0_D_800fe5dc >= 1.0f) {
            ovl0_func_800b5878(); ovl0_func_800b8bb8(); ovl0_func_800e1674();
            ovl0_func_800de89c(); func_8005c270(); func_8005c3e0(); ovl0_D_800fe610 = 0;
        }
    }
}
