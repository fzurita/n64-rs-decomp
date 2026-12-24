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

extern s32 D_80121780;
s32 func_8003752c(u16 arg0) {
    s32 var_v0;
    void *temp_a0;

    temp_a0 = (*(s32 **)(((arg0 * 8) + D_80121780)));
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = (*(s32 *)((s8 *)(temp_a0) + (8)));
    }
    return var_v0;
}
