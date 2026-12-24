/* @rodata_f32 0x3e800000=ovl0_D_8009a1f0 */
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

s32 ovl0_func_800eb33c(void *arg0, f32 arg1, f32 arg2, f32 arg3) {
    if (*(u8 *)((s8 *)arg0 + 0x112) == 1) {
        u8 *p = (u8 *)arg0 + 8;
        *(f32 *)(p + 0x7C) = arg2;
        *(f32 *)(p + 0xCC) = arg3;
        *(f32 *)(p + 0x60) = arg1 * 0.25f;
        return 1;
    }
    return 0;
}
