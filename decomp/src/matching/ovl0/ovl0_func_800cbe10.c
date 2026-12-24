/* @rodata_f32 0x41200000=ovl0_D_80098ccc,ovl0_D_80098cd8,ovl0_D_80098ce4 0xbf800000=ovl0_D_80098cd0,ovl0_D_80098cdc,ovl0_D_80098ce8 0x3ecccccd=ovl0_D_80098cd4,ovl0_D_80098ce0 0x3e4ccccd=ovl0_D_80098cec */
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
} Vec3f;

typedef struct {
    f32 m[12];
} Mat3x4;

typedef struct {
    s16 unk0;
    u16 target_id;
    u8 pad4[8];
    f32 unkC;
    f32 unk10;
    u8 pad14[12];
} ShotMsg;

typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    s32 model;
    s32 cfg;
    s32 ai;
    u8 pad3C[0x8A - 0x3C];
    s16 kind;
} ShipVars;

typedef struct {
    u8 pad0[4];
    ShipVars *vars;
} GameObj;

extern void func_80035cac(u16, s32, ShotMsg *);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, Mat3x4 *, s32);
extern void func_800864bc(void *, ShipVars *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern u8 ovl0_func_800e3340(s32, Mat3x4 *, s32, s32);
extern u16 ovl0_func_800e44ec(s32);
extern void ovl0_func_800e4860(s32, f32, s32);
extern u16 ovl0_func_800e4ab8(s32, s32, Mat3x4 *, void *, u8, f32, f32);

extern s32 ovl0_D_80098cb0;
extern s32 ovl0_D_80098cb4;
extern s32 ovl0_D_800fc528;
extern s32 D_801288b4;
extern f32 D_8012a30c;

s32 ovl0_func_800cbe10(GameObj *arg0, s32 arg1) {
    Mat3x4 m0;
    Mat3x4 m1;
    Mat3x4 tmp;
    ShotMsg msg;
    ShipVars *sv = arg0->vars;

    msg.unk0 = 0;
    msg.target_id = ovl0_func_800e44ec(sv->ai);
    msg.unkC = D_8012a30c;
    switch (sv->kind) {
    case 0:
    case 2:
    case 3:
        if (arg1 == 0) {
            ovl0_func_800e4860(sv->ai, 1.0f / 30.0f, 0);
            func_8004fbc4(sv->model, &ovl0_D_80098cb0, 0, &m0, NULL, 0);
        } else {
            func_8004fbc4(sv->model, &ovl0_D_80098cb0, 1, &m0, NULL, 0);
        }
        msg.unk10 = *(f32 *)((u32)(D_801288b4 * 4) + (u32)sv->cfg + 0xE0);
        if (ovl0_func_800e3340(sv->ai, &m0, 0, 0) == 1) {
            func_80035cac(ovl0_func_800e4ab8(sv->ai, 4, &m0, &ovl0_D_800fc528, 1, 10.0f, -1.0f), 0xA, &msg);
            func_800864bc(NULL, sv, &sv->vel, 10.0f, 0.4f, 0, 0xA, 0x6E, 0x3C);
        }
        break;
    case 1:
        if (arg1 == 0) {
            ovl0_func_800e4860(sv->ai, 1.0f / 6.0f, 0);
            func_8004fbc4(sv->model, &ovl0_D_80098cb0, 0, &m0, &tmp, 0);
            func_8004fbc4(sv->model, &ovl0_D_80098cb0, 1, &m1, &tmp, 1);
        } else {
            func_8004fbc4(sv->model, &ovl0_D_80098cb4, 0, &m0, &tmp, 0);
            func_8004fbc4(sv->model, &ovl0_D_80098cb4, 1, &m1, &tmp, 1);
        }
        msg.unk10 = *(f32 *)((u32)(D_801288b4 * 4) + (u32)sv->cfg + 0xE0);
        if (ovl0_func_800e3340(sv->ai, &m0, 0, 0) == 1) {
            func_80035cac(ovl0_func_800e4ab8(sv->ai, 4, &m0, &ovl0_D_800fc528, 1, 10.0f, -1.0f), 0xA, &msg);
            func_80035cac(ovl0_func_800e4ab8(sv->ai, 4, &m1, &ovl0_D_800fc528, 1, 10.0f, -1.0f), 0xA, &msg);
            func_800864bc(NULL, sv, &sv->vel, 10.0f, 0.4f, 0, 0xA, 0x6E, 0x3C);
        }
        break;
    case 4:
        if (arg1 == 0) {
            ovl0_func_800e4860(sv->ai, 1.0f / 15.0f, 0);
            func_8004fbc4(sv->model, &ovl0_D_80098cb0, 0, &m0, NULL, 0);
        } else {
            func_8004fbc4(sv->model, &ovl0_D_80098cb0, 1, &m0, NULL, 0);
        }
        if (ovl0_func_800e3340(sv->ai, &m0, 0, 0) == 1) {
            ovl0_func_800e4ab8(sv->ai, 0, &m0, &ovl0_D_800fc528, 1, 10.0f, -1.0f);
            func_800864bc(NULL, sv, &sv->vel, 15.0f, 0.2f, 0, 0x30, 0x6E, 0x3C);
        }
        break;
    }
    return 0;
}
