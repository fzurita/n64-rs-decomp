/* @rodata_f32 0x43160000=ovl0_D_80096888 0x42200000=ovl0_D_8009688c,ovl0_D_800968ac 0x3fcccccd=ovl0_D_80096890 0x40280000=ovl0_D_80096894 0x3d800000=ovl0_D_80096898 0x3fe00000=ovl0_D_8009689c 0x41700000=ovl0_D_800968a0 0x41200000=ovl0_D_800968a4,ovl0_D_800968d8 0xc1f00000=ovl0_D_800968a8 0x42700000=ovl0_D_800968b0 0x43340000=ovl0_D_800968b4 0x3f400000=ovl0_D_800968b8 0x40000000=ovl0_D_800968bc 0x41a00000=ovl0_D_800968c0 0x40a00000=ovl0_D_800968c4 0x3dcccccd=ovl0_D_800968c8 0x3f000000=ovl0_D_800968cc 0x3f800000=ovl0_D_800968d0 0xc1200000=ovl0_D_800968d4 */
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
extern void ovl0_func_8009b700(void *, f32, f32, f32);
extern void ovl0_func_800a4e48(void *);
extern s32 ovl0_func_800b099c(u16);
extern const char ovl0_D_80096870[];
extern const char ovl0_D_8009687c[];
extern s32 ovl0_D_800fd870[];
extern f32 ovl0_D_800fd880[];
extern Bind24 ovl0_D_800fda08[];
extern s32 ovl0_D_800fda98[][16];
extern s32 D_80121728;
extern Craft2A0 D_8012898c[];
void ovl0_func_800a5950(void *arg0, s32 arg1, s16 arg2) {
    f32 var_f30;
    u8 *temp_s0;

    temp_s0 = (u8 *)&D_8012898c[arg1];
    *(s16 *)(temp_s0 + 0x180) = arg2;
    *(s32 *)arg0 = arg1;
    *(s16 *)(temp_s0 + 0xB4) = 0;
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
    *(f32 *)(temp_s0 + 0xE8) = 2.625f;
    *(f32 *)(temp_s0 + 0xEC) = 2.625f;
    *(f32 *)(temp_s0 + 0xF0) = 0.0625f;
    *(f32 *)(temp_s0 + 0xF4) = 0.0625f;
    *(f32 *)(temp_s0 + 0xF8) = 1.6f;
    *(f32 *)(temp_s0 + 0xFC) = 1.75f;
    *(f32 *)(temp_s0 + 0x104) = 15.0f;
    *(f32 *)(temp_s0 + 0x108) = 10.0f;
    *(f32 *)(temp_s0 + 0x110) = -30.0f;
    *(f32 *)(temp_s0 + 0x114) = -30.0f;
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
    *(f32 *)(temp_s0 + 0x164) = 0.1f;
    *(f32 *)(temp_s0 + 0x168) = 0.5f;
    *(s32 *)(temp_s0 + 0x170) = 0;
    *(f32 *)(temp_s0 + 0x174) = 0.1f;
    ovl0_D_800fda98[*(s32 *)arg0][ovl0_func_800b099c(ovl0_D_800fda08[*(s32 *)arg0].f18)] = 0;
    *(s32 *)((s8 *)arg0 + 4) = 0;
    *(s32 *)((s8 *)arg0 + 8) = 0;
    ovl0_D_800fd870[*(s32 *)arg0] = 0;
    ovl0_D_800fd880[*(s32 *)arg0] = *(f32 *)((s8 *)arg0 + 4);
    *(f32 *)((s8 *)arg0 + 0x14) = 1.0f;
    *(s32 *)((s8 *)arg0 + 0xC) = func_80050c98(*(void **)temp_s0, ovl0_D_80096870, NULL);
    *(s32 *)((s8 *)arg0 + 0x10) = func_80050c98(*(void **)temp_s0, ovl0_D_8009687c, NULL);
    ovl0_func_8009b700((u8 *)(*(s32 *)((s8 *)arg0 + 0xC)) + 0x1C, 0.0f, 0.0f, -10.0f);
    ovl0_func_8009b700((u8 *)(*(s32 *)((s8 *)arg0 + 0x10)) + 0x1C, 0.0f, 0.0f, 10.0f);
    *(s8 *)((s8 *)arg0 + 0x19) = 0;
    *(u16 *)((s8 *)arg0 + 0x1A) = 0xFFFF;
    *(s8 *)((s8 *)arg0 + 0x18) = 0;
}
