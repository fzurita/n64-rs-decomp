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
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    u8 f34[0x2C];
    s32 f60;
    s32 f64;
    s32 f68;
    u8 pad6C[4];
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 f84;
    s32 f88;
    u32 model_type;
    u8 pad90[4];
    s32 path_off;
    s32 f98;
    s32 f9C;
    f32 fA0;
    f32 fA4;
    s32 fA8;
    s32 team;
    s32 fB0;
    u8 padB4[4];
    s32 fB8;
    s32 fBC;
} WingmanCfg;

typedef struct {
    u16 obj_id;
    u16 src_id;
    u16 pad4;
    u16 dmg;
} HitArg;

typedef struct {
    union {
        s32 f0;
        u8 b[4];
    } u;
    f32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB[0x18 - 0xB];
    u8 kind;
} CmdArg;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} DrawArg;

typedef struct {
    u16 id;
    s16 kind;
} IconInit;

typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    ModelInst *model;
    WingmanCfg *cfg;
    s32 ai;
    s32 shadow;
    f32 bound_r;
    f32 scale;
    u16 g0;
    u16 g1;
    u16 g2;
    u16 g3;
    u16 icon_id;
    u8 timer;
    u8 f53;
    u8 pad54[4];
    f32 f58;
    u8 state;
    u8 kind;
    u8 pad5E[0xA0 - 0x5E];
    s32 snd_handle;
    u8 padA4[0xEC - 0xA4];
    f32 sfoil_dir;
    u8 snd_active;
    u8 padF1[3];
    u8 hit_flag;
} WingmanData;

typedef struct {
    u8 pad0[4];
    WingmanData *data;
    WingmanData *pos_ptr;
    ModelInst *model_ptr;
    u8 pad10[6];
    u16 id;
} ObjHandle;

extern void func_8000227c(s32);
extern void func_80017e4c(Mat3x4 *, f32, f32, f32);
extern void func_80017edc(Mat3x4 *, f32);
extern void func_80017f78(Mat3x4 *, f32);
extern void func_80018014(Mat3x4 *, f32);
extern void func_800180f0(Mat3x4 *, f32, f32, f32);
extern f32 func_800188a4(Vec3f *);
extern u16 func_80035a54(u16, ObjHandle *);
extern void func_80035ba0(u16, ObjHandle *);
extern void func_80036144(u16);
extern s16 func_800373bc(void *, void *, s32, s32);
extern Vec3f *func_8003752c(u16);
extern void *func_8003eed8(u8 *);
extern s32 func_8003f0d0(WingmanData *);
extern ModelInst *func_8004e714(const char *);
extern void func_8004f000(ModelInst *);
extern s32 func_8004f4f0(s32, ModelInst *, WingmanData *, f32);
extern void func_8004fbc4(ModelInst *, const char *, s32, Mat3x4 *, s32, s32);
extern void func_800513b0(Mat3x4 *, WingmanData *, f32);
extern void func_800515d8(WingmanData *, f32, f32, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern s32 func_80060798(f32, f32, s32);
extern void func_80060948(s32, s32, WingmanData *, s32);
extern u16 func_800613c4(s32);
extern void func_8006ad68(void *);
extern void func_800864bc(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern u8 sndCheckEmitter(s32 *);
extern void func_800868bc(s32 *);
extern void ovl0_func_8009b9b0(WingmanData *, f32, u8 *);
extern void ovl0_func_800b0b40(void);
extern void ovl0_func_800c9220(void);
extern void ovl0_func_800c9344(WingmanData *);
extern void ovl0_func_800c9a84(WingmanData *, f32, s32);
extern void ovl0_func_800ca364(WingmanData *);
extern void ovl0_func_800ca694(WingmanData *, f32);
extern void ovl0_func_800cac10(WingmanData *, f32);
extern void ovl0_func_800de048(s32 *, s32, ObjHandle *, void (*)(void), void *);
extern void ovl0_func_800de144(s32 *);
extern void ovl0_func_800de180(s32);
extern void ovl0_func_800e1840(ObjHandle *, void *);
extern void ovl0_func_800e18a0(s32, s32, s32, f32);
extern u8 ovl0_func_800e226c(s32);
extern void ovl0_func_800e3968(s32, s32, WingmanCfg *, s32, s32 *);
extern s32 ovl0_func_800e3bd8(s32);
extern s32 ovl0_func_800e3c0c(s32, u16);
extern void ovl0_func_800e431c(s32, s32);
extern void ovl0_func_800e4590(ObjHandle *);
extern void ovl0_func_800e4824(s32, f32, s32, f32);
extern void ovl0_func_800e4d4c(ObjHandle *);
extern void ovl0_func_800eb004(s32, void *, s32, s32, f32, f32, f32);
extern void ovl0_func_800eb33c(s32, s32, f32, f32);
extern void ovl0_func_800eb59c(s32, f32);
extern void ovl0_func_800eb640(s32, s32, u8, u8, s32, s32);
extern void ovl0_func_800eb7b8(s32, Vec3f *);

extern const char ovl0_D_800989d4[];
extern const char ovl0_D_80098b70[];
extern const char ovl0_D_80098b78[];
extern const char ovl0_D_80098b80[];
extern const char ovl0_D_80098b88[];
extern const char ovl0_D_80098b90[];
extern const char ovl0_D_80098b98[];
extern const char ovl0_D_80098ba0[];
extern const char ovl0_D_80098ba4[];
extern s32 D_80128c30[];
extern u8 D_80129470[];
extern u16 D_8012a130[];
extern u16 D_8012a144;
extern u16 D_8012a154;

s32 ovl0_func_800cad9c(ObjHandle *arg0, u16 arg1, void *arg2) {
    WingmanData *data = arg0->data;
    IconInit icon;
    Vec3f diff;
    Mat3x4 pt;

    switch (arg1) {
    case 1: {
        void *p = arg2;
        const char *mname;
        f32 inv_r;
        switch (((WingmanCfg *)arg2)->model_type) {
        case 0:
        default:
            mname = ovl0_D_80098b70;
            break;
        case 1:
            mname = ovl0_D_80098b78;
            break;
        case 2:
            mname = ovl0_D_80098b80;
            break;
        case 3:
            mname = ovl0_D_80098b88;
            break;
        case 4:
            mname = ovl0_D_80098b90;
            break;
        case 5:
            mname = ovl0_D_80098b98;
            break;
        case 6:
            mname = ovl0_D_80098ba0;
            break;
        case 7:
            mname = ovl0_D_80098ba4;
            break;
        }
        data->model = func_8004e714(mname);
        data->cfg = (WingmanCfg *)arg2;
        data->pos.x = ((WingmanCfg *)arg2)->pos.x;
        data->pos.y = ((WingmanCfg *)arg2)->pos.y;
        data->pos.z = ((WingmanCfg *)arg2)->pos.z;
        func_800515d8(data, ((WingmanCfg *)arg2)->rot.x, ((WingmanCfg *)arg2)->rot.y, ((WingmanCfg *)arg2)->rot.z);
        data->vel.x = data->vel.y = data->vel.z = 0.0f;
        inv_r = 1.0f / data->model->def->radius_inv_base;
        data->scale = inv_r * ((WingmanCfg *)arg2)->scale.x;
        func_800180f0(&data->model->mat, inv_r * ((WingmanCfg *)arg2)->scale.x, inv_r * ((WingmanCfg *)arg2)->scale.y, inv_r * ((WingmanCfg *)arg2)->scale.z);
        func_80017edc(&data->model->mat, ((WingmanCfg *)arg2)->rot.x);
        func_80017f78(&data->model->mat, ((WingmanCfg *)arg2)->rot.y);
        func_80018014(&data->model->mat, ((WingmanCfg *)arg2)->rot.z);
        func_80017e4c(&data->model->mat, data->pos.x, data->pos.y, data->pos.z);
        arg0->pos_ptr = data;
        arg0->model_ptr = data->model;
        data->bound_r = data->model->def->bound_radius * data->cfg->scale.x;
        ovl0_func_800de048(&data->ai, 0, arg0, ovl0_func_800c9220, (arg1 == 1) ? NULL : p);
        data->kind = ((WingmanCfg *)arg2)->model_type;
        ovl0_func_800c9344(data);
        if (data->state != 4) {
            u8 *pstr = (u8 *)(((WingmanCfg *)arg2)->path_off + (u32)arg2);
            if (*pstr != '-') {
                ovl0_func_800eb004(data->ai, func_8003eed8(pstr), data->cfg->f98, data->cfg->fA8, data->cfg->fA0, data->cfg->fA4, 1.5f);
                ovl0_func_800eb33c(data->ai, data->cfg->f9C, 2.0f, 10.0f);
                data->state = 1;
            }
            data->g0 = func_80035a54(D_8012a130[0x1C / 2], arg0);
            data->g1 = func_80035a54(D_8012a130[0x24 / 2], arg0);
            data->g2 = func_80035a54(D_8012a130[(((WingmanCfg *)arg2)->team == 1) ? (0xA / 2) : 0], arg0);
            func_80035a54(D_8012a130[0x1E / 2], arg0);
            if (((WingmanCfg *)arg2)->fB0 != 0) {
                data->g3 = func_80035a54(D_8012a130[(((WingmanCfg *)arg2)->team == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
            } else {
                data->g3 = 0xFFFF;
            }
            icon.id = arg0->id;
            icon.kind = data->kind + 9;
            data->icon_id = func_800373bc(ovl0_func_800b0b40, &icon, 1, 0x64);
        } else {
            func_80035a54(D_8012a154, arg0);
            data->icon_id = 0xFFFF;
        }
        switch (data->kind) {
        case 0:
            data->shadow = func_80060798(0.25f, 0.25f, 2);
            break;
        case 1:
            data->shadow = func_80060798(0.15f, 0.3f, 3);
            break;
        case 2:
            data->shadow = func_80060798(0.125f, 0.125f, 0);
            break;
        case 3:
            data->shadow = func_80060798(0.2f, 0.15f, 1);
            break;
        case 4:
            data->shadow = func_80060798(0.125f, 0.125f, 4);
            break;
        case 5:
        case 6:
            data->shadow = 0;
            break;
        case 7:
            data->shadow = func_80060798(0.25f, 0.25f, 6);
            break;
        }
        data->timer = 0;
        return 1;
    }
    case 2:
        if (data->kind == 0) {
            if (data->snd_active != 0 && sndCheckEmitter(&data->snd_handle)) {
                data->snd_active = 0;
                func_800868bc(&data->snd_handle);
            }
        }
        if (data->shadow != 0) {
            func_8000227c(data->shadow);
        }
        ovl0_func_800e3968(data->ai, 0, data->cfg, 0, &data->cfg->f70);
        ovl0_func_800de144(&data->ai);
        func_8004f000(data->model);
        return 1;
    case 3: {
        f32 dt = *(f32 *)arg2;
        if ((data->cfg->f60 != 0 && D_80129470[data->cfg->f60 - 1] == 0) ||
            (data->cfg->f64 != 0 && D_80128c30[data->cfg->f64 - 1] < data->cfg->f68)) {
            func_80036144(arg0->id);
            return 1;
        }
        ovl0_func_8009b9b0(data, dt, data->cfg->f34);
        switch (data->state) {
        case 0:
            break;
        case 1:
            ovl0_func_800eb59c(data->ai, dt);
            if (data->kind == 0) {
                ovl0_func_800cac10(data, dt);
            }
            func_800513b0(&data->model->mat, data, data->scale);
            ovl0_func_800e18a0(data->ai, data->cfg->fB8, data->cfg->fBC, dt);
            if (ovl0_func_800e226c(data->ai) == 1) {
                ovl0_func_800e4824(data->ai, dt, 0, 0.0f);
            }
            ovl0_func_800c9a84(data, dt, 2);
            break;
        case 2:
        case 3:
            ovl0_func_800ca694(data, dt);
            break;
        case 4:
            ovl0_func_800c9a84(data, dt, 4);
            break;
        }
        if (data->cfg->f88 != 0) {
            if (data->state == 1 || data->state == 4) {
                if (func_8003f0d0(data) != 0) {
                    data->timer = 0;
                } else {
                    data->timer++;
                    if ((s8)data->timer >= 0x15) {
                        func_80036144(arg0->id);
                        return 1;
                    }
                }
                ovl0_func_800de180(data->ai);
            }
            return 1;
        }
        data->timer = 0;
        ovl0_func_800de180(data->ai);
        return 1;
    }
    case 4: {
        DrawArg *da = (DrawArg *)arg2;
        func_8004f4f0(da->f0, data->model, data, data->bound_r);
        if (data->shadow != 0) {
            func_80060948(da->f8, da->f0, data, data->shadow);
        }
        return 1;
    }
    case 6: {
        HitArg *hit = (HitArg *)arg2;
        if (hit->obj_id != 0xFFFF) {
            Vec3f *other = func_8003752c(hit->obj_id);
            f32 len;
            diff.x = data->pos.x - other->x;
            diff.y = data->pos.y - other->y;
            diff.z = data->pos.z - other->z;
            len = func_800188a4(&diff);
            if (len > 0.0f) {
                diff.x = (diff.x / len) * 0.5f;
                diff.y = (diff.y / len) * 0.5f;
                diff.z = (diff.z / len) * 0.5f;
                ovl0_func_800eb7b8(data->ai, &diff);
            }
        }
        data->hit_flag = 1;
        func_800864bc(0, &data->pos, &data->vel, 14.0f, 0.4f, 0, 0x3D, 0x7E, 0x5A);
        return 1;
    }
    case 5: {
        HitArg *hit = (HitArg *)arg2;
        if (ovl0_func_800e3bd8(data->ai) > 0) {
            func_8006ad68(arg2);
            if (data->hit_flag == 0) {
                func_800864bc(0, &data->pos, &data->vel, 14.0f, 0.4f, 0, 0x1A, 0x7E, 0x5A);
            }
            data->hit_flag = 0;
            if (hit->obj_id != 0xFFFF && hit->src_id != func_800613c4(0)) {
                ovl0_func_800c9a84(data, 0.0f, 0);
            }
            if (ovl0_func_800e3c0c(data->ai, hit->dmg) <= 0) {
                func_8004fbc4(data->model, ovl0_D_800989d4, 0, &pt, 0, 0);
                data->f58 = pt.m[1] - data->pos.y;
                data->state = 2;
                ovl0_func_800c9a84(data, 0.0f, 3);
                ovl0_func_800ca364(data);
                func_80035ba0(data->g0, arg0);
                func_80035ba0(data->g1, arg0);
                func_80035ba0(data->g2, arg0);
                if (data->g3 != 0xFFFF) {
                    func_80035ba0(data->g3, arg0);
                }
                func_80035a54(D_8012a144, arg0);
                func_8005a334(data->cfg->f78, data->cfg->f7C, data->cfg->f70, data->cfg->f74, data->cfg->f80, data->cfg->f84);
                ovl0_func_800e4d4c(arg0);
                ovl0_func_800e4590(arg0);
            }
        }
        if (hit->obj_id != 0xFFFF) {
            func_80036144(hit->obj_id);
        }
        return 1;
    }
    case 9:
        switch (((CmdArg *)arg2)->kind) {
        case 11:
            ovl0_func_800c9a84(data, 0.0f, 5);
            return 1;
        case 1:
            ovl0_func_800eb640(data->ai, ((CmdArg *)arg2)->u.f0, ((CmdArg *)arg2)->f9, ((CmdArg *)arg2)->fA, ((CmdArg *)arg2)->f8, *(s32 *)&((CmdArg *)arg2)->f4);
            return 1;
        case 4:
            data->f53 = ((CmdArg *)arg2)->u.b[3];
            break;
        case 0:
            if (((CmdArg *)arg2)->u.f0 == 2 && data->kind == 0) {
                if ((s32)((CmdArg *)arg2)->f4 == 0) {
                    data->sfoil_dir = -1.0f;
                    func_800864bc(0, &data->pos, &data->vel, 20.0f, 0.0f, 0, 0x1F, 0x5A, 0);
                } else {
                    data->sfoil_dir = 1.0f;
                    func_800864bc(0, &data->pos, &data->vel, 20.0f, 0.0f, 0, 0x1E, 0x5A, 0);
                }
            }
            return 1;
        case 8:
            if (ovl0_func_800e3bd8(data->ai) > 0) {
                func_80035ba0(data->g1, arg0);
                data->g1 = func_80035a54(D_8012a130[(((CmdArg *)arg2)->u.f0 == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
                func_80035ba0(data->g2, arg0);
                data->g2 = func_80035a54(D_8012a130[(((CmdArg *)arg2)->u.f0 == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
                if (data->g3 != 0xFFFF) {
                    func_80035ba0(data->g3, arg0);
                    if (data->cfg->fB0 != 0) {
                        data->g3 = func_80035a54(D_8012a130[(((CmdArg *)arg2)->u.f0 == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
                    }
                }
                ovl0_func_800e431c(data->ai, ((CmdArg *)arg2)->u.f0);
            }
            return 1;
        }
        break;
    case 7:
        ovl0_func_800e1840(arg0, arg2);
        return 1;
    case 11:
        ((u16 *)arg2)[1] = 0x27;
        break;
    }
    return 1;
}
