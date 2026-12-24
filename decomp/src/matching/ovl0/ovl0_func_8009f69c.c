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

extern u8 ovl0_D_800fd2d8;
s32 ovl0_func_8009f69c(void) {
    s32 var_a0;

    var_a0 = 0;
    if ((ovl0_D_800fd2d8 == 0) || (ovl0_D_800fd2d8 == 4)) {
        var_a0 = 1;
    }
    return var_a0;
}
