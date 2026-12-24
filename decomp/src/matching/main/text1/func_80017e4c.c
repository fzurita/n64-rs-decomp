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

void func_80017e4c(void *arg0, f32 arg1, f32 arg2, f32 arg3) {
    (*(f32 *)((s8 *)(arg0) + (0x24))) = (f32) ((*(f32 *)((s8 *)(arg0) + (0x24))) + arg1);
    (*(f32 *)((s8 *)(arg0) + (0x28))) = (f32) ((*(f32 *)((s8 *)(arg0) + (0x28))) + arg2);
    (*(f32 *)((s8 *)(arg0) + (0x2C))) = (f32) ((*(f32 *)((s8 *)(arg0) + (0x2C))) + arg3);
}
