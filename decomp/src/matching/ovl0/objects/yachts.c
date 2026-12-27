/* Merged Pure-C TU: ovl0/objects/yachts (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum YachtState {
    YACHT_NEW     = 0,
    YACHT_MOVING  = 1,
    YACHT_STOPPED = 2,
    YACHT_DYING   = 3
} YachtState;

typedef struct { f32 x, y, z, w; } Quat;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    u8 pad0[0x44];
    f32 bound_radius;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    u8 pad4[0x24];
    Mat3x4 mat;
} ModelInst;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    u8 zones[0x58 - 0x34];
    s32 fullHealth;
    F5_PTR_CELL(const char) model_name;
    u8 pad60[0xC];
    s32 health;
    s32 destroyed[6];
    s32 removeWhenFar;
    s32 path_off;
    f32 spline_speed;
    f32 lift_dist;
    f32 lift_roll;
    f32 path_start;
    s32 reset_blend;
    s32 side;
    s32 in_radar;
    s32 fireproof;
    s32 burnt[6];
    s32 hitPoints[3];
} YachtActor;
typedef struct {
    u8 pad0[2];
    u8 noHealth;
} AppearObj;
typedef struct {
    F5_PTR_CELL(const char) name;
    F5_PTR_CELL(AppearObj) appearObj;
    F5_PTR_CELL(Vec3f) appearPos;
    F5_PTR_CELL(YachtActor) cloneParam;
} SpawnAltParams;
typedef struct {
    u16 sourceId;
    u16 pad2;
    u16 type;
    u16 damage;
    F5_PTR_CELL(Vec3f) pos;
} HitMsg;
typedef struct {
    union {
        s32 i;
        f32 f;
    } u;
    s32 waitCount;
    u8 waitCounter;
    u8 waitFlag;
    u8 waitFlagValue;
    u8 padB[0x18 - 0xB];
    u8 kind;
} NoteMsg;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(YachtActor) actor;
    F5_PTR_CELL(void) ai;
    f32 radius;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    s32 reserved48;
    s32 farTicks;
    s32 maxHitPoints;
    s32 hitPoints;
    f32 bobPhaseX;
    f32 bobPhaseZ;
    f32 bobRateX;
    f32 bobRateZ;
    f32 bobAmount;
    Vec3f restFwd;
    Vec3f restUp;
    s32 engine;
    u8 pad88[0xC8 - 0x88];
    u8 engineOn;
    u8 state;
    u8 padCA[2];
    u8 glows;
    u8 padCD[0x104 - 0xCD];
} YachtVars;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(YachtVars) data;
    F5_PTR_CELL(YachtVars) frame;
    F5_PTR_CELL(ModelInst) inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} GameObj;

extern s32 g_Difficulty;
extern u8 g_InFrontend;
extern u16 g_ObjListIds[];
extern u16 g_ObjListMisc;

extern s32 Ai_InitHealth(void *, void *, void *);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern void quat_from_cardinal_axis_angle(Quat *, u8, f32);
extern void hal_QuatMul(Quat *, Quat *, Quat *);
extern f32 __sinf(f32);
extern f64 fabs(f64);
extern void *heap_alloc(s32, s32);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat3x4 *, f32);
extern void rot_matrix_angle_neg_call(Mat3x4 *, f32);
extern void rot_matrix_angle_fill(Mat3x4 *, f32);
extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);
extern f32 vec3_length(Vec3f *);
extern u16 actor_list_add(u16, GameObj *);
extern void actor_list_remove(u16, GameObj *);
extern void actor_destroy(u16);
extern Vec3f *Obj_GetFrame(u16);
extern void *Actor_Find(u8 *);
extern s32 level_obj_in_despawn_range(YachtVars *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void pose_to_mtx34_vec_scale(Mat3x4 *, YachtVars *, Vec3f *);
extern void pose_set_euler(YachtVars *, f32, f32, f32);
extern void ion_spark_spawn(Vec3f *, f32);
extern void explosion_spawn_tiny(Vec3f *, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern s32 Sfx_AttachCraftGlows(void *, void *);
extern void model_flares_submit(u8 *, ModelInst *, void *);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void Sfx_SpawnDebris(Vec3f *, Vec3f *, f32, f32, f32);
extern void shockwave_spawn_flat(void *, void *, void *, f32, f32);
extern void Sfx_FreeGlows(u8 *, ModelInst *);
extern void Sfx_AnimateGlows(u8 *, ModelInst *, f32);
extern void weapon_hit_fx_spawn(void *);
extern void spark_arc_actor_spawn(void *, u16, f32, s32);
extern void fx_predict_position(void *, void *, void *, f32);
extern void sndAddEmitter(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void sndAddEmitterEx(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern s32 _sndRemoveEmitter(void *);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern s32 L3d_CheckZone(void *, f32, void *);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(void *);
extern void Speech_Stub(s32);
extern s32 Ai_ForwardHit(void *, void *);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern void Ai_SaveState(void *, void *);
extern s32 ai_get_hp(void *);
extern s32 ai_sub_hp(void *, s32);
extern F5_RET_ABI(s16, s32) ai_get_faction(void *);
extern void actor_entry_mark_dead(GameObj *);
extern void Ai_CountMode1(GameObj *);
extern void ai_movement_stop(void *);
extern s32 ai_path_attach_ex(void *, void *, f32, f32, f32, f32, f32);
extern void AiMove_Update(void *, f32);
extern s32 ai_path_set_trail_params(void *, f32, u8, u8, u8, s32);
extern void ai_path_update_flags(void *, s32, s32);
extern void ai_path_trigger_pitch_up(void *);
extern void ai_path_set_speed(void *, f32, f32, f32, u8);
extern void ai_path_apply_impulse(void *, void *);

extern void Ai_SetMode(void *, s32);
extern s16 Rand_Next(void);

void Yacht_OnAiReset(GameObj *obj, s32 unused, SpawnAltParams *alt) {
    YachtVars *vars = F5_PTR_GET(obj->data, YachtVars);
    YachtActor *actor = F5_PTR_GET(vars->actor, YachtActor);
    f32 r1;
    f32 r2;

    Ai_InitHealth(F5_PTR_GET(vars->ai, void), &actor->health, actor);
    Ai_SetMode(F5_PTR_GET(vars->ai, void), F5_PTR_GET(vars->actor, YachtActor)->side);
    if ((obj->flags & 0x20) == 0) {
        vars->maxHitPoints = actor->fullHealth;
        if (vars->maxHitPoints == 0) {
            vars->maxHitPoints = g_Difficulty[actor->hitPoints];
            if (vars->maxHitPoints == 0) {
                vars->maxHitPoints = 1;
            }
        }
        vars->hitPoints = g_Difficulty[actor->hitPoints];
    } else {
        actor = F5_PTR_GET(alt->cloneParam, YachtActor);
        vars->maxHitPoints = g_Difficulty[actor->hitPoints];
        if (vars->maxHitPoints == 0) {
            vars->maxHitPoints = 1;
        }
        vars->hitPoints = vars->maxHitPoints;
    }
    if (vars->hitPoints > 0) {
        vars->state = 0;
    } else {
        vars->state = 2;
    }
    vars->bobPhaseX = 0.0f;
    r1 = (f32)(Rand_Next() & 0x7F) - 64.0f;
    vars->bobPhaseZ = 0.0f;
    vars->bobRateX = __builtin_fabsf(r1 / 320.0f);
    r2 = (f32)(Rand_Next() & 0x7F) - 64.0f;
    vars->bobAmount = 0.0f;
    vars->bobRateZ = __builtin_fabsf(r2 / 320.0f);
    vars->restFwd = vars->fwd;
    vars->restUp = vars->up;
    vars->engineOn = 0;
}

void Yacht_UpdateBob(YachtVars *yacht, f32 dt) {
    Quat qPitch;
    Quat qRoll;
    Quat qRot;
    Vec3f rotated;
    f32 amount;
    f32 phaseX;
    f32 phaseZ;
    phaseX = yacht->bobPhaseX + (dt * yacht->bobRateX);
    yacht->bobPhaseX = phaseX;
    if (phaseX > 1.0f) {
        yacht->bobPhaseX = phaseX - 2.0f;
    }
    phaseZ = yacht->bobPhaseZ + (dt * yacht->bobRateX);
    yacht->bobPhaseZ = phaseZ;
    if (phaseZ > 1.0f) {
        yacht->bobPhaseZ = phaseZ - 2.0f;
    }
    amount = yacht->bobAmount + (dt * 0.5f);
    yacht->bobAmount = amount;
    if (amount > 1.0f) {
        yacht->bobAmount = 1.0f;
    }
    quat_from_cardinal_axis_angle(&qPitch, 0, __sinf(yacht->bobPhaseX * 3.1415927f) * yacht->bobAmount);
    quat_from_cardinal_axis_angle(&qRoll, 2, __sinf(yacht->bobPhaseZ * 3.1415927f) * yacht->bobAmount);
    hal_QuatMul(&qRoll, &qPitch, &qRot);
    quat_rotate_vector(&qRot, &yacht->restFwd, &rotated);
    yacht->fwd = rotated;
    quat_rotate_vector(&qRot, &yacht->restUp, &rotated);
    yacht->up = rotated;
}

s32 Yacht_Handler(GameObj *obj, u16 msg, void *data) {
    YachtVars *yacht = F5_PTR_GET(obj->data, YachtVars);
    Vec3f p;
    Vec3f v;

    switch (msg) {
    case MSG_CREATE:
    case MSG_CREATE_ALT: {
        YachtActor *a = (YachtActor *)data;
        SpawnAltParams *alt = (SpawnAltParams *)data;
        u8 *pathName;
        s32 i;

        yacht = (YachtVars *)heap_alloc(0x104, 0);
        F5_PTR_SET(obj->data, YachtVars, yacht);
        if ((obj->flags & 0x20) == 0) {
            F5_PTR_SET(yacht->actor, YachtActor, a);
            yacht->pos.x = a->pos.x;
            yacht->pos.y = a->pos.y;
            yacht->pos.z = a->pos.z;
            pathName = F5_PTR(u8, (u32)a->path_off + F5_PTR_ADDR(a));
        } else {
            a = F5_PTR_GET(alt->cloneParam, YachtActor);
            F5_PTR_SET(yacht->actor, YachtActor, a);
            if (F5_PTR_GET(alt->appearObj, AppearObj)->noHealth == 3) {
                yacht->pos = *F5_PTR_GET(alt->appearPos, Vec3f);
                pathName = (u8 *)F5_PTR_GET(alt->name, const char);
            } else {
                yacht->pos.x = 0.0f;
                yacht->pos.y = 0.0f;
                yacht->pos.z = 0.0f;
                pathName = (u8 *)"-";
            }
        }
        F5_PTR_SET(yacht->inst, ModelInst, hob_inst_create(F5_PTR_GET(a->model_name, const char)));
        pose_set_euler(yacht, a->rot.x, a->rot.y, a->rot.z);
        yacht->vel.x = yacht->vel.y = yacht->vel.z = 0.0f;
        hal_MtxSetScale(&F5_PTR_GET(yacht->inst, ModelInst)->mat, a->scale.x, a->scale.y, a->scale.z);
        sincos_rotate_buffer_scaled(&F5_PTR_GET(yacht->inst, ModelInst)->mat, a->rot.x);
        rot_matrix_angle_neg_call(&F5_PTR_GET(yacht->inst, ModelInst)->mat, a->rot.y);
        rot_matrix_angle_fill(&F5_PTR_GET(yacht->inst, ModelInst)->mat, a->rot.z);
        vec3_add_inplace(&F5_PTR_GET(yacht->inst, ModelInst)->mat, yacht->pos.x, yacht->pos.y, yacht->pos.z);
        F5_PTR_SET(obj->frame, YachtVars, yacht);
        F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(yacht->inst, ModelInst));
        yacht->objNode = actor_list_add(g_ObjListIds[0x1C / 2], obj);
        yacht->targetNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x2E / 2) : ((a->side == 0) ? (0x2C / 2) : (0x2A / 2))], obj);
        yacht->sideNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0xA / 2) : 0], obj);
        if (a->in_radar != 0) {
            yacht->radarNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x1A / 2) : (0x18 / 2)], obj);
        } else {
            yacht->radarNode = 0xFFFF;
        }
        yacht->radius = F5_PTR_GET(F5_PTR_GET(yacht->inst, ModelInst)->def, ModelDef)->bound_radius * F5_PTR_GET(yacht->actor, YachtActor)->scale.x * 1.25f;
        actor_ai_create(&yacht->ai, 0, obj, Yacht_OnAiReset, (msg != 1) ? (void *)alt : NULL);
        if (yacht->state != 2 && pathName[0] != '-') {
            void *spline = Actor_Find(pathName);
            ai_path_attach_ex(F5_PTR_GET(yacht->ai, void), spline, F5_PTR_GET(yacht->actor, YachtActor)->spline_speed, F5_PTR_GET(yacht->actor, YachtActor)->path_start,
                               F5_PTR_GET(yacht->actor, YachtActor)->lift_dist, F5_PTR_GET(yacht->actor, YachtActor)->lift_roll, 0.5f);
            ai_path_update_flags(F5_PTR_GET(yacht->ai, void), 1, 0);
            ai_path_set_speed(F5_PTR_GET(yacht->ai, void), (f32)yacht->hitPoints / (f32)yacht->maxHitPoints, 0.0f, 0.0f, 1);
            yacht->state = 1;
            if (a->reset_blend != 0) {
                ai_path_trigger_pitch_up(F5_PTR_GET(yacht->ai, void));
            }
            yacht->engineOn = 1;
            sndAddEmitterEx(&yacht->engine, &yacht->pos, &yacht->vel, 10.0f, 0.1f, 0xF, 0x35, 1, 0x6E, 0x28);
        }
        yacht->farTicks = 0;
        yacht->reserved48 = 0;
        if (yacht->hitPoints <= 0) {
            for (i = 0; i < 6; i++) {
                spark_arc_actor_spawn(NULL, obj->id, 0.6f, 1);
            }
        }
        Sfx_AttachCraftGlows(&yacht->glows, F5_PTR_GET(yacht->inst, ModelInst));
        break;
    }
    case MSG_DESTROY:
        if (yacht->engineOn == 1) {
            _sndRemoveEmitter(&yacht->engine);
        }
        Ai_OnDestroyed(F5_PTR_GET(yacht->ai, void), ai_get_hp(F5_PTR_GET(yacht->ai, void)) <= 0, F5_PTR_GET(yacht->actor, YachtActor), 0, F5_PTR_GET(yacht->actor, YachtActor)->destroyed);
        actor_ai_destroy(&yacht->ai);
        Sfx_FreeGlows(&yacht->glows, F5_PTR_GET(yacht->inst, ModelInst));
        hob_inst_destroy(F5_PTR_GET(yacht->inst, ModelInst));
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        L3d_CheckZone(yacht, dt, F5_PTR_GET(yacht->actor, YachtActor)->zones);
        switch (yacht->state) {
        case YACHT_NEW:
            break;
        case YACHT_MOVING:
            AiMove_Update(F5_PTR_GET(yacht->ai, void), dt);
            break;
        case YACHT_DYING: {
            s32 count = (s16)(Rand_Next() % 5) + 5;
            s32 i;
            for (i = 0; i < count; i++) {
                f32 spin;
                f32 life;
                f32 scale;
                random_cone_dir(&p, &v, yacht->radius * 0.5f, 0x5A, 0, 0);
                p.x += yacht->pos.x;
                p.y += yacht->pos.y;
                p.z += yacht->pos.z;
                vec3_scale_random_range(&v, 2.0f, 4.0f);
                spin = (f32)(fabs((f64)((((f32)(Rand_Next() & 0x7F) - 64.0f) / 32.0f) * 5.0f)) + 20.0);
                life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 25.6f)) + 2.0);
                scale = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 213.33333f)) + 0.3f);
                Sfx_SpawnDebris(&p, &v, spin, life, scale);
            }
            shockwave_spawn_flat(&yacht->pos, 0, 0, 2.5f, 1.0f);
            ion_spark_spawn(&yacht->pos, yacht->radius * 3.0f);
            sndAddEmitter(0, &yacht->pos, &yacht->vel, 24.0f, 0.8f, 0, 0x22, 0x7D, 0x50);
            actor_destroy(obj->id);
            return 1;
        }
        case YACHT_STOPPED:
            Yacht_UpdateBob(yacht, dt);
            break;
        default:
            break;
        }
        if (F5_PTR_GET(yacht->actor, YachtActor)->removeWhenFar == 0 || level_obj_in_despawn_range(yacht) != 0) {
            yacht->farTicks = 0;
        } else {
            yacht->farTicks++;
            if (yacht->farTicks > 0x14) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        if (yacht->glows != 0xFF) {
            Sfx_AnimateGlows(&yacht->glows, F5_PTR_GET(yacht->inst, ModelInst), *(f32 *)data);
        }
        actor_ai_despawn_if_flagged(F5_PTR_GET(yacht->ai, void));
        break;
    }
    case MSG_DRAW:
        pose_to_mtx34_vec_scale(&F5_PTR_GET(yacht->inst, ModelInst)->mat, yacht, &F5_PTR_GET(yacht->actor, YachtActor)->scale);
        if (Model_Draw(F5_PTR_LOAD(data, void), F5_PTR_GET(yacht->inst, ModelInst), yacht, yacht->radius) != 0 && yacht->glows != 0xFF) {
            model_flares_submit(&yacht->glows, F5_PTR_GET(yacht->inst, ModelInst), data);
        }
        if (yacht->engineOn == 1) {
            sndUpdateEmitter(&yacht->engine, &yacht->pos, &yacht->vel, 0x6E);
        }
        break;
    case MSG_CONTACT: {
        u16 *who = (u16 *)data;
        if (*who != 0xFFFF) {
            Vec3f *other = Obj_GetFrame(*who);
            f32 len;
            p.x = yacht->pos.x - other->x;
            p.y = yacht->pos.y - other->y;
            p.z = yacht->pos.z - other->z;
            len = vec3_length(&p);
            if (len > 0.0f) {
                p.x = (p.x / len) * 0.2f;
                p.y = (p.y / len) * 0.2f;
                p.z = (p.z / len) * 0.2f;
                ai_path_apply_impulse(F5_PTR_GET(yacht->ai, void), &p);
            }
        }
        break;
    }
    case MSG_HIT: {
        HitMsg *hit = (HitMsg *)data;
        if (hit->type == 0xC && F5_PTR_GET(yacht->actor, YachtActor)->fireproof == 0) {
            if (F5_PTR_GET(hit->pos, Vec3f) != NULL) {
                fx_predict_position(F5_PTR_GET(hit->pos, Vec3f), 0, &p, 0.2f);
                explosion_spawn_tiny(&p, 0.4f);
            }
            if (yacht->hitPoints > 0) {
                sndAddEmitter(0, &yacht->pos, &yacht->vel, 20.0f, 0.3f, 0, 0x34, 0x7D, 0x50);
                if (ai_get_faction(F5_PTR_GET(yacht->ai, void)) == 1 && g_InFrontend == 0) {
                    Speech_Stub(0x1F4);
                }
                yacht->hitPoints -= hit->damage;
                if (yacht->hitPoints <= 0) {
                    s32 i;
                    yacht->hitPoints = 0;
                    if ((obj->flags & 0x20) == 0) {
                        F5_PTR(YachtActor, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(yacht->actor, YachtActor)))->hitPoints[0] = 0;
                        Ai_SaveState(F5_PTR_GET(yacht->ai, void), F5_PTR_GET(yacht->actor, YachtActor));
                    }
                    sndAddEmitter(0, &yacht->pos, &yacht->vel, 24.0f, 0.8f, 0, 0x43, 0x7E, 0x5A);
                    Actor_ApplyFlags(F5_PTR_GET(yacht->actor, YachtActor)->burnt[2], F5_PTR_GET(yacht->actor, YachtActor)->burnt[3], F5_PTR_GET(yacht->actor, YachtActor)->burnt[0],
                                  F5_PTR_GET(yacht->actor, YachtActor)->burnt[1], F5_PTR_GET(yacht->actor, YachtActor)->burnt[4], F5_PTR_GET(yacht->actor, YachtActor)->burnt[5]);
                    for (i = 0; i < 6; i++) {
                        spark_arc_actor_spawn(NULL, obj->id, 0.6f, 1);
                    }
                }
                ai_path_set_speed(F5_PTR_GET(yacht->ai, void), (f32)yacht->hitPoints / (f32)yacht->maxHitPoints,
                                   (yacht->hitPoints > 0) ? 0.1f : 0.0f, 4.0f, 1);
            }
        } else if (ai_get_hp(F5_PTR_GET(yacht->ai, void)) > 0) {
            weapon_hit_fx_spawn(hit);
            sndAddEmitter(0, &yacht->pos, &yacht->vel, 18.0f, 0.3f, 0, 0x4E, 0x78, 0x28);
            if (ai_get_faction(F5_PTR_GET(yacht->ai, void)) == 1 && g_InFrontend == 0) {
                Speech_Stub(0x1F4);
            }
            if (ai_sub_hp(F5_PTR_GET(yacht->ai, void), hit->damage) <= 0) {
                yacht->state = 3;
                actor_list_remove(yacht->objNode, obj);
                actor_list_remove(yacht->targetNode, obj);
                actor_list_remove(yacht->sideNode, obj);
                if (yacht->radarNode != 0xFFFF) {
                    actor_list_remove(yacht->radarNode, obj);
                }
                actor_list_add(g_ObjListMisc, obj);
                Actor_ApplyFlags(F5_PTR_GET(yacht->actor, YachtActor)->destroyed[2], F5_PTR_GET(yacht->actor, YachtActor)->destroyed[3], F5_PTR_GET(yacht->actor, YachtActor)->destroyed[0],
                              F5_PTR_GET(yacht->actor, YachtActor)->destroyed[1], F5_PTR_GET(yacht->actor, YachtActor)->destroyed[4], F5_PTR_GET(yacht->actor, YachtActor)->destroyed[5]);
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
        NoteMsg *note = (NoteMsg *)data;
        switch (note->kind) {
        case NOTE_PATH_WAIT:
            ai_path_set_trail_params(F5_PTR_GET(yacht->ai, void), note->u.f, note->waitFlag, note->waitFlagValue, note->waitCounter, note->waitCount);
            break;
        case NOTE_CLIP_SPEED:
            if (note->u.f == 0.0f) {
                ai_movement_stop(F5_PTR_GET(yacht->ai, void));
                yacht->state = 2;
                yacht->restFwd = yacht->fwd;
                yacht->restUp = yacht->up;
            }
            break;
        case NOTE_SIDE:
            if (ai_get_hp(F5_PTR_GET(yacht->ai, void)) > 0) {
                actor_list_remove(yacht->targetNode, obj);
                yacht->targetNode = actor_list_add(g_ObjListIds[(note->u.i == 1) ? (0x2E / 2) : (0x2C / 2)], obj);
                actor_list_remove(yacht->sideNode, obj);
                yacht->sideNode = actor_list_add(g_ObjListIds[(note->u.i == 1) ? (0xE / 2) : (0x12 / 2)], obj);
                if (yacht->radarNode != 0xFFFF) {
                    actor_list_remove(yacht->radarNode, obj);
                    if (F5_PTR_GET(yacht->actor, YachtActor)->in_radar != 0) {
                        yacht->radarNode = actor_list_add(g_ObjListIds[(note->u.i == 1) ? (0x1A / 2) : (0x18 / 2)], obj);
                    }
                }
                Ai_SetMode(F5_PTR_GET(yacht->ai, void), note->u.i);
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
