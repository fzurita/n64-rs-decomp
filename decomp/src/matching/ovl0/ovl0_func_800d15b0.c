/* @rodata_f32 0x3f800000=ovl0_D_8009918c 0x41700000=ovl0_D_80099190,ovl0_D_80099198 0x42480000=ovl0_D_80099194,ovl0_D_8009919c */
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
    u8 pad94[0x10];
    s32 unkA4;
    u8 padA8[0x28];
    s32 unkD0;
    s32 unkD4;
    f32 unkD8;
    s32 unkDC;
    f32 unkE0;
    s32 unkE4;
    s32 unkE8;
    s32 unkEC;
    f32 unkF0;
    u8 padF4[0x14];
    s32 unk108;
    s32 unk10C;
    s32 unk110;
    f32 unk114;
} Param_800d15b0;

typedef struct {
    u8 pad0[0x34];
    Param_800d15b0 *param;
    s32 unk38;
    u8 pad3C[0x50];
    s32 unk8C[3];
    s32 unk98[3];
    u8 padA4[0xD];
    s8 unkB1;
    u8 unkB2;
    u8 padB3;
    s16 unkB4;
    s16 unkB6;
    u8 padB8[0xE];
    s8 unkC6;
    u8 padC7[0x35];
    u8 unkFC;
    s8 unkFD;
} Data_800d15b0;

typedef struct {
    u8 pad0[4];
    Data_800d15b0 *data;
} Obj_800d15b0;

typedef struct {
    u8 pad0[8];
    f32 unk8;
    f32 unkC;
    f32 unk10[3];
    s32 unk1C[3];
    u8 pad28[0x8B];
    s8 unkB3;
    u8 unkB4[1];
} State_800d15b0;

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} Cfg_800d15b0;

extern f32 ovl0_func_800d1974();
extern f32 ovl0_func_800d1b04();
extern f32 ovl0_func_800d1c8c();
extern f32 ovl0_func_800d2168();
extern void ovl0_func_800d5a7c();
extern void ovl0_func_800d5a98();
extern s32 ovl0_func_800e3b5c(s32, void *, Param_800d15b0 *);
extern void ovl0_func_800e431c(s32, s32);
extern s32 ovl0_func_800e4374(s32, s32, s32, s32, f32);
extern s32 ovl0_func_800e4674(s32, s32, s32, s32, f32, void *, s32, f32, f32, s32);
extern s32 ovl0_func_800e4758(void *, s32, s32, s32, f32, void *, f32, f32, s32);
extern Cfg_800d15b0 ovl0_D_800fc790[];
extern s32 ovl0_D_800fdca0;
extern s32 ovl0_D_800fdca4;
extern s32 D_801288b4;

void ovl0_func_800d15b0(Obj_800d15b0 *arg0, State_800d15b0 *arg1) {
    Data_800d15b0 *s1 = arg0->data;
    Param_800d15b0 *s2 = s1->param;
    s32 i;

    s1->unkB4 = 0;
    for (i = 0; i < 3; i++) {
        s1->unk8C[i] = 0;
        s1->unk98[i] = 0;
        arg1->unk10[i] = 1.0f;
        arg1->unk1C[i] = 0;
    }
    s1->unkB6 = 0;
    arg1->unkB3 = 0;
    arg1->unkC = s1->param->unk90;
    s1->unkC6 = 0;
    s1->unkB1 = 0;
    ovl0_func_800e3b5c(s1->unk38, s1->param->unk6C, s1->param);
    ovl0_func_800e431c(s1->unk38, s1->param->unkA4);
    switch (s1->unkB2) {
    case 0:
        arg1->unk8 = ((Param_800d15b0 *)((u32)(D_801288b4 * 4) + (u32)s1->param))->unkD8;
        ovl0_func_800e4374(s1->unk38,
                           ((Param_800d15b0 *)((u32)(D_801288b4 * 4) + (u32)s1->param))->unkD0,
                           ((Param_800d15b0 *)((u32)(D_801288b4 * 4) + (u32)s1->param))->unkD4,
                           ((Param_800d15b0 *)((u32)(D_801288b4 * 4) + (u32)s1->param))->unkDC,
                           ((Param_800d15b0 *)((u32)(D_801288b4 * 4) + (u32)s1->param))->unkE0);
        ovl0_func_800e4674(s1->unk38, s2->unkE4, s2->unkE8, s2->unkEC, s2->unkF0, ovl0_func_800d1974, 0,
                           ovl0_D_800fc790[s1->unkB2].unk24, 15.0f, 0);
        ovl0_func_800e4674(s1->unk38, s2->unkE4, s2->unkE8, s2->unkEC, s2->unkF0, ovl0_func_800d1b04, 1,
                           ovl0_D_800fc790[s1->unkB2].unk28, 15.0f, 0);
        ovl0_func_800e4758(arg1->unkB4, s2->unk108, s2->unk10C, s2->unk110, s2->unk114, ovl0_func_800d1c8c,
                           ovl0_D_800fc790[s1->unkB2].unk2C, 50.0f, 0);
        s1->unkFC = 3;
        s1->unkFD = 0;
        ovl0_D_800fdca4 = 0;
        break;
    case 1:
        arg1->unk8 = ((Param_800d15b0 *)((u32)(D_801288b4 * 4) + (u32)s1->param))->unkD8;
        ovl0_func_800e4374(s1->unk38,
                           ((Param_800d15b0 *)((u32)(D_801288b4 * 4) + (u32)s1->param))->unkD0,
                           ((Param_800d15b0 *)((u32)(D_801288b4 * 4) + (u32)s1->param))->unkD4,
                           ((Param_800d15b0 *)((u32)(D_801288b4 * 4) + (u32)s1->param))->unkDC,
                           ((Param_800d15b0 *)((u32)(D_801288b4 * 4) + (u32)s1->param))->unkE0);
        ovl0_func_800e4674(s1->unk38, s2->unkE4, s2->unkE8, s2->unkEC, s2->unkF0, ovl0_func_800d5a7c, 0,
                           ovl0_D_800fc790[s1->unkB2].unk24, 15.0f, 0);
        ovl0_func_800e4674(s1->unk38, s2->unkE4, s2->unkE8, s2->unkEC, s2->unkF0, ovl0_func_800d5a98, 1,
                           ovl0_D_800fc790[s1->unkB2].unk28, 15.0f, 0);
        ovl0_func_800e4758(arg1->unkB4, s2->unk108, s2->unk10C, s2->unk110, s2->unk114, ovl0_func_800d2168,
                           ovl0_D_800fc790[s1->unkB2].unk2C, 50.0f, 0);
        break;
    case 3:
        s1->unkFC = 3;
        s1->unkFD = 0;
        ovl0_D_800fdca0 = 0;
        break;
    }
}
