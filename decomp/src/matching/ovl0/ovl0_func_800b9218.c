/* @rodata_f32 0x40800000=ovl0_D_800979e4 */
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

extern s32 func_80061320();
f32 ovl0_func_800b9218(void) {
    return (*(f32 *)((s8 *)(func_80061320(0)) + (4))) * 4.0f;
}
