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

extern s32 D_8002e750;
extern s32 D_8002e754;
void func_80016ccc(s32 arg0, s32 arg1) {
    D_8002e750 = arg0;
    D_8002e754 = arg1;
}
