/* @rodata_f32 0x3d088889=ovl0_D_80097240 */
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
    u8 pad0[0xC];
    s32 fC;
    s32 f10;
    u8 pad14[0xC];
    u8 f20[3];
    u8 f23;
} S_121710;
typedef struct { u16 f0; s8 f2; s8 f3; } Pad4;
typedef struct { f32 f0; s16 f4; s8 f6; s8 f7; } DemoHdr;
extern void func_80003b90(s32);
extern void func_80062ef4(void);
extern s32 ovl0_D_800fb6d0;
extern DemoHdr *ovl0_D_800fd890;
extern s32 ovl0_D_800fd894;
extern u8 ovl0_D_800fd8a0[3];
extern S_121710 D_80121710;
extern Pad4 D_80121758;
void ovl0_func_800b02a0(void) {
    s32 oldC = D_80121710.fC;
    D_80121710.fC = 0x11B;
    ovl0_D_800fd894 = oldC;
    ovl0_D_800fd8a0[0] = D_80121710.f20[0];
    ovl0_D_800fd8a0[1] = D_80121710.f20[1];
    ovl0_D_800fd8a0[2] = D_80121710.f20[2];
    if (oldC & 0x01000000) {
        D_80121710.fC = 0x0100011B;
    }
    D_80121710.f10 = 0x10;
    if (D_80121710.f23 != 0) {
        D_80121710.f10 = 0x11;
    }
    D_80121710.f20[0] = 0x7F;
    D_80121710.f20[1] = 0x7F;
    D_80121710.f20[2] = 0x7F;
    func_80062ef4();
    func_80003b90(1);
    ovl0_D_800fb6d0 = 0;
    D_80121758.f2 = 0;
    D_80121758.f3 = 0;
    D_80121758.f0 = 0;
    ovl0_D_800fd890->f6 = 0;
    ovl0_D_800fd890->f7 = 0;
    ovl0_D_800fd890->f4 = 0;
    ovl0_D_800fd890->f0 = 0.033333335f;
}
