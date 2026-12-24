/* @rodata_f32 0x41a00000=ovl0_D_8009ac04 0x41200000=ovl0_D_8009ac08 */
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
extern f32 ovl0_func_800b916c(const char *);
extern void ovl0_func_800b962c(const char *, s32);
extern const char ovl0_D_8009aba0[];
extern const char ovl0_D_8009abd4[];
extern const char ovl0_D_8009abe4[];
extern const char ovl0_D_8009abf4[];
extern f32 ovl0_D_800fed30;
extern s32 ovl0_D_800fed34;
void ovl0_func_800f8a84(f32 arg0) {
    f32 d;
    if (ovl0_func_800b8ee8(0x78) == 0) {
        d = ovl0_func_800b916c(ovl0_D_8009abe4);
    } else if (ovl0_func_800b8ee8(0x79) == 0) {
        d = ovl0_func_800b916c(ovl0_D_8009abf4);
    } else {
        d = ovl0_func_800b916c(ovl0_D_8009abd4);
    }
    if (d < 20.0f) {
        if (ovl0_D_800fed34 == 0) {
            ovl0_D_800fed34 = 1;
            ovl0_func_800b962c(ovl0_D_8009aba0, 1);
        }
        ovl0_D_800fed30 = 10.0f;
    } else if (ovl0_D_800fed34 != 0) {
        ovl0_D_800fed30 -= arg0;
        if (ovl0_D_800fed30 <= 0.0f) {
            ovl0_D_800fed34 = 0;
            ovl0_func_800b962c(ovl0_D_8009aba0, 0);
        }
    }
}
