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

extern u8 ovl0_D_800fe620;
s32 ovl0_func_800f0a98(void) {
    s32 var_a0;

    var_a0 = 0;
    if ((*(u8 *)(&ovl0_D_800fe620)) == 4) {
        var_a0 = (u8) (*(u8 *)((s8 *)(&ovl0_D_800fe620) + (1))) > 0U;
    }
    return var_a0;
}
