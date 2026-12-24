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

typedef struct {
    s32 f0;
    s16 f4;
    s16 f6;
    s8 f8;
    u8 f9;
    s16 fA;
    s8 fC;
    s8 fD;
    s8 fE;
    s8 fF;
    s16 f10;
    s16 f12;
} S_fddf0;
extern S_fddf0 ovl0_D_800fddf0;
extern u8 ovl0_D_800fde52;
extern u8 ovl0_D_800fde58;
void ovl0_func_800e1744(s16 arg0, s16 arg1) {
    ovl0_D_800fddf0.fA = 1;
    ovl0_D_800fddf0.f8 = 0x7F;
    ovl0_D_800fddf0.f4 = arg0;
    ovl0_D_800fddf0.f6 = arg1;
    ovl0_D_800fddf0.fF = 0;
    ovl0_D_800fddf0.f10 = 0x64;
    ovl0_D_800fddf0.f12 = 0x64;
    ovl0_D_800fddf0.fC = 0;
    ovl0_D_800fddf0.fD = 0;
    ovl0_D_800fddf0.fE = 0;
    ovl0_D_800fde58 = 1;
    ovl0_D_800fde52 = 1;
}
