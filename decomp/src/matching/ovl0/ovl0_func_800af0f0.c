/* @rodata_f32 0x43160000=ovl0_D_80097124 0x42200000=ovl0_D_80097128,ovl0_D_80097148 0x3fcccccd=ovl0_D_8009712c 0x40400000=ovl0_D_80097130 0x3dcccccd=ovl0_D_80097134 0x41700000=ovl0_D_80097138 0x41200000=ovl0_D_8009713c 0xc2200000=ovl0_D_80097140 0xc2340000=ovl0_D_80097144 0x42700000=ovl0_D_8009714c 0x43340000=ovl0_D_80097150 0x3f400000=ovl0_D_80097154 0x40000000=ovl0_D_80097158 0x41a00000=ovl0_D_8009715c 0x40a00000=ovl0_D_80097160 0x3da3d70a=ovl0_D_80097164 0x3ea3d70a=ovl0_D_80097168 */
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
typedef struct { u8 pad[0x18]; u16 f18; u8 pad2[0xA]; } Bind24;
extern s32 func_80050c98(void *, const char *, void *);
extern void ovl0_func_800a4e48(void *);
extern s32 ovl0_func_800b099c(u16);
extern const char ovl0_D_8009710c[];
extern const char ovl0_D_80097118[];
extern Bind24 ovl0_D_800fda08[];
extern s32 ovl0_D_800fda98[][16];
extern s32 D_80121728;
extern Craft2A0 D_8012898c[];
void ovl0_func_800af0f0(void *arg0, s32 arg1, s16 arg2) {
    f32 var_f30;
    u8 *temp_s0;

    temp_s0 = (u8 *)&D_8012898c[arg1];
    *(s16 *)(temp_s0 + 0x180) = arg2;
    *(s32 *)arg0 = arg1;
    *(s16 *)(temp_s0 + 0xB4) = 8;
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
    *(f32 *)(temp_s0 + 0xE8) = 3.0f;
    *(f32 *)(temp_s0 + 0xEC) = 3.0f;
    *(f32 *)(temp_s0 + 0xF0) = 0.1f;
    *(f32 *)(temp_s0 + 0xF4) = 0.1f;
    *(f32 *)(temp_s0 + 0xF8) = 1.6f;
    *(f32 *)(temp_s0 + 0xFC) = 3.0f;
    *(f32 *)(temp_s0 + 0x104) = 15.0f;
    *(f32 *)(temp_s0 + 0x108) = 10.0f;
    *(f32 *)(temp_s0 + 0x110) = -40.0f;
    *(f32 *)(temp_s0 + 0x114) = -45.0f;
    *(f32 *)(temp_s0 + 0x118) = 40.0f;
    *(f32 *)(temp_s0 + 0x120) = 60.0f;
    *(f32 *)(temp_s0 + 0x124) = 180.0f;
    *(f32 *)(temp_s0 + 0x130) = 0.75f;
    *(f32 *)(temp_s0 + 0x134) = 2.0f;
    *(f32 *)(temp_s0 + 0x138) = 20.0f;
    *(f32 *)(temp_s0 + 0x140) = 10.0f;
    *(f32 *)(temp_s0 + 0x144) = 60.0f;
    *(f32 *)(temp_s0 + 0x148) = 10.0f;
    *(f32 *)(temp_s0 + 0x150) = 5.0f;
    *(f32 *)(temp_s0 + 0x154) = 40.0f;
    *(f32 *)(temp_s0 + 0x128) = 0.1f;
    *(f32 *)(temp_s0 + 0x12C) = 0.1f;
    *(s16 *)(temp_s0 + 0x158) = 0;
    *(s32 *)(temp_s0 + 0x160) = 0;
    *(f32 *)(temp_s0 + 0x164) = 0.08f;
    *(f32 *)(temp_s0 + 0x168) = 0.32f;
    *(s32 *)(temp_s0 + 0x170) = 0;
    *(f32 *)(temp_s0 + 0x174) = 0.08f;
    ovl0_D_800fda98[*(s32 *)arg0][ovl0_func_800b099c(ovl0_D_800fda08[*(s32 *)arg0].f18)] = 0;
    *(s8 *)((s8 *)arg0 + 4) = 0;
    *(u16 *)((s8 *)arg0 + 6) = 0xFFFF;
    *(s32 *)((s8 *)arg0 + 0x1C) = func_80050c98(*(void **)temp_s0, ovl0_D_8009710c, (u8 *)arg0 + 0x14);
    *(s32 *)((s8 *)arg0 + 0x20) = func_80050c98(*(void **)temp_s0, ovl0_D_80097118, (u8 *)arg0 + 0x18);
}
