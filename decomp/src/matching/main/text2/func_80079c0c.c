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
void func_80079c0c(u32 arg0, s32 arg1, u8 arg2) {
    s32 temp_v0;

    temp_v0 = D_80094ff0[arg0 & 0xFFFF];
    (*(s32 *)((s8 *)(temp_v0) + 0xFC)) = arg1;
    (*(s16 *)((s8 *)(temp_v0) + 0x100)) = (s16) arg2;
}
