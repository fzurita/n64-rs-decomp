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

extern s32 func_800020c0();
extern s32 func_800051dc();
extern s32 func_800053a0();
extern s32 func_8000548c();
extern s32 func_800055a0();
extern s32 D_801288cc;
extern s32 D_801294f0;
s32 func_800592ac(s32 arg0) {
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = func_8000548c(D_801288cc, arg0);
    temp_s2 = func_800020c0(temp_v0, 0);
    temp_v0_2 = func_800051dc(D_801294f0, 0, D_801288cc, arg0, 0);
    func_800055a0(D_801294f0, 0, temp_v0_2, 0, temp_v0, temp_s2);
    func_800053a0(D_801294f0, temp_v0_2);
    return temp_s2;
}
