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

void ovl0_func_800e4860(s32 arg0, f32 arg1, s32 arg2) {
    void *var_a0;

    if (arg2 == 0) {
        var_a0 = (void *)(arg0 + 0x138);
    } else {
        var_a0 = (void *)(arg0 + 0x164);
    }
    if (((*(s32 *)((s8 *)(var_a0) + (0x18))) != 0) && ((*(u8 *)((s8 *)(var_a0) + (0x2B))) != 0)) {
        (*(f32 *)((s8 *)(var_a0) + (0x10))) = arg1;
    }
}
