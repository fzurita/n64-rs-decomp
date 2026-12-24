/* @rodata_f32 0x3d088889=ovl0_D_800991b4 0x40a00000=ovl0_D_800991b8 0x40c00000=ovl0_D_800991bc 0x41200000=ovl0_D_800991c0 0x3e99999a=ovl0_D_800991c4 */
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
} Transform_800d1c8c;

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    s8 unk14;
    u8 pad15[0xB];
} Msg10_800d1c8c;

typedef struct {
    u8 pad0[0xB4];
    u8 unkB4[4];
} Extra_800d1c8c;

typedef struct {
    u8 pad0[0x1A8];
    Extra_800d1c8c *unk1A8;
} Ai_800d1c8c;

typedef struct {
    u8 pad0[0x24];
    u8 unk24[0xC];
    s32 unk30;
    s32 unk34;
    Ai_800d1c8c *unk38;
    u8 pad3C[0x76];
    u8 unkB2;
    u8 padB3[3];
    s16 unkB6;
} Obj_800d1c8c;

typedef struct {
    u8 pad0[4];
    Obj_800d1c8c *unk4;
} Wrapper_800d1c8c;

typedef struct {
    u8 pad0[0x2C];
    f32 unk2C;
} WpnCfg_800d1c8c;

extern s32 func_80035cac(u16, s32, void *);
extern s32 func_8004fbc4(s32, void *, s32, void *, s32, s32);
extern u8 ovl0_func_800e3340(void *, void *, void *, f32 *);
extern s16 ovl0_func_800e44ec(void *);
extern u16 ovl0_func_800e4ab8(void *, s32, void *, void *, s32, f32, f32);
extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_800991b0;
extern WpnCfg_800d1c8c ovl0_D_800fc790[];

s32 ovl0_func_800d1c8c(Wrapper_800d1c8c *arg0) {
    Obj_800d1c8c *s1 = arg0->unk4;
    Extra_800d1c8c *extra = s1->unk38->unk1A8;
    Transform_800d1c8c sp28;
    Msg10_800d1c8c sp58;
    f32 sp78;
    s32 res;

    func_8004fbc4(s1->unk30, &ovl0_D_800991b0, s1->unkB6, &sp28, 0, 0);
    s1->unkB6 = (s1->unkB6 + 1) % 5;
    res = ovl0_func_800e3340(s1->unk38, &sp28, extra->unkB4, &sp78);
    if (res == 1) {
        u16 id;
        sp58.unk0 = 0;
        sp58.unk2 = ovl0_func_800e44ec(s1->unk38);
        sp58.unk14 = res;
        sp58.unk4 = 1.0f / 30.0f;
        sp58.unk8 = 5.0f;
        sp58.unkC = 6.0f;
        sp58.unk10 = 10.0f;
        id = ovl0_func_800e4ab8(s1->unk38, 11, &sp28, NULL, 0, ovl0_D_800fc790[s1->unkB2].unk2C, sp78);
        if (id != 0xFFFF) {
            func_80035cac(id, 10, &sp58);
        }
        func_800864bc(0, s1, s1->unk24, 15.0f, 0.3f, 0, 0x2F, 110, 40);
    }
    return 0;
}
