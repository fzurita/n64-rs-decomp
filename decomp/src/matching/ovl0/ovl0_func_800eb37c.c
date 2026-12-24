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

f32 ovl0_func_800eb37c(void *arg0, f32 arg1) {
    f32 var_f0;

    var_f0 = 0.0f;
    if ((*(u8 *)((s8 *)(arg0) + (0x112))) == 1) {
        var_f0 = (*(f32 *)((s8 *)(arg0) + (0x40)));
        (*(f32 *)((s8 *)(arg0) + (0x40))) = arg1;
    }
    return var_f0;
}
