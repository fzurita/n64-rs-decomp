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

extern s32 func_800373bc();
extern f32 func_800377bc();
s32 func_8003908c(s32 arg0) {
    return func_800373bc(&func_800377bc, arg0, 4, 0xF) & 0xFFFF;
}
