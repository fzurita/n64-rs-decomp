#include "types.h"

typedef struct {
    f32 m[4][3];
} Mat43;

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad_0x00[0xac];
    s32 f_0xac;
    s32 f_0xb0;
    f32 f_0xb4;
    f32 f_0xb8;
    s32 f_0xbc;
    s32 f_0xc0;
    s32 f_0xc4;
} TurretVars;

typedef struct {
    u8 pad_0x00[0x24];
    Vec3 pos;
    void *model;
    TurretVars *vars;
    void *ai;
    u8 pad_0x3c[0x64];
    s32 ammo;
    s16 weaponType;
    u8 pad_0xa6[0x08];
    s16 barrel;
} TurretObj;

typedef struct {
    u32 f_0x00;
    TurretObj *obj;
} TurretArg;

typedef struct {
    s16 type;
    s16 id;
    f32 f_0x04;
    f32 f_0x08;
    f32 f_0x0c;
    f32 f_0x10;
    u8 f_0x14;
    u8 pad_0x15[3];
    f32 f_0x18;
    f32 f_0x1c;
} Msg71638;

typedef struct {
    u8 pad_0x00[0x0c];
    f32 f_0x0c;
    u8 pad_0x10[0x2c];
} WeaponInfo;

typedef struct {
    u8 pad_0x00[0x18];
    WeaponInfo items[16];
} W93f9c;

extern u8 D_80129470[];
extern s32 D_80128c30[];
extern s32 D_801288b4;
extern W93f9c D_80093f9c;
extern char D_800344ac[];

extern Vec3 *func_800e4474(void *, Mat43 *);
extern void func_8004fbc4(void *, char *, u16, Mat43 *, s32, s32);
extern u8 func_800e49fc(void *, Mat43 *, f32, s32, f32 *);
extern s16 func_800e44ec(void *);
extern u16 func_800e4ab8(void *, s32, Mat43 *, WeaponInfo *, s32, f32, f32);
extern void func_80035cac(u16, s32, void *);
extern void func_800864bc(s32, TurretObj *, Vec3 *, f32, f32, s32, s32, s32, s32);

s32 func_80071638(TurretArg *arg0) {
    TurretObj *obj = arg0->obj;
    Mat43 mtx;
    Msg71638 msg;
    f32 dist;
    s32 ret = 0;
    TurretVars *vars = obj->vars;
    Vec3 *v;
    char *bone;
    u16 proj;

    if ((vars->f_0xbc != 0 && D_80129470[vars->f_0xbc - 1] == 0) ||
        (vars->f_0xc0 != 0 && D_80128c30[vars->f_0xc0 - 1] < vars->f_0xc4)) {
        return 0;
    }

    v = func_800e4474(obj->ai, &mtx);
    if (obj->vars->f_0xb4 * 0.25f < v->y) {
        return 0;
    }

    if (obj->barrel < 2) {
        bone = D_800344ac;
    } else {
        bone = "c_d";
    }
    func_8004fbc4(obj->model, bone, (u16)(obj->barrel & 1), &mtx, 0, 0);
    obj->barrel = (obj->barrel + 1) % 4;

    if (func_800e49fc(obj->ai, &mtx, 0.5f, 0, &dist) != 1) {
        return ret;
    }

    msg.type = 0;
    msg.id = func_800e44ec(obj->ai);
    msg.f_0x04 = 0.0f;
    msg.f_0x04 = (f32)(*(s32 *)((u8 *)obj->vars + D_801288b4 * 4 + 0xb0)) * (1.0f / 30.0f);
    msg.f_0x08 = 0.0f;
    msg.f_0x0c = 0.0f;
    msg.f_0x10 = -1.0f;
    msg.f_0x14 = 0;

    proj = func_800e4ab8(obj->ai, 0xB, &mtx, &D_80093f9c.items[obj->weaponType], 0, D_80093f9c.items[obj->weaponType].f_0x0c, dist);
    if (obj->vars->f_0xac != 0) {
        func_80035cac(proj, 0xA, &msg);
        msg.type = 4;
        msg.f_0x18 = obj->vars->f_0xb8;
        func_80035cac(proj, 0xA, &msg);
    }

    func_800864bc(0, obj, &obj->pos, 12.0f, 0.3f, 0, 0x15, 0x6E, 0x3C);
    if (--obj->ammo == 0) {
        ret = 1;
    }
    return ret;
}
