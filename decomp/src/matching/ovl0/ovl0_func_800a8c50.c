/* @rodata_f32 0x43af0000=ovl0_D_80096b54 0x42200000=ovl0_D_80096b58,ovl0_D_80096b90 0x3ccccccd=ovl0_D_80096b5c 0x40100000=ovl0_D_80096b60 0x3de66667=ovl0_D_80096b64 0x3fa66666=ovl0_D_80096b68 0x40000000=ovl0_D_80096b6c 0x41700000=ovl0_D_80096b70 0x41200000=ovl0_D_80096b74 0xc2200000=ovl0_D_80096b78 0xc20c0000=ovl0_D_80096b7c 0x42700000=ovl0_D_80096b80 0x43340000=ovl0_D_80096b84 0x3f400000=ovl0_D_80096b88 0x40a00000=ovl0_D_80096b8c 0x3e800000=ovl0_D_80096b94 0x3dcccccd=ovl0_D_80096b98 0x3e19999a=ovl0_D_80096b9c 0x3f000000=ovl0_D_80096ba0 */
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
extern const char ovl0_D_80096b48[];
extern s32 D_80121728;
extern Craft2A0 D_8012898c[];
void ovl0_func_800a8c50(void *arg0, s32 arg1, s16 arg2) {
    f32 var_f30;
    u8 *temp_s0;

    temp_s0 = (u8 *)&D_8012898c[arg1];
    *(s16 *)(temp_s0 + 0x180) = arg2;
    *(s32 *)arg0 = arg1;
    *(s16 *)(temp_s0 + 0xB4) = 1;
    ovl0_func_800a4e48(temp_s0);
    var_f30 = 350.0f;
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
    *(f32 *)(temp_s0 + 0xF0) = 0.025f;
    *(f32 *)(temp_s0 + 0xE8) = 2.25f;
    *(f32 *)(temp_s0 + 0xEC) = 2.25f;
    *(f32 *)(temp_s0 + 0xF4) = 0.112500004f;
    *(f32 *)(temp_s0 + 0xF8) = 1.3f;
    *(f32 *)(temp_s0 + 0xFC) = 2.0f;
    *(f32 *)(temp_s0 + 0x104) = 15.0f;
    *(f32 *)(temp_s0 + 0x108) = 10.0f;
    *(f32 *)(temp_s0 + 0x110) = -40.0f;
    *(f32 *)(temp_s0 + 0x114) = -35.0f;
    *(f32 *)(temp_s0 + 0x118) = 60.0f;
    *(f32 *)(temp_s0 + 0x120) = 60.0f;
    *(f32 *)(temp_s0 + 0x124) = 180.0f;
    *(f32 *)(temp_s0 + 0x130) = 0.75f;
    *(f32 *)(temp_s0 + 0x134) = 2.0f;
    *(f32 *)(temp_s0 + 0x138) = 10.0f;
    *(f32 *)(temp_s0 + 0x140) = 5.0f;
    *(f32 *)(temp_s0 + 0x144) = 40.0f;
    *(f32 *)(temp_s0 + 0x148) = 5.0f;
    *(f32 *)(temp_s0 + 0x150) = 5.0f;
    *(f32 *)(temp_s0 + 0x154) = 40.0f;
    *(f32 *)(temp_s0 + 0x128) = 0.1f;
    *(f32 *)(temp_s0 + 0x12C) = 0.15f;
    *(s16 *)(temp_s0 + 0x158) = 0;
    *(s32 *)(temp_s0 + 0x160) = 0;
    *(f32 *)(temp_s0 + 0x164) = 0.25f;
    *(f32 *)(temp_s0 + 0x168) = 0.5f;
    *(s32 *)(temp_s0 + 0x170) = 0;
    *(f32 *)(temp_s0 + 0x174) = 0.25f;
    *(u16 *)((s8 *)arg0 + 4) = 0xFFFF;
    *(s32 *)((s8 *)arg0 + 8) = 0;
    *(s32 *)((s8 *)arg0 + 0xC) = 0;
    *(s32 *)((s8 *)arg0 + 0x14) = func_80050c98(*(void **)temp_s0, ovl0_D_80096b48, (u8 *)arg0 + 0x10);
}
