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
    u8 f0;
    u8 f1[1];
    u8 pad2[0xA];
    u8 fC[0x13];
    s8 f1F;
    u8 pad20;
    s8 f21;
    u8 pad22[2];
    s8 f24;
} S16e0_80063358;
typedef struct {
    u8 f0;
    u8 pad1[3];
    s8 f4;
    u8 pad5[2];
    u8 f7[4];
    u8 padB;
    u32 fC[1];
    u8 pad10[8];
    u32 f18;
} S1710_80063358;
extern s32 func_80007d2c(void *, s32);
extern s32 func_80007ff0(void *, s32, s32);
extern void func_80063504(void);
extern void func_80063538(u8);
extern s8 func_800636a8(void *);
extern S16e0_80063358 D_801216e0;
extern S1710_80063358 D_80121710;
void func_80063358(s32 arg0, s8 arg1) {
    u32 i;
    func_80063504();
    for (i = 0; i < 1; i++) {
        D_801216e0.f1[i] = 0;
        func_80007d2c((u8 *)&D_80121710 + 7 + i * 4, arg0);
        D_80121710.fC[i] &= 0xFF8001FF;
    }
    D_801216e0.f1F = 0;
    func_80007ff0(D_801216e0.fC, 0, 0x13);
    D_80121710.f0 = 0;
    D_80121710.f4 = arg1;
    D_801216e0.f21 = 1;
    if (D_80121710.f18 & 0x01000000) {
        D_80121710.fC[0] |= 0x1FE00;
    }
    D_801216e0.f24 = func_800636a8(&D_80121710);
    func_80063538(arg1);
}
