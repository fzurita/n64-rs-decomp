/* @rodata_f32 0x40a00000=ovl0_D_8009996c 0x41200000=ovl0_D_80099970 0xbf800000=ovl0_D_80099974 0x3ecccccd=ovl0_D_80099978 */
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
} Transform_800db814;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[8];
    f32 unkC;
    f32 unk10;
    u8 pad14[0xC];
} Msg10_800db814;

typedef struct {
    u8 pad0[0xD8];
    f32 unkD8;
} Sub_800db814;

typedef struct {
    u8 pad0[0x24];
    u8 unk24[0xC];
    s32 unk30;
    Sub_800db814 *unk34;
    s32 unk38;
    u8 pad3C[0x20];
    f32 unk5C;
} Obj_800db814;

typedef struct {
    u8 pad0[4];
    Obj_800db814 *unk4;
} Wrapper_800db814;

extern s32 func_80035cac(u16, s32, void *);
extern s32 func_8004fbc4(s32, void *, s32, void *, s32, s32);
extern s32 ovl0_func_800e3340(s32, void *, s32, void *);
extern s16 ovl0_func_800e44ec(s32);
extern f32 ovl0_func_800e4860(s32, f32, s32);
extern u16 ovl0_func_800e4ab8(s32, s32, void *, void *, s32, f32, f32);
extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_80099968;
extern s32 ovl0_D_800fcd68;
extern s32 D_801288b4;

s32 ovl0_func_800db814(Wrapper_800db814 *arg0, s32 arg1) {
    Obj_800db814 *s1 = arg0->unk4;
    Transform_800db814 sp28;
    Msg10_800db814 sp58;
    u8 res;

    func_8004fbc4(s1->unk30, &ovl0_D_80099968, arg1, &sp28, 0, 0);
    if (arg1 == 0) {
        ovl0_func_800e4860(s1->unk38, 1.0f / 15.0f, 0);
        s1->unk5C = 0.0f;
    }
    res = ovl0_func_800e3340(s1->unk38, &sp28, 0, NULL);
    if (res == 1) {
        sp58.unk0 = 0;
        sp58.unk2 = ovl0_func_800e44ec(s1->unk38);
        sp58.unkC = 5.0f;
        sp58.unk10 = ((Sub_800db814 *)((u32)(D_801288b4 * 4) + (u32)s1->unk34))->unkD8;
        func_80035cac(ovl0_func_800e4ab8(s1->unk38, 4, &sp28, &ovl0_D_800fcd68, res, 10.0f, -1.0f), 10, &sp58);
        func_800864bc(0, s1, s1->unk24, 20.0f, 0.4f, 0, 12, 120, 40);
    }
    return 0;
}
