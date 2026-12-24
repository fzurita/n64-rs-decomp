/* @rodata_f32 0x3dcccccd=ovl0_D_80099500 */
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
} Transform_800d6404;

typedef struct {
    u8 pad0[0xDC];
    f32 unkDC;
} Sub_800d6404;

typedef struct {
    u8 pad0[0x24];
    u8 unk24[0xC];
    s32 unk30;
    Sub_800d6404 *unk34;
    s32 unk38;
    u8 pad3C[0x5D];
    u8 unk99;
    u8 pad9A[0xA];
    f32 unkA4;
    f32 unkA8;
} Obj_800d6404;

typedef struct {
    u8 pad0[4];
    Obj_800d6404 *unk4;
} Wrapper_800d6404;

typedef struct {
    u8 unk0[0xC];
    u8 unkC[0xC];
    f32 unk18;
    f32 unk1C;
} WpnCfg_800d6404;

extern s32 func_8004fbc4(s32, void *, s32, void *, s32, s32);
extern s32 ovl0_func_800e2a60(s32, void *, f32, f32);
extern u8 ovl0_func_800e3340(s32, void *, s32, f32 *);
extern s32 ovl0_func_800e4ab8(s32, s32, void *, void *, s32, f32, f32);
extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_800994f4;
extern s32 ovl0_D_800994fc;
extern WpnCfg_800d6404 ovl0_D_800fcba0[];
extern s32 D_801288b4;

s32 ovl0_func_800d6404(Wrapper_800d6404 *arg0) {
    Obj_800d6404 *s1 = arg0->unk4;
    Transform_800d6404 sp28;
    Transform_800d6404 sp58;
    f32 sp88;
    f32 sp8C;
    f32 f;
    s32 res1;
    s32 res2;

    func_8004fbc4(s1->unk30, &ovl0_D_800994f4, 0, &sp28, 0, 0);
    func_8004fbc4(s1->unk30, &ovl0_D_800994fc, 0, &sp58, 0, 0);
    f = ((Sub_800d6404 *)((u32)(D_801288b4 * 4) + (u32)s1->unk34))->unkDC;
    if (f != 0.0f) {
        ovl0_func_800e2a60(s1->unk38, &sp28, ovl0_D_800fcba0[s1->unk99].unk18, f);
        ovl0_func_800e2a60(s1->unk38, &sp58, ovl0_D_800fcba0[s1->unk99].unk1C, f);
    }
    res1 = ovl0_func_800e3340(s1->unk38, &sp28, 0, &sp88);
    if (res1 == 1) {
        res2 = ovl0_func_800e3340(s1->unk38, &sp58, 0, &sp8C);
        if (res2 == 1) {
            s1->unkA4 = 0.0f;
            s1->unkA8 = 0.0f;
            ovl0_func_800e4ab8(s1->unk38, 2, &sp28, ovl0_D_800fcba0[s1->unk99].unk0, res2, ovl0_D_800fcba0[s1->unk99].unk18, sp88);
            ovl0_func_800e4ab8(s1->unk38, 2, &sp58, ovl0_D_800fcba0[s1->unk99].unkC, 0, ovl0_D_800fcba0[s1->unk99].unk1C, sp8C);
            func_800864bc(0, s1, s1->unk24, 14.0f, 0.1f, 0, 0x1C, 110, 40);
        }
    }
    return 0;
}
