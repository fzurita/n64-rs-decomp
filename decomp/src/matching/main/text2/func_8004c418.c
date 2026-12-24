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

extern s32 D_80128854;
u32 func_8004c418(u16 arg0) {
    void *temp_a0;

    temp_a0 = (arg0 * 0x10) + D_80128854;
    return (u32) ((u32) (*(u32 *)((s8 *)(temp_a0) + (8))) >> 8) % (u32) (*(s16 *)((s8 *)(temp_a0) + (4)));
}
