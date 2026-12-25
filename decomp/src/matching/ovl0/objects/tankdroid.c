/* Merged Pure-C TU: ovl0/objects/tankdroid (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x6C];
    u8 unk6C[0x34];
    s32 unkA0;
    u8 padA4[0x0C];
    s32 unkB0;
    s32 unkB4;
    f32 unkB8;
    s32 unkBC;
    f32 unkC0;
    s32 unkC4;
    s32 unkC8;
    s32 unkCC;
    f32 unkD0;
} AiCfg;
typedef struct {
    u8 pad0[0x34];
    AiCfg *cfg;
    void *unk38;
    u8 pad3C[0xF3 - 0x3C];
    s8 unkF3;
    f32 unkF4;
    f32 unkF8;
    s32 unkFC;
} AiObj;
typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    s16 f0;
    u8 pad2[0x16];
    f32 f18;
    s8 f1C;
    u8 pad1D[3];
} Msg58;
typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    s32 model;
    void *cfg;
    void *unk38;
    u8 pad3C[0xF8 - 0x3C];
    s32 unkF8;
} AiObj_u1;
typedef struct {
    s32 pad0;
    AiObj_u1 *obj;
} AiWrap_u1;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 q[4];
} Quat;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    u8 pad30[8];
    s32 ai;
    u8 pad3C[0x18];
    f32 yaw;
    f32 pitch;
    f32 pivot_y;
    u8 pad60[8];
    s32 snd_handle;
    u8 pad6C[0xF0 - 0x6C];
    u8 snd_active;
    u8 padF1[3];
    f32 turn_rate;
} TurretObj;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjBody;
typedef struct {
    u8 pad0[0x34];
    f32 radius;
    u8 pad38[0xC];
    f32 sphereScale;
} ModelDef;
typedef struct {
    ModelDef *def;
    void *lodDist;
    u8 pad8[0x20];
    Mat3x4 mat;
} ModelInst;
typedef struct {
    u8 pad0[0x1C];
    Mat3x4 mat;
} ModelNode;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 quat[4];
    Vec3f trans;
} NodeInfo;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    u8 zones[0x70 - 0x34];
    s32 destroyed[6];
    u8 pad88[4];
    s32 path_off;
    s32 spline_speed[3];
    u8 pad9C[4];
    s32 side;
    s32 in_radar;
    s32 targetMode1;
    s32 targetMode2;
    u8 padB0[0xD4 - 0xB0];
    f32 gunTurn[3];
} TankDroidActor;
typedef struct {
    u16 sourceId;
    u16 pad2;
    u16 type;
    u16 damage;
} HitMsg;
typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB[0x18 - 0xB];
    u8 kind;
} NoteMsg;
typedef struct {
    ObjBody body;
    ModelInst *inst;
    TankDroidActor *actor;
    s32 ai;
    ModelNode *tnode_Guns;
    ModelNode *tnode_Barrels;
    NodeInfo *turretInfo;
    NodeInfo *barrelInfo;
    f32 radius;
    f32 scale;
    f32 yaw;
    f32 pitch;
    f32 gunHeight;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    s32 turnSound;
    u8 pad6C[0xAC - 0x6C];
    s32 treadSound;
    u8 padB0[0xF0 - 0xB0];
    u8 turnSoundOn;
    u8 treadSoundOn;
    s8 farTicks;
    u8 state;
    u8 padF4[4];
    f32 flash;
    f32 recoil;
} TankDroidVars;
typedef struct {
    u8 pad0[4];
    TankDroidVars *data;
    TankDroidVars *frame;
    ModelInst *inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} GameObj;

extern s32 D_801288b4;
extern s32 ovl0_D_800fc480;
extern s32 ovl0_D_800fc48c;
extern Vec3f ovl0_D_800fc474;
extern s32 ovl0_D_800fc470;
extern u8 D_80121709;
extern u16 D_8012a130[];
extern u16 D_8012a144;

extern void ovl0_func_800e3b5c(void *, void *, void *);
extern void ai_target_cone_init(void *, s32, s32, s32, f32);
extern void ovl0_func_800e4674(void *, s32, s32, s32, f32, void *, s32, f32, f32, s32);
extern void actor_send_msg(u16, s32, Msg58 *);
extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4 *, s32, s32);
extern void ovl0_func_800e2a60(void *, Mat3x4 *, f32, f32);
extern u8 ovl0_func_800e3340(void *, Mat3x4 *, s32, f32 *);
extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void func_80013e38(Mat3x4 *, Vec3f *, Vec3f *);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void hal_MtxInverse(Mat3x4 *, Mat3x4 *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void func_80017f78(Mat3x4 *, f32);
extern void sincos_rotate_buffer_apply(Mat3x4 *, f32);
extern void rot_matrix_angle_fill_b(Mat3x4 *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern void hal_VecNormalizeTo(Vec3f *, Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void sndAddEmitterEx(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(s32 *);
extern u8 ovl0_func_800e217c(s32);
extern u8 ovl0_func_800e2468(s32);
extern Vec3f *ovl0_func_800e4474(s32, Mat3x4 *);
extern f64 fabs(f64);
extern s16 func_80003b60(void);
extern void hal_MtxIdentity(Mat3x4 *);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void func_80017e80(Mat3x4 *, f32, f32, f32);
extern void func_80017edc(Mat3x4 *, f32);
extern void rot_matrix_angle_fill(Mat3x4 *, f32);
extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);
extern void quat_to_matrix_convert_b(Mat3x4 *, f32 *);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035ba0(u16, GameObj *);
extern void func_80036144(u16);
extern void *Actor_Find(u8 *);
extern s32 func_8003f0d0(TankDroidVars *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(s32, ModelInst *, TankDroidVars *, f32);
extern ModelNode *func_80050c98(ModelInst *, const char *, NodeInfo **);
extern void func_800515d8(TankDroidVars *, f32, f32, f32);
extern void func_80056438(Vec3f *);
extern void ion_spark_spawn(Vec3f *, f32);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern void shadow_spawn_static_decal(TankDroidVars *, f32, f32, s32);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void dust_cloud_emitter_spawn(Vec3f *, u16, f32, f32, f32, f32);
extern void func_8006ad68(void *);
extern void sndUpdateEmitter(s32 *, Vec3f *, Vec3f *, s32);
extern void ovl0_func_8009b9b0(TankDroidVars *, f32, u8 *);
extern void ovl0_func_800de048(s32 *, s32, GameObj *, void (*)(void), void *);
extern void ovl0_func_800de144(s32 *);
extern void ovl0_func_800de180(s32);
extern void ovl0_func_800e182c(s32);
extern void ovl0_func_800e1840(GameObj *, void *);
extern u8 ovl0_func_800e18a0(s32, s32, s32, f32);
extern u8 ovl0_func_800e226c(s32);
extern u8 ovl0_func_800e2664(s32, f32, f32);
extern void Ai_OnDestroyed(s32, s32, TankDroidActor *, s32, s32 *);
extern s32 ovl0_func_800e3bd8(s32);
extern s32 ovl0_func_800e3c0c(s32, u16);
extern s32 ovl0_func_800e4368(s32);
extern void ovl0_func_800e4510(s32);
extern void ovl0_func_800e4590(GameObj *);
extern void ovl0_func_800e4824(s32, f32, f32, s32);
extern void ovl0_func_800e4d4c(GameObj *);
extern void ai_path_attach_ex(s32, void *, s32, f32, f32, f32, f32);
extern void AiMove_Update(s32, f32);
extern void ovl0_func_800eb640(s32, s32, u8, u8, s32, s32);
extern void ovl0_func_800eb67c(s32, s32, s32);
void ovl0_func_800c91dc(s32 arg0, s32 arg1);
void ovl0_func_800c91f8(s32 arg0, s32 arg1);

void ovl0_func_800c7990(AiWrap *arg0) {
    extern void Ai_SetMode(void *, s32);

    AiObj *obj = arg0->obj;
    AiCfg *cfg = obj->cfg;
    AiCfg *diff_cfg;

    obj->unkF3 = 0;
    obj->unkF8 = 1.0f;
    obj->unkFC = 0;
    obj->unkF4 = ((AiCfg *)((u32)(D_801288b4 * 4) + (u32)obj->cfg))->unkB8;
    ovl0_func_800e3b5c(obj->unk38, obj->cfg->unk6C, obj->cfg);
    diff_cfg = (AiCfg *)((u32)(D_801288b4 * 4) + (u32)obj->cfg);
    ai_target_cone_init(obj->unk38, diff_cfg->unkB0, diff_cfg->unkB4, diff_cfg->unkBC, diff_cfg->unkC0);
    ovl0_func_800e4674(obj->unk38, cfg->unkC4, cfg->unkC8, cfg->unkCC, cfg->unkD0, ovl0_func_800c91dc, 0, 10.0f, 15.0f, 0);
    ovl0_func_800e4674(obj->unk38, cfg->unkC4, cfg->unkC8, cfg->unkCC, cfg->unkD0, ovl0_func_800c91f8, 1, 10.0f, 15.0f, 0);
    Ai_SetMode(obj->unk38, obj->cfg->unkA0);
}

s32 ovl0_func_800c7ae4(AiWrap_u1 *arg0, s32 arg1, s32 arg2) {
    extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);

    Mat3x4 mat;
    Msg58 msg;
    f32 spd;
    AiObj_u1 *obj = arg0->obj;
    f32 val;

    if (arg2 == 0) {
        hob_inst_get_hardpoint(obj->model, "a", 0, &mat, 0, 0);
        if (ovl0_func_800e3340(obj->unk38, &mat, 0, &spd) == 1) {
            val = *(f32 *)((u32)(D_801288b4 * 4) + (u32)obj->cfg + 0xC0);
            val += 10.0f;
            val *= 0.25f;
            msg.f1C = 0;
            msg.f18 = val;
            if (val > 50.0f) {
                msg.f18 = 50.0f;
            }
            msg.f0 = 2;
            obj->unkF8 = 0;
            actor_send_msg(ovl0_func_800e4ab8(obj->unk38, 2, &mat, &ovl0_D_800fc480, 1, 10.0f, spd), 10, &msg);
            sndAddEmitter(NULL, obj, obj->vel, 10.0f, 0.3f, 0, 0xC, 0x7D, 0x28);
        }
    } else {
        hob_inst_get_hardpoint(obj->model, "b", 0, &mat, 0, 0);
        val = *(f32 *)((u32)(D_801288b4 * 4) + (u32)obj->cfg + 0xD4);
        if (val != 0.0f) {
            ovl0_func_800e2a60(obj->unk38, &mat, 10.0f, val);
        }
        if (ovl0_func_800e3340(obj->unk38, &mat, 1, &spd) == 1) {
            ovl0_func_800e4ab8(obj->unk38, 2, &mat, &ovl0_D_800fc48c, 1, 10.0f, spd);
            sndAddEmitter(NULL, obj, obj->vel, 10.0f, 0.1f, 0, 0x1C, 0x78, 0x28);
        }
    }
    return 0;
}

static __inline__ f32 signed_angle(Vec3f *u, Vec3f *v) {
    f32 d = three_component_dot_product(u, v);
    f32 l1 = vec3_length(u);
    f32 l2 = vec3_length(v);
    f32 ang = math_acos_via_asin_complement(d / (l1 * l2)) * 57.29578f;
    Vec3f cross;
    Vec3f a;
    Vec3f b;
    a = *u;
    a.y = 0.0f;
    b = *v;
    b.y = 0.0f;
    func_80013f98(&cross, &a, &b);
    if (!(cross.y >= 0.0f)) {
        ang = -ang;
    }
    return ang;
}

void ovl0_func_800c7cfc(TurretObj *arg0, f32 arg1) {
    extern void pose_to_mtx34_scaled(Mat3x4 *, TurretObj *, f32);

    Mat3x4 mat;
    Mat3x4 inv;
    Vec3f dir;
    Vec3f cur;
    Mat3x4 dummy_m;

    if (ovl0_func_800e217c(arg0->ai) == 1 && ovl0_func_800e2468(arg0->ai) == 1) {
        Vec3f *target;
        f32 ang;
        f32 max_ang;
        f32 yaw;
        f32 pitch;

        target = ovl0_func_800e4474(arg0->ai, &dummy_m);
        pose_to_mtx34_scaled(&mat, arg0, 1.0f);
        hal_MtxInverse(&inv, &mat);
        func_80013e38(&inv, target, &cur);
        cur.y -= arg0->pivot_y;
        hal_VecNormalizeTo(&dir, &cur);
        sincos_rotate_buffer_apply(&mat, arg0->pitch);
        func_80017f78(&mat, arg0->yaw);
        func_80013e38(&mat, &ovl0_D_800fc474, &cur);
        ang = math_acos_via_asin_complement(three_component_dot_product(&cur, &dir)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3f tmp;
            Quat q;
            if (ang > 10.0f && arg0->snd_active == 0) {
                arg0->snd_active = 1;
                sndAddEmitterEx(&arg0->snd_handle, &arg0->pos, &arg0->vel, 8.0f, 0.1f, 7, 0x49, 1, 0x6E, 0x28);
            }
            max_ang = arg0->turn_rate * (arg1 * 30.0f);
            if (ang > max_ang) {
                ang = max_ang;
            }
            func_80013f98(&tmp, &cur, &dir);
            hal_VecNormalize(&tmp);
            quat_from_unit_axis_angle(&q, &tmp, ang);
            func_8001721c(&q, &cur, &dir);
            tmp.x = dir.x;
            tmp.y = 0.0f;
            tmp.z = dir.z;
            yaw = signed_angle(&ovl0_D_800fc474, &tmp);
            rot_matrix_angle_fill_b(&mat, -yaw);
            func_80013e38(&mat, &dir, &tmp);
            tmp.x = 0.0f;
            arg0->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&ovl0_D_800fc474, &tmp) / (vec3_length(&ovl0_D_800fc474) * vec3_length(&tmp))) * 57.29578f;
            if (!(tmp.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch;
            if (pitch > 35.0f) {
                arg0->pitch = 35.0f;
            } else if (pitch < -10.0f) {
                arg0->pitch = -10.0f;
            }
        } else {
            if (arg0->snd_active == 1) {
                arg0->snd_active = 0;
                func_800868bc(&arg0->snd_handle);
            }
        }
    } else {
        Mat3x4 m2;
        Vec3f dir2;
        Vec3f cur2;
        f32 ang;
        f32 max_ang;
        f32 yaw;
        f32 pitch;

        sincos_rotate_buffer_apply(&m2, arg0->pitch);
        func_80017f78(&m2, arg0->yaw);
        func_80013e38(&m2, &ovl0_D_800fc474, &cur2);
        ang = math_acos_via_asin_complement(three_component_dot_product(&ovl0_D_800fc474, &cur2)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3f tmp2;
            Quat q2;
            if (ang > 10.0f && arg0->snd_active == 0) {
                arg0->snd_active = 1;
                sndAddEmitterEx(&arg0->snd_handle, &arg0->pos, &arg0->vel, 8.0f, 0.1f, 7, 0x49, 1, 0x6E, 0x28);
            }
            max_ang = arg0->turn_rate * (arg1 * 30.0f);
            if (ang > max_ang) {
                ang = max_ang;
            }
            func_80013f98(&tmp2, &cur2, &ovl0_D_800fc474);
            hal_VecNormalize(&tmp2);
            quat_from_unit_axis_angle(&q2, &tmp2, ang);
            func_8001721c(&q2, &cur2, &dir2);
            tmp2.x = dir2.x;
            tmp2.y = 0.0f;
            tmp2.z = dir2.z;
            yaw = signed_angle(&ovl0_D_800fc474, &tmp2);
            rot_matrix_angle_fill_b(&m2, -yaw);
            func_80013e38(&m2, &dir2, &tmp2);
            tmp2.x = 0.0f;
            arg0->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&ovl0_D_800fc474, &tmp2) / (vec3_length(&ovl0_D_800fc474) * vec3_length(&tmp2))) * 57.29578f;
            if (!(tmp2.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch;
        } else {
            if (arg0->snd_active == 1) {
                arg0->snd_active = 0;
                func_800868bc(&arg0->snd_handle);
            }
        }
    }
}

static __inline__ void node_mtx_begin(Mat3x4 *m, NodeInfo *info) {
    hal_MtxIdentity(m);
    if (info->flags & 1) {
        vec3_add_inplace(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
    }
    if (info->flags & 2) {
        func_80017e80(m, info->scale.x, info->scale.y, info->scale.z);
    }
    if (info->flags & 4) {
        quat_to_matrix_convert_b(m, info->quat);
    }
}

static __inline__ void node_mtx_end(Mat3x4 *m, NodeInfo *info) {
    if ((info->flags & 9) == 9) {
        vec3_add_inplace(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        vec3_add_inplace(m, info->trans.x, info->trans.y, info->trans.z);
    } else if (info->flags & 1) {
        vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

static __inline__ void update_timers(TankDroidVars *tdroid, f32 step) {
    if (tdroid->flash < 1.0f) {
        tdroid->flash += step;
        if (tdroid->flash > 1.0f) {
            tdroid->flash = 1.0f;
            tdroid->recoil = 0.0f;
        } else if (tdroid->flash < 0.2f) {
            tdroid->recoil = tdroid->flash * 5.0f;
        } else {
            tdroid->recoil = 1.0f - (tdroid->flash - 0.2f) * 1.25f;
        }
    }
}

static __inline__ void update_follow(TankDroidVars *tdroid, f32 dt) {
    if (ovl0_func_800e217c(tdroid->ai) == 1) {
        ObjBody saved;
        Mat3x4 m;
        saved = tdroid->body;
        sincos_rotate_buffer_apply(&m, tdroid->pitch);
        func_80017f78(&m, tdroid->yaw);
        func_80013e38(&m, &saved.fwd, &tdroid->body.fwd);
        func_80013e38(&m, &saved.up, &tdroid->body.up);
        if (ovl0_func_800e226c(tdroid->ai) == 1) {
            ovl0_func_800e4824(tdroid->ai, dt, 0.0f, 0);
        }
        if (ovl0_func_800e2664(tdroid->ai, 80.0f,
                               ((TankDroidActor *)((u32)(D_801288b4 * 4) + (u32)tdroid->actor))->gunTurn[0]) == 1) {
            ovl0_func_800e4824(tdroid->ai, dt, 0.0f, 1);
        }
        tdroid->body = saved;
    }
}

s32 TankDroid_Handler(GameObj *arg0, u16 arg1, void *arg2) {
    extern void pose_to_mtx34_scaled(Mat3x4 *, TankDroidVars *, f32);
    extern void sndAddEmitter(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
    extern void Ai_SetMode(s32, s32);

    TankDroidVars *tdroid = arg0->data;

    switch (arg1) {
    case 1: {
        TankDroidActor *a = (TankDroidActor *)arg2;
        f32 inv;
        u8 *pathName;

        tdroid->actor = a;
        tdroid->inst = hob_inst_create("tankdroid");
        tdroid->inst->lodDist = &ovl0_D_800fc470;
        tdroid->body.pos.x = a->pos.x;
        tdroid->body.pos.y = a->pos.y;
        tdroid->body.pos.z = a->pos.z;
        func_800515d8(tdroid, a->rot.x, a->rot.y, a->rot.z);
        tdroid->body.vel.x = tdroid->body.vel.y = tdroid->body.vel.z = 0.0f;
        inv = 1.0f / tdroid->inst->def->radius;
        tdroid->scale = inv * a->scale.x;
        hal_MtxSetScale(&tdroid->inst->mat, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        func_80017edc(&tdroid->inst->mat, a->rot.x);
        func_80017f78(&tdroid->inst->mat, a->rot.y);
        rot_matrix_angle_fill(&tdroid->inst->mat, a->rot.z);
        vec3_add_inplace(&tdroid->inst->mat, tdroid->body.pos.x, tdroid->body.pos.y, tdroid->body.pos.z);
        arg0->frame = tdroid;
        arg0->inst = tdroid->inst;
        tdroid->objNode = func_80035a54(D_8012a130[0x1C / 2], arg0);
        tdroid->targetNode = func_80035a54(D_8012a130[(a->side == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
        tdroid->gunHeight = (tdroid->scale / 0.075f) * -0.54f;
        tdroid->tnode_Guns = func_80050c98(tdroid->inst, "toptrns", &tdroid->turretInfo);
        tdroid->tnode_Barrels = func_80050c98(tdroid->inst, "barreltr", &tdroid->barrelInfo);
        tdroid->sideNode = func_80035a54(D_8012a130[(a->side == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
        if (a->in_radar != 0) {
            tdroid->radarNode = func_80035a54(D_8012a130[(a->side == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
        } else {
            tdroid->radarNode = 0xFFFF;
        }
        tdroid->radius = tdroid->inst->def->sphereScale * tdroid->scale;
        tdroid->yaw = 0.0f;
        tdroid->pitch = 0.0f;
        tdroid->farTicks = 0;
        tdroid->turnSoundOn = 0;
        tdroid->treadSoundOn = 0;
        ovl0_func_800de048(&tdroid->ai, 0, arg0, ovl0_func_800c7990, NULL);
        pathName = (u8 *)((u32)a->path_off + (u32)a);
        if (*pathName != '-') {
            ai_path_attach_ex(tdroid->ai, Actor_Find(pathName),
                               ((TankDroidActor *)((u32)(D_801288b4 * 4) + (u32)tdroid->actor))->spline_speed[0],
                               0.0f, 0.0f, 0.0f, 0.0f);
            ovl0_func_800eb67c(tdroid->ai, 7, 0);
            tdroid->treadSoundOn = 1;
            sndAddEmitterEx(&tdroid->treadSound, &tdroid->body.pos, &tdroid->body.vel, 12.0f, 0.5f, 0xF, 0x3A, 1, 0x78, 0);
        }
        break;
    }
    case 2:
        if (tdroid->turnSoundOn == 1) {
            tdroid->turnSoundOn = 0;
            func_800868bc(&tdroid->turnSound);
        }
        if (tdroid->treadSoundOn == 1) {
            tdroid->treadSoundOn = 0;
            func_800868bc(&tdroid->treadSound);
        }
        Ai_OnDestroyed(tdroid->ai, ovl0_func_800e3bd8(tdroid->ai) <= 0, tdroid->actor, 0, tdroid->actor->destroyed);
        ovl0_func_800de144(&tdroid->ai);
        hob_inst_destroy(tdroid->inst);
        break;
    case 3: {
        f32 dt = *(f32 *)arg2;
        update_timers(tdroid, dt * 4.0f);
        switch (tdroid->state) {
        case 0:
            tdroid->state = 1;
        case 1:
            ovl0_func_8009b9b0(tdroid, dt, tdroid->actor->zones);
            AiMove_Update(tdroid->ai, dt);
            if (ovl0_func_800e18a0(tdroid->ai, tdroid->actor->targetMode1, tdroid->actor->targetMode2, dt) != 0) {
                tdroid->state = 1;
            }
            ovl0_func_800c7cfc(tdroid, dt);
            update_follow(tdroid, dt);
            break;
        case 2: {
            s32 count = (s16)(func_80003b60() % 2) + 3;
            s32 i;
            for (i = 0; i < count; i++) {
                Vec3f p;
                Vec3f v;
                f32 spin;
                f32 life;
                f32 scale;
                func_80066b2c(&p, &v, tdroid->radius * 0.5f, 0x5A, 0, 0);
                p.x += tdroid->body.pos.x;
                p.y += tdroid->body.pos.y;
                p.z += tdroid->body.pos.z;
                vec3_scale_random_range(&v, 3.0f, 4.0f);
                spin = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 27.0);
                life = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 91.42857f)) + 0.6f);
                scale = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f)) + 0.2f);
                func_80066e84(&p, &v, spin, life, scale);
            }
            dust_cloud_emitter_spawn(&tdroid->body.pos, 0xFFFF, 1.0f, 0.7f, 1.2f, 0.5f);
            shadow_spawn_static_decal(tdroid, tdroid->scale * 8.0f, tdroid->scale * 10.0f, 0xC);
            ion_spark_spawn(&tdroid->body.pos, tdroid->radius * 5.0f);
            func_80056438(&tdroid->body.pos);
            sndAddEmitter(0, &tdroid->body.pos, &tdroid->body.vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
            func_80036144(arg0->id);
            return 1;
        }
        default:
            break;
        }
        if (func_8003f0d0(tdroid) != 0) {
            tdroid->farTicks = 0;
        } else {
            tdroid->farTicks++;
            if (tdroid->farTicks > 0x14) {
                func_80036144(arg0->id);
                return 1;
            }
        }
        ovl0_func_800de180(tdroid->ai);
        break;
    }
    case 4: {
        Mat3x4 *nm;
        NodeInfo *info;

        nm = &tdroid->tnode_Guns->mat;
        info = tdroid->turretInfo;
        node_mtx_begin(nm, info);
        func_80017f78(nm, tdroid->yaw);
        node_mtx_end(nm, info);

        nm = &tdroid->tnode_Barrels->mat;
        info = tdroid->barrelInfo;
        node_mtx_begin(nm, info);
        vec3_add_inplace(nm, 0.0f, 0.0f, -tdroid->recoil * 1.2f);
        func_80017edc(nm, tdroid->pitch);
        node_mtx_end(nm, info);

        if (tdroid->turnSoundOn != 0) {
            sndUpdateEmitter(&tdroid->turnSound, &tdroid->body.pos, &tdroid->body.vel, 0x64);
        }
        pose_to_mtx34_scaled(&tdroid->inst->mat, tdroid, tdroid->scale);
        Model_Draw(*(s32 *)arg2, tdroid->inst, tdroid, tdroid->radius);
        break;
    }
    case 5: {
        HitMsg *hit = (HitMsg *)arg2;
        if (ovl0_func_800e3bd8(tdroid->ai) > 0) {
            func_8006ad68(hit);
            sndAddEmitter(0, &tdroid->body.pos, &tdroid->body.vel, 24.0f, 0.5f, 0, 0x29, 0x7D, 0x50);
            if (ovl0_func_800e4368(tdroid->ai) == 1 && D_80121709 == 0) {
                ovl0_func_800e182c(0x1F4);
            }
            if (ovl0_func_800e3c0c(tdroid->ai, hit->damage) <= 0) {
                tdroid->state = 2;
                func_80035ba0(tdroid->objNode, arg0);
                func_80035ba0(tdroid->targetNode, arg0);
                func_80035ba0(tdroid->sideNode, arg0);
                if (tdroid->radarNode != 0xFFFF) {
                    func_80035ba0(tdroid->radarNode, arg0);
                }
                func_80035a54(D_8012a144, arg0);
                func_8005a334(tdroid->actor->destroyed[2], tdroid->actor->destroyed[3], tdroid->actor->destroyed[0],
                              tdroid->actor->destroyed[1], tdroid->actor->destroyed[4], tdroid->actor->destroyed[5]);
                ovl0_func_800e4d4c(arg0);
                ovl0_func_800e4510(tdroid->ai);
                ovl0_func_800e4590(arg0);
                if (tdroid->turnSoundOn == 1) {
                    tdroid->turnSoundOn = 0;
                    func_800868bc(&tdroid->turnSound);
                }
                if (tdroid->treadSoundOn == 1) {
                    tdroid->treadSoundOn = 0;
                    func_800868bc(&tdroid->treadSound);
                }
            }
        }
        if (hit->sourceId != 0xFFFF) {
            func_80036144(hit->sourceId);
        }
        break;
    }
    case 9: {
        NoteMsg *note = (NoteMsg *)arg2;
        switch (note->kind) {
        case 1:
            ovl0_func_800eb640(tdroid->ai, note->f0, note->f9, note->fA, note->f8, note->f4);
            break;
        case 2:
            break;
        case 3:
            break;
        case 8:
            if (ovl0_func_800e3bd8(tdroid->ai) > 0) {
                func_80035ba0(tdroid->targetNode, arg0);
                tdroid->targetNode = func_80035a54(D_8012a130[(note->f0 == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
                func_80035ba0(tdroid->sideNode, arg0);
                tdroid->sideNode = func_80035a54(D_8012a130[(note->f0 == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
                if (tdroid->radarNode != 0xFFFF) {
                    func_80035ba0(tdroid->radarNode, arg0);
                    if (tdroid->actor->in_radar != 0) {
                        tdroid->radarNode = func_80035a54(D_8012a130[(note->f0 == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
                    }
                }
                Ai_SetMode(tdroid->ai, note->f0);
            }
            break;
        default:
            break;
        }
        break;
    }
    case 7:
        ovl0_func_800e1840(arg0, arg2);
        break;
    default:
        break;
    }
    return 1;
}

void ovl0_func_800c91dc(s32 arg0, s32 arg1) {
    ovl0_func_800c7ae4(arg0, arg1, 0);
}

void ovl0_func_800c91f8(s32 arg0, s32 arg1) {
    ovl0_func_800c7ae4(arg0, arg1, 1);
}
