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

void ovl1_func_800a4e04(void *arg0, s16 arg1, s16 arg2) {
    (*(f32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0xC)))) + (0x18))) = (f32) arg1;
    (*(f32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0xC)))) + (0x1C))) = (f32) arg2;
}
