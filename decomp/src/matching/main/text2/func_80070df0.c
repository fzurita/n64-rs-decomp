/* @rodata_base_mod8 4 */
#include "types.h"

typedef struct {
    u8 pad_0x00[0x1a7];
    u8 f_0x1a7;
} AiState;

typedef struct {
    u8 pad_0x00[0x60];
    u8 f_0x60[0x24];
    f32 f_0x84;
    f32 f_0x88;
    f32 f_0x8c;
    f32 f_0x90;
    f32 f_0x94;
    f32 f_0x98;
    f32 f_0x9c;
    f32 f_0xa0;
    f32 f_0xa4;
    s32 f_0xa8;
} TurretVars;

typedef struct {
    u8 pad_0x00[0x34];
    TurretVars *vars;
    AiState *ai;
    u8 pad_0x3c[0x58];
    f32 f_0x94;
    f32 f_0x98;
    s32 f_0x9c;
    s32 f_0xa0;
    s16 weaponType;
    u8 pad_0xa6[6];
    s16 f_0xac;
    s16 f_0xae;
} TurretObj;

typedef struct {
    u32 f_0x00;
    TurretObj *obj;
} TurretArg;

typedef struct {
    u8 pad_0x00[0x24];
    f32 f_0x24;
    u8 pad_0x28[0x14];
} WeaponInfo;

extern s32 D_801288b4;
extern WeaponInfo D_80093f9c[];

extern void func_800e3b5c(AiState *, void *, s32);
extern void func_800e4374(AiState *, f32, f32, f32, f32);
extern void func_800e4674(AiState *, f32, f32, f32, f32, void *, s32, f32, f32, s32);
extern void func_800e431c(AiState *, s32);

extern void func_80071040(void);
extern void func_80071500(void);
extern void func_80071204(void);
extern void func_800713c8(void);
extern void func_80071638(void);

void func_80070df0(TurretArg *arg0) {
    TurretObj *obj = arg0->obj;
    TurretVars *vars = obj->vars;
    f32 b, a, c, d;
    void *fn;

    obj->f_0xac = 0;
    obj->ai->f_0x1a7 = 1;
    func_800e3b5c(obj->ai, vars->f_0x60, 0);

    obj->f_0x94 = *(f32 *)((u8 *)vars + D_801288b4 * 4 + 0x88) * 30.0f;
    obj->f_0x9c = 0;
    obj->f_0xae = 0;
    obj->f_0x98 = 1.0f;

    a = *(f32 *)((u8 *)vars + D_801288b4 * 4 + 0x84);
    b = *(f32 *)((u8 *)vars + D_801288b4 * 4 + 0x8c);
    c = *(f32 *)((u8 *)vars + D_801288b4 * 4 + 0x90);
    d = *(f32 *)((u8 *)vars + D_801288b4 * 4 + 0x94);

    if (obj->weaponType != 4) {
        if (b > 50.0f) b = 50.0f;
        if (d > 50.0f) d = 50.0f;
        if (a > 70.0f) a = 70.0f;
        if (c > 70.0f) c = 70.0f;
    }

    func_800e4374(obj->ai, a, b, c, d);

    switch (obj->weaponType) {
        case 0:
            fn = func_80071040;
            goto common_fire;
        case 1:
            fn = func_80071500;
            goto common_fire;
        case 2:
            fn = func_80071204;
            goto common_fire;
        case 3:
            fn = func_800713c8;
        common_fire:
            func_800e4674(obj->ai, vars->f_0x98, vars->f_0x9c, vars->f_0xa0, vars->f_0xa4, fn, 0, D_80093f9c[obj->weaponType].f_0x24, 15.0f, 0);
            break;
        case 4:
            func_800e4674(obj->ai, vars->f_0x98, vars->f_0x9c, vars->f_0xa0, vars->f_0xa4, func_80071638, 0, D_80093f9c[obj->weaponType].f_0x24, 50.0f, 0);
            obj->f_0xa0 = *(s32 *)((u8 *)vars + D_801288b4 * 4 + 0xa8);
            break;
    }

    if ((((u32)vars << 1) & 1U)) { do { do { do { vars->f_0xa8 = (s32)vars; vars->f_0x84 = (f32)(s32)vars; } while (0); } while (0); } while (0); }
    func_800e431c(obj->ai, 1);
}
