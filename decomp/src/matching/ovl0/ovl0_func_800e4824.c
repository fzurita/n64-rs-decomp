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

extern s32 ovl0_func_800e2884(s32, s32, f32, f32);
void ovl0_func_800e4824(s32 arg0, f32 arg1, f32 arg2, s32 arg3) {
    s32 var_a1;

    if (arg3 == 0) {
        var_a1 = arg0 + 0x138;
    } else {
        var_a1 = arg0 + 0x164;
    }
    ovl0_func_800e2884(arg0, var_a1, arg1, arg2);
}
