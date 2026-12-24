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
    u8 pad0[5];
    u8 f5;
    u8 pad6[6];
    s32 fC;
    s32 f10;
    u8 pad14[0xC];
    u8 f20[3];
} S_121710;
extern void func_80062ef4(void);
extern s32 ovl0_D_800fd894;
extern s32 ovl0_D_800fd898;
extern u8 ovl0_D_800fd89c;
extern u8 ovl0_D_800fd8a0[3];
extern S_121710 D_80121710;
void ovl0_func_800b0a4c(void) {
    D_80121710.fC = ovl0_D_800fd894;
    D_80121710.f10 = ovl0_D_800fd898;
    D_80121710.f5 = ovl0_D_800fd89c;
    D_80121710.f20[0] = ovl0_D_800fd8a0[0];
    D_80121710.f20[1] = ovl0_D_800fd8a0[1];
    D_80121710.f20[2] = ovl0_D_800fd8a0[2];
    func_80062ef4();
}
