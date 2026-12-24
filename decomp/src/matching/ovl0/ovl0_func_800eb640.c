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

s32 ovl0_func_800eb640(void *arg0, f32 arg1, s8 arg2, s8 arg3, s8 arg4, s32 arg5) {
    if ((*(u8 *)((s8 *)(arg0) + (0x112))) == 1) {
        (*(f32 *)((s8 *)(arg0) + (0x10C))) = arg1;
        (*(s8 *)((s8 *)(arg0) + (0x104))) = arg2;
        (*(s8 *)((s8 *)(arg0) + (0x105))) = arg3;
        (*(s8 *)((s8 *)(arg0) + (0x106))) = arg4;
        (*(s32 *)((s8 *)(arg0) + (0x108))) = arg5;
        return 1;
    }
    return 0;
}
