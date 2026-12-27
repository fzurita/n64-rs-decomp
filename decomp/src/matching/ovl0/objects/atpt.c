/* Merged Pure-C TU: ovl0/objects/atpt (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

enum AtptState {
    ATPT_STATE_IDLE      = 0,
    ATPT_STATE_ACTIVE    = 1,
    ATPT_STATE_EXPLODING = 2,
    ATPT_STATE_DEAD      = 3
};

enum AtptClip {
    ATPT_CLIP_WALK  = 0,
    ATPT_CLIP_START = 1,
    ATPT_CLIP_STOP  = 2
};

enum AtptAnimRequest {
    ATPT_REQ_NONE  = 0,
    ATPT_REQ_STOP  = 1,
    ATPT_REQ_START = 2,
    ATPT_REQ_WALK  = 3
};

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
typedef struct {
    f32 m[12];
} Mat34;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
} ObjBody;
typedef struct {
    u8 data[0x30];
} GunLocatorFrame;
typedef struct {
    s16 kind;
    s16 leader;
    u8 pad4[8];
    f32 speed;
    f32 shotTurn;
    u8 pad14[0xC];
} PtShotInit;
typedef struct {
    u8 pad0[0x34];
    f32 radius;
    u8 pad38[0xC];
    f32 sphereScale;
} ModelDef;
typedef struct {
    u8 pad0[0x1C];
    Mat34 local;
} ModelNode;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3 pivot;
    Vec3 scale;
    u8 rot[0x10];
    Vec3 trans;
} ModelNodeInfo;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(void) lodDist;
    u8 pad8[0x10];
    F5_PTR_CELL(void) child;
    u8 pad1C[0xC];
    Mat34 local;
} ModelInst;
typedef struct {
    u8 pad0[0x4];
    f32 offsFwd;
    u8 pad8[0x8];
    f32 heightShift;
    f32 fadeHeight;
    f32 maxAlpha;
} Shadow;
typedef struct {
    u8 pad0[0x10];
    Vec3 pos;
    Vec3 euler;
    Vec3 scale;
    u8 zones[0x38];
    s32 health;
    s32 ev70;
    s32 ev74;
    s32 ev78;
    s32 ev7C;
    s32 ev80;
    s32 ev84;
    s32 removeWhenFar;
    s32 pathNameOfs;
    f32 splineSpeed;
    f32 liftDist;
    f32 liftRoll;
    f32 pathStart;
    s32 side;
    u8 padA4[4];
    s32 inRadarList;
    s32 targetMode1;
    s32 targetMode2;
    f32 cone;
    f32 range;
    f32 trackSpeed;
    f32 playerCone;
    f32 playerRange;
    f32 gunPeriod;
    f32 gunPause;
    f32 gunShots;
    f32 gunVariance;
    f32 shotTurn;
} AtptActor;
typedef struct {
    F5_PTR_CELL(u8) name;
    F5_PTR_CELL(u8) appearObj;
    F5_PTR_CELL(Vec3) appearPos;
    F5_PTR_CELL(AtptActor) cloneParam;
} SpawnAltParams;
typedef struct {
    ObjBody body;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(AtptActor) actor;
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(ModelNode) gunsNode;
    F5_PTR_CELL(ModelNode) barrelsNode;
    F5_PTR_CELL(ModelNodeInfo) gunsInfo;
    F5_PTR_CELL(ModelNodeInfo) barrelsInfo;
    F5_PTR_CELL(Shadow) shadow;
    f32 radius;
    f32 scale;
    f32 trackingSpeed;
    f32 recoilTimer;
    union {
        f32 f;
        s32 raw;
    } recoil;
    f32 yaw;
    f32 pitch;
    s16 state;
    s16 reserved6E;
    f32 soundPhase;
    f32 nextSound;
    s16 soundIndex;
    u16 objNode;
    u16 targetNode;
    u8 pad7E[2];
    u16 sideNode;
    u16 radarNode;
    s16 clip;
    u8 pad86[2];
    F5_PTR_CELL(void) animData[3];
    s32 animObj;
    s32 animTrack;
    union {
        f32 f;
        s32 raw;
    } phase;
    f32 clipLength;
    f32 stride;
    f32 waitTime;
    s32 waitCount;
    u8 waitCounter;
    u8 waitFlag;
    u8 waitFlagValue;
    u8 request;
    s32 farTicks;
} AtptVars;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(AtptVars) data;
    F5_PTR_CELL(AtptVars) frame;
    F5_PTR_CELL(ModelInst) inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} GameObj;
typedef struct {
    F5_PTR_CELL(void) view;
    u8 pad4[4];
    F5_PTR_CELL(void) drawList;
} DrawMsgArgs;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    u8 pad4[2];
    u16 damage;
} HitMsg;
typedef struct {
    union {
        s32 i;
        f32 f;
    } param;
    s32 waitCount;
    u8 waitCounter;
    u8 waitFlag;
    u8 waitFlagValue;
    u8 padB;
    u8 padC[0xC];
    u8 kind;
} NoteMsg;
typedef struct {
    u8 pad0[0x28];
    Mat34 view;
} CameraCtx;

extern s32 g_Difficulty;
extern f32 g_atpt_walk_sfx_times[];
extern u8 g_atpt_walk_sfx_kinds[];
extern f32 g_atpt_start_sfx_times[];
extern u8 g_atpt_start_sfx_kinds[];
extern f32 g_atpt_stop_sfx_times[];
extern u8 g_atpt_stop_sfx_kinds[];
extern s32 g_atpt_shot_spread;
extern Vec3 g_atpt_forward;
extern u8 g_ExpansionPakPresent[];
extern s32 g_CurrentLevelId;
extern f32 g_MissionTime;
extern u8 g_HeightCache;
extern F5_PTR_CELL(CameraCtx) g_ViewCamera;
extern u16 g_ObjListIds[];
extern s32 g_atpt_lod_dist_hires;
extern s32 g_atpt_lod_dist_lores;
extern f32 g_AtptSpeechTime;

extern s32 Ai_InitHealth(void *, void *, void *);
extern void Ai_SetMode(void *, s32);
extern void ai_target_cone_init(void *, f32, f32, f32, f32);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern s32 actor_send_msg(u16, s32, void *);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern s32 ai_check_line_of_fire(void *, void *, void *, void *);
extern s32 ai_get_target_id(void *);
extern void ai_set_weapon_sub_delay(void *, f32, s32);
extern u16 ai_fire_projectile(void *, s32, void *, void *, u8, f32, f32);
extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
extern void hal_MtxInverse(Mat34 *, Mat34 *);
extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_fill_b(Mat34 *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
extern f32 vec3_length(Vec3 *);
extern f32 hal_VecNormalize(void *);
extern f32 hal_VecNormalizeTo(void *, void *);
extern f32 three_component_dot_product(Vec3 *, Vec3 *);
extern s32 ai_has_valid_target(void *);
extern s32 ai_is_target_in_cone(void *);
extern void * ai_get_target_pose(void *, void *);
extern void ai_predict_target_pos(AtptVars *, void *, f32, Vec3 *);
extern s32 asys_EnableTrack(s32, s32);
extern void heap_free(void *);
extern s32 Rand_Next(void);
extern void hal_MtxIdentity(Mat34 *);
extern void vec3_add_inplace(Mat34 *, f32, f32, f32);
extern void matrix_scale_mul(Mat34 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat34 *, f32);
extern void rot_matrix_angle_fill(Mat34 *, f32);
extern void hal_MtxSetScale(Mat34 *, f32, f32, f32);
extern void quat_to_matrix_convert_b(Mat34 *, void *);
extern u16 actor_list_add(u16, GameObj *);
extern void actor_list_remove(u16, GameObj *);
extern void actor_destroy(u16);
extern void *Actor_Find(const u8 *);
extern s32 level_obj_in_despawn_range(AtptVars *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern F5_RET_ABI(u8, s32) Model_IsVisible(void *, ModelInst *, AtptVars *, f32);
extern ModelNode *hob_inst_find_node_by_name(ModelInst *, const char *, void *);
extern void hob_inst_release_slot(ModelInst *);
extern void pose_set_euler(AtptVars *, f32, f32, f32);
extern void Shockwave_Spawn(AtptVars *);
extern void ion_spark_spawn(Vec3 *, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void Speech_Queue(s32, u8, f32, s16);
extern s32 World_LineOfSight(void *, void *, void *, void *);
extern void coll_model_world_center_get(ModelInst *, Vec3 *);
extern Shadow *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, AtptVars *, Shadow *);
extern void shadow_spawn_static_decal(AtptVars *, f32, f32, s32);
extern u16 Player_GetObjId(s32);
extern void random_cone_dir(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3 *, f32, f32);
extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);
extern void shockwave_spawn(s32, void *, void *, void *, f32, f32, f32, f32);
extern u16 dust_cloud_emitter_spawn(void *, u16, f32, f32, f32, f32);
extern void weapon_hit_fx_spawn(void *);
extern void asys_SetTime(s32, f32);
extern void asys_Apply(s32);
extern s32 L3d_CheckZone(void *, f32, void *);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(void *);
extern s32 Ai_ForwardHit(void *, void *);
extern s32 ai_acquire_target(void *, s32, s32, f32);
extern s32 ai_is_target_in_alt_cone(void *);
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
extern void *AnimSystem_Load(const char *);
extern f64 fabs(f64);
extern f32 fabsf(f32);
s32 Atpt_AimGun(GameObj *obj, s32 gunIdx);

extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
extern void rot_matrix_angle_neg_call(Mat34 *, f32);
extern void sincos_rotate_buffer_apply(Mat34 *, f32);
extern void pose_to_mtx34_scaled(Mat34 *, AtptVars *, f32);
extern s32 asys_Create(void *, void *);
extern void asys_Free(s32);
extern void asys_DisableTrack(s32);
extern void asys_SetLength(s32, f32);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);

void Atpt_OnAiReset(GameObj *obj) {
    AtptVars *atpt = F5_PTR_GET(obj->data, AtptVars);

    if (Ai_InitHealth(F5_PTR_GET(atpt->ai, void), &F5_PTR_GET(atpt->actor, AtptActor)->health, F5_PTR_GET(atpt->actor, AtptActor)) > 0) {
        s32 off;
        AtptActor *sub;
        AtptActor *p;
        void *actorPtr;

        atpt->state = 0;
        atpt->recoil.raw = 0;
        atpt->reserved6E = 0;
        atpt->recoilTimer = 1.0f;
        off = g_Difficulty * 4;
        atpt->trackingSpeed = F5_PTR(AtptActor, (u32)off + F5_PTR_ADDR(F5_PTR_GET(atpt->actor, AtptActor)))->trackSpeed * 10.0f;
        actorPtr = F5_PTR_GET(atpt->actor, AtptActor);
        p = F5_PTR(AtptActor, (u32)off + F5_PTR_ADDR(actorPtr));
        sub = (AtptActor *)actorPtr;
        ai_target_cone_init(F5_PTR_GET(atpt->ai, void), p->cone, p->range, p->playerCone, p->playerRange);
        actorPtr = (void *)&Atpt_AimGun;
        ai_set_weapon_slot(F5_PTR_GET(atpt->ai, void), sub->gunPeriod, sub->gunPause, sub->gunShots, sub->gunVariance, actorPtr, 0, 10.0f, 15.0f, 0.0f);
        Ai_SetMode(F5_PTR_GET(atpt->ai, void), F5_PTR_GET(atpt->actor, AtptActor)->side);
    } else {
        atpt->state = 3;
    }
}

void Atpt_AdvanceAnim(AtptVars *atpt, f32 dt, u8 silent) {
    f32 *times;
    u8 *kinds;

    switch (atpt->clip) {
    case ATPT_CLIP_WALK:
        times = g_atpt_walk_sfx_times;
        kinds = g_atpt_walk_sfx_kinds;
        break;
    case ATPT_CLIP_START:
        times = g_atpt_start_sfx_times;
        kinds = g_atpt_start_sfx_kinds;
        break;
    case ATPT_CLIP_STOP:
        times = g_atpt_stop_sfx_times;
        kinds = g_atpt_stop_sfx_kinds;
        break;
    default:
        return;
    }

    atpt->soundPhase += dt / atpt->clipLength;
    if (atpt->soundPhase > 1.0f) {
        atpt->soundIndex = 0;
        atpt->soundPhase = atpt->phase.f;
        atpt->nextSound = times[0];
        return;
    }
    if (!silent && atpt->nextSound <= atpt->soundPhase) {
        s16 idx = atpt->soundIndex;
        atpt->soundIndex = idx + 1;
        if (kinds[idx] == 0) {
            sndAddEmitter(0, atpt, &atpt->body.vel, 12.0f, 0.3f, 0, 0x61, 120, 40);
        } else {
            sndAddEmitter(0, atpt, &atpt->body.vel, 12.0f, 0.3f, 0, 0x62, 120, 40);
        }
        atpt->nextSound = times[atpt->soundIndex];
    }
}

s32 Atpt_AimGun(GameObj *obj, s32 gunIdx) {
    AtptVars *atpt = F5_PTR_GET(obj->data, AtptVars);
    GunLocatorFrame gunFrame;
    PtShotInit shotInit;
    u8 res;

    hob_inst_get_hardpoint(F5_PTR_GET(atpt->inst, ModelInst), "a_b", gunIdx, &gunFrame, 0, 0);
    if (gunIdx == 0) {
        ai_set_weapon_sub_delay(F5_PTR_GET(atpt->ai, void), 1.0f / 15.0f, 0);
        atpt->recoilTimer = 0.0f;
    }
    res = ai_check_line_of_fire(F5_PTR_GET(atpt->ai, void), &gunFrame, 0, NULL);
    if (res == 1) {
        shotInit.kind = 0;
        shotInit.leader = ai_get_target_id(F5_PTR_GET(atpt->ai, void));
        shotInit.speed = 5.0f;
        shotInit.shotTurn = F5_PTR(AtptActor, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(atpt->actor, AtptActor)))->shotTurn;
        actor_send_msg(ai_fire_projectile(F5_PTR_GET(atpt->ai, void), 4, &gunFrame, &g_atpt_shot_spread, res, 10.0f, -1.0f), 10, &shotInit);
        sndAddEmitter(0, atpt, &atpt->body.vel, 20.0f, 0.4f, 0, 12, 120, 40);
    }
    return 0;
}

void Atpt_UpdateMove(AtptVars *atpt, f32 dt) {

    if ((u8)ai_has_valid_target(F5_PTR_GET(atpt->ai, void)) == 1 && (u8)ai_is_target_in_cone(F5_PTR_GET(atpt->ai, void)) == 1) {
        Mat34 mat;
        Mat34 inv;
        Vec3 target;
        Vec3 cur;
        Vec3 aim;
        u8 tgtPoseBuf[0x30];
        f32 ang;

        ai_predict_target_pos(atpt, ai_get_target_pose(F5_PTR_GET(atpt->ai, void), tgtPoseBuf), 10.0f, &aim);
        pose_to_mtx34_scaled(&mat, atpt, 1.0f);
        hal_MtxInverse(&inv, &mat);
        hal_MtxTransformPoint(&inv, &aim, &cur);
        cur.x += atpt->scale * -0.033912f;
        cur.y += atpt->scale * 13.6147f;
        cur.z += atpt->scale * -6.70809f;
        hal_VecNormalizeTo(&target, &cur);
        sincos_rotate_buffer_apply(&mat, atpt->pitch);
        rot_matrix_angle_neg_call(&mat, atpt->yaw);
        hal_MtxTransformPoint(&mat, &g_atpt_forward, &cur);
        ang = math_acos_via_asin_complement(three_component_dot_product(&cur, &target)) * 57.29578f;
        if (ang > 0.001f) {
            struct { Vec3 s; f32 pad; } axis_w;
            Quat q;
            Vec3 cross;
            struct { Vec3 s; f32 pad; } a_w;
            struct { Vec3 s; f32 pad; } b_w;
            f32 yaw;
            f32 pitch;

            if (atpt->trackingSpeed * dt < ang) {
                ang = atpt->trackingSpeed * dt;
            }
            hal_VecCross(&axis_w.s, &cur, &target);
            hal_VecNormalize(&axis_w.s);
            quat_from_unit_axis_angle(&q, &axis_w.s, ang);
            quat_rotate_vector(&q, &cur, &target);
            axis_w.s.x = target.x;
            axis_w.s.y = 0.0f;
            axis_w.s.z = target.z;
            yaw = math_acos_via_asin_complement(three_component_dot_product(&g_atpt_forward, &axis_w.s) / (vec3_length(&g_atpt_forward) * vec3_length(&axis_w.s))) * 57.29578f;
            a_w.s = g_atpt_forward;
            a_w.s.y = 0.0f;
            b_w.s = axis_w.s;
            b_w.s.y = 0.0f;
            hal_VecCross(&cross, &a_w.s, &b_w.s);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            rot_matrix_angle_fill_b(&mat, -yaw);
            hal_MtxTransformPoint(&mat, &target, &axis_w.s);
            axis_w.s.x = 0.0f;
            atpt->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_atpt_forward, &axis_w.s) / (vec3_length(&g_atpt_forward) * vec3_length(&axis_w.s))) * 57.29578f;
            if (!(axis_w.s.y <= 0.0f)) {
                pitch = -pitch;
            }
            atpt->pitch = pitch;
            if (atpt->yaw > 25.0f) {
                atpt->yaw = 25.0f;
            } else if (atpt->yaw < -25.0f) {
                atpt->yaw = -25.0f;
            }
            if (atpt->pitch > 25.0f) {
                atpt->pitch = 25.0f;
            } else if (atpt->pitch < -25.0f) {
                atpt->pitch = -25.0f;
            }
        }
    } else {
        Mat34 mat;
        Vec3 target;
        Vec3 cur;
        f32 ang;

        sincos_rotate_buffer_apply(&mat, atpt->pitch);
        rot_matrix_angle_neg_call(&mat, atpt->yaw);
        hal_MtxTransformPoint(&mat, &g_atpt_forward, &cur);
        ang = math_acos_via_asin_complement(three_component_dot_product(&g_atpt_forward, &cur)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3 axis;
            Quat q;
            Vec3 cross;
            Vec3 a;
            Vec3 b;
            f32 yaw;
            f32 pitch;

            if (atpt->trackingSpeed * (dt * 30.0f) < ang) {
                ang = atpt->trackingSpeed * (dt * 30.0f);
            }
            hal_VecCross(&axis, &cur, &g_atpt_forward);
            hal_VecNormalize(&axis);
            quat_from_unit_axis_angle(&q, &axis, ang);
            quat_rotate_vector(&q, &cur, &target);
            axis.x = target.x;
            axis.y = 0.0f;
            axis.z = target.z;
            yaw = math_acos_via_asin_complement(three_component_dot_product(&g_atpt_forward, &axis) / (vec3_length(&g_atpt_forward) * vec3_length(&axis))) * 57.29578f;
            a = g_atpt_forward;
            a.y = 0.0f;
            b = axis;
            b.y = 0.0f;
            hal_VecCross(&cross, &a, &b);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            rot_matrix_angle_fill_b(&mat, -yaw);
            hal_MtxTransformPoint(&mat, &target, &axis);
            axis.x = 0.0f;
            atpt->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_atpt_forward, &axis) / (vec3_length(&g_atpt_forward) * vec3_length(&axis))) * 57.29578f;
            if (!(axis.y <= 0.0f)) {
                pitch = -pitch;
            }
            atpt->pitch = pitch;
        }
    }
}

void Atpt_SwitchAnim(AtptVars *atpt) {
    asys_DisableTrack(atpt->animTrack);
    asys_Free(atpt->animObj);
    switch (atpt->request) {
    case ATPT_REQ_STOP:
        atpt->clip = ATPT_CLIP_STOP;
        atpt->clipLength = 1.0f / (atpt->clipLength * atpt->stride);
        atpt->stride = 0.14400001f / atpt->scale;
        break;
    case ATPT_REQ_START:
        atpt->phase.raw = 0;
        atpt->clip = ATPT_CLIP_START;
        atpt->clipLength = 1.0f / (atpt->clipLength * atpt->stride);
        atpt->stride = 0.074999996f / atpt->scale;
        break;
    case ATPT_REQ_WALK:
        atpt->clip = ATPT_CLIP_WALK;
        atpt->clipLength = 1.0f / (atpt->clipLength * atpt->stride);
        atpt->stride = 0.06f / atpt->scale;
        break;
    default:
        return;
    }
    atpt->clipLength = 1.0f / (atpt->clipLength * atpt->stride);
    atpt->animObj = asys_Create(F5_PTR_GET(F5_PTR_GET(atpt->inst, ModelInst)->child, void), F5_PTR_GET(atpt->animData[atpt->clip], void));
    atpt->animTrack = asys_EnableTrack(atpt->animObj, 0);
    asys_SetLength(atpt->animObj, atpt->clipLength);
    Atpt_AdvanceAnim(atpt, 10.0f, 1);
    atpt->request = 0;
}

static inline s32 Atpt_UpdateFollowLeader(AtptVars *atpt) {

    s32 ret = 0;
    if ((u8)ai_has_valid_target(F5_PTR_GET(atpt->ai, void)) == 1) {
        ObjBody saved;
        Mat34 m;

        saved = atpt->body;
        sincos_rotate_buffer_apply(&m, atpt->pitch);
        rot_matrix_angle_neg_call(&m, atpt->yaw);
        hal_MtxTransformPoint(&m, &saved.fwd, &atpt->body.fwd);
        hal_MtxTransformPoint(&m, &saved.up, &atpt->body.up);
        if ((u8)ai_is_target_in_alt_cone(F5_PTR_GET(atpt->ai, void)) == 1) {
            ret = 1;
        }
        atpt->body = saved;
    }
    return ret;
}

s32 Atpt_Handler(GameObj *obj, u16 msg, void *data) {
    AtptVars *atpt = F5_PTR_GET(obj->data, AtptVars);

    switch (msg) {
        case MSG_CREATE:
        case MSG_CREATE_ALT: {
            AtptActor *a = (AtptActor *)data;
            SpawnAltParams *alt = (SpawnAltParams *)data;
            const u8 *pathName;
            f32 inv;

            if ((obj->flags & 0x20) == 0) {
                F5_PTR_SET(atpt->actor, AtptActor, a);
                atpt->body.pos.x = a->pos.x;
                atpt->body.pos.y = a->pos.y;
                atpt->body.pos.z = a->pos.z;
                pathName = F5_PTR(u8, a->pathNameOfs + F5_PTR_ADDR(a));
            } else {
                a = F5_PTR_GET(alt->cloneParam, AtptActor);
                F5_PTR_SET(atpt->actor, AtptActor, a);
                if (F5_PTR_GET(alt->appearObj, u8)[2] == 3) {
                    atpt->body.pos = *F5_PTR_GET(alt->appearPos, Vec3);
                    pathName = F5_PTR_GET(alt->name, u8);
                } else {
                    atpt->body.pos.x = 0.0f;
                    atpt->body.pos.y = 0.0f;
                    atpt->body.pos.z = 0.0f;
                    pathName = (const u8 *)"-";
                }
            }
            F5_PTR_SET(atpt->inst, ModelInst, hob_inst_create("atpt_imp"));
            F5_PTR_SET(F5_PTR_GET(atpt->inst, ModelInst)->lodDist, void, (g_ExpansionPakPresent[0] != 0) ? &g_atpt_lod_dist_hires : &g_atpt_lod_dist_lores);
            pose_set_euler(atpt, a->euler.x, a->euler.y, a->euler.z);
            atpt->body.vel.x = atpt->body.vel.y = atpt->body.vel.z = 0.0f;
            inv = 1.0f / F5_PTR_GET(F5_PTR_GET(atpt->inst, ModelInst)->def, ModelDef)->radius;
            atpt->scale = inv * a->scale.x;
            hal_MtxSetScale(&F5_PTR_GET(atpt->inst, ModelInst)->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
            sincos_rotate_buffer_scaled(&F5_PTR_GET(atpt->inst, ModelInst)->local, a->euler.x);
            rot_matrix_angle_neg_call(&F5_PTR_GET(atpt->inst, ModelInst)->local, a->euler.y);
            rot_matrix_angle_fill(&F5_PTR_GET(atpt->inst, ModelInst)->local, a->euler.z);
            vec3_add_inplace(&F5_PTR_GET(atpt->inst, ModelInst)->local, atpt->body.pos.x, atpt->body.pos.y, atpt->body.pos.z);
            F5_PTR_SET(obj->frame, AtptVars, atpt);
            F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(atpt->inst, ModelInst));
            atpt->objNode = actor_list_add(g_ObjListIds[0xE], obj);
            atpt->targetNode = actor_list_add(g_ObjListIds[a->side == 1 ? 0x17 : 0x16], obj);
            F5_PTR_SET(atpt->gunsNode, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(atpt->inst, ModelInst), "rohr_tra", &atpt->gunsInfo));
            F5_PTR_SET(atpt->barrelsNode, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(atpt->inst, ModelInst), "barrel_t", &atpt->barrelsInfo));
            atpt->sideNode = actor_list_add(g_ObjListIds[a->side == 1 ? 7 : 9], obj);
            if (a->inRadarList != 0) {
                atpt->radarNode = actor_list_add(g_ObjListIds[a->side == 1 ? 0xD : 0xC], obj);
            } else {
                atpt->radarNode = 0xFFFF;
            }
            atpt->radius = F5_PTR_GET(F5_PTR_GET(atpt->inst, ModelInst)->def, ModelDef)->sphereScale * atpt->scale;
            atpt->yaw = 0.0f;
            atpt->pitch = 0.0f;
            atpt->farTicks = 0;
            F5_PTR_SET(atpt->shadow, Shadow, shadow_mesh_alloc(atpt->scale * 6.0f, atpt->scale * 10.0f, 0xA));
            F5_PTR_GET(atpt->shadow, Shadow)->fadeHeight = 1.0f;
            F5_PTR_GET(atpt->shadow, Shadow)->offsFwd = atpt->scale * 0.0f;
            F5_PTR_GET(atpt->shadow, Shadow)->heightShift = 0.0f;
            F5_PTR_GET(atpt->shadow, Shadow)->maxAlpha = 0.6f;
            actor_ai_create(&atpt->ai, 0, obj, Atpt_OnAiReset, msg != 1 ? (void *)alt : NULL);
            if (*pathName != '-') {
                ai_path_attach_ex(F5_PTR_GET(atpt->ai, void), Actor_Find(pathName), F5_PTR_GET(atpt->actor, AtptActor)->splineSpeed, F5_PTR_GET(atpt->actor, AtptActor)->pathStart, F5_PTR_GET(atpt->actor, AtptActor)->liftDist, F5_PTR_GET(atpt->actor, AtptActor)->liftRoll, 0.0f);
                ai_path_update_flags(F5_PTR_GET(atpt->ai, void), 0x17, 0);
            }
            atpt->clip = 0;
            atpt->soundPhase = 0.0f;
            atpt->stride = 0.06f / atpt->scale;
            atpt->nextSound = g_atpt_walk_sfx_times[0];
            atpt->soundIndex = 0;
            atpt->request = 0;
            F5_PTR_SET(atpt->animData[0], void, AnimSystem_Load("reb_stuff/atpt_walk"));
            F5_PTR_SET(atpt->animData[1], void, AnimSystem_Load("reb_stuff/atpt_start"));
            F5_PTR_SET(atpt->animData[2], void, AnimSystem_Load("reb_stuff/atpt_stop"));
            atpt->animObj = asys_Create(F5_PTR_GET(F5_PTR_GET(atpt->inst, ModelInst)->child, void), F5_PTR_GET(atpt->animData[atpt->clip], void));
            atpt->animTrack = asys_EnableTrack(atpt->animObj, 0);
            atpt->phase.f = fabsf(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f);
            atpt->clipLength = 1.0f / (F5_PTR_GET(atpt->actor, AtptActor)->splineSpeed * atpt->stride);
            asys_SetLength(atpt->animObj, atpt->clipLength);
            asys_SetTime(atpt->animObj, 0.0f);
            break;
        }
        case MSG_DESTROY: {
            if (F5_PTR_GET(atpt->animData[0], void) != NULL) {
                F5_PTR_SET(atpt->animData[0], void, NULL);
                asys_DisableTrack(atpt->animTrack);
                asys_Free(atpt->animObj);
            }
            heap_free(F5_PTR_GET(atpt->shadow, Shadow));
            Ai_OnDestroyed(F5_PTR_GET(atpt->ai, void), ai_get_hp(F5_PTR_GET(atpt->ai, void)) <= 0, F5_PTR_GET(atpt->actor, AtptActor), 0, &F5_PTR_GET(atpt->actor, AtptActor)->ev70);
            actor_ai_destroy(&atpt->ai);
            hob_inst_destroy(F5_PTR_GET(atpt->inst, ModelInst));
            break;
        }
        case MSG_UPDATE: {
            f32 dt = *(f32 *)data;
            f32 step = dt * 4.0f;
            if (atpt->recoilTimer < 1.0f) {
                atpt->recoilTimer += step;
                if (atpt->recoilTimer > 1.0f) {
                    atpt->recoilTimer = 1.0f;
                    atpt->recoil.f = 0.0f;
                } else if (atpt->recoilTimer < 0.2f) {
                    atpt->recoil.f = atpt->recoilTimer * 5.0f;
                } else {
                    atpt->recoil.f = 1.0f - (atpt->recoilTimer - 0.2f) * 1.25f;
                }
            }
            switch (atpt->state) {
                case ATPT_STATE_IDLE:
                    atpt->state = ATPT_STATE_ACTIVE;
                case ATPT_STATE_ACTIVE: {
                    switch (atpt->clip) {
                        case ATPT_CLIP_WALK:
                            L3d_CheckZone(atpt, dt, F5_PTR_GET(atpt->actor, AtptActor)->zones);
                            AiMove_Update(F5_PTR_GET(atpt->ai, void), dt);
                            atpt->phase.f += dt / atpt->clipLength;
                            if (atpt->phase.f >= 1.0f) {
                                atpt->phase.f -= 1.0f;
                                if (atpt->request != 0) {
                                    Atpt_SwitchAnim(atpt);
                                }
                            }
                            Atpt_AdvanceAnim(atpt, dt, 0);
                            break;
                        case ATPT_CLIP_START:
                            L3d_CheckZone(atpt, dt, F5_PTR_GET(atpt->actor, AtptActor)->zones);
                            AiMove_Update(F5_PTR_GET(atpt->ai, void), dt);
                            atpt->phase.f += dt / atpt->clipLength;
                            if (atpt->phase.f >= 1.0f) {
                                atpt->phase.f -= 1.0f;
                                atpt->request = ATPT_REQ_WALK;
                                Atpt_SwitchAnim(atpt);
                            }
                            Atpt_AdvanceAnim(atpt, dt, 0);
                            break;
                        case ATPT_CLIP_STOP:
                            if (atpt->phase.f < 1.0f) {
                                atpt->phase.f += dt / atpt->clipLength;
                                if (atpt->phase.f >= 1.0f) {
                                    atpt->phase.f = 1.0f;
                                    ai_path_set_trail_params(F5_PTR_GET(atpt->ai, void), atpt->waitTime, atpt->waitFlag, atpt->waitFlagValue, atpt->waitCounter, atpt->waitCount);
                                } else {
                                    L3d_CheckZone(atpt, dt, F5_PTR_GET(atpt->actor, AtptActor)->zones);
                                    AiMove_Update(F5_PTR_GET(atpt->ai, void), dt);
                                    Atpt_AdvanceAnim(atpt, dt, 0);
                                }
                            } else {
                                AiMove_Update(F5_PTR_GET(atpt->ai, void), dt);
                                if (atpt->request != 0) {
                                    Atpt_SwitchAnim(atpt);
                                }
                            }
                            break;
                        default:
                            break;
                    }
                    asys_SetTime(atpt->animObj, atpt->phase.f * atpt->clipLength);
                    if ((u8)ai_acquire_target(F5_PTR_GET(atpt->ai, void), F5_PTR_GET(atpt->actor, AtptActor)->targetMode1, F5_PTR_GET(atpt->actor, AtptActor)->targetMode2, dt) != 0) {
                        atpt->state = ATPT_STATE_ACTIVE;
                    }
                    Atpt_UpdateMove(atpt, dt);
                    if (Atpt_UpdateFollowLeader(atpt) == 1) {
                        ai_update_weapon(F5_PTR_GET(atpt->ai, void), dt, 0, 0.0f);
                    }
                    break;
                }
                case ATPT_STATE_EXPLODING: {
                    Vec3 p;
                    Vec3 v;
                    Vec3 center;
                    u8 color[4] = {0x9C, 0x52, 0x10, 0xFF};
                    f32 size = atpt->scale * 13.333f;
                    s16 r;
                    s32 count;
                    s32 i;

                    coll_model_world_center_get(F5_PTR_GET(atpt->inst, ModelInst), &center);
                    ion_spark_spawn(&center, atpt->radius * 3.0f);
                    Shockwave_Spawn(atpt);
                    sndAddEmitter(0, atpt, &atpt->body.vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
                    if (g_ExpansionPakPresent[0] != 0) {
                    do_flash:
                        shockwave_spawn(0x8002, &center, 0, NULL, size * 0.75f, size * 1.2f, 1.0f, 0.6f);
                        shockwave_spawn(0x8003, &center, 0, color, size * 0.6f, size, 1.0f, 0.6f);
                    } else {
                        switch (g_CurrentLevelId) {
                            case LEVEL_CORELLIA:
                            case LEVEL_CONSTRUCTION_YARDS:
                            case LEVEL_KESSEL_2:
                            case LEVEL_SULLUST:
                                break;
                            default:
                                goto do_flash;
                        }
                    }
                    dust_cloud_emitter_spawn(atpt, 0xFFFF, 1.6f, size * 1.6f, 1.4f, 1.0f);
                    r = Rand_Next();
                    count = (s16)(r % 3) + 4;
                    for (i = 0; i < count; i++) {
                        f32 spin;
                        f32 life;
                        f32 sc;

                        random_cone_dir(&p, &v, atpt->radius * 0.5f, 0x3C, 0, 0);
                        p.x += center.x;
                        p.y += center.y;
                        p.z += center.z;
                        vec3_scale_random_range(&v, 3.0f, 4.0f);
                        spin = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                        life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.0078125f)) + 1.399999976158142);
                        sc = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + 0.20000000298023224);
                        Sfx_SpawnDebris(&p, &v, spin, life, sc);
                    }
                    shadow_spawn_static_decal(atpt, atpt->scale * 14.400001f, atpt->scale * 20.0f, 0xC);
                    atpt->state = 3;
                    actor_destroy(obj->id);
                    return 1;
                }
                default:
                    break;
            }
            if (F5_PTR_GET(atpt->actor, AtptActor)->removeWhenFar == 0 || level_obj_in_despawn_range(atpt) != 0) {
                atpt->farTicks = 0;
            } else {
                atpt->farTicks++;
                if (atpt->farTicks > 0x14) {
                    actor_destroy(obj->id);
                    return 1;
                }
            }
            actor_ai_despawn_if_flagged(F5_PTR_GET(atpt->ai, void));
            break;
        }
        case MSG_DRAW: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            if (Model_IsVisible(F5_PTR_GET(args->view, void), F5_PTR_GET(atpt->inst, ModelInst), atpt, atpt->radius) != 0) {
                if (atpt->state != 3) {
                    Vec3 pt;
                    Vec3 from;
                    Vec3 delta;
                    ModelNodeInfo *info;
                    Mat34 *m;

                    pt.x = atpt->body.pos.x - (atpt->body.fwd.x * atpt->scale * 0.3f);
                    pt.y = atpt->body.pos.y - (atpt->scale * 20.0f);
                    pt.z = atpt->body.pos.z - (atpt->body.fwd.z * atpt->scale * 0.3f);
                    m = &F5_PTR_GET(g_ViewCamera, CameraCtx)->view;
                    from.x = m->m[9];
                    from.y = m->m[10];
                    from.z = m->m[11];
                    delta.x = pt.x - from.x;
                    delta.y = pt.y - from.y;
                    delta.z = pt.z - from.z;
                    if (World_LineOfSight(&from, &delta, &g_HeightCache, 0) == 0) {
                        asys_Apply(atpt->animObj);
                    }
                    info = F5_PTR_GET(atpt->gunsInfo, ModelNodeInfo);
                    m = &F5_PTR_GET(atpt->gunsNode, ModelNode)->local;
                    vec3_add_inplace(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
                    sincos_rotate_buffer_scaled(m, atpt->pitch);
                    rot_matrix_angle_neg_call(m, atpt->yaw);
                    vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
                    info = F5_PTR_GET(atpt->barrelsInfo, ModelNodeInfo);
                    m = &F5_PTR_GET(atpt->barrelsNode, ModelNode)->local;
                    hal_MtxIdentity(m);
                    if (info->flags & 1) {
                        vec3_add_inplace(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
                    }
                    if (info->flags & 2) {
                        matrix_scale_mul(m, info->scale.x, info->scale.y, info->scale.z);
                    }
                    if (info->flags & 4) {
                        quat_to_matrix_convert_b(m, info->rot);
                    }
                    vec3_add_inplace(m, 0.0f, 0.0f, atpt->recoil.f * -2.0f);
                    if ((info->flags & 9) == 9) {
                        vec3_add_inplace(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
                    } else if ((info->flags & 9) == 8) {
                        vec3_add_inplace(m, info->trans.x, info->trans.y, info->trans.z);
                    } else if (info->flags & 1) {
                        vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
                    }
                }
                pose_to_mtx34_scaled(&F5_PTR_GET(atpt->inst, ModelInst)->local, atpt, atpt->scale);
                Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(atpt->inst, ModelInst), atpt, atpt->radius);
            } else {
                hob_inst_release_slot(F5_PTR_GET(atpt->inst, ModelInst));
                pose_to_mtx34_scaled(&F5_PTR_GET(atpt->inst, ModelInst)->local, atpt, atpt->scale);
            }
            if (F5_PTR_GET(atpt->shadow, Shadow) != NULL) {
                shadow_mesh_submit(F5_PTR_GET(args->drawList, void), F5_PTR_GET(args->view, void), atpt, F5_PTR_GET(atpt->shadow, Shadow));
            }
            break;
        }
        case MSG_HIT: {
            HitMsg *hit = (HitMsg *)data;
            if (ai_get_hp(F5_PTR_GET(atpt->ai, void)) > 0) {
                weapon_hit_fx_spawn(data);
                sndAddEmitter(0, atpt, &atpt->body.vel, 24.0f, 0.5f, 0, 0x29, 0x7D, 0x50);
                if (ai_sub_hp(F5_PTR_GET(atpt->ai, void), hit->damage) <= 0) {
                    atpt->state = 2;
                    actor_list_remove(atpt->objNode, obj);
                    actor_list_remove(atpt->targetNode, obj);
                    actor_list_remove(atpt->sideNode, obj);
                    if (atpt->radarNode != 0xFFFF) {
                        actor_list_remove(atpt->radarNode, obj);
                    }
                    actor_list_add(g_ObjListIds[0xA], obj);
                    Actor_ApplyFlags(F5_PTR_GET(atpt->actor, AtptActor)->ev78, F5_PTR_GET(atpt->actor, AtptActor)->ev7C, F5_PTR_GET(atpt->actor, AtptActor)->ev70, F5_PTR_GET(atpt->actor, AtptActor)->ev74, F5_PTR_GET(atpt->actor, AtptActor)->ev80, F5_PTR_GET(atpt->actor, AtptActor)->ev84);
                    Ai_CountMode1(obj);
                    ai_clear_target(F5_PTR_GET(atpt->ai, void));
                    actor_entry_mark_dead(obj);
                } else if (hit->shooterId != 0xFFFF && ai_get_faction(F5_PTR_GET(atpt->ai, void)) == 0 && hit->shooterId == (Player_GetObjId(0) & 0xFFFF) && g_AtptSpeechTime < g_MissionTime) {
                    g_AtptSpeechTime = g_MissionTime + 20.0f;
                    if (g_CurrentLevelId == 0xB) {
                        Speech_Queue((Rand_Next() & 1) ? 0x1F0 : 0x217, 0x73, 0, 0.0f);
                    } else {
                        Speech_Queue(0x217, 0x73, 0, 0.0f);
                    }
                }
            }
            if (hit->sourceId != 0xFFFF) {
                actor_destroy(hit->sourceId);
            }
            break;
        }
        case MSG_NOTE: {
            NoteMsg *ev = (NoteMsg *)data;
            switch (ev->kind) {
                case NOTE_PATH_WAIT:
                    atpt->waitFlag = ev->waitFlag;
                    atpt->waitFlagValue = ev->waitFlagValue;
                    atpt->waitCounter = ev->waitCounter;
                    atpt->waitCount = ev->waitCount;
                    atpt->waitTime = ev->param.f;
                    atpt->request = ATPT_REQ_STOP;
                    break;
                case NOTE_CLIP_SPEED:
                    atpt->clipLength = 1.0f / (ev->param.f * atpt->stride);
                    asys_SetLength(atpt->animObj, atpt->clipLength);
                    break;
                case NOTE_WALK:
                    atpt->request = ATPT_REQ_START;
                    break;
                case NOTE_SIDE:
                    if (ai_get_hp(F5_PTR_GET(atpt->ai, void)) > 0) {
                        actor_list_remove(atpt->targetNode, obj);
                        atpt->targetNode = actor_list_add(g_ObjListIds[ev->param.i == 1 ? 0x17 : 0x16], obj);
                        actor_list_remove(atpt->sideNode, obj);
                        atpt->sideNode = actor_list_add(g_ObjListIds[ev->param.i == 1 ? 7 : 9], obj);
                        if (atpt->radarNode != 0xFFFF) {
                            actor_list_remove(atpt->radarNode, obj);
                            if (F5_PTR_GET(atpt->actor, AtptActor)->inRadarList != 0) {
                                atpt->radarNode = actor_list_add(g_ObjListIds[ev->param.i == 1 ? 0xD : 0xC], obj);
                            }
                        }
                        Ai_SetMode(F5_PTR_GET(atpt->ai, void), ev->param.i);
                    }
                    break;
                default:
                    break;
            }
            break;
        }
        case MSG_FORWARD_HIT:
            Ai_ForwardHit(obj, data);
            break;
        default:
            break;
    }
    return 1;
}

void Atpt_ResetLevel(void) {
    g_AtptSpeechTime = 0.0f;
}
