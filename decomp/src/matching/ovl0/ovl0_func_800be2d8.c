/* @rodata_f32 0x3dcf4c6f=ovl0_D_80097e9c 0x3f800000=ovl0_D_80097ea0 0x3f4ccccd=ovl0_D_80097ea4 0x41200000=ovl0_D_80097ea8 */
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
    u8 pad0[0x24]; u8 f24[0xC]; u8 *f30; s32 f34; s32 f38; u8 pad3C[0x18]; f32 f54;
    u8 pad58[0x15]; s8 f6D; u8 f6E; u8 f6F; s32 f70[2]; s32 f78; s32 f7C;
    f32 f80; f32 f84; f32 f88; u8 pad8C[4]; s8 f90; u8 pad91[0x56]; s8 fE7; u8 padE8[8]; f32 fF0; f32 fF4;
} ArgBE2;
extern s32 func_8007a540(); extern s32 func_8007a73c(); extern s32 func_8007a858(); extern s32 func_8007a8e0();
extern s32 func_8007ac98(s32, f32); extern void ovl0_func_800e3ae0();
extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern f32 ovl0_D_800fc220[1];
void ovl0_func_800be2d8(ArgBE2 *arg0) {
    f32 temp_f2;
    f32 temp_f2_2;
    f32 rate;
    s32 temp_v0;

    func_8007a8e0(arg0->f7C);
    func_8007a73c(arg0->f78);
    arg0->f6F = 1;
    temp_f2 = arg0->f84 * arg0->f88;
    arg0->f88 = 0.101220004f / arg0->f54;
    arg0->f84 = 1.0f / temp_f2;
    func_800864bc(0, arg0, arg0->f24, 24.0f, 0.8f, 0, 0x5F, 0x7F, 0x7F);
    arg0->f6D = 0;
    ovl0_func_800e3ae0(arg0->f38, arg0->f34);
    arg0->f84 = 1.0f / (arg0->f84 * arg0->f88);
    temp_v0 = func_8007a540(*(s32 *)(arg0->f30 + 0x18), arg0->f70[arg0->f6F]);
    arg0->f78 = temp_v0;
    arg0->f7C = func_8007a858(temp_v0, 0);
    rate = arg0->f84;
    func_8007ac98(arg0->f78, rate);
    if (arg0->f6F == 0) {
        rate = arg0->f84;
        temp_f2_2 = arg0->fF0 + (10.0f / rate);
        arg0->fF0 = temp_f2_2;
        if (temp_f2_2 > 1.0f) {
            arg0->fE7 = 0;
            arg0->fF0 = arg0->f80;
            arg0->fF4 = ovl0_D_800fc220[0];
        }
    }
    arg0->f90 = 0;
}
