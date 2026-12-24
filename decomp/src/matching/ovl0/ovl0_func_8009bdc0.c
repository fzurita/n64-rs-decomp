/* @rodata_f32 0x43160000=ovl0_D_800961e0 0x42200000=ovl0_D_800961e4,ovl0_D_80096238 0x3fa80000=ovl0_D_800961e8,ovl0_D_800961f0 0x40280000=ovl0_D_800961ec,ovl0_D_800961f4 0x3d733333=ovl0_D_800961f8,ovl0_D_80096200 0x3df33333=ovl0_D_800961fc,ovl0_D_80096204 0x3fb33333=ovl0_D_80096208 0x3fe66666=ovl0_D_8009620c 0x41700000=ovl0_D_80096210 0x41200000=ovl0_D_80096214 0x3f800000=ovl0_D_80096218 0xc2200000=ovl0_D_8009621c 0x420c0000=ovl0_D_80096220 0x3f400000=ovl0_D_80096224 0x40400000=ovl0_D_80096228 0x41a00000=ovl0_D_8009622c 0x42700000=ovl0_D_80096230 0x40a00000=ovl0_D_80096234 0x3e4ccccd=ovl0_D_8009623c 0x3e19999a=ovl0_D_80096240 0x3e0c49ba=ovl0_D_80096244 */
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

typedef struct { u8 pad[0x2A0]; } Craft2A0;
typedef struct { u8 pad[0xC]; s32 fC[3]; s32 f18; } S_121710;
extern s32 func_80050c98(void *, const char *, void *);
extern void ovl0_func_8009f4ec(void);
extern void ovl0_func_800a4e48(void *);
extern const char ovl0_D_800961b0[];
extern const char ovl0_D_800961bc[];
extern const char ovl0_D_800961c8[];
extern const char ovl0_D_800961d4[];
extern u8 D_80092c8c;
extern S_121710 D_80121710;
extern Craft2A0 D_8012898c[];
void ovl0_func_8009bdc0(void *arg0, s32 arg1, s16 arg2) {
    f32 var_f0;
    u8 *temp_s0;

    temp_s0 = (u8 *)&D_8012898c[arg1];
    *(s16 *)(temp_s0 + 0x180) = arg2;
    *(s32 *)arg0 = arg1;
    *(s16 *)(temp_s0 + 0xB4) = 4;
    ovl0_func_800a4e48(temp_s0);
    var_f0 = 150.0f;
    if (D_80121710.f18 & 0x40) {
        var_f0 = 40.0f;
    }
    *(f32 *)(temp_s0 + 0xC0) = var_f0;
    *(f32 *)(temp_s0 + 0xC4) = var_f0;
    *(f32 *)(temp_s0 + 0xE8) = (*(u8 *)((s8 *)arg0 + 0x2D) == 0) ? 2.625f : 1.3125f;
    *(f32 *)(temp_s0 + 0xEC) = (*(u8 *)((s8 *)arg0 + 0x2D) == 0) ? 2.625f : 1.3125f;
    *(f32 *)(temp_s0 + 0xF0) = (*(u8 *)((s8 *)arg0 + 0x2D) == 0) ? 0.11875f : 0.059375f;
    *(f32 *)(temp_s0 + 0xF4) = (*(u8 *)((s8 *)arg0 + 0x2D) == 0) ? 0.11875f : 0.059375f;
    *(s32 *)(temp_s0 + 0x13C) = 0;
    *(s32 *)(temp_s0 + 0x14C) = 0;
    *(s32 *)(temp_s0 + 0x11C) = 0;
    *(s32 *)(temp_s0 + 0xD8) = 0;
    *(s32 *)(temp_s0 + 0xDC) = 0;
    *(s32 *)(temp_s0 + 0xE0) = 0;
    *(f32 *)(temp_s0 + 0xF8) = 1.4f;
    *(f32 *)(temp_s0 + 0xFC) = 1.8f;
    *(f32 *)(temp_s0 + 0x104) = 15.0f;
    *(f32 *)(temp_s0 + 0x108) = 10.0f;
    *(f32 *)(temp_s0 + 0x10C) = 1.0f;
    *(f32 *)(temp_s0 + 0x110) = -40.0f;
    *(f32 *)(temp_s0 + 0x114) = -40.0f;
    *(f32 *)(temp_s0 + 0x118) = 35.0f;
    *(f32 *)(temp_s0 + 0x120) = 35.0f;
    *(f32 *)(temp_s0 + 0x124) = 35.0f;
    *(f32 *)(temp_s0 + 0x130) = 0.75f;
    *(f32 *)(temp_s0 + 0x134) = 3.0f;
    *(f32 *)(temp_s0 + 0x138) = 20.0f;
    *(f32 *)(temp_s0 + 0x140) = 10.0f;
    *(f32 *)(temp_s0 + 0x144) = 60.0f;
    *(f32 *)(temp_s0 + 0x148) = 10.0f;
    *(f32 *)(temp_s0 + 0x150) = 5.0f;
    *(f32 *)(temp_s0 + 0x154) = 40.0f;
    *(f32 *)(temp_s0 + 0x128) = 0.2f;
    *(f32 *)(temp_s0 + 0x12C) = 0.15f;
    *(s16 *)(temp_s0 + 0x158) = 0;
    *(s32 *)(temp_s0 + 0x160) = 0;
    *(s32 *)(temp_s0 + 0x170) = 0;
    *(f32 *)(temp_s0 + 0x164) = 0.137f;
    *(s32 *)(temp_s0 + 0x168) = 0;
    *(s32 *)(temp_s0 + 0x174) = 0;
    D_80121710.fC[arg1] &= ~0x01000000;
    *(s32 *)((s8 *)arg0 + 4) = 0;
    *(s32 *)((s8 *)arg0 + 8) = 0;
    *(s32 *)((s8 *)arg0 + 0xC) = func_80050c98(*(void **)temp_s0, ovl0_D_800961b0, (u8 *)arg0 + 0x1C);
    *(s32 *)((s8 *)arg0 + 0x10) = func_80050c98(*(void **)temp_s0, ovl0_D_800961bc, (u8 *)arg0 + 0x20);
    *(s32 *)((s8 *)arg0 + 0x14) = func_80050c98(*(void **)temp_s0, ovl0_D_800961c8, (u8 *)arg0 + 0x24);
    *(s32 *)((s8 *)arg0 + 0x18) = func_80050c98(*(void **)temp_s0, ovl0_D_800961d4, (u8 *)arg0 + 0x28);
    *(s32 *)(temp_s0 + 0x194) = 4;
    ovl0_func_8009f4ec();
    *(u8 *)((s8 *)arg0 + 0x2F) = 0xFF;
    *(s8 *)((s8 *)arg0 + 0x2C) = 0;
    *(u8 *)((s8 *)arg0 + 0x2D) = 0;
    *(s8 *)((s8 *)arg0 + 0x11C) = 0;
    D_80092c8c = 0;
    *(u16 *)((s8 *)arg0 + 0x10C) = 0xFFFF;
}
