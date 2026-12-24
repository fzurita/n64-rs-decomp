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

s32 ovl0_func_800eb550(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    if (*(u8 *)((s8 *)arg0 + 0x112) == 3) {
        u8 *p = (u8 *)arg0 + 8;
        *(s32 *)(p + 0x18) = 0;
        *(f32 *)(p + 0x24) = arg1;
        *(f32 *)(p + 0x28) = arg2;
        *(f32 *)(p + 0x1C) = arg3;
        *(f32 *)(p + 0x20) = arg4;
        *(f32 *)(p + 0x2C) = arg5;
        return 1;
    }
    return 0;
}
