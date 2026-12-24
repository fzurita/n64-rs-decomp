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

extern void func_80002ac8(void *, s32);
extern u8 D_800a2ed0[];
extern u8 D_800c17a0[];
extern u8 D_800fedf0[];
void func_80035290(u8 arg0) {
    u8 *var_v1 = NULL;
    s32 var_a1 = 0;
    if (arg0 == 2) {
        var_v1 = D_800a2ed0;
        var_a1 = D_800fedf0 - var_v1;
    } else if (arg0 == 1) {
        var_v1 = D_800c17a0;
        var_a1 = D_800fedf0 - var_v1;
    }
    func_80002ac8(var_v1, var_a1);
}
