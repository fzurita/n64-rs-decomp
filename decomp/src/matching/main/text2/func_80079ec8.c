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

extern s32 D_80094ff0[];
s16 func_80079ec8(u32 arg0) {
    return (*(s16 *)((s8 *)(D_80094ff0[arg0 & 0xFFFF]) + 6));
}
