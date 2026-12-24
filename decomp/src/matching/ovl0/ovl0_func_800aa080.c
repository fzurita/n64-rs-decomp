/* @rodata_f32 0x43160000=ovl0_D_80096c64 0x42200000=ovl0_D_80096c68 0x3e199999=ovl0_D_80096c6c 0x40400000=ovl0_D_80096c70 0x3eaaaaab=ovl0_D_80096c74 0x3fcccccd=ovl0_D_80096c78 0x3fc00000=ovl0_D_80096c7c 0x41700000=ovl0_D_80096c80 0x41a00000=ovl0_D_80096c84 0xc2200000=ovl0_D_80096c88 0xc2340000=ovl0_D_80096c8c 0x42480000=ovl0_D_80096c90 0x42340000=ovl0_D_80096c94 0x42960000=ovl0_D_80096c98 0x41200000=ovl0_D_80096c9c 0x3e800000=ovl0_D_80096ca0 0x3e4ccccd=ovl0_D_80096ca4 0x3f400000=ovl0_D_80096ca8 0x3fe00000=ovl0_D_80096cac 0x42700000=ovl0_D_80096cb0 0x40a00000=ovl0_D_80096cb4 0x3d4ccccd=ovl0_D_80096cb8 */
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
extern s32 func_80050c98(void *, const char *, void *);
extern void ovl0_func_800a4e48(void *);
extern const char ovl0_D_80096c4c[];
extern const char ovl0_D_80096c58[];
extern s32 D_80121728;
extern Craft2A0 D_8012898c[];
void ovl0_func_800aa080(void *arg0, s32 arg1, s16 arg2) {
    f32 var_f30;
    u8 *temp_s0;

    temp_s0 = (u8 *)&D_8012898c[arg1];
    *(s16 *)(temp_s0 + 0x180) = arg2;
    *(s32 *)arg0 = arg1;
    *(s16 *)(temp_s0 + 0xB4) = 3;
    ovl0_func_800a4e48(temp_s0);
    var_f30 = 150.0f;
    if (D_80121728 & 0x40) {
        var_f30 = 40.0f;
    }
    *(f32 *)(temp_s0 + 0xC0) = var_f30;
    *(f32 *)(temp_s0 + 0xC4) = var_f30;
    *(s32 *)(temp_s0 + 0x13C) = 0;
    *(s32 *)(temp_s0 + 0x14C) = 0;
    *(s32 *)(temp_s0 + 0x11C) = 0;
    *(s32 *)(temp_s0 + 0xD8) = 0;
    *(s32 *)(temp_s0 + 0xDC) = 0;
    *(s32 *)(temp_s0 + 0xE0) = 0;
    *(f32 *)(temp_s0 + 0xF0) = 0.14999999f;
    *(f32 *)(temp_s0 + 0xE8) = 3.0f;
    *(f32 *)(temp_s0 + 0xEC) = 3.0f;
    *(f32 *)(temp_s0 + 0xF4) = 0.33333334f;
    *(f32 *)(temp_s0 + 0xF8) = 1.6f;
    *(f32 *)(temp_s0 + 0xFC) = 1.5f;
    *(f32 *)(temp_s0 + 0x104) = 15.0f;
    *(f32 *)(temp_s0 + 0x108) = 20.0f;
    *(f32 *)(temp_s0 + 0x110) = -40.0f;
    *(f32 *)(temp_s0 + 0x114) = -45.0f;
    *(f32 *)(temp_s0 + 0x118) = 50.0f;
    *(f32 *)(temp_s0 + 0x120) = 45.0f;
    *(f32 *)(temp_s0 + 0x124) = 75.0f;
    *(f32 *)(temp_s0 + 0x138) = 20.0f;
    *(f32 *)(temp_s0 + 0x140) = 10.0f;
    *(f32 *)(temp_s0 + 0x148) = 10.0f;
    *(f32 *)(temp_s0 + 0x154) = 50.0f;
    *(f32 *)(temp_s0 + 0x128) = 0.25f;
    *(f32 *)(temp_s0 + 0x12C) = 0.25f;
    *(f32 *)(temp_s0 + 0x130) = 0.75f;
    *(f32 *)(temp_s0 + 0x134) = 1.75f;
    *(f32 *)(temp_s0 + 0x144) = 60.0f;
    *(f32 *)(temp_s0 + 0x150) = 5.0f;
    *(s16 *)(temp_s0 + 0x158) = 0;
    *(s32 *)(temp_s0 + 0x160) = 0;
    *(f32 *)(temp_s0 + 0x164) = 0.2f;
    *(f32 *)(temp_s0 + 0x168) = 0.05f;
    *(s32 *)((s8 *)arg0 + 0x18) = 0;
    *(s8 *)((s8 *)arg0 + 0x1C) = 0;
    *(s8 *)((s8 *)arg0 + 0x1D) = 0;
    *(s32 *)(temp_s0 + 0x170) = 0;
    *(f32 *)(temp_s0 + 0x174) = 0.2f;
    *(s32 *)(temp_s0 + 0x190) = 0;
    *(s32 *)((s8 *)arg0 + 0xC) = func_80050c98(*(void **)temp_s0, ovl0_D_80096c4c, (u8 *)arg0 + 4);
    *(s32 *)((s8 *)arg0 + 0x10) = func_80050c98(*(void **)temp_s0, ovl0_D_80096c58, (u8 *)arg0 + 8);
    *(u16 *)((s8 *)arg0 + 0x20) = 0xFFFF;
}
