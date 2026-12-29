/* Merged Pure-C TU: ovl0/objects/tankdroid (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum TankState {
    TANK_NEW    = 0,
    TANK_MOVING = 1,
    TANK_DYING  = 2
} TankState;

typedef struct {
    u8 pad0[0x6C];
    u8 health[0x34];
    s32 side;
    u8 padA4[0x0C];
    f32 cone;
    f32 range;
    f32 trackSpeed;
    f32 playerCone;
    f32 playerRange;
    f32 gunPeriod;
    f32 gunPause;
    f32 gunShots;
    f32 gunVariance;
} AiCfg;
typedef struct {
    u8 pad0[0x34];
    F5_PTR_CELL(AiCfg) cfg;
    F5_PTR_CELL(void) ai;
    u8 pad3C[0xF3 - 0x3C];
    s8 state;
    f32 trackingSpeed;
    f32 flash;
    s32 recoil;
} AiObj;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(AiObj) obj;
} AiWrap;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    s16 kind;
    u8 pad2[0x16];
    f32 range;
    s8 mode;
    u8 pad1D[3];
} ShotModifyMsg;
typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    F5_PTR_CELL(void) model;
    F5_PTR_CELL(void) cfg;
    F5_PTR_CELL(void) ai;
    u8 pad3C[0xF8 - 0x3C];
    s32 flash;
} TankDroidGunObj;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(TankDroidGunObj) obj;
} TankDroidGunWrap;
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
    F5_PTR_CELL(void) ai;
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
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(void) lodDist;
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
    f32 spline_speed[3];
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
    union {
        s32 i;
        f32 f;
    } val;
    s32 waitCount;
    u8 waitCounter;
    u8 waitFlag;
    u8 waitFlagValue;
    u8 padB[0x18 - 0xB];
    u8 kind;
} NoteMsg;
typedef struct {
    ObjBody body;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(TankDroidActor) actor;
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(ModelNode) tnode_Guns;
    F5_PTR_CELL(ModelNode) tnode_Barrels;
    F5_PTR_CELL(NodeInfo) turretInfo;
    F5_PTR_CELL(NodeInfo) barrelInfo;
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
    F5_PTR_CELL(TankDroidVars) data;
    F5_PTR_CELL(TankDroidVars) frame;
    F5_PTR_CELL(ModelInst) inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} GameObj;

extern s32 g_Difficulty;
extern s32 g_tankdroid_cannon_spread;
extern s32 g_tankdroid_gun_spread;
extern Vec3f g_tankdroid_forward;
extern s32 g_tankdroid_lod_dist;
extern u8 g_InFrontend;
extern u16 g_ObjListIds[];
extern u16 g_ObjListMisc;

extern s32 Ai_InitHealth(void *, void *, void *);
extern void ai_target_cone_init(void *, f32, f32, f32, f32);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern s32 actor_send_msg(u16, u32, void *);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern void ai_turn_toward_lead_target(void *, Mat3x4 *, f32, f32);
extern u8 ai_check_line_of_fire(void *, Mat3x4 *, void *, f32 *);
extern u16 ai_fire_projectile(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void hal_MtxTransformPoint(Mat3x4 *, Vec3f *, Vec3f *);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void hal_MtxInverse(Mat3x4 *, Mat3x4 *);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_neg_call(Mat3x4 *, f32);
extern void sincos_rotate_buffer_apply(Mat3x4 *, f32);
extern void rot_matrix_angle_fill_b(Mat3x4 *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 hal_VecNormalizeTo(void *, void *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void sndAddEmitterEx(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern s32 _sndRemoveEmitter(void *);
extern u8 ai_has_valid_target(void *);
extern u8 ai_is_target_in_cone(void *);
extern void * ai_get_target_pose(void *, void *);
extern f64 fabs(f64);
extern s16 Rand_Next(void);
extern void hal_MtxIdentity(Mat3x4 *);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void matrix_scale_mul(Mat3x4 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat3x4 *, f32);
extern void rot_matrix_angle_fill(Mat3x4 *, f32);
extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);
extern void quat_to_matrix_convert_b(Mat3x4 *, f32 *);
extern u16 actor_list_add(u16, GameObj *);
extern void actor_list_remove(u16, GameObj *);
extern void actor_destroy(u16);
extern void *Actor_Find(u8 *);
extern s32 level_obj_in_despawn_range(TankDroidVars *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern ModelNode *hob_inst_find_node_by_name(ModelInst *, const char *, void *);
extern void pose_set_euler(TankDroidVars *, f32, f32, f32);
extern void Shockwave_Spawn(Vec3f *);
extern void ion_spark_spawn(Vec3f *, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void shadow_spawn_static_decal(TankDroidVars *, f32, f32, s32);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void Sfx_SpawnDebris(Vec3f *, Vec3f *, f32, f32, f32);
extern u16 dust_cloud_emitter_spawn(void *, u16, f32, f32, f32, f32);
extern void weapon_hit_fx_spawn(void *);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern s32 L3d_CheckZone(void *, f32, void *);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(void *);
extern void Speech_Stub(s32);
extern s32 Ai_ForwardHit(void *, void *);
extern u8 ai_acquire_target(void *, s32, s32, f32);
extern u8 ai_is_target_in_alt_cone(void *);
extern u8 Ai_TargetInCone(void *, f32, f32);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern s32 ai_get_hp(void *);
extern s32 ai_sub_hp(void *, s32);
extern F5_RET_ABI(s16, s32) ai_get_faction(void *);
extern void ai_clear_target(void *);
extern void actor_entry_mark_dead(GameObj *);
extern void ai_update_weapon(void *, f32, f32, s32);
extern void Ai_CountMode1(GameObj *);
extern s32 ai_path_attach_ex(void *, void *, f32, f32, f32, f32, f32);
extern void AiMove_Update(void *, f32);
extern s32 ai_path_set_trail_params(void *, f32, u8, u8, u8, s32);
extern void ai_path_update_flags(void *, s32, s32);
extern void Ai_SetMode(void *, s32);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern void pose_to_mtx34_scaled(void *, void *, f32);
void TankDroid_AimGunCallback0(TankDroidGunWrap *wrap, s32 subStep);
void TankDroid_AimGunCallback1(TankDroidGunWrap *wrap, s32 subStep);

void TankDroid_OnAiReset(AiWrap *wrap) {
    AiObj *obj = F5_PTR_GET(wrap->obj, AiObj);
    AiCfg *cfg = F5_PTR_GET(obj->cfg, AiCfg);
    AiCfg *diff_cfg;

    obj->state = 0;
    obj->flash = 1.0f;
    obj->recoil = 0;
    obj->trackingSpeed = F5_PTR(AiCfg, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(obj->cfg, AiCfg)))->trackSpeed;
    Ai_InitHealth(F5_PTR_GET(obj->ai, void), F5_PTR_GET(obj->cfg, AiCfg)->health, F5_PTR_GET(obj->cfg, AiCfg));
    diff_cfg = F5_PTR(AiCfg, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(obj->cfg, AiCfg)));
    ai_target_cone_init(F5_PTR_GET(obj->ai, void), diff_cfg->cone, diff_cfg->range, diff_cfg->playerCone, diff_cfg->playerRange);
    ai_set_weapon_slot(F5_PTR_GET(obj->ai, void), cfg->gunPeriod, cfg->gunPause, cfg->gunShots, cfg->gunVariance, TankDroid_AimGunCallback0, 0, 10.0f, 15.0f, 0.0f);
    ai_set_weapon_slot(F5_PTR_GET(obj->ai, void), cfg->gunPeriod, cfg->gunPause, cfg->gunShots, cfg->gunVariance, TankDroid_AimGunCallback1, 1, 10.0f, 15.0f, 0.0f);
    Ai_SetMode(F5_PTR_GET(obj->ai, void), F5_PTR_GET(obj->cfg, AiCfg)->side);
}

s32 TankDroid_AimGun(TankDroidGunWrap *wrap, s32 subStep, s32 weaponSlot) {
    Mat3x4 mat;
    ShotModifyMsg msg;
    f32 spd;
    TankDroidGunObj *obj = F5_PTR_GET(wrap->obj, TankDroidGunObj);
    f32 val;

    if (weaponSlot == 0) {
        hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a", 0, &mat, 0, 0);
        if (ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat, NULL, &spd) == 1) {
            val = *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(obj->cfg, void)) + 0xC0);
            val += 10.0f;
            val *= 0.25f;
            msg.mode = 0;
            msg.range = val;
            if (val > 50.0f) {
                msg.range = 50.0f;
            }
            msg.kind = 2;
            obj->flash = 0;
            actor_send_msg(ai_fire_projectile(F5_PTR_GET(obj->ai, void), 2, &mat, &g_tankdroid_cannon_spread, 1, 10.0f, spd), 10, &msg);
            sndAddEmitter(NULL, obj, obj->vel, 10.0f, 0.3f, 0, 0xC, 0x7D, 0x28);
        }
    } else {
        hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "b", 0, &mat, 0, 0);
        val = *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(obj->cfg, void)) + 0xD4);
        if (val != 0.0f) {
            ai_turn_toward_lead_target(F5_PTR_GET(obj->ai, void), &mat, 10.0f, val);
        }
        if (ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat, (void *)1, &spd) == 1) {
            ai_fire_projectile(F5_PTR_GET(obj->ai, void), 2, &mat, &g_tankdroid_gun_spread, 1, 10.0f, spd);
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
    hal_VecCross(&cross, &a, &b);
    if (!(cross.y >= 0.0f)) {
        ang = -ang;
    }
    return ang;
}

void TankDroid_UpdateMove(TurretObj *turret, f32 dt) {
    Mat3x4 mat;
    Mat3x4 inv;
    Vec3f dir;
    Vec3f cur;
    Mat3x4 dummy_m;

    if (ai_has_valid_target(F5_PTR_GET(turret->ai, void)) == 1 && ai_is_target_in_cone(F5_PTR_GET(turret->ai, void)) == 1) {
        Vec3f *target;
        f32 ang;
        f32 max_ang;
        f32 yaw;
        f32 pitch;

        target = ai_get_target_pose(F5_PTR_GET(turret->ai, void), &dummy_m);
        pose_to_mtx34_scaled(&mat, turret, 1.0f);
        hal_MtxInverse(&inv, &mat);
        hal_MtxTransformPoint(&inv, target, &cur);
        cur.y -= turret->pivot_y;
        hal_VecNormalizeTo(&dir, &cur);
        sincos_rotate_buffer_apply(&mat, turret->pitch);
        rot_matrix_angle_neg_call(&mat, turret->yaw);
        hal_MtxTransformPoint(&mat, &g_tankdroid_forward, &cur);
        ang = math_acos_via_asin_complement(three_component_dot_product(&cur, &dir)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3f axis;
            Quat q;
            if (ang > 10.0f && turret->snd_active == 0) {
                turret->snd_active = 1;
                sndAddEmitterEx(&turret->snd_handle, &turret->pos, &turret->vel, 8.0f, 0.1f, 7, 0x49, 1, 0x6E, 0x28);
            }
            max_ang = turret->turn_rate * (dt * 30.0f);
            if (ang > max_ang) {
                ang = max_ang;
            }
            hal_VecCross(&axis, &cur, &dir);
            hal_VecNormalize(&axis);
            quat_from_unit_axis_angle(&q, &axis, ang);
            quat_rotate_vector(&q, &cur, &dir);
            axis.x = dir.x;
            axis.y = 0.0f;
            axis.z = dir.z;
            yaw = signed_angle(&g_tankdroid_forward, &axis);
            rot_matrix_angle_fill_b(&mat, -yaw);
            hal_MtxTransformPoint(&mat, &dir, &axis);
            axis.x = 0.0f;
            turret->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_tankdroid_forward, &axis) / (vec3_length(&g_tankdroid_forward) * vec3_length(&axis))) * 57.29578f;
            if (!(axis.y <= 0.0f)) {
                pitch = -pitch;
            }
            turret->pitch = pitch;
            if (pitch > 35.0f) {
                turret->pitch = 35.0f;
            } else if (pitch < -10.0f) {
                turret->pitch = -10.0f;
            }
        } else {
            if (turret->snd_active == 1) {
                turret->snd_active = 0;
                _sndRemoveEmitter(&turret->snd_handle);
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

        sincos_rotate_buffer_apply(&m2, turret->pitch);
        rot_matrix_angle_neg_call(&m2, turret->yaw);
        hal_MtxTransformPoint(&m2, &g_tankdroid_forward, &cur2);
        ang = math_acos_via_asin_complement(three_component_dot_product(&g_tankdroid_forward, &cur2)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3f axis2;
            Quat q2;
            if (ang > 10.0f && turret->snd_active == 0) {
                turret->snd_active = 1;
                sndAddEmitterEx(&turret->snd_handle, &turret->pos, &turret->vel, 8.0f, 0.1f, 7, 0x49, 1, 0x6E, 0x28);
            }
            max_ang = turret->turn_rate * (dt * 30.0f);
            if (ang > max_ang) {
                ang = max_ang;
            }
            hal_VecCross(&axis2, &cur2, &g_tankdroid_forward);
            hal_VecNormalize(&axis2);
            quat_from_unit_axis_angle(&q2, &axis2, ang);
            quat_rotate_vector(&q2, &cur2, &dir2);
            axis2.x = dir2.x;
            axis2.y = 0.0f;
            axis2.z = dir2.z;
            yaw = signed_angle(&g_tankdroid_forward, &axis2);
            rot_matrix_angle_fill_b(&m2, -yaw);
            hal_MtxTransformPoint(&m2, &dir2, &axis2);
            axis2.x = 0.0f;
            turret->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_tankdroid_forward, &axis2) / (vec3_length(&g_tankdroid_forward) * vec3_length(&axis2))) * 57.29578f;
            if (!(axis2.y <= 0.0f)) {
                pitch = -pitch;
            }
            turret->pitch = pitch;
        } else {
            if (turret->snd_active == 1) {
                turret->snd_active = 0;
                _sndRemoveEmitter(&turret->snd_handle);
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
        matrix_scale_mul(m, info->scale.x, info->scale.y, info->scale.z);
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
    if (ai_has_valid_target(F5_PTR_GET(tdroid->ai, void)) == 1) {
        ObjBody saved;
        Mat3x4 m;
        saved = tdroid->body;
        sincos_rotate_buffer_apply(&m, tdroid->pitch);
        rot_matrix_angle_neg_call(&m, tdroid->yaw);
        hal_MtxTransformPoint(&m, &saved.fwd, &tdroid->body.fwd);
        hal_MtxTransformPoint(&m, &saved.up, &tdroid->body.up);
        if (ai_is_target_in_alt_cone(F5_PTR_GET(tdroid->ai, void)) == 1) {
            ai_update_weapon(F5_PTR_GET(tdroid->ai, void), dt, 0.0f, 0);
        }
        if (Ai_TargetInCone(F5_PTR_GET(tdroid->ai, void), 80.0f,
                               F5_PTR(TankDroidActor, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(tdroid->actor, TankDroidActor)))->gunTurn[0]) == 1) {
            ai_update_weapon(F5_PTR_GET(tdroid->ai, void), dt, 0.0f, 1);
        }
        tdroid->body = saved;
    }
}

s32 TankDroid_Handler(GameObj *obj, u16 msg, void *param) {
    TankDroidVars *tdroid = F5_PTR_GET(obj->data, TankDroidVars);

    switch (msg) {
    case MSG_CREATE: {
        TankDroidActor *a = (TankDroidActor *)param;
        f32 inv;
        u8 *pathName;

        F5_PTR_SET(tdroid->actor, TankDroidActor, a);
        F5_PTR_SET(tdroid->inst, ModelInst, hob_inst_create("tankdroid"));
        F5_PTR_SET(F5_PTR_GET(tdroid->inst, ModelInst)->lodDist, void, &g_tankdroid_lod_dist);
        tdroid->body.pos.x = a->pos.x;
        tdroid->body.pos.y = a->pos.y;
        tdroid->body.pos.z = a->pos.z;
        pose_set_euler(tdroid, a->rot.x, a->rot.y, a->rot.z);
        tdroid->body.vel.x = tdroid->body.vel.y = tdroid->body.vel.z = 0.0f;
        inv = 1.0f / F5_PTR_GET(F5_PTR_GET(tdroid->inst, ModelInst)->def, ModelDef)->radius;
        tdroid->scale = inv * a->scale.x;
        hal_MtxSetScale(&F5_PTR_GET(tdroid->inst, ModelInst)->mat, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        sincos_rotate_buffer_scaled(&F5_PTR_GET(tdroid->inst, ModelInst)->mat, a->rot.x);
        rot_matrix_angle_neg_call(&F5_PTR_GET(tdroid->inst, ModelInst)->mat, a->rot.y);
        rot_matrix_angle_fill(&F5_PTR_GET(tdroid->inst, ModelInst)->mat, a->rot.z);
        vec3_add_inplace(&F5_PTR_GET(tdroid->inst, ModelInst)->mat, tdroid->body.pos.x, tdroid->body.pos.y, tdroid->body.pos.z);
        F5_PTR_SET(obj->frame, TankDroidVars, tdroid);
        F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(tdroid->inst, ModelInst));
        tdroid->objNode = actor_list_add(g_ObjListIds[0x1C / 2], obj);
        tdroid->targetNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x2E / 2) : (0x2C / 2)], obj);
        tdroid->gunHeight = (tdroid->scale / 0.075f) * -0.54f;
        F5_PTR_SET(tdroid->tnode_Guns, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(tdroid->inst, ModelInst), "toptrns", &tdroid->turretInfo));
        F5_PTR_SET(tdroid->tnode_Barrels, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(tdroid->inst, ModelInst), "barreltr", &tdroid->barrelInfo));
        tdroid->sideNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0xE / 2) : (0x12 / 2)], obj);
        if (a->in_radar != 0) {
            tdroid->radarNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x1A / 2) : (0x18 / 2)], obj);
        } else {
            tdroid->radarNode = 0xFFFF;
        }
        tdroid->radius = F5_PTR_GET(F5_PTR_GET(tdroid->inst, ModelInst)->def, ModelDef)->sphereScale * tdroid->scale;
        tdroid->yaw = 0.0f;
        tdroid->pitch = 0.0f;
        tdroid->farTicks = 0;
        tdroid->turnSoundOn = 0;
        tdroid->treadSoundOn = 0;
        actor_ai_create(&tdroid->ai, 0, obj, TankDroid_OnAiReset, NULL);
        pathName = F5_PTR(u8, (u32)a->path_off + F5_PTR_ADDR(a));
        if (*pathName != '-') {
            ai_path_attach_ex(F5_PTR_GET(tdroid->ai, void), Actor_Find(pathName),
                               F5_PTR(TankDroidActor, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(tdroid->actor, TankDroidActor)))->spline_speed[0],
                               0.0f, 0.0f, 0.0f, 0.0f);
            ai_path_update_flags(F5_PTR_GET(tdroid->ai, void), 7, 0);
            tdroid->treadSoundOn = 1;
            sndAddEmitterEx(&tdroid->treadSound, &tdroid->body.pos, &tdroid->body.vel, 12.0f, 0.5f, 0xF, 0x3A, 1, 0x78, 0);
        }
        break;
    }
    case MSG_DESTROY:
        if (tdroid->turnSoundOn == 1) {
            tdroid->turnSoundOn = 0;
            _sndRemoveEmitter(&tdroid->turnSound);
        }
        if (tdroid->treadSoundOn == 1) {
            tdroid->treadSoundOn = 0;
            _sndRemoveEmitter(&tdroid->treadSound);
        }
        Ai_OnDestroyed(F5_PTR_GET(tdroid->ai, void), ai_get_hp(F5_PTR_GET(tdroid->ai, void)) <= 0, F5_PTR_GET(tdroid->actor, TankDroidActor), 0, F5_PTR_GET(tdroid->actor, TankDroidActor)->destroyed);
        actor_ai_destroy(&tdroid->ai);
        hob_inst_destroy(F5_PTR_GET(tdroid->inst, ModelInst));
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)param;
        update_timers(tdroid, dt * 4.0f);
        switch (tdroid->state) {
        case TANK_NEW:
            tdroid->state = 1;
        case TANK_MOVING:
            L3d_CheckZone(tdroid, dt, F5_PTR_GET(tdroid->actor, TankDroidActor)->zones);
            AiMove_Update(F5_PTR_GET(tdroid->ai, void), dt);
            if (ai_acquire_target(F5_PTR_GET(tdroid->ai, void), F5_PTR_GET(tdroid->actor, TankDroidActor)->targetMode1, F5_PTR_GET(tdroid->actor, TankDroidActor)->targetMode2, dt) != 0) {
                tdroid->state = 1;
            }
            TankDroid_UpdateMove(tdroid, dt);
            update_follow(tdroid, dt);
            break;
        case TANK_DYING: {
            s32 count = (s16)(Rand_Next() % 2) + 3;
            s32 i;
            for (i = 0; i < count; i++) {
                Vec3f p;
                Vec3f v;
                f32 spin;
                f32 life;
                f32 scale;
                random_cone_dir(&p, &v, tdroid->radius * 0.5f, 0x5A, 0, 0);
                p.x += tdroid->body.pos.x;
                p.y += tdroid->body.pos.y;
                p.z += tdroid->body.pos.z;
                vec3_scale_random_range(&v, 3.0f, 4.0f);
                spin = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 27.0);
                life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 91.42857f)) + 0.6f);
                scale = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + 0.2f);
                Sfx_SpawnDebris(&p, &v, spin, life, scale);
            }
            dust_cloud_emitter_spawn(&tdroid->body.pos, 0xFFFF, 1.0f, 0.7f, 1.2f, 0.5f);
            shadow_spawn_static_decal(tdroid, tdroid->scale * 8.0f, tdroid->scale * 10.0f, 0xC);
            ion_spark_spawn(&tdroid->body.pos, tdroid->radius * 5.0f);
            Shockwave_Spawn(&tdroid->body.pos);
            sndAddEmitter(0, &tdroid->body.pos, &tdroid->body.vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
            actor_destroy(obj->id);
            return 1;
        }
        default:
            break;
        }
        if (level_obj_in_despawn_range(tdroid) != 0) {
            tdroid->farTicks = 0;
        } else {
            tdroid->farTicks++;
            if (tdroid->farTicks > 0x14) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        actor_ai_despawn_if_flagged(F5_PTR_GET(tdroid->ai, void));
        break;
    }
    case MSG_DRAW: {
        Mat3x4 *nm;
        NodeInfo *info;

        nm = &F5_PTR_GET(tdroid->tnode_Guns, ModelNode)->mat;
        info = F5_PTR_GET(tdroid->turretInfo, NodeInfo);
        node_mtx_begin(nm, info);
        rot_matrix_angle_neg_call(nm, tdroid->yaw);
        node_mtx_end(nm, info);

        nm = &F5_PTR_GET(tdroid->tnode_Barrels, ModelNode)->mat;
        info = F5_PTR_GET(tdroid->barrelInfo, NodeInfo);
        node_mtx_begin(nm, info);
        vec3_add_inplace(nm, 0.0f, 0.0f, -tdroid->recoil * 1.2f);
        sincos_rotate_buffer_scaled(nm, tdroid->pitch);
        node_mtx_end(nm, info);

        if (tdroid->turnSoundOn != 0) {
            sndUpdateEmitter(&tdroid->turnSound, &tdroid->body.pos, &tdroid->body.vel, 0x64);
        }
        pose_to_mtx34_scaled(&F5_PTR_GET(tdroid->inst, ModelInst)->mat, tdroid, tdroid->scale);
        Model_Draw(F5_PTR_LOAD(param, void), F5_PTR_GET(tdroid->inst, ModelInst), tdroid, tdroid->radius);
        break;
    }
    case MSG_HIT: {
        HitMsg *hit = (HitMsg *)param;
        if (ai_get_hp(F5_PTR_GET(tdroid->ai, void)) > 0) {
            weapon_hit_fx_spawn(hit);
            sndAddEmitter(0, &tdroid->body.pos, &tdroid->body.vel, 24.0f, 0.5f, 0, 0x29, 0x7D, 0x50);
            if (ai_get_faction(F5_PTR_GET(tdroid->ai, void)) == 1 && g_InFrontend == 0) {
                Speech_Stub(0x1F4);
            }
            if (ai_sub_hp(F5_PTR_GET(tdroid->ai, void), hit->damage) <= 0) {
                tdroid->state = 2;
                actor_list_remove(tdroid->objNode, obj);
                actor_list_remove(tdroid->targetNode, obj);
                actor_list_remove(tdroid->sideNode, obj);
                if (tdroid->radarNode != 0xFFFF) {
                    actor_list_remove(tdroid->radarNode, obj);
                }
                actor_list_add(g_ObjListMisc, obj);
                Actor_ApplyFlags(F5_PTR_GET(tdroid->actor, TankDroidActor)->destroyed[2], F5_PTR_GET(tdroid->actor, TankDroidActor)->destroyed[3], F5_PTR_GET(tdroid->actor, TankDroidActor)->destroyed[0],
                              F5_PTR_GET(tdroid->actor, TankDroidActor)->destroyed[1], F5_PTR_GET(tdroid->actor, TankDroidActor)->destroyed[4], F5_PTR_GET(tdroid->actor, TankDroidActor)->destroyed[5]);
                Ai_CountMode1(obj);
                ai_clear_target(F5_PTR_GET(tdroid->ai, void));
                actor_entry_mark_dead(obj);
                if (tdroid->turnSoundOn == 1) {
                    tdroid->turnSoundOn = 0;
                    _sndRemoveEmitter(&tdroid->turnSound);
                }
                if (tdroid->treadSoundOn == 1) {
                    tdroid->treadSoundOn = 0;
                    _sndRemoveEmitter(&tdroid->treadSound);
                }
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    case MSG_NOTE: {
        NoteMsg *note = (NoteMsg *)param;
        switch (note->kind) {
        case NOTE_PATH_WAIT:
            ai_path_set_trail_params(F5_PTR_GET(tdroid->ai, void), note->val.f, note->waitFlag, note->waitFlagValue, note->waitCounter, note->waitCount);
            break;
        case NOTE_CLIP_SPEED:
            break;
        case NOTE_WALK:
            break;
        case NOTE_SIDE:
            if (ai_get_hp(F5_PTR_GET(tdroid->ai, void)) > 0) {
                actor_list_remove(tdroid->targetNode, obj);
                tdroid->targetNode = actor_list_add(g_ObjListIds[(note->val.i == 1) ? (0x2E / 2) : (0x2C / 2)], obj);
                actor_list_remove(tdroid->sideNode, obj);
                tdroid->sideNode = actor_list_add(g_ObjListIds[(note->val.i == 1) ? (0xE / 2) : (0x12 / 2)], obj);
                if (tdroid->radarNode != 0xFFFF) {
                    actor_list_remove(tdroid->radarNode, obj);
                    if (F5_PTR_GET(tdroid->actor, TankDroidActor)->in_radar != 0) {
                        tdroid->radarNode = actor_list_add(g_ObjListIds[(note->val.i == 1) ? (0x1A / 2) : (0x18 / 2)], obj);
                    }
                }
                Ai_SetMode(F5_PTR_GET(tdroid->ai, void), note->val.i);
            }
            break;
        default:
            break;
        }
        break;
    }
    case MSG_FORWARD_HIT:
        Ai_ForwardHit(obj, param);
        break;
    default:
        break;
    }
    return 1;
}

void TankDroid_AimGunCallback0(TankDroidGunWrap *wrap, s32 subStep) {
    TankDroid_AimGun(wrap, subStep, 0);
}

void TankDroid_AimGunCallback1(TankDroidGunWrap *wrap, s32 subStep) {
    TankDroid_AimGun(wrap, subStep, 1);
}
