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

extern s32 ovl0_func_800b8ee8(s32);
extern s32 ovl0_func_800b8f7c(s32);
extern s32 ovl0_func_800b9038(void);
extern s32 ovl0_func_800b9150(void *);
extern f32 ovl0_func_800b95e8(s32, f32);
extern void ovl0_func_800b962c(void *, s32);
extern void ovl0_func_800b9664(s32);
extern s32 ovl0_D_8009ac10;
extern s32 ovl0_D_8009ac1c;
extern s32 ovl0_D_800fed40;
s32 ovl0_func_800f8e90(void) {
    if (ovl0_func_800b8ee8(0x3C) > 0) {
        ovl0_func_800b9038();
    }
    if ((ovl0_func_800b8ee8(0x32) == 0xC) && (ovl0_D_800fed40 == 0)) {
        ovl0_D_800fed40 = 1;
        ovl0_func_800b9150(&ovl0_D_8009ac10);
        ovl0_func_800b8f7c(1);
        ovl0_func_800b95e8(0xF5, 0.0f);
        ovl0_func_800b95e8(0x172, 0.5f);
        ovl0_func_800b962c(&ovl0_D_8009ac1c, 0);
        ovl0_func_800b9664(3);
    }
    return 0;
}
