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

extern void func_80018b78(void *, s32, void *, u8, s32);
extern u8 **D_8011aafc;

s32 func_8001d5a0(u16 arg0, u8 *arg1, u8 arg2, u8 arg3, u8 arg4, s32 arg5) {
    s32 flags;
    s32 var_a1;
    u8 *var_t0;

    flags = (arg5 != 0) << 14;
    if (arg4 != 0) {
        var_t0 = arg1 + (arg2 * 4);
        var_a1 = flags | 0x8000;
    } else {
        var_a1 = flags;
        var_t0 = arg1 + (arg2 * 3);
    }
    func_80018b78(D_8011aafc[arg0] + (arg2 * 2), var_a1, var_t0, arg3, arg5);
    return 1;
}
