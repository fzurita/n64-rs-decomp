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
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} PhysState;

typedef struct {
    u8 pad0[0x34];
    f32 radius_inv_base;
} ModelDef;

typedef struct {
    ModelDef *def;
    void *cb;
    u8 pad8[0x10];
    s32 skel;
    u8 pad1C[0xC];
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
    u8 pad0[4];
    f32 f4;
    u8 pad8[8];
    s32 f10;
    f32 f14;
    f32 f18;
} ShadowCfg;

typedef struct {
    PhysState phys;
    ModelInst *model;
    PartInst *part1;
    PartInst *part2;
    PartDef *part1_def;
    PartDef *part2_def;
    f32 scale;
    f32 yaw;
    f32 pitch;
    f32 recoil_t;
    f32 recoil_z;
    f32 fire_cd;
    s8 fire_side;
    u8 pad5D[3];
    f32 speed;
    f32 f64;
    f32 f68;
    f32 f6C;
    u8 pad70[2];
    u16 obj_id;
    s32 anims[3];
    s32 anim_inst;
    s32 anim_f84;
    f32 anim_t;
    f32 anim_rate;
    f32 inv_scale;
    u8 pad94[0xB];
    s8 f9F;
    s16 anim_idx;
    s8 fA2;
    s8 fA3;
    void *saved_cam;
    u16 saved_btn;
    s8 fAA;
    s8 fAB;
    u16 fire_obj;
    s8 fAE;
    u8 saved_flag;
    s32 hp;
} AtstData;

typedef struct {
    u8 pad0[4];
    AtstData *data;
    PhysState *pos_ptr;
    ModelInst *model_ptr;
    u8 pad10[4];
    u16 flags;
    u16 id;
} ObjHandle;

typedef struct {
    u16 obj_id;
    u16 pad2;
    u16 pad4;
    u16 dmg;
    s32 hit_ptr;
} HitArg;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} DrawArg;

typedef struct {
    s32 f0;
    s32 f4;
    Vec3f vel;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
} FireFxInit;

typedef struct {
    u8 pad0[0xC];
    s32 flags;
    u8 pad10[0x10];
} GlobalFlags;

typedef struct {
    u8 pad0[4];
    struct {
        u8 pad0[4];
        u16 mode;
    } *view;
    u8 pad8[0x144 - 8];
} PlayerViewWrap;

typedef struct {
    ModelInst *model;
    PhysState phys;
    u8 pad34[0xB6 - 0x34];
    u16 id_b6;
    s32 player_idx;
    ShadowCfg *shadow;
    u8 padC0[0x180 - 0xC0];
    u16 flags;
} Player0Craft;

extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern void c_memcpy(void *, void *, s32);
extern void func_80013c14(Mat3x4 *, Mat3x4 *, Mat3x4 *);
extern void func_80017e0c(Mat3x4 *);
extern void func_80017e4c(Mat3x4 *, f32, f32, f32);
extern void func_80017e80(Mat3x4 *, f32, f32, f32);
extern void func_80017f78(Mat3x4 *, f32);
extern void func_80018128(Mat3x4 *, f32);
extern void func_80018768(Mat3x4 *, f32 *);
extern void func_80035a54(u16, ObjHandle *);
extern void func_80035cac(u16, s32, void *);
extern void func_80036144(u16);
extern void func_80047084(s32, f32, f32, Mat3x4 *, f32, f32);
extern Mat3x4 D_80128bdc;
static __inline__ void call_47084(s32 a, f32 s, f32 d, f32 *p) { f32 dt = *p; if (((u32)p << 1) & 1U) { dt = 0.0f; } func_80047084(a, s, s, &D_80128bdc, d, dt); }
extern ModelInst *func_8004e714(const char *);
extern void func_8004f000(ModelInst *);
extern void func_8004f4f0(s32, ModelInst *, PhysState *, f32);
extern PartInst *func_80050c98(ModelInst *, const char *, PartDef **);
extern void func_800511d4(ModelInst *);
extern void func_800513b0(Mat3x4 *, PhysState *, f32);
extern void func_80056438(AtstData *);
extern void func_80058ba0(Vec3f *, f32);
extern void func_8005f6bc(ModelInst *, Vec3f *);
extern ShadowCfg *func_80060798(f32, f32, s32);
extern void func_80060948(s32, s32, PhysState *, ShadowCfg *);
extern void func_80068250(Vec3f *, s32, f32, f32, f32, f32);
extern void func_8006894c(Vec3f *, f32, f32);
extern void func_80069d30(s32, Vec3f *, f32, s32, s32, s32);
extern void func_8006c2b4(s32, s32, Vec3f *, f32);
extern u16 func_8006e718(FireFxInit *, ObjHandle *, const char *);
extern s32 func_8007a540(s32, s32);
extern s32 func_8007a858(s32, s32);
extern void func_8007aa48(s32, f32);
extern void func_8007ac98(s32, f32);
extern void func_8007aea8(s32);
extern void func_800864bc(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void ovl0_func_800a12a0(ModelInst **, PhysState *);
extern void ovl0_func_800c29ec(AtstData *, s32);
extern void ovl0_func_800c3098(AtstData *, f32);
extern void ovl0_func_800e45a0(ObjHandle *);
extern s32 ovl0_func_800eba00(const char *);
extern void ovl0_func_800eeedc(s32, void *, PhysState *);
extern void ovl0_func_800f0000(void);
extern void ovl0_func_800f090c(void);

extern u8 D_800926c8[];
extern const char ovl0_D_80098208[];
extern const char ovl0_D_80098210[];
extern const char ovl0_D_8009821c[];
extern const char ovl0_D_80098228[];
extern u8 ovl0_D_800fc270[];
extern u8 ovl0_D_800fc2cc[];
extern struct { u8 pad0[6]; u16 btn; } ovl0_D_800fda08;
extern u16 ovl0_D_800fda0e;
extern s32 ovl0_D_800fe5d0;
extern s32 ovl0_D_800fe60c;
extern GlobalFlags D_80121710;
extern u16 D_80121758;
extern Player0Craft D_8012898c;
extern Mat3x4 D_80128bdc;
extern PlayerViewWrap D_801298e8[];
extern u16 D_8012a130[];

s32 ovl0_func_800c3b78(ObjHandle *arg0, u16 arg1, void *arg2) {
    AtstData *data = arg0->data;
    Vec3f hit_pos;
    union { FireFxInit fx; Mat3x4 rot; } u;
    Vec3f center;
    Mat3x4 tmp;

    if (arg1 != 2 && (ovl0_D_800fe60c & 4)) {
        return 1;
    }
    {
        Player0Craft *pc = &D_8012898c;
        switch (arg1) {
        case 1: {
            ShadowCfg *sh;
            f32 rate;
            data->saved_cam = func_800020c0(0x168, 0);
            c_memcpy(data->saved_cam, D_800926c8, 0x168);
            c_memcpy(D_800926c8, ovl0_D_800fc2cc, 0x168);
            data->saved_btn = ovl0_D_800fda08.btn;
            pc = &D_8012898c;
            ovl0_D_800fda08.btn = 0;
            data->saved_flag = ((D_80121710.flags & 0x80) != 0);
            D_80121710.flags &= ~0x80;
            D_8012898c.model = func_8004e714(ovl0_D_80098208);
            data->model = D_8012898c.model;
            D_8012898c.model->cb = ovl0_D_800fc270;
            pc->id_b6 = arg0->id;
            arg0->model_ptr = D_8012898c.model;
            arg0->pos_ptr = &pc->phys;
            ((u16 *)pc)[-1] = arg0->id;
            pc->player_idx = 0;
            ovl0_func_800a12a0(&pc->model, NULL);
            ovl0_func_800c29ec(data, 1);
            func_80035a54(D_8012a130[1], arg0);
            func_80035a54(D_8012a130[0x1C / 2], arg0);
            data->scale = (1.0f / data->model->def->radius_inv_base) * 0.2f;
            sh = func_80060798(0.18f, 0.18f, 0xA);
            sh->f14 = 1.0f;
            sh->f10 = 0;
            sh->f4 = -0.08f;
            sh->f18 = 0.5f;
            pc->shadow = sh;
            data->part1 = func_80050c98(data->model, ovl0_D_80098210, &data->part1_def);
            data->part2 = func_80050c98(data->model, ovl0_D_8009821c, &data->part2_def);
            data->yaw = 0.0f;
            data->pitch = 0.0f;
            data->speed = 0.1f;
            data->obj_id = arg0->id;
            data->fAA = 1;
            data->inv_scale = 0.5f / data->scale;
            data->hp = 0x28;
            data->recoil_t = 1.0f;
            data->recoil_z = 0.0f;
            data->fire_cd = 0.0f;
            data->fire_side = 0;
            data->f68 = 0.0f;
            data->f6C = 0.0f;
            data->f64 = 0.0f;
            data->fA3 = 0;
            data->fA2 = 0;
            data->fAB = 0;
            data->fire_obj = 0xFFFF;
            data->fAE = 0;
            data->f9F = 0;
            data->anim_idx = 0;
            data->anims[0] = ovl0_func_800eba00(ovl0_D_80098228);
            data->anims[1] = 0;
            data->anims[2] = 0;
            data->anim_inst = func_8007a540(data->model->skel, data->anims[data->anim_idx]);
            data->anim_f84 = func_8007a858(data->anim_inst, 0);
            rate = 1.0f / (data->speed * data->inv_scale);
            data->anim_t = 0.0f;
            data->anim_rate = rate;
            func_8007ac98(data->anim_inst, rate);
            func_8007aa48(data->anim_inst, 0.0f);
            ovl0_func_800e45a0(arg0);
            arg0->flags |= 0xC0;
            data->phys = pc->phys;
            return 1;
        }
        case 12:
            ovl0_func_800a12a0(&pc->model, &pc->phys);
            ovl0_func_800c29ec(data, 0x40);
            ovl0_func_800f090c();
            return 1;
        case 2:
            c_memcpy(D_800926c8, data->saved_cam, 0x168);
            func_8000227c(data->saved_cam);
            ovl0_D_800fda0e = data->saved_btn;
            if (data->saved_flag != 0) {
                D_80121710.flags |= 0x80;
            }
            func_8000227c(pc->shadow);
            func_8004f000(pc->model);
            ovl0_func_800f0000();
            return 1;
        case 3: {
            f32 *pdt = (f32 *)arg2;
            D_80121758 &= 0xF0FF;
            D_80121710.flags &= ~0x80;
            if (data->hp > 0) {
                ovl0_func_800c3098(data, *(f32 *)arg2);
            }
            pc->phys = data->phys;
            call_47084(0, 0.046875f, 1.0f, pdt);
            return 1;
        }
        case 5: {
            HitArg *hit = (HitArg *)arg2;
            if (hit->hit_ptr != 0) {
                func_8006c2b4(hit->hit_ptr, 0, &hit_pos, -0.1f);
                func_8006894c(&hit_pos, 0.05f, 0.2f);
                func_80058ba0(&hit_pos, 0.2f);
            }
            if (data->hp > 0) {
                data->hp -= hit->dmg;
                if (data->hp <= 0) {
                    func_8005f6bc(data->model, &center);
                    center.y -= 0.12f;
                    func_80056438(data);
                    func_80068250(&center, 0xFFFF, 1.2f, 0.5f, 0.6f, 10.0f);
                    func_80058ba0(&center, 3.0f);
                    func_800864bc(0, &data->phys.pos, &data->phys.vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
                    func_80069d30(0, &u.fx.vel, 0.0f, 5, -0xF, 1);
                    u.fx.f2C = 180.0f;
                    u.fx.f24 = -0.05f;
                    u.fx.f1C = 0.5f;
                    u.fx.f20 = 0.0f;
                    u.fx.f28 = 0.0f;
                    u.fx.vel.x *= -2.0f;
                    u.fx.vel.y *= -2.0f;
                    u.fx.vel.z *= -2.0f;
                    u.fx.f14 = 4.0f;
                    u.fx.f18 = -3.0f;
                    data->fire_obj = func_8006e718(&u.fx, arg0, ovl0_D_80098210);
                    ovl0_D_800fe5d0 |= 2;
                }
            }
            if (hit->obj_id != 0xFFFF) {
                func_80036144(hit->obj_id);
            }
            return 1;
        }
        case 15:
            *(u16 *)arg2 = 0xFFFF;
            return 1;
        case 4: {
            DrawArg *da = (DrawArg *)arg2;
            if (data->hp > 0) {
                PartDef *pd;
                Mat3x4 *pm;

                func_8007aea8(data->anim_inst);
                pm = &data->part1->mat;
                func_80018128(&u.rot, -data->pitch);
                func_80017f78(&u.rot, data->yaw);
                c_memcpy(&tmp, pm, 0x30);
                func_80013c14(&tmp, &u.rot, pm);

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
                func_80017e4c(pm, 0.0f, 0.0f, data->recoil_z * 8.0f);
                if ((pd->flags & 9) == 9) {
                    func_80017e4c(pm, pd->trans.x + pd->pivot.x, pd->trans.y + pd->pivot.y, pd->trans.z + pd->pivot.z);
                } else if ((pd->flags & 9) == 8) {
                    func_80017e4c(pm, pd->trans.x, pd->trans.y, pd->trans.z);
                } else if (pd->flags & 1) {
                    func_80017e4c(pm, pd->pivot.x, pd->pivot.y, pd->pivot.z);
                }
            }
            func_800513b0(&pc->model->mat, &pc->phys, 0.2f);
            func_800513b0(&D_80128bdc, &pc->phys, 1.0f);
            func_800511d4(pc->model);
            if (!(pc->flags & 0x100)) {
                if (D_801298e8[pc->player_idx].view->mode != 3) {
                    func_8004f4f0(da->f0, pc->model, &pc->phys, 1.0f);
                    if (data->fire_obj != 0xFFFF) {
                        func_80035cac(data->fire_obj, 0xE, arg2);
                    }
                    if (!(pc->flags & 0x80)) {
                        func_80060948(da->f8, da->f0, &pc->phys, pc->shadow);
                    }
                }
                ovl0_func_800eeedc(0, da, &pc->phys);
            }
            return 1;
        }
        }
    }
    return 1;
}
