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

f32 func_80018960(void *arg0, void *arg1) {
    return ((*(f32 *)(arg0)) * (*(f32 *)(arg1))) + ((*(f32 *)((s8 *)(arg0) + (4))) * (*(f32 *)((s8 *)(arg1) + (4)))) + ((*(f32 *)((s8 *)(arg0) + (8))) * (*(f32 *)((s8 *)(arg1) + (8))));
}
