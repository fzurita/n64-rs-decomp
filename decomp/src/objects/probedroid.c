/* Merged Pure-C TU: ovl0/objects/probedroid (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

enum ProbeDroidState {
    PROBE_STATE_IDLE        = 0,
    PROBE_STATE_WANDER      = 1,
    PROBE_STATE_FALLING     = 2,
    PROBE_STATE_DYING_TIMED = 3,
    PROBE_STATE_EXPLODE     = 4,
    PROBE_STATE_SPLASH      = 5
};

enum ProbeDeathVariant {
    PROBE_DEATH_INSTANT_BLAST = 0,
    PROBE_DEATH_TIMED_FALL    = 1,
    PROBE_DEATH_DUST_FALL     = 2,
    PROBE_DEATH_SMOKE_FALL    = 3
};

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
} Mat3x4;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    u8 pad30[8];
    F5_PTR_CELL(void) ai;
} AiObj;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(AiObj) obj;
} AiWrap;
typedef struct {
    f32 posX;
    f32 posY;
    f32 posZ;
    u8 pad_0[0x38];
    f32 radius;
    u8 pad_1[0x14];
    f32 homeX;
    f32 homeY;
    f32 homeZ;
    f32 wanderRange;
    f32 targetX;
    f32 targetY;
    f32 targetZ;
    f32 speed;
    u8 pad_2[0x66];
    s16 state;
} ProbeWanderVars;
typedef struct {
    f32 q[4];
} Quat;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad30[8];
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(void) shadow;
    u8 pad40[8];
    f32 pulse;
    f32 pulse_cur;
    f32 pulse_mul;
    s32 idleTimeBits;
    f32 timer;
    u8 pad5C[0x6C - 0x5C];
    Vec3f goal;
    f32 speed;
    Vec3f spin_axis;
    f32 spin_speed;
    u8 pad8C[0xE1 - 0x8C];
    s8 blast;
    s16 state;
} ProbeObj;
typedef struct {
    u8 pad0[0x44];
    f32 sphereScale;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(void) lodDist;
    u8 pad8[0x20];
    u8 nodes[1];
} ModelInst;
typedef struct {
    u8 pad0[0x10];
    f32 heightShift;
    f32 fadeHeight;
} Shadow;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f euler;
    Vec3f scale;
    u8 zones[0x38];
    s32 health[1];
    s32 destroyed_70;
    s32 destroyed_74;
    s32 destroyed_78;
    s32 destroyed_7C;
    s32 destroyed_80;
    s32 destroyed_84;
    s32 removeWhenFar;
    s32 areaName;
    s32 side;
    s32 inRadarList;
    s32 targetMode1;
    s32 targetMode2;
    f32 cone;
    f32 range;
    f32 playerCone;
    f32 playerRange;
    f32 gunPeriod;
    f32 gunPause;
    f32 gunShots;
    f32 gunVariance;
    f32 aimSpread;
    f32 weaponRateScale;
} ProbeActor;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    f32 radius;
} AreaActor;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(ProbeActor) actor;
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(Shadow) shadow;
    f32 scale;
    f32 radius;
    f32 bob;
    f32 bobStep;
    f32 bobAccel;
    f32 idleTime;
    f32 idleLimit;
    Vec3f home;
    f32 wanderRange;
    u8 pad6C[0x10];
    Vec3f tumbleAxis;
    f32 tumbleRate;
    u16 objNode;
    u16 sideNode;
    u16 radarNode;
    u16 targetNode;
    s32 farTicks;
    u8 hover[0x44];
    f32 humTimer;
    u8 hoverOn;
    u8 blast;
    s16 state;
    u8 glows[0x38];
} ProbeVars;
typedef struct {
    u32 flags;
    F5_PTR_CELL(ProbeVars) data;
    F5_PTR_CELL(void) frame;
    F5_PTR_CELL(ModelInst) inst;
    u8 pad10[6];
    u16 id;
} GameObj;
typedef struct {
    F5_PTR_CELL(void) view;
    F5_PTR_CELL(void) drawList0;
    F5_PTR_CELL(void) drawList1;
} DrawMsgArgs;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    u16 type;
    u16 damage;
    F5_PTR_CELL(f32) pos;
} ObjHitMsg;
typedef struct {
    u16 otherId;
    u8 handled;
    u8 pad3;
} ContactMsg;

extern s32 g_Difficulty;
extern s32 g_HeightCache;
extern u8 g_probedroid_lod_dist[];
extern u16 g_ObjListIds[];

extern s32 Ai_InitHealth(void *, void *, void *);
extern void Ai_SetMode(void *, s32);
extern void ai_target_cone_init(void *, f32, f32, f32, f32);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern s32 ai_set_weapon_rate_scale(void *, f32);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern u8 ai_check_line_of_fire(void *, Mat3x4 *, void *, f32 *);
extern Vec3f *ai_get_target_pose(void *, Mat3x4 *);
extern void ai_apply_aim_spread(void *, Mat3x4 *, s32);
extern u16 ai_fire_projectile(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void heap_free(void *);
extern f32 math_scalar_util(f32);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 hal_VecNormalizeTo(void *, void *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void basis_orthonormalize(ProbeObj *);
extern f32 World_GetHeight(f32, f32, s32 *, void *);
extern s32 World_GetSurfaceType(f32, f32, s32 *);
extern u8 Ai_FindTargetNear(void *, f32, s32);
extern void *heap_alloc(s32, s32);
extern void gsys_free(void *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 hob_inst_submit_scaled_visible(void *, ModelInst *, void *, f32, f32);
extern void pose_set_euler(void *, f32, f32, f32);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern u16 actor_list_add(u16, GameObj *);
extern void actor_list_remove(u16, GameObj *);
extern s32 actor_send_msg(u16, u32, void *);
extern void actor_destroy(u16);
extern u16 actor_list_iter_begin(u16, void *);
extern Vec3f *Obj_GetFrame(u16);
extern AreaActor *Actor_Find(const char *);
extern s32 level_obj_in_despawn_range(Vec3f *);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(void *);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern s32 ai_get_hp(void *);
extern s32 ai_sub_hp(void *, s32);
extern s32 ai_acquire_target(void *, s32, s32, f32);
extern u8 ai_is_target_in_alt_cone(void *);
extern void ai_update_weapon(void *, f32, f32, s32);
extern void Ai_CountMode1(GameObj *);
extern void actor_entry_mark_dead(GameObj *);
extern Shadow *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, void *, Shadow *);
extern void sndAddEmitterEx(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern s32 _sndRemoveEmitter(void *);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern s32 Sfx_AttachCraftGlows(void *, void *);
extern void Sfx_FreeGlows(void *, ModelInst *);
extern void Sfx_AnimateGlows(void *, ModelInst *, f32);
extern void model_flares_submit(void *, ModelInst *, void *);
extern s32 L3d_CheckZone(void *, f32, void *);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void Sfx_SpawnDebris(Vec3f *, Vec3f *, f32, f32, f32);
extern void shockwave_spawn_flat(Vec3f *, void *, void *, f32, f32);
extern u16 Sfx_SpawnSmokePuff(void *, f32, f32);
extern void water_splash_spawn(Vec3f *, f32, f32, f32, f32, f32);
extern void ion_spark_spawn(Vec3f *, f32);
extern void explosion_spawn(Vec3f *);
extern void Shockwave_Spawn(Vec3f *);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void weapon_hit_fx_spawn(void *);
extern void fx_random_dir_toward_camera(void *, Vec3f *, f32, s32, s32, s32);
extern void shockwave_spawn(s32, Vec3f *, Vec3f *, void *, f32, f32, f32, f32);
extern u16 dust_cloud_emitter_spawn(void *, u16, f32, f32, f32, f32);
extern u16 smoke_trail_emitter_spawn(void *, u16, f32, f32, f32, f32);
extern f64 fabs(f64);
extern s16 Rand_Next(void);
extern f32 hal_VecNormalize(void *);
extern f32 vec3_length(void *);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
s32 ProbeDroid_FollowLeader(AiWrap *wrap);

void ProbeDroid_OnAiReset(GameObj *obj) {
    ProbeActor *actor;
    ProbeVars *droid;
    ProbeActor *diffActor;

    droid = F5_PTR_GET(obj->data, ProbeVars);
    droid->state = 0;
    droid->idleTime = 0.0f;
    droid->idleLimit = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.03125f)) + 1.0);
    actor = F5_PTR_GET(droid->actor, ProbeActor);
    Ai_InitHealth(F5_PTR_GET(droid->ai, void), actor->health, actor);
    diffActor = F5_PTR(ProbeActor, (s32)g_Difficulty * 4 + F5_PTR_ADDR(actor));
    ai_target_cone_init(F5_PTR_GET(droid->ai, void), diffActor->cone, diffActor->range, diffActor->playerCone, diffActor->playerRange);
    Ai_SetMode(F5_PTR_GET(droid->ai, void), actor->side);
    ai_set_weapon_slot(F5_PTR_GET(droid->ai, void), actor->gunPeriod, actor->gunPause, actor->gunShots, actor->gunVariance, &ProbeDroid_FollowLeader, 0, 10.0f, 15.0f, F5_PTR(ProbeActor, (s32)g_Difficulty * 4 + F5_PTR_ADDR(actor))->aimSpread);
    ai_set_weapon_rate_scale(F5_PTR_GET(droid->ai, void), actor->weaponRateScale);
}

s32 ProbeDroid_FollowLeader(AiWrap *wrap) {
    Vec3f up = { 0.0f, 1.0f, 0.0f };
    Vec3f fwd;
    Vec3f right;
    Mat3x4 tmp_mat;
    Mat3x4 mat;
    f32 spd;
    AiObj *obj;
    Vec3f *tgt;

    obj = F5_PTR_GET(wrap->obj, AiObj);
    tgt = ai_get_target_pose(F5_PTR_GET(obj->ai, void), &tmp_mat);
    fwd.x = tgt->x - obj->pos.x;
    fwd.y = tgt->y - obj->pos.y;
    fwd.z = tgt->z - obj->pos.z;
    hal_VecCross(&right, &up, &fwd);
    hal_VecCross(&up, &fwd, &right);
    hal_VecNormalize(&up);
    hal_VecNormalize(&right);
    hal_VecNormalize(&fwd);
    mat.fwd = fwd;
    mat.up = up;
    mat.pos = obj->pos;
    ai_apply_aim_spread(F5_PTR_GET(obj->ai, void), &mat, 0);
    if (ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat, NULL, &spd) == 1) {
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 3, &mat, NULL, 1, 10.0f, spd);
        sndAddEmitter(NULL, obj, &obj->vel, 20.0f, 0.5f, 0, 0x1C, 0x73, 0);
    }
    return 0;
}

void ProbeDroid_PickWanderTarget(ProbeWanderVars *droid) {
    f32 offset[3];
    f64 moveSpeed;
    if (droid->wanderRange > 0.0f) {
        offset[0] = ((f32) (Rand_Next() & 0x7F) - 64.0f) / (64.0f / droid->wanderRange);
        offset[1] = ((f32) (Rand_Next() & 0x7F) - 64.0f) / (64.0f / droid->wanderRange);
        offset[2] = ((f32) (Rand_Next() & 0x7F) - 64.0f) / (64.0f / droid->wanderRange);
        if (vec3_length(offset) > (droid->wanderRange - droid->radius)) {
            hal_VecNormalize(offset);
            offset[0] *= droid->wanderRange - droid->radius;
            offset[1] *= droid->wanderRange - droid->radius;
            offset[2] *= droid->wanderRange - droid->radius;
        }
        droid->targetX = (f32) (droid->homeX + offset[0]);
        droid->targetY = (f32) (droid->homeY + offset[1]);
        droid->targetZ = (f32) (droid->homeZ + offset[2]);
    } else {
        droid->targetX = (f32) droid->posX;
        droid->targetY = (f32) droid->posY;
        droid->targetZ = (f32) droid->posZ;
    }
    moveSpeed = fabs((f64) (((f32) (Rand_Next() & 0x7F) - 64.0f) * 0.0078125f)) + 0.25;
    droid->state = 1;
    droid->speed = (f32) moveSpeed;
}

void ProbeDroid_UpdateMove(ProbeObj *droid, f32 dt) {
    Vec3f diff;
    Vec3f flat_fwd;
    Quat q;
    Quat q2;
    f32 f;

    switch (droid->state) {
    case PROBE_STATE_WANDER:
        diff.x = droid->goal.x - droid->pos.x;
        diff.y = droid->goal.y - droid->pos.y;
        diff.z = droid->goal.z - droid->pos.z;
        hal_VecNormalizeTo(&droid->vel, &diff);
        if (vec3_length(&diff) > 0.5f) {
            f32 max_f;
            diff.y = 0.0f;
            hal_VecNormalize(&diff);
            flat_fwd.x = droid->fwd.x;
            flat_fwd.y = 0.0f;
            flat_fwd.z = droid->fwd.z;
            hal_VecNormalize(&flat_fwd);
            f = -math_scalar_util(three_component_dot_product(&flat_fwd, &diff)) * 57.29578f;
            max_f = dt * 15.0f;
            if (fabs((f64)f) > (f64)max_f) {
                f = (f < 0.0f) ? (dt * -15.0f) : max_f;
            }
            if (fabs((f64)f) > (f64)0.0001f) {
                quat_from_unit_axis_angle(&q, &droid->up, f);
                quat_rotate_vector(&q, &droid->fwd, &droid->fwd);
                basis_orthonormalize(droid);
            }
            droid->vel.x *= droid->speed;
            droid->vel.y *= droid->speed;
            droid->vel.z *= droid->speed;
            droid->pos.x += droid->vel.x * dt;
            droid->pos.y += droid->vel.y * dt;
            droid->pos.z += droid->vel.z * dt;
        } else {
            f32 t;
            droid->state = 0;
            droid->idleTimeBits = 0;
            t = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.03125f)) + 1.0);
            droid->vel.x = 0.0f;
            droid->vel.y = 0.0f;
            droid->vel.z = 0.0f;
            droid->timer = t;
        }
    case PROBE_STATE_IDLE:
        if (droid->pulse_cur > 0.0f) {
            if (droid->pulse > 0.5f) {
                droid->pulse_mul *= 0.98f;
                if (droid->pulse_mul < 1.0f) {
                    droid->pulse_mul = 1.0f;
                }
            }
            droid->pulse_cur *= droid->pulse_mul;
            droid->pulse = droid->pulse_cur;
            if (droid->pulse_mul == 1.0f || droid->pulse >= 1.0f) {
                droid->pulse_cur = 0.0f;
            }
        } else {
            droid->pulse *= 0.9f;
            if (droid->pulse < 0.05f) {
                droid->pulse_cur = 0.05f;
                droid->pulse_mul = 1.1f;
            }
        }
        break;
    case PROBE_STATE_FALLING:
    case PROBE_STATE_DYING_TIMED:
        quat_from_unit_axis_angle(&q2, &droid->spin_axis, droid->spin_speed * dt * 5.0f);
        quat_rotate_vector(&q2, &droid->fwd, &droid->fwd);
        quat_rotate_vector(&q2, &droid->up, &droid->up);
        if (droid->state == 3) {
            droid->vel.y += dt * 1.2f;
            droid->timer -= dt;
            if (droid->timer <= 0.0f) {
                droid->blast = 1;
                goto enter_explode;
            }
        } else {
            droid->vel.y += dt * 2.2f;
        }
        droid->pos.y += droid->vel.y * dt;
        droid->pos.x += droid->vel.x * dt;
        droid->pos.z += droid->vel.z * dt;
        if (Ai_FindTargetNear(F5_PTR_GET(droid->ai, void), dt, 10) == 1) {
        enter_explode:
            droid->state = 4;
            if (F5_PTR_GET(droid->shadow, void) != NULL) {
                heap_free(F5_PTR_GET(droid->shadow, void));
                F5_PTR_SET(droid->shadow, void, NULL);
            }
        } else {
            f = World_GetHeight(droid->pos.x, droid->pos.z, &g_HeightCache, NULL);
            if (f < droid->pos.y) {
                droid->blast = 2;
                droid->pos.y = f;
                droid->state = (World_GetSurfaceType(droid->pos.x, droid->pos.z, &g_HeightCache) == 0) ? 4 : 5;
                if (F5_PTR_GET(droid->shadow, void) != NULL) {
                    heap_free(F5_PTR_GET(droid->shadow, void));
                    F5_PTR_SET(droid->shadow, void, NULL);
                }
            }
        }
        break;
    }
}

s32 ProbeDroid_Handler(GameObj *obj, s16 msg, void *data) {
    ProbeVars *droid = F5_PTR_GET(obj->data, ProbeVars);

    switch ((u16)msg) {
    case MSG_CREATE: {
        ProbeActor *a = (ProbeActor *)data;
        const u8 *pathName;
        AreaActor *link;

        droid = (ProbeVars *)heap_alloc(sizeof(ProbeVars), 0);
        F5_PTR_SET(obj->data, ProbeVars, droid);
        F5_PTR_SET(droid->actor, ProbeActor, a);
        F5_PTR_SET(droid->inst, ModelInst, hob_inst_create("probe_droid"));
        F5_PTR_SET(F5_PTR_GET(droid->inst, ModelInst)->lodDist, void, g_probedroid_lod_dist);
        pose_set_euler(droid, a->euler.x, a->euler.y, a->euler.z);
        droid->pos = a->pos;
        droid->vel.z = 0.0001f;
        droid->vel.y = 0.0001f;
        droid->vel.x = 0.0001f;
        droid->scale = a->scale.x;
        if (a->scale.y > droid->scale) {
            droid->scale = a->scale.y;
        }
        if (a->scale.z > droid->scale) {
            droid->scale = a->scale.z;
        }
        pose_to_mtx34_scaled(F5_PTR_GET(droid->inst, ModelInst)->nodes, droid, droid->scale);
        F5_PTR_SET(obj->frame, void, droid);
        F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(droid->inst, ModelInst));
        droid->sideNode = actor_list_add(g_ObjListIds[a->side == 1 ? 5 : 0], obj);
        if (a->inRadarList != 0) {
            droid->radarNode = actor_list_add(g_ObjListIds[a->side == 1 ? 13 : 12], obj);
        } else {
            droid->radarNode = 0xFFFF;
        }
        droid->objNode = actor_list_add(g_ObjListIds[14], obj);
        droid->targetNode = actor_list_add(g_ObjListIds[a->side == 1 ? 25 : 24], obj);
        droid->bobStep = 0.0f;
        droid->farTicks = 0;
        droid->bob = 1.0f;
        droid->radius = F5_PTR_GET(F5_PTR_GET(droid->inst, ModelInst)->def, ModelDef)->sphereScale * droid->scale;
        actor_ai_create(&droid->ai, 0, obj, (void *)ProbeDroid_OnAiReset, NULL);
        pathName = F5_PTR(const u8, (u32)a->areaName + F5_PTR_ADDR(a));
        if (pathName[0] != '-' && (link = Actor_Find((const char *)pathName)) != NULL) {
            droid->home = link->pos;
            droid->wanderRange = link->radius - droid->radius;
            if (droid->wanderRange < 0.0f) {
                droid->wanderRange = 0.0f;
            }
        } else {
            droid->home = droid->pos;
            droid->wanderRange = 1.0f;
        }
        F5_PTR_SET(droid->shadow, Shadow, shadow_mesh_alloc(0.2f, 0.2f, 10));
        F5_PTR_GET(droid->shadow, Shadow)->fadeHeight = 7.0f;
        F5_PTR_GET(droid->shadow, Shadow)->heightShift = 0.2f;
        sndAddEmitterEx(droid->hover, &droid->pos, &droid->vel, 15.0f, 0.8f, 15, 0x1D, 1, 0x6E, 0);
        droid->hoverOn = 1;
        droid->humTimer = 0.0f;
        Sfx_AttachCraftGlows(droid->glows, F5_PTR_GET(droid->inst, ModelInst));
        break;
    }
    case MSG_DESTROY:
        if (droid->hoverOn == 1) {
            _sndRemoveEmitter(droid->hover);
        }
        if (F5_PTR_GET(droid->shadow, Shadow) != NULL) {
            gsys_free(F5_PTR_GET(droid->shadow, Shadow));
        }
        Ai_OnDestroyed(F5_PTR_GET(droid->ai, void), droid->state > 1, F5_PTR_GET(droid->actor, ProbeActor), 0, &F5_PTR_GET(droid->actor, ProbeActor)->destroyed_70);
        Sfx_FreeGlows(droid->glows, F5_PTR_GET(droid->inst, ModelInst));
        actor_ai_destroy(&droid->ai);
        hob_inst_destroy(F5_PTR_GET(droid->inst, ModelInst));
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        L3d_CheckZone(droid, dt, F5_PTR_GET(droid->actor, ProbeActor)->zones);
        switch (droid->state) {
        case PROBE_STATE_IDLE:
            droid->idleTime += dt;
            if (droid->idleTime >= droid->idleLimit) {
                ProbeDroid_PickWanderTarget((ProbeWanderVars *)droid);
            }
            ProbeDroid_UpdateMove((ProbeObj *)droid, dt);
            ai_acquire_target(F5_PTR_GET(droid->ai, void), F5_PTR_GET(droid->actor, ProbeActor)->targetMode1, F5_PTR_GET(droid->actor, ProbeActor)->targetMode2, dt);
            if (ai_is_target_in_alt_cone(F5_PTR_GET(droid->ai, void)) != 0) {
                ai_update_weapon(F5_PTR_GET(droid->ai, void), dt, 0, 0.0f);
            }
            break;
        case PROBE_STATE_WANDER:
            ProbeDroid_UpdateMove((ProbeObj *)droid, dt);
            droid->humTimer -= dt;
            if (droid->humTimer <= 0.0f) {
                u16 player;
                droid->humTimer = 5.0f;
                player = actor_list_iter_begin(g_ObjListIds[1], NULL);
                if (player != 0xFFFF) {
                    Vec3f *pf = Obj_GetFrame(player);
                    Vec3f d;
                    d.x = pf->x - droid->pos.x;
                    d.y = pf->y - droid->pos.y;
                    d.z = pf->z - droid->pos.z;
                    if (vec3_length(&d) <= 10.0f) {
                        sndAddEmitter(0, &droid->pos, &droid->vel, 10.0f, 0.2f, 0, 0x1B, 0x78, 0x50);
                    }
                }
            }
            ai_acquire_target(F5_PTR_GET(droid->ai, void), F5_PTR_GET(droid->actor, ProbeActor)->targetMode1, F5_PTR_GET(droid->actor, ProbeActor)->targetMode2, dt);
            if (ai_is_target_in_alt_cone(F5_PTR_GET(droid->ai, void)) != 0) {
                ai_update_weapon(F5_PTR_GET(droid->ai, void), dt, 0, 0.0f);
            }
            break;
        case PROBE_STATE_FALLING:
        case PROBE_STATE_DYING_TIMED:
            ProbeDroid_UpdateMove((ProbeObj *)droid, dt);
            break;
        case PROBE_STATE_EXPLODE: {
            if (droid->blast != 0) {
                s32 i;
                s32 pieces = (s16)(Rand_Next() % 3) + 2;
                for (i = 0; i < pieces; i++) {
                    Vec3f pos, vel;
                    if (droid->blast == 2) {
                        random_cone_dir(&pos, &vel, droid->radius * 0.5f, 0x1E, 0, 0);
                    } else {
                        random_cone_dir(&pos, &vel, droid->radius * 0.5f, 0x5A, 0, 0);
                    }
                    pos.x += droid->pos.x;
                    pos.y += droid->pos.y;
                    pos.z += droid->pos.z;
                    vec3_scale_random_range(&vel, 3.0f, 4.0f);
                    Sfx_SpawnDebris(&pos, &vel, 60.0f, 0.8f, 0.3f);
                }
                if (droid->blast == 2) {
                    shockwave_spawn_flat(&droid->pos, NULL, NULL, 0.5f, 1.0f);
                }
            }
            ion_spark_spawn(&droid->pos, droid->radius * 4.0f);
            Shockwave_Spawn(&droid->pos);
            sndAddEmitter(0, &droid->pos, &droid->vel, 24.0f, 0.4f, 0, 0x23, 0x7D, 0x28);
            actor_destroy(obj->id);
            return 1;
        }
        case PROBE_STATE_SPLASH: {
            s32 i;
            s32 pieces = (s16)(Rand_Next() % 3) + 3;
            for (i = 0; i < pieces; i++) {
                Vec3f pos, vel;
                f32 spin, life, scale;
                random_cone_dir(&pos, &vel, droid->radius * 0.5f, 0x50, 0, 0);
                pos.x += droid->pos.x;
                pos.y += droid->pos.y;
                pos.z += droid->pos.z;
                vec3_scale_random_range(&vel, 1.0f, 2.5f);
                spin = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 20.0);
                life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 80.0f)) + 0.5);
                scale = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + (f64)0.2f);
                Sfx_SpawnDebris(&pos, &vel, spin, life, scale);
                Sfx_SpawnSmokePuff(&pos, 0.05f, 0.2f);
            }
            water_splash_spawn(&droid->pos, 0.05f, 0.8f, 0.8f, 1.0f, 1.0f);
            Shockwave_Spawn(&droid->pos);
            sndAddEmitter(0, &droid->pos, &droid->vel, 20.0f, 0.4f, 0, 0x72, 0x7D, 0x28);
            actor_destroy(obj->id);
            return 1;
        }
        }
        if (level_obj_in_despawn_range(&droid->pos) != 0) {
            droid->farTicks = 0;
        } else {
            droid->farTicks++;
            if (droid->farTicks > 20) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        actor_ai_despawn_if_flagged(F5_PTR_GET(droid->ai, void));
        if (droid->glows[0] != 0xFF) {
            Sfx_AnimateGlows(droid->glows, F5_PTR_GET(droid->inst, ModelInst), *(f32 *)data);
        }
        break;
    }
    case MSG_DRAW: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        Vec3f saved = droid->pos;
        droid->pos.y += (droid->bob - 0.5f) * -0.08f;
        if (hob_inst_submit_scaled_visible(F5_PTR_GET(args->view, void), F5_PTR_GET(droid->inst, ModelInst), droid, F5_PTR_GET(droid->actor, ProbeActor)->scale.x, 0.02f) != 0 &&
            droid->glows[0] != 0xFF) {
            model_flares_submit(droid->glows, F5_PTR_GET(droid->inst, ModelInst), data);
        }
        droid->pos = saved;
        if (F5_PTR_GET(droid->shadow, Shadow) != NULL) {
            shadow_mesh_submit(F5_PTR_GET(args->drawList1, void), F5_PTR_GET(args->view, void), droid, F5_PTR_GET(droid->shadow, Shadow));
        }
        if (droid->hoverOn == 1) {
            sndUpdateEmitter(droid->hover, &droid->pos, &droid->vel, 0x6E);
        }
        break;
    }
    case MSG_CONTACT: {
        ContactMsg *cm = (ContactMsg *)data;
        if (droid->state != 2 && cm->otherId != 0xFFFF) {
            Vec3f *of = Obj_GetFrame(cm->otherId);
            ObjHitMsg hit;
            droid->vel.x = droid->pos.x - of->x;
            droid->vel.y = droid->pos.y - of->y;
            droid->vel.z = droid->pos.z - of->z;
            hal_VecNormalize(&droid->vel);
            droid->vel.x *= 1.5f;
            droid->vel.y *= 1.5f;
            droid->vel.z *= 1.5f;
            droid->state = 2;
            do {
                droid->tumbleAxis.x = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
                droid->tumbleAxis.y = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
                droid->tumbleAxis.z = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
            } while (vec3_length(&droid->tumbleAxis) == 0.0f);
            hal_VecNormalize(&droid->tumbleAxis);
            droid->tumbleRate = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 0.35555556416511536f;
            ion_spark_spawn(&droid->pos, 0.5f);
            sndAddEmitter(0, &droid->pos, &droid->vel, 24.0f, 0.6f, 0, 0x4E, 0x7D, 0x50);
            {
                s32 *hp = F5_PTR(s32, (u32)(g_Difficulty << 2) + F5_PTR_ADDR(F5_PTR_GET(droid->actor, ProbeActor))) + (0x6C / 4);
                if (*hp > 0) {
                    *hp = 0;
                actor_list_remove(droid->objNode, obj);
                actor_list_remove(droid->targetNode, obj);
                actor_list_remove(droid->sideNode, obj);
                if (droid->radarNode != 0xFFFF) {
                    actor_list_remove(droid->radarNode, obj);
                }
                actor_list_add(g_ObjListIds[10], obj);
                Actor_ApplyFlags(F5_PTR_GET(droid->actor, ProbeActor)->destroyed_78, F5_PTR_GET(droid->actor, ProbeActor)->destroyed_7C,
                              F5_PTR_GET(droid->actor, ProbeActor)->destroyed_70, F5_PTR_GET(droid->actor, ProbeActor)->destroyed_74,
                              F5_PTR_GET(droid->actor, ProbeActor)->destroyed_80, F5_PTR_GET(droid->actor, ProbeActor)->destroyed_84);
                Ai_CountMode1(obj);
                actor_entry_mark_dead(obj);
                }
            }
            hit.sourceId = 0xFFFF;
            hit.shooterId = 0xFFFF;
            hit.damage = 0x32;
            F5_PTR_SET(hit.pos, f32, NULL);
            hit.type = 7;
            actor_send_msg(cm->otherId, 5, &hit);
        }
        cm->handled = 1;
        break;
    }
    case MSG_HIT: {
        ObjHitMsg *hit = (ObjHitMsg *)data;
        if (ai_get_hp(F5_PTR_GET(droid->ai, void)) > 0) {
            weapon_hit_fx_spawn(hit);
            sndAddEmitter(0, &droid->pos, &droid->vel, 24.0f, 0.6f, 0, 0x29, 0x7D, 0x50);
            if (ai_sub_hp(F5_PTR_GET(droid->ai, void), hit->damage) <= 0) {
                if (F5_PTR_GET(hit->pos, f32) != NULL) {
                    droid->vel.x = F5_PTR_GET(hit->pos, f32)[3] * 1.5f;
                    droid->vel.y = F5_PTR_GET(hit->pos, f32)[4] * 1.5f;
                    droid->vel.z = F5_PTR_GET(hit->pos, f32)[5] * 1.5f;
                }
                do {
                    droid->tumbleAxis.x = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
                    droid->tumbleAxis.y = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
                    droid->tumbleAxis.z = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
                } while (vec3_length(&droid->tumbleAxis) == 0.0f);
                hal_VecNormalize(&droid->tumbleAxis);
                droid->tumbleRate = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 0.35555556416511536f;
                if (droid->hoverOn == 1) {
                    droid->hoverOn = 0;
                    _sndRemoveEmitter(droid->hover);
                }
                if (hit->type != 0xC) {
                    switch (Rand_Next() & 3) {
                    case PROBE_DEATH_INSTANT_BLAST: {
                        Vec3f dir;
                        droid->state = 4;
                        droid->blast = Rand_Next() & 1;
                        fx_random_dir_toward_camera(NULL, &dir, 0.0f, 0, 5, 1);
                        shockwave_spawn(1, &droid->pos, &dir, NULL, 0.1f, 0.5f, 0.1f, 1.0f);
                        break;
                    }
                    case PROBE_DEATH_TIMED_FALL:
                        droid->state = 3;
                        droid->vel.x *= 1.5f;
                        droid->vel.y *= 1.5f;
                        droid->vel.z *= 1.5f;
                        droid->idleLimit = 0.5f;
                        explosion_spawn(&droid->pos);
                        sndAddEmitter(0, &droid->pos, &droid->vel, 24.0f, 0.4f, 0, 0x23, 0x7D, 0x28);
                        break;
                    case PROBE_DEATH_DUST_FALL:
                        droid->state = 2;
                        explosion_spawn(&droid->pos);
                        sndAddEmitter(0, &droid->pos, &droid->vel, 24.0f, 0.4f, 0, 0x23, 0x7D, 0x28);
                        dust_cloud_emitter_spawn(&droid->pos, obj->id, 1.5f, 0.7f, 1.2f, 1.0f);
                        break;
                    case PROBE_DEATH_SMOKE_FALL:
                        droid->state = 2;
                        explosion_spawn(&droid->pos);
                        sndAddEmitter(0, &droid->pos, &droid->vel, 24.0f, 0.4f, 0, 0x23, 0x7D, 0x28);
                        smoke_trail_emitter_spawn(&droid->pos, obj->id, 1.5f, 0.4f, 1.2f, 1.0f);
                        break;
                    }
                } else {
                    droid->state = 2;
                    sndAddEmitter(0, &droid->pos, &droid->vel, 24.0f, 0.4f, 0, 0x23, 0x7D, 0x28);
                }
                actor_list_remove(droid->objNode, obj);
                actor_list_remove(droid->targetNode, obj);
                actor_list_remove(droid->sideNode, obj);
                if (droid->radarNode != 0xFFFF) {
                    actor_list_remove(droid->radarNode, obj);
                }
                actor_list_add(g_ObjListIds[10], obj);
                Actor_ApplyFlags(F5_PTR_GET(droid->actor, ProbeActor)->destroyed_78, F5_PTR_GET(droid->actor, ProbeActor)->destroyed_7C,
                              F5_PTR_GET(droid->actor, ProbeActor)->destroyed_70, F5_PTR_GET(droid->actor, ProbeActor)->destroyed_74,
                              F5_PTR_GET(droid->actor, ProbeActor)->destroyed_80, F5_PTR_GET(droid->actor, ProbeActor)->destroyed_84);
                Ai_CountMode1(obj);
                actor_entry_mark_dead(obj);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    }
    return 1;
}
