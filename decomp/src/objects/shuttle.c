/* Merged Pure-C TU: ovl0/objects/shuttle (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

enum ShuttleKind {
    SHUTTLE_KIND_IMPERIAL = 0,
    SHUTTLE_KIND_HEAVY    = 1,
    SHUTTLE_KIND_BOSS     = 2,
    SHUTTLE_KIND_RAPTOR   = 3
};

enum ShuttleState {
    SHUTTLE_STATE_IDLE     = 0,
    SHUTTLE_STATE_FLYING   = 1,
    SHUTTLE_STATE_FALLING  = 2,
    SHUTTLE_STATE_CRASHING = 3,
    SHUTTLE_STATE_DEAD     = 4
};

enum ShuttleDeathMode {
    SHUTTLE_DEATH_INSTANT    = 0,
    SHUTTLE_DEATH_TRAIL_FALL = 1,
    SHUTTLE_DEATH_ION_FALL   = 2
};

enum ShuttleTrailKind {
    SHUTTLE_TRAIL_DUST   = 0,
    SHUTTLE_TRAIL_DEBRIS = 1,
    SHUTTLE_TRAIL_SMOKE  = 2
};

typedef struct {
    u8 pad0[0x6C];
    u8 healthData[0x50];
    s32 side;
    u8 padC0[8];
    f32 coneDeg;
    f32 coneRange;
    f32 gunPeriod;
    f32 gunPause;
    f32 gunShots;
    f32 gunVariance;
    f32 bossGunVariance;
    u8 padE4[0xF0 - 0xE4];
    f32 secGunPeriod;
    f32 secGunPause;
    f32 secGunShots;
    f32 secGunVariance;
} Cfg;
typedef struct {
    u8 pad0[0x34];
    F5_PTR_CELL(Cfg) cfg;
    F5_PTR_CELL(void) ai;
    u8 pad3C[0x5C - 0x3C];
    s16 barrel;
    s16 state;
    u8 pad60[0xC5 - 0x60];
    u8 type;
} EnemyData;
typedef struct {
    u32 pad0;
    F5_PTR_CELL(EnemyData) data;
} GameObj;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    F5_PTR_CELL(void) model;
    F5_PTR_CELL(void) cfg;
    F5_PTR_CELL(void) ai;
    u8 pad3C[0x5C - 0x3C];
    s16 barrel;
    s16 pad5E;
    f32 wingAngle;
    u8 pad64[0xC5 - 0x64];
    u8 kind;
} ShuttleAimObj;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(ShuttleAimObj) obj;
} ShuttleAimWrap;
typedef struct {
    s16 kind;
    s16 targetId;
    f32 steerInterval;
    f32 maxActiveTime;
    f32 maxSpeed;
    f32 turnRate;
    s8 mode;
    u8 pad15[0x0B];
} Msg58;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjFrame;
typedef struct {
    u8 pad0[0x198];
    u16 obj_id;
} ObjAI;
typedef struct {
    Vec3f pos;
    u8 padC[0x2C];
    F5_PTR_CELL(ObjAI) ai;
    u8 pad3C[0x10];
    f32 radius;
    u8 pad50[0xE];
    s16 state;
    u8 pad60[0x10];
    Vec3f spin_axis;
    f32 spin_speed;
    u8 pad80[0xC5 - 0x80];
    u8 kind;
} ShipObj;
typedef struct {
    F5_PTR_CELL(void) view;
    s32 flags;
    s32 drawList;
} DrawArg;
typedef struct {
    f32 q[4];
} Quat;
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
    u16 flags;
    u8 padA[0x28 - 0xA];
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
    u16 baseType;
    u8 pad2[0xE];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    u8 zones[0x70 - 0x34];
    s32 destroyed[6];
    s32 removeWhenFar;
    s32 path_off;
    f32 splineSpeed;
    f32 liftDist;
    f32 liftRoll;
    f32 pathStart;
    s32 followFlag40;
    s32 followFlag80;
    s32 follow_a8;
    f32 follow_ac;
    s32 wingsOpen;
    s32 resetBlend;
    s32 pathFlag;
    s32 side;
    s32 in_radar;
    s32 targetMode;
    s32 targetMode2;
    u8 padCC[0xE8 - 0xCC];
    f32 shellRange[1];
    f32 shellCone[1];
} ShuttleActor;
typedef struct {
    u8 pad0[2];
    u8 noHealth;
} AppearObj;
typedef struct {
    F5_PTR_CELL(u8) name;
    F5_PTR_CELL(AppearObj) appearObj;
    F5_PTR_CELL(Vec3f) appearPos;
    F5_PTR_CELL(ShuttleActor) cloneParam;
} SpawnAltParams;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    u16 type;
    u16 damage;
    F5_PTR_CELL(Vec3f) pos;
} HitMsg;
typedef struct {
    union {
        s32 i;
        f32 f;
        F5_PTR_CELL(u8) str;
        struct {
            u16 sourceId;
            u16 damage;
        } hit;
    } u;
    union {
        s32 i;
        f32 f;
    } p1;
    union {
        f32 f;
        struct {
            u8 waitCounter;
            u8 waitFlag;
            u8 waitFlagValue;
        } w;
    } p2;
    u8 padC[0x18 - 0xC];
    u8 kind;
} NoteMsg;
typedef struct {
    ObjBody body;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(ShuttleActor) actor;
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(ModelNode) tnode_Wing1;
    F5_PTR_CELL(ModelNode) tnode_Wing2;
    F5_PTR_CELL(NodeInfo) wing1Info;
    F5_PTR_CELL(NodeInfo) wing2Info;
    f32 radius;
    f32 scale;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    u16 pad5C;
    s16 state;
    f32 wingAngle;
    f32 wingPhase;
    f32 wingRate;
    s32 farTicks;
    Vec3f tumbleAxis;
    f32 tumbleRate;
    s32 engine;
    u8 pad84[0xC4 - 0x84];
    u8 engineOn;
    u8 kind;
    u8 padC6[2];
    u8 glows;
} ShuttleVars;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(ShuttleVars) data;
    F5_PTR_CELL(ShuttleVars) frame;
    F5_PTR_CELL(ModelInst) inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} ShuttleGameObj;

extern s32 g_Difficulty;
extern s32 g_shuttle_gun_a_spread;
extern s32 g_shuttle_gun_b_spread;
extern s32 g_shuttle_gun_c_spread;
extern s32 g_shuttle_lod_dist;
extern u8 g_InFrontend;
extern s32 g_HeightCache;
extern u16 g_ObjListIds[];
extern u16 g_ObjListMisc;

extern s32 Ai_InitHealth(void *, void *, void *);
extern void ai_target_cone_init(void *, f32, f32, f32, f32);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern void ai_turn_toward_lead_target(void *, Mat3x4 *, f32, f32);
extern s32 ai_check_line_of_fire(void *, void *, void *, f32 *);
extern void ai_set_weapon_sub_delay(void *, f32, s32);
extern u16 ai_fire_projectile(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern s16 ai_get_target_id(void *);
extern f64 fabs(f64);
extern void c_memcpy(void *, void *, s32);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern u16 debris_trail_emitter_create(u16, void *, f32, f32, f32);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void Sfx_SpawnDebris(Vec3f *, Vec3f *, f32, f32, f32);
extern u16 smoke_trail_emitter_spawn(void *, u16, f32, f32, f32, f32);
extern f32 __cosf(f32);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern void hal_MtxIdentity(Mat3x4 *);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void matrix_scale_mul(Mat3x4 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat3x4 *, f32);
extern void rot_matrix_angle_neg_call(Mat3x4 *, f32);
extern void rot_matrix_angle_fill(Mat3x4 *, f32);
extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern void quat_to_matrix_convert_b(Mat3x4 *, f32 *);
extern u16 actor_list_add(u16, ShuttleGameObj *);
extern void actor_list_remove(u16, ShuttleGameObj *);
extern void actor_destroy(u16);
extern Vec3f *Obj_GetFrame(u16);
extern void *Actor_Find(u8 *);
extern s32 level_obj_in_despawn_range(ShuttleVars *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern ModelNode *hob_inst_find_node_by_name(ModelInst *, const char *, void *);
extern void pose_to_mtx34_scaled(Mat3x4 *, ShuttleVars *, f32);
extern void pose_set_euler(ShuttleVars *, f32, f32, f32);
extern void explosion_spawn_tiny(Vec3f *, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern s32 Sfx_AttachCraftGlows(void *, void *);
extern void model_flares_submit(u8 *, ModelInst *, void *);
extern void shockwave_spawn_flat(void *, void *, void *, f32, f32);
extern void Sfx_FreeGlows(u8 *, ModelInst *);
extern void Sfx_AnimateGlows(u8 *, ModelInst *, f32);
extern u16 Sfx_SpawnSmokePuff(void *, f32, f32);
extern void fx_predict_position(void *, void *, void *, f32);
extern void sndAddEmitterEx(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern s32 _sndRemoveEmitter(void *);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern s32 L3d_CheckZone(void *, f32, void *);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(void *);
extern void Speech_Stub(s32);
extern s32 Ai_ForwardHit(void *, void *);
extern s32 ai_acquire_target(void *, s32, s32, f32);
extern s32 ai_is_target_in_alt_cone(void *);
extern s32 Ai_TargetInCone(void *, f32, f32);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern s32 ai_get_hp(void *);
extern s32 ai_sub_hp(void *, s32);
extern F5_RET_ABI(s16, s32) ai_get_faction(void *);
extern void actor_entry_mark_dead(ShuttleGameObj *);
extern void ai_update_weapon(void *, f32, f32, s32);
extern void Ai_CountMode1(ShuttleGameObj *);
extern s32 AiMove_StartFollow(void *, const u8 *, f32, f32, s32);
extern s32 ai_path_attach_ex(void *, void *, f32, f32, f32, f32, f32);
extern void AiMove_Update(void *, f32);
extern s32 ai_path_set_trail_params(void *, f32, u8, u8, u8, s32);
extern void ai_path_update_flags(void *, s32, s32);
extern void ai_path_trigger_pitch_up(void *);
extern f32 ai_path_get_speed(void *);
extern void ai_path_apply_impulse(void *, void *);
extern s32 Ai_FindTargetNear(void *, f32, s32);
extern void Ai_SetMode(void *, s32);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 actor_send_msg(u16, u32, void *);
extern s16 Rand_Next(void);
extern void ion_spark_spawn(void *, f32);
extern void shockwave_spawn_raw(s32, void *, void *, f32, f32, f32);
extern u16 dust_cloud_emitter_spawn(void *, u16, f32, f32, f32, f32);
s32 Shuttle_AimGun_A(ShuttleAimWrap *wrap, s32 barrelStep);
s32 Shuttle_AimGun_B(ShuttleAimWrap *wrap, s32 barrelStep);
s32 Shuttle_AimGun_C(ShuttleAimWrap *wrap);

void Shuttle_OnAiReset(GameObj *obj) {
    EnemyData *s = F5_PTR_GET(obj->data, EnemyData);
    Cfg *cfg = F5_PTR_GET(s->cfg, Cfg);
    Cfg *dcfg;

    s->state = 0;
    s->barrel = 0;
    Ai_InitHealth(F5_PTR_GET(s->ai, void), cfg->healthData, cfg);
    Ai_SetMode(F5_PTR_GET(s->ai, void), F5_PTR_GET(s->cfg, Cfg)->side);

    switch (s->type) {
        case SHUTTLE_KIND_IMPERIAL:
            dcfg = F5_PTR(Cfg, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(cfg));
            ai_target_cone_init(F5_PTR_GET(s->ai, void), dcfg->coneDeg, dcfg->coneRange, dcfg->coneDeg, dcfg->coneRange);
            ai_set_weapon_slot(F5_PTR_GET(s->ai, void), cfg->gunPeriod, cfg->gunPause, cfg->gunShots, cfg->gunVariance, Shuttle_AimGun_A, 0, 10.0f, 15.0f, 0.0f);
            break;
        case SHUTTLE_KIND_HEAVY:
            dcfg = F5_PTR(Cfg, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(cfg));
            ai_target_cone_init(F5_PTR_GET(s->ai, void), dcfg->coneDeg, dcfg->coneRange, dcfg->coneDeg, dcfg->coneRange);
            ai_set_weapon_slot(F5_PTR_GET(s->ai, void), cfg->gunPeriod, cfg->gunPause, cfg->gunShots, cfg->gunVariance, Shuttle_AimGun_B, 0, 10.0f, 15.0f, 0.0f);
            break;
        case SHUTTLE_KIND_BOSS:
            dcfg = F5_PTR(Cfg, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(cfg));
            ai_target_cone_init(F5_PTR_GET(s->ai, void), dcfg->coneRange, dcfg->gunPeriod, dcfg->coneRange, dcfg->gunPeriod);
            ai_set_weapon_slot(F5_PTR_GET(s->ai, void), cfg->gunPause, cfg->gunShots, cfg->gunVariance, cfg->bossGunVariance, Shuttle_AimGun_B, 0, 10.0f, 15.0f, 0.0f);
            ai_set_weapon_slot(F5_PTR_GET(s->ai, void), cfg->secGunPeriod, cfg->secGunPause, cfg->secGunShots, cfg->secGunVariance, Shuttle_AimGun_C, 1, 5.0f, 50.0f, 0.0f);
            break;
    }
}

s32 Shuttle_AimGun_A(ShuttleAimWrap *wrap, s32 barrelStep) {
    Mat3x4 mat;
    f32 spd;
    ShuttleAimObj *obj = F5_PTR_GET(wrap->obj, ShuttleAimObj);
    f32 val;

    if (obj->wingAngle < 90.0f) {
        return 0;
    }
    if (obj->barrel == 0) {
        if (barrelStep == 0) {
            hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a_c", 0, &mat, 0, 0);
            ai_set_weapon_sub_delay(F5_PTR_GET(obj->ai, void), 1.0f / 6.0f, 0);
        } else {
            hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a_c", 1, &mat, 0, 0);
            obj->barrel ^= 1;
        }
    } else {
        if (barrelStep == 0) {
            hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "b_d", 0, &mat, 0, 0);
            ai_set_weapon_sub_delay(F5_PTR_GET(obj->ai, void), 1.0f / 6.0f, 0);
        } else {
            hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "b_d", 1, &mat, 0, 0);
            obj->barrel ^= 1;
        }
    }
    val = *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(obj->cfg, void)) + 0xE0);
    if (val != 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(obj->ai, void), &mat, 10.0f, val);
    }
    if ((u8)ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat, NULL, &spd) == 1) {
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 2, &mat, &g_shuttle_gun_a_spread, 1, 10.0f, spd);
        sndAddEmitter(NULL, obj, obj->vel, 18.0f, 0.3f, 0, 0x47, 0x6E, 0x28);
        return 0;
    }
    return 0;
}

s32 Shuttle_AimGun_B(ShuttleAimWrap *wrap, s32 barrelStep) {
    Mat3x4 mat;
    f32 spd;
    ShuttleAimObj *obj = F5_PTR_GET(wrap->obj, ShuttleAimObj);
    f32 val;

    if (obj->wingAngle < 70.0f) {
        return 0;
    }
    if (obj->barrel == 0) {
        if (barrelStep == 0) {
            hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a_b", 0, &mat, 0, 0);
            ai_set_weapon_sub_delay(F5_PTR_GET(obj->ai, void), 1.0f / 6.0f, 0);
        } else {
            hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a_b", 1, &mat, 0, 0);
            obj->barrel ^= 1;
        }
    } else {
        if (barrelStep == 0) {
            hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "c_d", 0, &mat, 0, 0);
            ai_set_weapon_sub_delay(F5_PTR_GET(obj->ai, void), 1.0f / 6.0f, 0);
        } else {
            hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "c_d", 1, &mat, 0, 0);
            obj->barrel ^= 1;
        }
    }
    if (obj->kind == 1) {
        val = *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(obj->cfg, void)) + 0xE0);
    } else {
        val = *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(obj->cfg, void)) + 0x100);
    }
    if (val != 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(obj->ai, void), &mat, 10.0f, val);
    }
    if ((u8)ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat, NULL, &spd) == 1) {
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 2, &mat, &g_shuttle_gun_b_spread, 1, 10.0f, spd);
        sndAddEmitter(NULL, obj, obj->vel, 18.0f, 0.3f, 0, 0x47, 0x6E, 0x28);
        return 0;
    }
    return 0;
}

s32 Shuttle_AimGun_C(ShuttleAimWrap *wrap) {
    Mat3x4 mat;
    Msg58 msg;
    f32 spd;
    ShuttleAimObj *obj = F5_PTR_GET(wrap->obj, ShuttleAimObj);
    f32 val;
    u16 id;

    if (obj->wingAngle < 70.0f) {
        return 0;
    }
    hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "scnd", obj->barrel, &mat, 0, 0);
    obj->barrel ^= 1;
    val = *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(obj->cfg, void)) + 0x100);
    if (val != 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(obj->ai, void), &mat, 5.0f, val);
    }
    if ((u8)ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat, (void *)1, &spd) == 1) {
        id = ai_fire_projectile(F5_PTR_GET(obj->ai, void), 11, &mat, &g_shuttle_gun_c_spread, 0, 5.0f, spd);
        msg.kind = 0;
        msg.steerInterval = 0.0f;
        msg.maxActiveTime = 0.0f;
        msg.maxSpeed = 0.0f;
        msg.mode = 1;
        msg.turnRate = -1.0f;
        msg.targetId = ai_get_target_id(F5_PTR_GET(obj->ai, void));
        actor_send_msg(id, 10, &msg);
        sndAddEmitter(NULL, obj, obj->vel, 18.0f, 0.3f, 0, 0x2F, 0x78, 0x50);
    }
    return 0;
}

void Shuttle_SpawnEffects(ShipObj *ship, s32 sourceId, s32 shooterId, s32 hitType) {
    Vec3f v;
    Vec3f p;
    ObjFrame frame;
    s32 mode = 0;

    if (hitType == 0xC) {
        mode = 2;
    }
    switch (mode) {
    case SHUTTLE_DEATH_INSTANT:
        ion_spark_spawn(ship, ship->radius * 4.0f);
        ship->state = 4;
        c_memcpy(&frame, ship, 0x30);
        if (ship->kind == 0) {
            frame.vel.x = ship->radius;
            frame.vel.y = ship->radius;
            frame.vel.z = ship->radius;
        } else {
            frame.vel.x = ship->radius * 0.6f;
            frame.vel.y = ship->radius * 0.6f;
            frame.vel.z = ship->radius * 0.6f;
        }
        shockwave_spawn_raw(2, &frame, 0, ship->radius * 0.8f, ship->radius * 1.2f, 0.5f);
        dust_cloud_emitter_spawn(ship, 0xFFFF, 1.0f, 0.7f, 1.2f, 0.5f);
        {
            s32 count = ((s16)Rand_Next() % 5) + 5;
            for (mode = 0; mode < count; mode++) {
                f32 a;
                f32 b;
                f32 c;
                random_cone_dir(&p, &v, ship->radius * 0.5f, 0x87, 0, 0);
                p.x += ship->pos.x;
                p.y += ship->pos.y;
                p.z += ship->pos.z;
                vec3_scale_random_range(&v, 3.0f, 4.0f);
                a = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.03125f * 5.0f)) + 40.0);
                b = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 128.0f)) + 1.0);
                c = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 213.33333f)) + (f64)0.3f);
                Sfx_SpawnDebris(&p, &v, a, b, c);
            }
        }
        break;
    case SHUTTLE_DEATH_TRAIL_FALL:
        ship->state = SHUTTLE_STATE_FALLING;
        switch ((s16)Rand_Next() % 3) {
        case SHUTTLE_TRAIL_DUST:
            dust_cloud_emitter_spawn(ship, F5_PTR_GET(ship->ai, ObjAI)->obj_id, 2.0f, 0.7f, 1.2f, 1.5f);
            break;
        case SHUTTLE_TRAIL_DEBRIS:
            debris_trail_emitter_create(F5_PTR_GET(ship->ai, ObjAI)->obj_id, ship, 0.6f, 20.0f, 3.0f);
            break;
        case SHUTTLE_TRAIL_SMOKE:
            smoke_trail_emitter_spawn(ship, F5_PTR_GET(ship->ai, ObjAI)->obj_id, 1.0f, 0.5f, 0, 5.0f);
            break;
        }
        break;
    case SHUTTLE_DEATH_ION_FALL:
    default:
        ship->state = SHUTTLE_STATE_FALLING;
        break;
    }
    do {
        ship->spin_axis.x = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
        ship->spin_axis.y = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
        ship->spin_axis.z = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
    } while (vec3_length(&ship->spin_axis) == 0.0f);
    hal_VecNormalize(&ship->spin_axis);
    ship->spin_speed = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.0625f)) + 4.0);
}

static __inline__ void update_wings(ShuttleVars *shuttle, f32 dt) {
    if (shuttle->wingRate > 0.0f) {
        shuttle->wingPhase += shuttle->wingRate * dt;
        if (shuttle->wingPhase > 1.0f) {
            shuttle->wingPhase = 1.0f;
            shuttle->wingRate = 0.0f;
        }
        shuttle->wingAngle = (1.0f - (__cosf(shuttle->wingPhase * 3.1415927f) + 1.0f) * 0.5f) * 110.0f;
    } else if (shuttle->wingRate < 0.0f) {
        shuttle->wingPhase += shuttle->wingRate * dt;
        if (shuttle->wingPhase < 0.0f) {
            shuttle->wingPhase = 0.0f;
            shuttle->wingRate = 0.0f;
        }
        shuttle->wingAngle = (1.0f - (__cosf(shuttle->wingPhase * 3.1415927f) + 1.0f) * 0.5f) * 110.0f;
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

s32 Shuttle_Handler(ShuttleGameObj *obj, u16 msg, void *param) {
    ShuttleVars *shuttle = F5_PTR_GET(obj->data, ShuttleVars);
    union {
        Quat q;
        Vec3f v;
    } u28;
    union {
        Vec3f v;
        HitMsg hit;
    } u38;
    ObjBody frame;

    switch (msg) {
    case MSG_CREATE:
    case MSG_CREATE_ALT: {
        ShuttleActor *a = (ShuttleActor *)param;
        SpawnAltParams *alt = (SpawnAltParams *)param;
        u8 *pathName;
        u32 kind = 0;
        f32 inv;

        if ((obj->flags & 0x20) == 0) {
            F5_PTR_SET(shuttle->actor, ShuttleActor, a);
            shuttle->body.pos.x = a->pos.x;
            shuttle->body.pos.y = a->pos.y;
            shuttle->body.pos.z = a->pos.z;
            pathName = F5_PTR(u8, (u32)a->path_off + F5_PTR_ADDR(a));
        } else {
            a = F5_PTR_GET(alt->cloneParam, ShuttleActor);
            F5_PTR_SET(shuttle->actor, ShuttleActor, a);
            if (F5_PTR_GET(alt->appearObj, AppearObj)->noHealth == 3) {
                shuttle->body.pos = *F5_PTR_GET(alt->appearPos, Vec3f);
                pathName = F5_PTR_GET(alt->name, u8);
            } else {
                shuttle->body.pos.x = 0.0f;
                shuttle->body.pos.y = 0.0f;
                shuttle->body.pos.z = 0.0f;
                pathName = (u8 *)"-";
            }
        }
        switch (a->baseType) {
        case ACTORTYPE_SHUTTLE:
            kind = SHUTTLE_KIND_IMPERIAL;
            F5_PTR_SET(shuttle->inst, ModelInst, hob_inst_create("imp_shuttle"));
            break;
        case ACTORTYPE_HEAVY_SHUTTLE:
            kind = SHUTTLE_KIND_HEAVY;
            F5_PTR_SET(shuttle->inst, ModelInst, hob_inst_create("v_hls_hi"));
            break;
        case ACTORTYPE_BOSS_SHUTTLE:
            kind = SHUTTLE_KIND_BOSS;
            F5_PTR_SET(shuttle->inst, ModelInst, hob_inst_create("mshuttle"));
            break;
        case ACTORTYPE_RAPTOR:
            kind = SHUTTLE_KIND_RAPTOR;
            F5_PTR_SET(shuttle->inst, ModelInst, hob_inst_create("raptor"));
            break;
        default:
            break;
        }
        F5_PTR_GET(shuttle->inst, ModelInst)->flags |= 0x40;
        F5_PTR_SET(F5_PTR_GET(shuttle->inst, ModelInst)->lodDist, void, &g_shuttle_lod_dist);
        shuttle->kind = kind;
        pose_set_euler(shuttle, a->rot.x, a->rot.y, a->rot.z);
        shuttle->body.vel.x = shuttle->body.vel.y = shuttle->body.vel.z = 0.0001f;
        inv = 1.0f / F5_PTR_GET(F5_PTR_GET(shuttle->inst, ModelInst)->def, ModelDef)->radius;
        shuttle->scale = inv * a->scale.x;
        hal_MtxSetScale(&F5_PTR_GET(shuttle->inst, ModelInst)->mat, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        sincos_rotate_buffer_scaled(&F5_PTR_GET(shuttle->inst, ModelInst)->mat, a->rot.x);
        rot_matrix_angle_neg_call(&F5_PTR_GET(shuttle->inst, ModelInst)->mat, a->rot.y);
        rot_matrix_angle_fill(&F5_PTR_GET(shuttle->inst, ModelInst)->mat, a->rot.z);
        vec3_add_inplace(&F5_PTR_GET(shuttle->inst, ModelInst)->mat, shuttle->body.pos.x, shuttle->body.pos.y, shuttle->body.pos.z);
        if (shuttle->kind != 3) {
            F5_PTR_SET(shuttle->tnode_Wing1, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(shuttle->inst, ModelInst), "wngrot_a", &shuttle->wing1Info));
            F5_PTR_SET(shuttle->tnode_Wing2, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(shuttle->inst, ModelInst), "wngrot_b", &shuttle->wing2Info));
        }
        F5_PTR_SET(obj->frame, ShuttleVars, shuttle);
        F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(shuttle->inst, ModelInst));
        shuttle->objNode = actor_list_add(g_ObjListIds[0x1C / 2], obj);
        shuttle->targetNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x32 / 2) : (0x30 / 2)], obj);
        shuttle->sideNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0xA / 2) : 0], obj);
        if (a->in_radar != 0) {
            shuttle->radarNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x1A / 2) : (0x18 / 2)], obj);
        } else {
            shuttle->radarNode = 0xFFFF;
        }
        shuttle->radius = F5_PTR_GET(F5_PTR_GET(shuttle->inst, ModelInst)->def, ModelDef)->sphereScale * F5_PTR_GET(shuttle->actor, ShuttleActor)->scale.x;
        actor_ai_create(&shuttle->ai, 0, obj, Shuttle_OnAiReset, (msg != 1) ? (void *)alt : NULL);
        if (pathName[0] == '+') {
            u16 flags = 0;
            AiMove_StartFollow(F5_PTR_GET(shuttle->ai, void), pathName + 1, F5_PTR_GET(shuttle->actor, ShuttleActor)->splineSpeed,
                               F5_PTR_GET(shuttle->actor, ShuttleActor)->follow_ac, F5_PTR_GET(shuttle->actor, ShuttleActor)->follow_a8);
            if (F5_PTR_GET(shuttle->actor, ShuttleActor)->followFlag40 != 0) {
                flags |= 0x40;
            }
            if (F5_PTR_GET(shuttle->actor, ShuttleActor)->followFlag80 != 0) {
                flags |= 0x80;
            }
            ai_path_update_flags(F5_PTR_GET(shuttle->ai, void), flags, (u16)~flags);
        } else if (pathName[0] != '-') {
            ai_path_attach_ex(F5_PTR_GET(shuttle->ai, void), Actor_Find(pathName), F5_PTR_GET(shuttle->actor, ShuttleActor)->splineSpeed,
                               F5_PTR_GET(shuttle->actor, ShuttleActor)->pathStart, F5_PTR_GET(shuttle->actor, ShuttleActor)->liftDist, F5_PTR_GET(shuttle->actor, ShuttleActor)->liftRoll, 0.5f);
            shuttle->state = 1;
            ai_path_update_flags(F5_PTR_GET(shuttle->ai, void), (F5_PTR_GET(shuttle->actor, ShuttleActor)->pathFlag != 0) ? 0xA : 2, 0);
            if (a->resetBlend != 0) {
                ai_path_trigger_pitch_up(F5_PTR_GET(shuttle->ai, void));
            }
        }
        shuttle->farTicks = 0;
        if (a->wingsOpen == 0) {
            shuttle->wingAngle = 0.0f;
            shuttle->wingPhase = 0.0f;
        } else {
            shuttle->wingAngle = 110.0f;
            if (((u32)shuttle << 1) & 1U) {
                shuttle->farTicks = 0;
            }
            shuttle->wingPhase = 1.0f;
        }
        shuttle->wingRate = 0.0f;
        if (shuttle->kind != 3) {
            shuttle->engineOn = 1;
            sndAddEmitterEx(&shuttle->engine, &shuttle->body.pos, &shuttle->body.vel, 14.0f, 0.4f, 0xF, 0x38, 1, 0x78, 0x28);
        } else {
            shuttle->engineOn = 1;
            sndAddEmitterEx(&shuttle->engine, &shuttle->body.pos, &shuttle->body.vel, 18.0f, 0.6f, 0xF, 0x52, 1, 0x7F, 0x28);
        }
        Sfx_AttachCraftGlows(&shuttle->glows, F5_PTR_GET(shuttle->inst, ModelInst));
        if ((kind << 1) & 1U) {
            shuttle->farTicks = 0;
        }
        break;
    }
    case MSG_DESTROY:
        if (shuttle->engineOn == 1) {
            _sndRemoveEmitter(&shuttle->engine);
        }
        Ai_OnDestroyed(F5_PTR_GET(shuttle->ai, void), ai_get_hp(F5_PTR_GET(shuttle->ai, void)) <= 0, F5_PTR_GET(shuttle->actor, ShuttleActor), 0, F5_PTR_GET(shuttle->actor, ShuttleActor)->destroyed);
        actor_ai_destroy(&shuttle->ai);
        Sfx_FreeGlows(&shuttle->glows, F5_PTR_GET(shuttle->inst, ModelInst));
        hob_inst_destroy(F5_PTR_GET(shuttle->inst, ModelInst));
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)param;
        L3d_CheckZone(shuttle, dt, F5_PTR_GET(shuttle->actor, ShuttleActor)->zones);
        switch (shuttle->state) {
        case SHUTTLE_STATE_IDLE:
            update_wings(shuttle, dt);
            break;
        case SHUTTLE_STATE_FLYING:
            AiMove_Update(F5_PTR_GET(shuttle->ai, void), dt);
            update_wings(shuttle, dt);
            switch (shuttle->kind) {
            case SHUTTLE_KIND_IMPERIAL:
            case SHUTTLE_KIND_HEAVY:
                ai_acquire_target(F5_PTR_GET(shuttle->ai, void), F5_PTR_GET(shuttle->actor, ShuttleActor)->targetMode, 6, dt);
                if ((u8)ai_is_target_in_alt_cone(F5_PTR_GET(shuttle->ai, void)) == 1) {
                    ai_update_weapon(F5_PTR_GET(shuttle->ai, void), dt, 0.0f, 0);
                }
                break;
            case SHUTTLE_KIND_BOSS: {
                ShuttleActor *a = F5_PTR_GET(shuttle->actor, ShuttleActor);
                ai_acquire_target(F5_PTR_GET(shuttle->ai, void), a->targetMode, a->targetMode2, dt);
                if ((u8)ai_is_target_in_alt_cone(F5_PTR_GET(shuttle->ai, void)) == 1) {
                    ai_update_weapon(F5_PTR_GET(shuttle->ai, void), dt, 0.0f, 0);
                }
                if ((u8)Ai_TargetInCone(F5_PTR_GET(shuttle->ai, void),
                                       *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(a) + 0xEC),
                                       *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(a) + 0xE8)) == 1) {
                    ai_update_weapon(F5_PTR_GET(shuttle->ai, void), dt, 0.0f, 1);
                }
                break;
            }
            default:
                break;
            }
            break;
        case SHUTTLE_STATE_FALLING:
            if (shuttle->state == 2) {
                f32 gy;
                shuttle->body.pos.x += shuttle->body.vel.x * dt;
                shuttle->body.pos.y += shuttle->body.vel.y * dt;
                shuttle->body.pos.z += shuttle->body.vel.z * dt;
                if ((u8)Ai_FindTargetNear(F5_PTR_GET(shuttle->ai, void), dt, 0x64) == 1) {
                    shuttle->state = 3;
                }
                shuttle->body.vel.y += dt * 2.2f;
                gy = World_GetHeight(shuttle->body.pos.x, shuttle->body.pos.z, &g_HeightCache, 0);
                if (gy < shuttle->body.pos.y) {
                    shuttle->body.pos.y = gy;
                    shuttle->state = 3;
                }
                quat_from_unit_axis_angle(&u28.q, &shuttle->tumbleAxis, -shuttle->tumbleRate);
                quat_rotate_vector(&u28.q, &shuttle->body.fwd, &u38.v);
                shuttle->body.fwd = u38.v;
#ifdef PC_PORT
                /* On N64 GCC 2.8.1, u38 sits 16 bytes below frame on the stack;
                 * avoid stack-layout-dependent pointer arithmetic on PC hosts. */
                quat_rotate_vector(&u28.q, &shuttle->body.up, &u38.v);
#else
                quat_rotate_vector(&u28.q, &shuttle->body.up, (Vec3f *)((u8 *)&frame - (16U | (((u32)shuttle << 1) & 1U))));
#endif
                shuttle->body.up = u38.v;
            }
            break;
        case SHUTTLE_STATE_CRASHING: {
            s32 count = (s16)(Rand_Next() % 5) + 5;
            s32 i;
            for (i = 0; i < count; i++) {
                f32 spin;
                f32 life;
                f32 scale;
                random_cone_dir(&u28.v, &u38.v, shuttle->radius * 0.5f, 0x5A, 0, 0);
                u28.v.x += shuttle->body.pos.x;
                u28.v.y += shuttle->body.pos.y;
                u28.v.z += shuttle->body.pos.z;
                vec3_scale_random_range(&u38.v, 3.0f, 4.0f);
                spin = (f32)(fabs((f64)((((f32)(Rand_Next() & 0x7F) - 64.0f) / 32.0f) * 5.0f)) + 40.0);
                life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 128.0f)) + 1.0);
                scale = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 213.33333f)) + 0.3f);
                Sfx_SpawnDebris(&u28.v, &u38.v, spin, life, scale);
            }
            dust_cloud_emitter_spawn(&shuttle->body.pos, 0xFFFF, 2.0f, 1.5f, 1.2f, 0.8f);
            shockwave_spawn_flat(&shuttle->body.pos, 0, 0, 2.5f, 1.0f);
            c_memcpy(&frame, &shuttle->body, 0x30);
            if (shuttle->kind == 0) {
                frame.vel.x = shuttle->radius;
                frame.vel.y = shuttle->radius;
                frame.vel.z = shuttle->radius;
            } else {
                frame.vel.x = shuttle->radius * 0.6f;
                frame.vel.y = shuttle->radius * 0.6f;
                frame.vel.z = shuttle->radius * 0.6f;
            }
            shockwave_spawn_raw(2, &frame, 0, shuttle->radius * 0.8f, shuttle->radius * 1.2f, 0.5f);
            ion_spark_spawn(&shuttle->body.pos, shuttle->radius * 4.0f);
            if (shuttle->kind != 3) {
                sndAddEmitter(0, &shuttle->body.pos, &shuttle->body.vel, 24.0f, 0.3f, 0, 0x21, 0x7D, 0x50);
            } else {
                sndAddEmitter(0, &shuttle->body.pos, &shuttle->body.vel, 24.0f, 0.8f, 0, 0x21, 0x7F, 0x50);
            }
            actor_destroy(obj->id);
            return 1;
        }
        case SHUTTLE_STATE_DEAD:
            actor_destroy(obj->id);
            return 1;
        default:
            break;
        }
        if (F5_PTR_GET(shuttle->actor, ShuttleActor)->removeWhenFar == 0 || level_obj_in_despawn_range(shuttle) != 0) {
            shuttle->farTicks = 0;
        } else {
            shuttle->farTicks++;
            if (shuttle->farTicks > 0x14) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        actor_ai_despawn_if_flagged(F5_PTR_GET(shuttle->ai, void));
        if (shuttle->glows != 0xFF) {
            Sfx_AnimateGlows(&shuttle->glows, F5_PTR_GET(shuttle->inst, ModelInst), *(f32 *)param);
        }
        break;
    }
    case MSG_DRAW: {
        DrawArg *args = (DrawArg *)param;
        if (shuttle->kind != 3) {
            Mat3x4 *m = &F5_PTR_GET(shuttle->tnode_Wing1, ModelNode)->mat;
            NodeInfo *info = F5_PTR_GET(shuttle->wing1Info, NodeInfo);
            node_mtx_begin(m, info);
            rot_matrix_angle_fill(m, shuttle->wingAngle);
            node_mtx_end(m, info);

            m = &F5_PTR_GET(shuttle->tnode_Wing2, ModelNode)->mat;
            info = F5_PTR_GET(shuttle->wing2Info, NodeInfo);
            node_mtx_begin(m, info);
            rot_matrix_angle_fill(m, -shuttle->wingAngle);
            node_mtx_end(m, info);
        }
        pose_to_mtx34_scaled(&F5_PTR_GET(shuttle->inst, ModelInst)->mat, shuttle, shuttle->scale);
        if (Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(shuttle->inst, ModelInst), shuttle, shuttle->radius) != 0 && shuttle->glows != 0xFF) {
            model_flares_submit(&shuttle->glows, F5_PTR_GET(shuttle->inst, ModelInst), args);
        }
        if (shuttle->engineOn == 1) {
            sndUpdateEmitter(&shuttle->engine, &shuttle->body.pos, &shuttle->body.vel, 0x6E);
        }
        break;
    }
    case MSG_CONTACT: {
        u16 *who = (u16 *)param;
        if (*who != 0xFFFF) {
            Vec3f *other = Obj_GetFrame(*who);
            f32 len;
            u28.v.x = shuttle->body.pos.x - other->x;
            u28.v.y = shuttle->body.pos.y - other->y;
            u28.v.z = shuttle->body.pos.z - other->z;
            len = vec3_length(&u28.v);
            if (len > 0.0f) {
                u28.v.x = (u28.v.x / len) * 0.2f;
                u28.v.y = (u28.v.y / len) * 0.2f;
                u28.v.z = (u28.v.z / len) * 0.2f;
                ai_path_apply_impulse(F5_PTR_GET(shuttle->ai, void), &u28.v);
            }
        }
        break;
    }
    case MSG_HIT: {
        HitMsg *hit = (HitMsg *)param;
        if (ai_get_hp(F5_PTR_GET(shuttle->ai, void)) > 0) {
            if (F5_PTR_GET(hit->pos, Vec3f) != NULL) {
                fx_predict_position(F5_PTR_GET(hit->pos, Vec3f), 0, &u28.v, 0.2f);
                if (hit->type != 0xC) {
                    Sfx_SpawnSmokePuff(&u28.v, 0.05f, 0.2f);
                    ion_spark_spawn(&u28.v, 0.2f);
                } else {
                    explosion_spawn_tiny(&u28.v, 0.4f);
                }
            }
            if (shuttle->kind != 3) {
                sndAddEmitter(0, &shuttle->body.pos, &shuttle->body.vel, 18.0f, 0.1f, 0, 0x4E, 0x78, 0x50);
            } else {
                sndAddEmitter(0, &shuttle->body.pos, &shuttle->body.vel, 20.0f, 0.3f, 0, 0x4E, 0x78, 0x50);
            }
            if (ai_get_faction(F5_PTR_GET(shuttle->ai, void)) == 1 && g_InFrontend == 0) {
                Speech_Stub(0x1F4);
            }
            if (ai_sub_hp(F5_PTR_GET(shuttle->ai, void), hit->damage) <= 0) {
                Shuttle_SpawnEffects(shuttle, hit->sourceId, hit->shooterId, hit->type);
                actor_list_remove(shuttle->objNode, obj);
                actor_list_remove(shuttle->targetNode, obj);
                actor_list_remove(shuttle->sideNode, obj);
                if (shuttle->radarNode != 0xFFFF) {
                    actor_list_remove(shuttle->radarNode, obj);
                }
                actor_list_add(g_ObjListMisc, obj);
                Actor_ApplyFlags(F5_PTR_GET(shuttle->actor, ShuttleActor)->destroyed[2], F5_PTR_GET(shuttle->actor, ShuttleActor)->destroyed[3], F5_PTR_GET(shuttle->actor, ShuttleActor)->destroyed[0],
                              F5_PTR_GET(shuttle->actor, ShuttleActor)->destroyed[1], F5_PTR_GET(shuttle->actor, ShuttleActor)->destroyed[4], F5_PTR_GET(shuttle->actor, ShuttleActor)->destroyed[5]);
                Ai_CountMode1(obj);
                actor_entry_mark_dead(obj);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    case MSG_NOTE: {
        NoteMsg *ev = (NoteMsg *)param;
        switch (ev->kind) {
        case NOTE_USER:
            if (ev->u.i == 1) {
                if ((s32)ev->p1.f == 0) {
                    shuttle->wingRate = -1.0f / ev->p2.f;
                    if (shuttle->kind != 3) {
                        sndAddEmitter(0, &shuttle->body.pos, &shuttle->body.vel, 10.0f, 0.1f, 0, 0x4F, 0x78, 0x28);
                    }
                } else {
                    shuttle->wingRate = 1.0f / ev->p2.f;
                    if (shuttle->kind != 3) {
                        sndAddEmitter(0, &shuttle->body.pos, &shuttle->body.vel, 10.0f, 0.1f, 0, 0x4F, 0x78, 0x28);
                    }
                }
            }
            break;
        case NOTE_PATH_WAIT:
            ai_path_set_trail_params(F5_PTR_GET(shuttle->ai, void), ev->u.f, ev->p2.w.waitFlag, ev->p2.w.waitFlagValue, ev->p2.w.waitCounter, ev->p1.i);
            break;
        case NOTE_RELAY_HIT:
            if (shuttle->kind != 2) {
                u38.hit.sourceId = ev->u.hit.sourceId;
                u38.hit.shooterId = 0xFFFF;
                u38.hit.type = 7;
                u38.hit.damage = ev->u.hit.damage;
                F5_PTR_SET(u38.hit.pos, Vec3f, NULL);
                actor_send_msg(obj->id, 5, &u38.hit);
            }
            break;
        case NOTE_FOLLOW: {
            u8 *name = F5_PTR_GET(ev->u.str, u8);
            if (name[0] == '+') {
                u16 flags = 0;
                AiMove_StartFollow(F5_PTR_GET(shuttle->ai, void), name + 1, ai_path_get_speed(F5_PTR_GET(shuttle->ai, void)),
                                   F5_PTR_GET(shuttle->actor, ShuttleActor)->follow_ac, F5_PTR_GET(shuttle->actor, ShuttleActor)->follow_a8);
                if (F5_PTR_GET(shuttle->actor, ShuttleActor)->followFlag40 != 0) {
                    flags |= 0x40;
                }
                if (F5_PTR_GET(shuttle->actor, ShuttleActor)->followFlag80 != 0) {
                    flags |= 0x80;
                }
                ai_path_update_flags(F5_PTR_GET(shuttle->ai, void), flags, (u16)~flags);
            }
            break;
        }
        case NOTE_SIDE:
            if (ai_get_hp(F5_PTR_GET(shuttle->ai, void)) > 0) {
                actor_list_remove(shuttle->targetNode, obj);
                shuttle->targetNode = actor_list_add(g_ObjListIds[(ev->u.i == 1) ? (0x2E / 2) : (0x2C / 2)], obj);
                actor_list_remove(shuttle->sideNode, obj);
                shuttle->sideNode = actor_list_add(g_ObjListIds[(ev->u.i == 1) ? (0xE / 2) : (0x12 / 2)], obj);
                if (shuttle->radarNode != 0xFFFF) {
                    actor_list_remove(shuttle->radarNode, obj);
                    if (F5_PTR_GET(shuttle->actor, ShuttleActor)->in_radar != 0) {
                        shuttle->radarNode = actor_list_add(g_ObjListIds[(ev->u.i == 1) ? (0x1A / 2) : (0x18 / 2)], obj);
                    }
                }
                Ai_SetMode(F5_PTR_GET(shuttle->ai, void), ev->u.i);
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
