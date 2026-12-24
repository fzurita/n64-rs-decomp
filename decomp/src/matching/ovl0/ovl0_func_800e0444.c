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
    u16 f4;
    u16 f6;
    u8 f8;
    u8 pad9;
    u16 fA;
} S_fdff0;
typedef struct {
    s32 f0;
    u16 f4;
    u16 f6;
    u16 f8;
    u8 fA;
    u8 padB[0x11];
} S_fdf10;
extern u8 ovl0_D_800fdf00;
extern S_fdf10 ovl0_D_800fdf10[];
extern S_fdff0 ovl0_D_800fdff0;
void ovl0_func_800e0444(void) {
    ovl0_D_800fdf10[ovl0_D_800fdf00].f0 = ovl0_D_800fdff0.f0;
    ovl0_D_800fdf10[ovl0_D_800fdf00].f4 = ovl0_D_800fdff0.f4;
    ovl0_D_800fdf10[ovl0_D_800fdf00].f6 = ovl0_D_800fdff0.f6;
    ovl0_D_800fdf10[ovl0_D_800fdf00].fA = ovl0_D_800fdff0.f8;
    ovl0_D_800fdf10[ovl0_D_800fdf00].f8 = ovl0_D_800fdff0.fA;
    ovl0_D_800fdf00++;
}
