/* @rodata_f32 0x42adcca5=ovl1_D_8009a124 */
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

void ovl1_func_800bbbd4(void *arg0, s32 arg1, s32 arg2) {
    (*(s32 *)((s8 *)(arg0) + (0x14EC))) = 0;
    (*(s32 *)((s8 *)(arg0) + (0x14F8))) = arg1;
    (*(s32 *)((s8 *)(arg0) + (0x14FC))) = arg2;
    (*(f32 *)((s8 *)(arg0) + (0x14F0))) = 86.8997f;
}
