/* @rodata_f32 0x3e99999a=ovl0_D_800991cc */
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
    f32 x;
    f32 y;
    f32 z;
} Vec3_800d2168;

typedef struct {
    u8 data[0x30];
} Transform_800d2168;

typedef struct {
    u8 pad0[0xB4];
    u8 unkB4[4];
} Extra_800d2168;

typedef struct {
    u8 pad0[0x1A8];
    Extra_800d2168 *unk1A8;
} Ai_800d2168;

typedef struct {
    u8 pad0[0xF4];
    f32 unkF4;
} Sub_800d2168;

typedef struct {
    u8 pad0[0xC];
    Vec3_800d2168 dir;
    u8 pad18[0xC];
    u8 unk24[0xC];
    s32 unk30;
    Sub_800d2168 *unk34;
    Ai_800d2168 *unk38;
    u8 pad3C[0x76];
    u8 unkB2;
    u8 padB3[3];
    s16 unkB6;
} Obj_800d2168;

typedef struct {
    u8 pad0[4];
    Obj_800d2168 *unk4;
} Wrapper_800d2168;

typedef struct {
    u8 pad0[0x2C];
    f32 unk2C;
} WpnCfg_800d2168;

extern s32 func_8004fbc4(s32, void *, s32, void *, s32, s32);
extern void ovl0_func_800e2a60(void *, void *, f32, f32);
extern u8 ovl0_func_800e3340(void *, void *, void *, f32 *);
extern u16 ovl0_func_800e4ab8(void *, s32, void *, void *, s32, f32, f32);
extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_800991b0;
extern WpnCfg_800d2168 ovl0_D_800fc790[];
extern s32 D_801288b4;

s32 ovl0_func_800d2168(Wrapper_800d2168 *arg0) {
    Obj_800d2168 *s0 = arg0->unk4;
    Extra_800d2168 *extra = s0->unk38->unk1A8;
    Transform_800d2168 sp28;
    Vec3_800d2168 saved;
    f32 sp68;
    f32 f;
    u8 res;

    saved = s0->dir;
    s0->dir.x = -s0->dir.x;
    s0->dir.y = -s0->dir.y;
    s0->dir.z = -s0->dir.z;
    func_8004fbc4(s0->unk30, &ovl0_D_800991b0, s0->unkB6, &sp28, 0, 0);
    f = ((Sub_800d2168 *)((u32)(D_801288b4 * 4) + (u32)s0->unk34))->unkF4;
    if (f != 0.0f) {
        ovl0_func_800e2a60(s0->unk38, &sp28, ovl0_D_800fc790[s0->unkB2].unk2C, f);
    }
    res = ovl0_func_800e3340(s0->unk38, &sp28, extra->unkB4, &sp68);
    s0->dir = saved;
    s0->unkB6 ^= 1;
    if (res == 1) {
        ovl0_func_800e4ab8(s0->unk38, 11, &sp28, NULL, 0, ovl0_D_800fc790[s0->unkB2].unk2C, sp68);
        func_800864bc(0, s0, s0->unk24, 15.0f, 0.3f, 0, 0x2F, 110, 40);
    }
    return 0;
}
