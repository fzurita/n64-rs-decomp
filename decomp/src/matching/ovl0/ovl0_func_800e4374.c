/* @rodata_f32 0x3c8efa35=ovl0_D_80099c88 0x3e800000=ovl0_D_80099c8c 0x3d088889=ovl0_D_80099c90 */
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

extern s16 func_80003b60(void);
extern f32 func_80025000(f32);
void ovl0_func_800e4374(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 temp_f0;

    (*(f32 *)((s8 *)(arg0) + (0x114))) = func_80025000(arg1 * 0.017453292f);
    (*(f32 *)((s8 *)(arg0) + (0x118))) = (f32) (arg2 * 0.25f);
    (*(f32 *)((s8 *)(arg0) + (0x11C))) = func_80025000(arg3 * 0.017453292f);
    (*(f32 *)((s8 *)(arg0) + (0x120))) = (f32) (arg4 * 0.25f);
    temp_f0 = (f32) (func_80003b60() % 30) * 0.033333335f;
    (*(s8 *)((s8 *)(arg0) + (0x136))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x137))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x135))) = 1;
    (*(f32 *)((s8 *)(arg0) + (0x124))) = temp_f0;
}
