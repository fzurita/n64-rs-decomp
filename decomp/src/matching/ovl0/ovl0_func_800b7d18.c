/* @rodata_f32 0x3f800000=ovl0_D_800978d0 */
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

void ovl0_func_800b7d18(void *arg0, f32 arg1) {
    f32 temp_f2;

    temp_f2 = (*(f32 *)((s8 *)(arg0) + (0xDCC)));
    if (temp_f2 < 1.0f) {
        (*(f32 *)((s8 *)(arg0) + (0xDCC))) = (f32) (temp_f2 + arg1);
    }
}
