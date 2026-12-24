/* @rodata_f32 0x3e99999a=ovl0_D_800991ac */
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
} Transform_800d1b04;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
} Extra_800d1b04;

typedef struct {
    u8 pad0[0x1A8];
    Extra_800d1b04 *unk1A8;
} Ai_800d1b04;

typedef struct {
    u8 pad0[0xF4];
    f32 unkF4;
} Sub_800d1b04;

typedef struct {
    u8 pad0[0x24];
    u8 unk24[0xC];
    s32 unk30;
    Sub_800d1b04 *unk34;
    Ai_800d1b04 *unk38;
    u8 pad3C[0x76];
    u8 unkB2;
} Obj_800d1b04;

typedef struct {
    u8 pad0[4];
    Obj_800d1b04 *unk4;
} Wrapper_800d1b04;

typedef struct {
    u8 pad0[0xC];
    u8 unkC[0x1C];
    f32 unk28;
    f32 unk2C;
} WpnCfg_800d1b04;

extern s32 func_8004fbc4(s32, void *, s32, void *, s32, s32);
extern s32 ovl0_func_800e2a60(void *, void *, f32, f32);
extern s32 ovl0_func_800e3340(void *, void *, s32, f32 *);
extern f32 ovl0_func_800e4860(void *, f32, s32);
extern s32 ovl0_func_800e4ab8(void *, s32, void *, void *, s32, f32, f32);
extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_800991a8;
extern WpnCfg_800d1b04 ovl0_D_800fc790[];
extern s32 D_801288b4;

s32 ovl0_func_800d1b04(Wrapper_800d1b04 *arg0, s32 arg1) {
    Obj_800d1b04 *s1 = arg0->unk4;
    Extra_800d1b04 *s2 = s1->unk38->unk1A8;
    Transform_800d1b04 sp28;
    f32 sp58;
    f32 f;

    func_8004fbc4(s1->unk30, &ovl0_D_800991a8, arg1, &sp28, 0, 0);
    if (arg1 == 0) {
        ovl0_func_800e4860(s1->unk38, 1.0f / 30.0f, 1);
        s2->unk14 = 0;
    }
    f = ((Sub_800d1b04 *)((u32)(D_801288b4 * 4) + (u32)s1->unk34))->unkF4;
    if (f != 0.0f) {
        ovl0_func_800e2a60(s1->unk38, &sp28, ovl0_D_800fc790[s1->unkB2].unk28, f);
    }
    if ((ovl0_func_800e3340(s1->unk38, &sp28, 1, &sp58) & 0xFF) == 1) {
        ovl0_func_800e4ab8(s1->unk38, 2, &sp28, ovl0_D_800fc790[s1->unkB2].unkC, 0, ovl0_D_800fc790[s1->unkB2].unk28, sp58);
        func_800864bc(0, s1, s1->unk24, 15.0f, 0.3f, 0, 12, 110, 40);
    }
    return 0;
}
