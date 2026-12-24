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

typedef struct { u8 c[4]; } Name4;
extern s32 func_80035cac(u16, s32, s32 *);
extern u16 ovl0_D_800fdbc0;
extern Name4 ovl0_D_800fdbc8;
void ovl0_func_800b58a8(Name4 *arg0, s32 arg1) {
    ovl0_D_800fdbc8 = *arg0;
    func_80035cac(ovl0_D_800fdbc0, 5, &arg1);
}
