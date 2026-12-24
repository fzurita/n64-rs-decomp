/* @rodata_f32 0x43160000=ovl0_D_800982fc 0x40280000=ovl0_D_80098300 0x3df33333=ovl0_D_80098304 0x3fb33333=ovl0_D_80098308 0x3fe66666=ovl0_D_8009830c 0x41700000=ovl0_D_80098310 0x41200000=ovl0_D_80098314 0x3f800000=ovl0_D_80098318 0xc2200000=ovl0_D_8009831c 0x420c0000=ovl0_D_80098320 0x3f400000=ovl0_D_80098324 0x40400000=ovl0_D_80098328 0x41a00000=ovl0_D_8009832c 0x42700000=ovl0_D_80098330 0x40a00000=ovl0_D_80098334 0x42200000=ovl0_D_80098338 0x3e4ccccd=ovl0_D_8009833c 0x3e19999a=ovl0_D_80098340 */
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
typedef struct { u8 pad[0xC]; s32 fC; } S_121710;
extern void ovl0_func_800a4e48(void *);
extern u8 ovl0_func_800f0864(s32);
extern S_121710 D_80121710;
extern Craft2A0 D_8012898c[];
void ovl0_func_800c29ec(void *arg0, s16 arg1) {
    u8 *temp_s0 = (u8 *)&D_8012898c[0];
    *(s16 *)(temp_s0 + 0x180) = arg1;
    *(s16 *)(temp_s0 + 0xB4) = 0;
    ovl0_func_800a4e48(temp_s0);
    *(f32 *)(temp_s0 + 0xC0) = 150.0f;
    *(f32 *)(temp_s0 + 0xC4) = 150.0f;
    *(s32 *)(temp_s0 + 0x13C) = 0;
    *(s32 *)(temp_s0 + 0x14C) = 0;
    *(s32 *)(temp_s0 + 0x11C) = 0;
    *(s32 *)(temp_s0 + 0xD8) = 0;
    *(s32 *)(temp_s0 + 0xDC) = 0;
    *(s32 *)(temp_s0 + 0xE0) = 0;
    *(f32 *)(temp_s0 + 0xE8) = 2.625f;
    *(f32 *)(temp_s0 + 0xEC) = 2.625f;
    *(f32 *)(temp_s0 + 0xF0) = 0.11875f;
    *(f32 *)(temp_s0 + 0xF4) = 0.11875f;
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
    *(s32 *)(temp_s0 + 0x164) = 0;
    *(s32 *)(temp_s0 + 0x168) = 0;
    *(s32 *)(temp_s0 + 0x174) = 0;
    *(s32 *)(temp_s0 + 0x194) = 4;
    D_80121710.fC &= ~0x01000000;
    *(s32 *)(temp_s0 + 0x178) = ovl0_func_800f0864(0);
}
