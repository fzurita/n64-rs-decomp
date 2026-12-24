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

extern s32 ovl0_func_800b8e68(s32);
extern void ovl0_func_800b962c(const char *, s32);
extern s32 ovl0_func_800b9664(s32);
extern const char ovl0_D_8009acfc[];
extern s32 ovl0_D_800fedb0;
extern s32 ovl0_D_800fedb4;
extern s32 ovl0_D_800fedbc;
void ovl0_func_800fa660(void) {
    if (ovl0_D_800fedb0 == 0) {
        if (ovl0_func_800b8e68(9) != 0) {
            ovl0_D_800fedb0 = 1;
        } else if (ovl0_func_800b8e68(8) != 0) {
            ovl0_D_800fedb0 = 2;
        } else if (ovl0_func_800b8e68(7) != 0) {
            ovl0_D_800fedb0 = 3;
        }
        ovl0_func_800b962c(ovl0_D_8009acfc, ovl0_D_800fedb0);
        return;
    }
    if (ovl0_D_800fedb4 == 0) {
        if (ovl0_func_800b8e68(3) != 0) {
            ovl0_D_800fedb4 = 1;
            ovl0_func_800b9664(0);
        } else if (ovl0_D_800fedbc != 0) {
            ovl0_D_800fedb4 = 1;
            ovl0_func_800b9664(1);
        }
    }
}
