/* @rodata_f32 0x41480000=ovl0_D_80096e28 0x3e4ccccd=ovl0_D_80096e2c */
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
extern void func_8004fbc4(s32, s32, s32, void *, void *, s32);
extern void func_80055c10(s32, u16, void *, void *, u8, f32, f32);
extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern void ovl0_func_800a5640(s32, u16);
extern s32 ovl0_D_800fb588[];
extern s32 ovl0_D_800fb590;
extern u8 D_80121710;
extern Craft2A0 D_8012898c[];
void ovl0_func_800ac090(s32 *arg0, u8 arg1) {
    u8 sp28[0x30];
    u8 sp58[0x30];
    u8 *craft = (u8 *)&D_8012898c[*arg0];
    func_8004fbc4(*(s32 *)craft, ovl0_D_800fb588[arg1], 0, sp28, sp58, 0);
    func_80055c10(0, *(u16 *)(craft + 0xB6), sp28, &ovl0_D_800fb590, 1, 12.5f, *(f32 *)(craft + 0x16C));
    func_8004fbc4(*(s32 *)craft, ovl0_D_800fb588[arg1], 1, sp28, sp58, 1);
    func_80055c10(0, *(u16 *)(craft + 0xB6), sp28, &ovl0_D_800fb590, 1, 12.5f, *(f32 *)(craft + 0x16C));
    func_800864bc(0, sp28, craft + 0x28, 20.0f, 0.2f, 0, 0x2E, 0x6E, 0x3C);
    ovl0_func_800a5640((D_80121710 != 0xF) ? 0x133 : 0x28C, 9);
}
