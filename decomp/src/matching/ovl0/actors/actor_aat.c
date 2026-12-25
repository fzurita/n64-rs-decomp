/* Merged Pure-C TU: ovl0/actors/actor_aat (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    u8 pad0[0x34];
    f32 radius_inv_base;
    u8 pad38[0xC];
    f32 bound_radius;
} ModelDef;
typedef struct {
    ModelDef *def;
    u8 pad4[0x24];
    Mat3x4 mat;
} ModelInst;
typedef struct {
    u8 pad0[0x1C];
    Mat3x4 mat;
} PartInst;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 rot[4];
    Vec3f trans;
} PartDef;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    u8 pad34[0x70 - 0x34];
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 f84;
    u8 pad88[4];
    s32 team;
    s32 f90;
    u8 pad94[4];
    s32 spin_mode;
    s32 target_arg;
} SpawnCfg;
typedef struct {
    u16 obj_id;
    u16 pad2;
    u16 pad4;
    u16 dmg;
} HitArg;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    ModelInst *model;
    SpawnCfg *cfg;
    s32 ai;
    PartInst *part1;
    PartInst *part2;
    PartDef *part1_def;
    PartDef *part2_def;
    f32 bound_r;
    f32 scale;
    f32 yaw;
    f32 pitch;
    f32 f5C;
    f32 spin_speed;
    u16 g0;
    u16 g1;
    u16 g2;
    u16 g3;
    s32 snd_handle;
    u8 pad70[0xB0 - 0x70];
    u8 snd_active;
    u8 state;
    u16 timer;
    u8 fire_fx[0x20];
} TurretData;
typedef struct {
    u8 pad0[4];
    TurretData *data;
    TurretData *pos_ptr;
    ModelInst *model_ptr;
    u8 pad10[6];
    u16 id;
} ObjHandle;

extern const char ovl0_D_80098f18[];
extern const char ovl0_D_80098f20[];
extern const char ovl0_D_80098f2c[];
extern u8 D_80121709;
extern u16 D_8012a130[];
extern u16 D_8012a144;
extern u8 D_8012a59b;

extern f64 fabs(f64);
extern s32 func_80003b60(void);
extern f32 func_80017dc0(f32, f32);
extern void func_80017e0c(Mat3x4 *);
extern void func_80017e4c(Mat3x4 *, f32, f32, f32);
extern void func_80017e80(Mat3x4 *, f32, f32, f32);
extern void func_80017edc(Mat3x4 *, f32);
extern void func_80017f78(Mat3x4 *, f32);
extern void func_80018014(Mat3x4 *, f32);
extern void func_800180f0(Mat3x4 *, f32, f32, f32);
extern void func_80018768(Mat3x4 *, f32 *);
extern u16 func_80035a54(u16, ObjHandle *);
extern void func_80035ba0(u16, ObjHandle *);
extern void func_80036144(u16);
extern s32 func_8003f0d0(TurretData *);
extern ModelInst *func_8004e714(const char *);
extern void func_8004f000(ModelInst *);
extern s32 func_8004f4f0(s32, ModelInst *, TurretData *, f32);
extern PartInst *func_80050c98(ModelInst *, const char *, PartDef **);
extern void func_800513b0(Mat3x4 *, TurretData *, f32);
extern void func_800515d8(TurretData *, f32, f32, f32);
extern void func_80056438(TurretData *);
extern void func_80058ba0(Vec3f *, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern void func_8005f6bc(ModelInst *, Vec3f *);
extern void func_80061124(TurretData *, f32, f32, s32);
extern void func_80065e08(void *, ModelInst *);
extern void func_80066428(void *, ModelInst *, void *);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void func_80066e00(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void func_80067184(s32, Vec3f *, s32, s32, f32, f32, f32, f32);
extern void func_800675f8(void *, ModelInst *);
extern void func_800676e0(void *, ModelInst *, f32);
extern void func_80068250(Vec3f *, s32, f32, f32, f32, f32);
extern void func_8006ad68(void *);
extern void func_800864bc(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void func_800868bc(s32 *);
extern void sndUpdateEmitter(s32 *, Vec3f *, Vec3f *, s32);
extern void ovl0_func_800cdd10(TurretData *, f32);
extern void ovl0_func_800de048(s32 *, s32, ObjHandle *, void (*)(void), s32);
extern void ovl0_func_800de144(s32 *);
extern void ovl0_func_800de180(s32);
extern void ovl0_func_800e182c(s32);
extern void ovl0_func_800e1840(ObjHandle *, void *);
extern void ovl0_func_800e18a0(s32, s32, s32, f32);
extern void ovl0_func_800e3968(s32, s32, SpawnCfg *, s32, s32 *);
extern s32 ovl0_func_800e3bd8(s32);
extern s32 ovl0_func_800e3c0c(s32, u16);
extern s32 ovl0_func_800e4368(s32);
extern void ovl0_func_800e4510(s32);
extern void ovl0_func_800e4590(ObjHandle *);
extern void ovl0_func_800e4d4c(ObjHandle *);
extern s32 ovl0_func_800e3b5c(s32, void *, void *);
extern void ovl0_func_800e431c(s32, s32);
extern s32 ovl0_func_800e4374(s32, s32, s32, f32, f32);
void ovl0_func_800cec6c(void *arg0);

s32 ovl0_func_800ce100(ObjHandle *arg0, u16 arg1, void *arg2) {
    TurretData *data = arg0->data;

    switch (arg1) {
    case 1: {
        SpawnCfg *cfg = (SpawnCfg *)arg2;
        f32 inv_r;
        data->cfg = cfg;
        data->model = func_8004e714(ovl0_D_80098f18);
        data->pos.x = cfg->pos.x;
        data->pos.y = cfg->pos.y;
        data->pos.z = cfg->pos.z;
        func_800515d8(data, cfg->rot.x, cfg->rot.y + 180.0f, cfg->rot.z);
        data->vel.x = data->vel.y = data->vel.z = 0.0f;
        inv_r = 1.0f / data->model->def->radius_inv_base;
        data->scale = inv_r * cfg->scale.x;
        func_800180f0(&data->model->mat, inv_r * cfg->scale.x, inv_r * cfg->scale.y, inv_r * cfg->scale.z);
        func_80017edc(&data->model->mat, cfg->rot.x);
        func_80017f78(&data->model->mat, cfg->rot.y + 180.0f);
        func_80018014(&data->model->mat, cfg->rot.z);
        func_80017e4c(&data->model->mat, data->pos.x, data->pos.y, data->pos.z);
        arg0->pos_ptr = data;
        arg0->model_ptr = data->model;
        data->g0 = func_80035a54(D_8012a130[0x1C / 2], arg0);
        data->g1 = func_80035a54(D_8012a130[(cfg->team == 1) ? (0x26 / 2) : ((cfg->team == 0) ? (0x28 / 2) : (0x2A / 2))], arg0);
        data->f5C = (data->scale / 0.05f) * -4.0f;
        data->part1 = func_80050c98(data->model, ovl0_D_80098f20, &data->part1_def);
        data->part2 = func_80050c98(data->model, ovl0_D_80098f2c, &data->part2_def);
        data->g2 = func_80035a54(D_8012a130[(cfg->team == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
        if (cfg->f90 != 0) {
            data->g3 = func_80035a54(D_8012a130[(cfg->team == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
        } else {
            data->g3 = 0xFFFF;
        }
        data->bound_r = data->model->def->bound_radius * data->scale;
        data->yaw = 0.0f;
        data->pitch = 0.0f;
        data->timer = 0;
        data->snd_active = 0;
        ovl0_func_800de048(&data->ai, 0, arg0, ovl0_func_800cec6c, 0);
        func_80065e08(data->fire_fx, data->model);
        return 1;
    }
    case 2:
        if (data->snd_active == 1) {
            data->snd_active = 0;
            func_800868bc(&data->snd_handle);
        }
        ovl0_func_800e3968(data->ai, ovl0_func_800e3bd8(data->ai) <= 0, data->cfg, 0, &data->cfg->f70);
        ovl0_func_800de144(&data->ai);
        func_800675f8(data->fire_fx, data->model);
        func_8004f000(data->model);
        return 1;
    case 3: {
        f32 dt = *(f32 *)arg2;
        switch (data->state) {
        case 0:
            break;
        case 1:
            if (D_8012a59b == 1) {
                if (data->cfg->spin_mode != 0) {
                    data->yaw = func_80017dc0(data->yaw + data->spin_speed * (dt * 30.0f), 360.0f);
                } else {
                    ovl0_func_800e18a0(data->ai, data->cfg->target_arg, 6, dt);
                    ovl0_func_800cdd10(data, dt);
                }
            }
            break;
        case 2: {
            Vec3f center;
            Vec3f ppos;
            Vec3f pvel;
            f32 sc20;
            s32 i;
            s32 n;
            func_8005f6bc(data->model, &center);
            sc20 = data->scale * 20.0f;
            func_80058ba0(&center, data->bound_r * 3.0f);
            func_80056438(data);
            func_80067184(0x8002, &center, 0, 0, sc20 * 0.75f, sc20 * 1.2f, 1.0f, 0.4f);
            func_80068250(&center, 0xFFFF, 1.6f, sc20 * 2.5f, 1.5f, 1.0f);
            n = (s16)func_80003b60() % 3 + 7;
            for (i = 0; i < n; i++) {
                f32 a, b, c;
                func_80066b2c(&ppos, &pvel, data->bound_r / 3.0f, 0x3C, 0, 0);
                ppos.x += center.x;
                ppos.y += center.y;
                ppos.z += center.z;
                func_80066e00(&pvel, 1.5f, 3.0f);
                a = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                b = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 42.666668f)) + 2.5);
                c = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f)) + 0.2f);
                func_80066e84(&ppos, &pvel, a, b, c);
            }
            func_80061124(data, data->scale * 35.0f, data->scale * 35.0f, 0xC);
            func_800864bc(0, &data->pos, &data->vel, 24.0f, 0.5f, 0, 0x25, 0x7F, 0x50);
            func_80036144(arg0->id);
            return 1;
        }
        }
        if (func_8003f0d0(data) != 0) {
            data->timer = 0;
        } else {
            data->timer++;
            if ((s16)data->timer >= 0x15) {
                func_80036144(arg0->id);
                return 1;
            }
        }
        ovl0_func_800de180(data->ai);
        if (data->fire_fx[0] != 0xFF) {
            func_800676e0(data->fire_fx, data->model, *(f32 *)arg2);
        }
        return 1;
    }
    case 4: {
        PartDef *pd;
        Mat3x4 *pm;

        pd = data->part1_def;
        pm = &data->part1->mat;
        func_80017e0c(pm);
        if (pd->flags & 1) {
            func_80017e4c(pm, -pd->pivot.x, -pd->pivot.y, -pd->pivot.z);
        }
        if (pd->flags & 2) {
            func_80017e80(pm, pd->scale.x, pd->scale.y, pd->scale.z);
        }
        if (pd->flags & 4) {
            func_80018768(pm, pd->rot);
        }
        func_80017f78(pm, data->yaw);
        if ((pd->flags & 9) == 9) {
            func_80017e4c(pm, pd->trans.x + pd->pivot.x, pd->trans.y + pd->pivot.y, pd->trans.z + pd->pivot.z);
        } else if ((pd->flags & 9) == 8) {
            func_80017e4c(pm, pd->trans.x, pd->trans.y, pd->trans.z);
        } else if (pd->flags & 1) {
            func_80017e4c(pm, pd->pivot.x, pd->pivot.y, pd->pivot.z);
        }

        pd = data->part2_def;
        pm = &data->part2->mat;
        func_80017e0c(pm);
        if (pd->flags & 1) {
            func_80017e4c(pm, -pd->pivot.x, -pd->pivot.y, -pd->pivot.z);
        }
        if (pd->flags & 2) {
            func_80017e80(pm, pd->scale.x, pd->scale.y, pd->scale.z);
        }
        if (pd->flags & 4) {
            func_80018768(pm, pd->rot);
        }
        func_80017edc(pm, data->pitch);
        if ((pd->flags & 9) == 9) {
            func_80017e4c(pm, pd->trans.x + pd->pivot.x, pd->trans.y + pd->pivot.y, pd->trans.z + pd->pivot.z);
        } else if ((pd->flags & 9) == 8) {
            func_80017e4c(pm, pd->trans.x, pd->trans.y, pd->trans.z);
        } else if (pd->flags & 1) {
            func_80017e4c(pm, pd->pivot.x, pd->pivot.y, pd->pivot.z);
        }

        func_800513b0(&data->model->mat, data, data->scale);
        if (func_8004f4f0(*(s32 *)arg2, data->model, data, data->bound_r) != 0 && data->fire_fx[0] != 0xFF) {
            func_80066428(data->fire_fx, data->model, arg2);
        }
        if (data->snd_active != 0) {
            sndUpdateEmitter(&data->snd_handle, &data->pos, &data->vel, 0x64);
        }
        return 1;
    }
    case 5: {
        HitArg *hit = (HitArg *)arg2;
        if (ovl0_func_800e3bd8(data->ai) > 0) {
            func_8006ad68(arg2);
            func_800864bc(0, &data->pos, &data->vel, 20.0f, 0.5f, 0, 0x29, 0x7F, 0x50);
            if (ovl0_func_800e4368(data->ai) == 1 && D_80121709 == 0) {
                ovl0_func_800e182c(0x1F4);
            }
            if (ovl0_func_800e3c0c(data->ai, hit->dmg) <= 0) {
                data->state = 2;
                func_80035ba0(data->g0, arg0);
                func_80035ba0(data->g1, arg0);
                func_80035ba0(data->g2, arg0);
                if (data->g3 != 0xFFFF) {
                    func_80035ba0(data->g3, arg0);
                }
                func_80035a54(D_8012a144, arg0);
                func_8005a334(data->cfg->f78, data->cfg->f7C, data->cfg->f70, data->cfg->f74, data->cfg->f80, data->cfg->f84);
                ovl0_func_800e4d4c(arg0);
                ovl0_func_800e4510(data->ai);
                ovl0_func_800e4590(arg0);
                if (data->snd_active == 1) {
                    data->snd_active = 0;
                    func_800868bc(&data->snd_handle);
                }
            }
        }
        if (hit->obj_id != 0xFFFF) {
            func_80036144(hit->obj_id);
        }
        return 1;
    }
    case 7:
        ovl0_func_800e1840(arg0, arg2);
        return 1;
    }
    return 1;
}

void ovl0_func_800cec6c(void *arg0) {
    u8 *s0 = *(u8 **)((u8 *)arg0 + 4);
    *(s8 *)(s0 + 0xB1) = 1;
    *(f32 *)(s0 + 0x60) = *(f32 *)(*(u8 **)(s0 + 0x34) + 0x94);
    ovl0_func_800e3b5c(*(s32 *)(s0 + 0x38), *(u8 **)(s0 + 0x34) + 0x6C, *(u8 **)(s0 + 0x34));
    ovl0_func_800e4374(*(s32 *)(s0 + 0x38), *(s32 *)(*(u8 **)(s0 + 0x34) + 0xA0), *(s32 *)(*(u8 **)(s0 + 0x34) + 0xA4), 0.0f, 0.0f);
    ovl0_func_800e431c(*(s32 *)(s0 + 0x38), *(s32 *)(*(u8 **)(s0 + 0x34) + 0x8C));
}
