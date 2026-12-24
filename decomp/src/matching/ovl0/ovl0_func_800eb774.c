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

f32 ovl0_func_800eb774(void *arg0) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x112)));
    switch (temp_v1) {                              
    case 1:
        return (*(f32 *)((s8 *)(arg0) + (0x50)));
    case 4:
        return (*(f32 *)((s8 *)(arg0) + (0x28)));
    default:
        return 0.0f;
    }
}
