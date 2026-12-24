/* @rodata_f32 0x457ff000=D_80033c74 */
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

extern s32 func_80003b60();
void func_80066e00(void *arg0, f32 arg1, f32 arg2) {
    f32 temp_f0;

    temp_f0 = (((f32) (func_80003b60() & 0xFFF) * (arg2 - arg1)) / 4095.0f) + arg1;
    (*(f32 *)(arg0)) = (f32) ((*(f32 *)(arg0)) * temp_f0);
    (*(f32 *)((s8 *)(arg0) + (4))) = (f32) ((*(f32 *)((s8 *)(arg0) + (4))) * temp_f0);
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) ((*(f32 *)((s8 *)(arg0) + (8))) * temp_f0);
}
