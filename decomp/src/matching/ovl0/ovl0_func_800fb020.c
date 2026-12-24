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

extern u8 ovl0_func_800b8e0c(s32, s32);
extern s32 ovl0_func_800b8e68(s32);
extern s32 ovl0_func_800b8ee8(s32);
extern u8 ovl0_func_800b9130(void *, f32);
extern void ovl0_func_800b962c(const char *, s32);
extern void ovl0_func_800b9664(s32);
extern void ovl0_func_800fb148(void);
extern void ovl0_func_800fb164(void);
extern const char ovl0_D_8009ae00[];
extern s32 ovl0_D_800fede0;
s32 ovl0_func_800fb020(void) {
    if (ovl0_D_800fede0 == 0) {
        if (ovl0_func_800b8ee8(1) == 0x25 && ovl0_func_800b8ee8(2) == 0xF) {
            ovl0_D_800fede0 = 1;
            ovl0_func_800b962c(ovl0_D_8009ae00, 0);
            ovl0_func_800b9664(0);
            ovl0_func_800b9130(ovl0_func_800fb148, 5.5f);
        } else if (ovl0_func_800b8ee8(1) == 0x25 && ovl0_func_800b8e68(4) == 1) {
            ovl0_D_800fede0 = 1;
            ovl0_func_800b962c(ovl0_D_8009ae00, 0);
            ovl0_func_800b9664(1);
            ovl0_func_800b9130(ovl0_func_800fb164, 4.5f);
        }
        if (ovl0_func_800b8e68(3) == 0 && ovl0_func_800b8ee8(3) > 0) {
            if (ovl0_func_800b8ee8(3) == (0xF - ovl0_func_800b8ee8(2))) {
                ovl0_func_800b8e0c(3, 1);
            }
        }
    }
    return 0;
}
