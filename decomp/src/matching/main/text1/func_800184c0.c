/* @rodata_f32 0x3c0efa35=D_80000938 */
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

extern f32 func_80025000(f32);
extern f32 func_8002b2e0(f32);
void func_800184c0(void *arg0, void *arg1, f32 arg2) {
    f32 temp_f0;
    f32 temp_f20;

    temp_f20 = arg2 * 0.008726646f;
    (*(f32 *)(arg0)) = func_80025000(temp_f20);
    temp_f0 = func_8002b2e0(temp_f20);
    (*(f32 *)((s8 *)(arg0) + (4))) = (f32) ((*(f32 *)(arg1)) * temp_f0);
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) ((*(f32 *)((s8 *)(arg1) + (4))) * temp_f0);
    (*(f32 *)((s8 *)(arg0) + (0xC))) = (f32) ((*(f32 *)((s8 *)(arg1) + (8))) * temp_f0);
}
