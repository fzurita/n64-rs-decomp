/* @rodata_f32 0x3dcccccd=ovl0_D_800994f8 */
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
    u8 data[0x30];
} Transform_800d62c4;

typedef struct {
    u8 pad0[0xDC];
    f32 unkDC;
} Sub_800d62c4;

typedef struct {
    u8 pad0[0x24];
    u8 unk24[0xC];
    s32 unk30;
    Sub_800d62c4 *unk34;
    s32 unk38;
    u8 pad3C[0x5D];
    u8 unk99;
    u8 pad9A[0xE];
    f32 unkA8;
} Obj_800d62c4;

typedef struct {
    u8 pad0[4];
    Obj_800d62c4 *unk4;
} Wrapper_800d62c4;

typedef struct {
    u8 pad0[0xC];
    u8 unkC[0x10];
    f32 unk1C;
} WpnCfg_800d62c4;

extern s32 func_8004fbc4(s32, void *, s32, void *, s32, s32);
extern s32 ovl0_func_800e2a60(s32, void *, f32, f32);
extern s32 ovl0_func_800e3340(s32, void *, s32, f32 *);
extern s32 ovl0_func_800e4ab8(s32, s32, void *, void *, s32, f32, f32);
extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_800994f4;
extern WpnCfg_800d62c4 ovl0_D_800fcba0[];
extern s32 D_801288b4;

s32 ovl0_func_800d62c4(Wrapper_800d62c4 *arg0) {
    Obj_800d62c4 *s0 = arg0->unk4;
    Transform_800d62c4 sp28;
    f32 sp58;
    f32 f;
    u8 res;

    func_8004fbc4(s0->unk30, &ovl0_D_800994f4, 0, &sp28, 0, 0);
    f = ((Sub_800d62c4 *)((u32)(D_801288b4 * 4) + (u32)s0->unk34))->unkDC;
    if (f != 0.0f) {
        ovl0_func_800e2a60(s0->unk38, &sp28, ovl0_D_800fcba0[s0->unk99].unk1C, f);
    }
    res = ovl0_func_800e3340(s0->unk38, &sp28, 1, &sp58);
    if (res == 1) {
        s0->unkA8 = 0.0f;
        ovl0_func_800e4ab8(s0->unk38, 2, &sp28, ovl0_D_800fcba0[s0->unk99].unkC, res, ovl0_D_800fcba0[s0->unk99].unk1C, sp58);
        func_800864bc(0, s0, s0->unk24, 14.0f, 0.1f, 0, 0x1C, 0x78, 0x28);
    }
    return 0;
}
