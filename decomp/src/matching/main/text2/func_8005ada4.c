/* @rodata_f32 0x3f800000=D_80033054 */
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

void func_8005ada4(void *arg0, void *arg1, void *arg2, f32 arg3) {
    f32 temp_f4;

    temp_f4 = 1.0f - arg3;
    (*(f32 *)(arg0)) = (f32) (((*(f32 *)(arg1)) * temp_f4) + ((*(f32 *)(arg2)) * arg3));
    (*(f32 *)((s8 *)(arg0) + (4))) = (f32) (((*(f32 *)((s8 *)(arg1) + (4))) * temp_f4) + ((*(f32 *)((s8 *)(arg2) + (4))) * arg3));
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) (((*(f32 *)((s8 *)(arg1) + (8))) * temp_f4) + ((*(f32 *)((s8 *)(arg2) + (8))) * arg3));
}
