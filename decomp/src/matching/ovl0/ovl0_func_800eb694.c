/* @rodata_f32 0x3f800000=ovl0_D_8009a1f4 */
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

void ovl0_func_800eb694(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x112))) == 1) {
        (*(s32 *)((s8 *)(arg0) + (0xFC))) = 0;
        (*(f32 *)((s8 *)(arg0) + (0x100))) = 1.0f;
    }
}
