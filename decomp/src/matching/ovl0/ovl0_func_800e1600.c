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

extern s32 func_8005b3b0();
extern s32 func_8007dc6c();
extern f32 ovl0_func_800e09f4();
extern s32 ovl0_D_800fdcd0;
extern s32 ovl0_D_800fdd30;
extern u8 ovl0_D_800fde50;
s32 ovl0_func_800e1600(void) {
    if (ovl0_D_800fde50 != 0) {
        func_8007dc6c(ovl0_D_800fdd30);
    }
    func_8007dc6c(ovl0_D_800fdcd0);
    func_8005b3b0(-1);
    ovl0_func_800e09f4(1);
    return 1;
}
