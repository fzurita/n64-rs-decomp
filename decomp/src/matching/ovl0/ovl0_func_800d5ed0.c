/* @rodata_f32 0x3f800000=ovl0_D_800994e0 0x41700000=ovl0_D_800994e4,ovl0_D_800994e8 */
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
    u8 pad0[0x6C];
    u8 unk6C[0x24];
    f32 unk90;
    u8 pad94[0x14];
    s32 unkA8;
    u8 padAC[0xC];
    s32 unkB8;
    s32 unkBC;
    f32 unkC0;
    s32 unkC4;
    f32 unkC8;
    s32 unkCC;
    s32 unkD0;
    s32 unkD4;
    f32 unkD8;
} Sub_800d5ed0;

typedef struct {
    u8 pad0[0x34];
    Sub_800d5ed0 *unk34;
    s32 unk38;
    u8 pad3C[0x38];
    s32 unk74[2];
    s32 unk7C[2];
    u8 pad84[0x15];
    u8 unk99;
    s8 unk9A;
    s8 unk9B;
    f32 unk9C;
    f32 unkA0;
    f32 unkA4[2];
    s32 unkAC[2];
} Obj_800d5ed0;

typedef struct {
    u8 pad0[4];
    Obj_800d5ed0 *unk4;
} Wrapper_800d5ed0;

typedef struct {
    u8 unk0[0x18];
    f32 unk18;
    f32 unk1C;
} WpnCfg_800d5ed0;

extern s32 ovl0_func_800d60c4();
extern s32 ovl0_func_800d62c4();
extern s32 ovl0_func_800d6404();
extern s32 ovl0_func_800e3b5c(s32, void *, void *);
extern void ovl0_func_800e431c(s32, s32);
extern s32 ovl0_func_800e4374(s32, s32, s32, s32, f32);
extern f32 ovl0_func_800e4674(s32, s32, s32, s32, f32, void *, s32, f32, f32, s32);
extern WpnCfg_800d5ed0 ovl0_D_800fcba0[];
extern s32 D_801288b4;

void ovl0_func_800d5ed0(Wrapper_800d5ed0 *arg0) {
    Obj_800d5ed0 *s1 = arg0->unk4;
    Sub_800d5ed0 *s2 = s1->unk34;
    s32 i;
    s32 off;
    Sub_800d5ed0 *p;

    s1->unk9A = 0;
    for (i = 0; i < 2; i++) {
        s1->unk74[i] = 0;
        s1->unk7C[i] = 0;
        s1->unkA4[i] = 1.0f;
        s1->unkAC[i] = 0;
    }
    s1->unk9B = 0;
    s1->unkA0 = s1->unk34->unk90;
    ovl0_func_800e3b5c(s1->unk38, s1->unk34->unk6C, s1->unk34);
    ovl0_func_800e431c(s1->unk38, s1->unk34->unkA8);
    off = D_801288b4 * 4;
    s1->unk9C = ((Sub_800d5ed0 *)((u32)off + (u32)s1->unk34))->unkC0;
    p = (Sub_800d5ed0 *)((u32)off + (u32)s1->unk34);
    ovl0_func_800e4374(s1->unk38, p->unkB8, p->unkBC, p->unkC4, p->unkC8);
    switch (s1->unk99) {
    case 0:
        ovl0_func_800e4674(s1->unk38, s2->unkCC, s2->unkD0, s2->unkD4, s2->unkD8, (void *)&ovl0_func_800d60c4, 0, ovl0_D_800fcba0[s1->unk99].unk18, 15.0f, 0);
        ovl0_func_800e4674(s1->unk38, s2->unkCC, s2->unkD0, s2->unkD4, s2->unkD8, (void *)&ovl0_func_800d62c4, 1, ovl0_D_800fcba0[s1->unk99].unk1C, 15.0f, 0);
        break;
    case 1:
        ovl0_func_800e4674(s1->unk38, s2->unkCC, s2->unkD0, s2->unkD4, s2->unkD8, (void *)&ovl0_func_800d6404, 0, ovl0_D_800fcba0[s1->unk99].unk18, 15.0f, 0);
        break;
    }
}
