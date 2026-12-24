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

extern s32 func_8000227c();
extern s32 func_800053a0();
extern s32 func_800077ec();
extern s32 D_801281e4;
extern s32 D_80128610;
extern s32 D_80128618;
extern s32 D_801294f0;
void func_80040980(void) {
    func_8000227c(D_801281e4);
    func_800077ec(D_80128610);
    func_800053a0(D_801294f0, D_80128618);
}
