/* Merged Pure-C TU: ovl0/objects/genericvehicle (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum VehicleKind {
    VEHICLE_LIGHT  = 0,
    VEHICLE_HEAVY  = 1,
    VEHICLE_MEDIUM = 2,
    VEHICLE_HOVER  = 3,
    VEHICLE_LARGE  = 4
} VehicleKind;

typedef enum VehicleState {
    VEHICLE_NEW    = 0,
    VEHICLE_MOVING = 1,
    VEHICLE_DYING  = 2
} VehicleState;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    Vec3 pos;
    Vec3 dir;
    Vec3 up;
    Vec3 vel;
} ObjBody;
typedef struct {
    u8 pad0[0x198];
    u16 myId;
} VehicleAi;
typedef struct {
    ObjBody body;
    F5_PTR_CELL(void) inst;
    u8 pad34[4];
    F5_PTR_CELL(VehicleAi) ai;
    s16 kind;
    u16 pad3E;
    f32 radius;
    f32 scale;
} VehicleFxVars;
typedef struct {
    f32 m[12];
} Mat34;
typedef struct {
    u8 pad0[0x44];
    f32 sphereScale;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    u8 pad4[0x24];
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
    f32 enable;
    f32 heightShift;
    f32 length;
    f32 width;
    f32 depth;
    f32 maxAlpha;
    u16 pad18;
    u16 type;
} VehicleShadowDef;
typedef struct {
    u8 pad0[0x10];
    Vec3 pos;
    Vec3 euler;
    Vec3 scale;
    u8 zones[0x28];
    F5_PTR_CELL(void) modelName;
    u8 pad60[0xC];
    s32 health;
    s32 ev70;
    s32 ev74;
    s32 ev78;
    s32 ev7C;
    s32 ev80;
    s32 ev84;
    s32 removeWhenFar;
#ifdef PC_PORT
    /* Level DAT VehicleActor.kind (+0x8C) is stored and byte-swapped as a 32-bit s32:
     * on N64 BE its low halfword sits at +0x8E, whereas on little-endian PC hosts it sits at +0x8C. */
    u16 kind;
    u8 pad8E[2];
#else
    u8 pad8C[2];
    u16 kind;
#endif
    s32 pathNameOfs;
    f32 splineSpeed;
    f32 liftDist;
    f32 liftRoll;
    f32 pathStart;
    f32 pathA4;
    f32 hoverHeight;
    s32 side;
    s32 inRadarList;
} VehicleActor;
typedef struct {
    Vec3 pos;
    u8 padC[0x18];
    Vec3 vel;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(VehicleActor) actor;
    F5_PTR_CELL(void) ai;
    s16 kind;
    s16 state;
    f32 radius;
    f32 scale;
    f32 hoverPhase;
    f32 hoverRate;
    f32 moveSpeed;
    F5_PTR_CELL(Shadow) shadow;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    u8 engine[0x44];
    u8 engineOn;
    u8 engineVolume;
    u16 farTicks;
} GenvVars;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(GenvVars) data;
    F5_PTR_CELL(GenvVars) frame;
    F5_PTR_CELL(ModelInst) inst;
    u8 pad10[6];
    u16 id;
} GameObj;
typedef struct {
    F5_PTR_CELL(void) view;
    u8 pad4[4];
    F5_PTR_CELL(void) drawList;
} DrawMsgArgs;
typedef struct {
    u16 sourceId;
    u8 pad2[4];
    u16 damage;
} HitMsg;
typedef struct {
    union {
        struct {
            f32 waitTime;
            s32 count;
            u8 counter;
            u8 flag;
            u8 flagValue;
        } wait;
        struct {
            u32 pad0;
            f32 speed;
            f32 minSpeed;
            f32 blendTime;
            u8 relative;
        } speed;
        s32 side;
        u8 raw[0x18];
    } u;
    u8 kind;
} NoteMsg;

extern u16 g_ObjListIds[];
extern VehicleShadowDef g_VehicleShadowDefs[];

extern double fabs(double);
extern s32 Rand_Next(void);
extern void Shockwave_Spawn(void *);
extern void ion_spark_spawn(void *, f32);
extern void coll_model_world_center_get(void *, void *);
extern void shadow_spawn_static_decal(void *, f32, f32, s16);
extern void random_cone_dir(void *, void *, f32, s32, s32, s32);
extern void vec3_scale_random_range(void *, f32, f32);
extern void Sfx_SpawnDebris(void *, void *, f32, f32, f32);
extern void shockwave_spawn_raw(s32, void *, void *, f32, f32, f32);
extern void actor_local_to_world_pos(u16, void *, void *);
extern void heap_free(void *);
extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
extern void vec3_add_inplace(Mat34 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat34 *, f32);
extern void rot_matrix_angle_neg_call(Mat34 *, f32);
extern void rot_matrix_angle_fill(Mat34 *, f32);
extern void hal_MtxSetScale(Mat34 *, f32, f32, f32);
extern f32 __sinf(f32);
extern u16 actor_list_add(u16, GameObj *);
extern void actor_list_remove(u16, GameObj *);
extern void actor_destroy(u16);
extern void *Actor_Find(u8 *);
extern s32 level_obj_in_despawn_range(GenvVars *);
extern void * hob_inst_create(void *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void pose_to_mtx34_scaled(Mat34 *, GenvVars *, f32);
extern void pose_set_euler(GenvVars *, f32, f32, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern Shadow *shadow_mesh_alloc(f32, f32, u16);
extern void shadow_mesh_submit(void *, void *, void *, void *);
extern void weapon_hit_fx_spawn(void *);
extern void sndAddEmitter(void *, GenvVars *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern void sndAddEmitterEx(void *, GenvVars *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
extern s32 _sndRemoveEmitter(void *);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern s32 L3d_CheckZone(void *, f32, void *);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(void *);
extern s32 Ai_ForwardHit(void *, void *);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern s32 ai_get_hp(void *);
extern s32 ai_sub_hp(void *, s32);
extern void Ai_SetMode(void *, s32);
extern void ai_clear_target(void *);
extern void actor_entry_mark_dead(GameObj *);
extern void Ai_CountMode1(GameObj *);
extern s32 ai_path_attach_ex(void *, void *, f32, f32, f32, f32, f32);
extern f32 ai_path_set_hover_height(void *, f32);
extern void AiMove_Update(void *, f32);
extern s32 ai_path_set_trail_params(void *, f32, u8, u8, u8, s32);
extern void ai_path_update_flags(void *, s32, s32);
extern void ai_path_set_speed(void *, f32, f32, f32, u8);
extern s32 Ai_InitHealth(void *, void *, void *);
void Vehicle_InitVars(GameObj *obj);

void Vehicle_SpawnEffects(VehicleFxVars *fx) {
    ObjBody b;
    Vec3 hitDir;
    Vec3 center;
    Vec3 p;
    Vec3 v;
    s32 i;
    s32 count;

    actor_local_to_world_pos(F5_PTR_GET(fx->ai, VehicleAi)->myId, &hitDir, 0);
    coll_model_world_center_get(F5_PTR_GET(fx->inst, void), &center);
    switch (fx->kind) {
    case VEHICLE_LIGHT:
        Shockwave_Spawn(fx);
        ion_spark_spawn(fx, fx->radius * 1.2f);
        count = ((s16)Rand_Next()) % 3 + 5;
        for (i = 0; i < count; i++) {
            f32 a;
            f32 c;
            f32 d;
            random_cone_dir(&p, &v, fx->radius * 0.25f, 70, 0, 0);
            p.x += fx->body.pos.x;
            p.y += fx->body.pos.y;
            p.z += fx->body.pos.z;
            vec3_scale_random_range(&v, 1.0f, 2.0f);
            a = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f) + 12.0;
            c = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 213.33333f) + 0.6000000238418579;
            d = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f) + 0.20000000298023224;
            Sfx_SpawnDebris(&p, &v, a, c, d);
        }
        shadow_spawn_static_decal(fx, fx->scale, fx->scale * 1.5f, 12);
        break;
    case VEHICLE_HEAVY:
        b.up = fx->body.up;
        b.dir = fx->body.dir;
        b.vel = hitDir;
        b.pos = center;
        shockwave_spawn_raw(2, &b, 0, 0.8f, 1.2f, 0.6f);
        ion_spark_spawn(fx, fx->radius * 5.0f);
        Shockwave_Spawn(fx);
        for (i = 0; i < 15; i++) {
            f32 a;
            f32 c;
            f32 d;
            random_cone_dir(&p, &v, fx->radius * 0.25f, 50, 0, 0);
            p.x += fx->body.pos.x;
            p.y += fx->body.pos.y;
            p.z += fx->body.pos.z;
            vec3_scale_random_range(&v, 1.5f, 4.0f);
            a = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f) + 12.0;
            c = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 25.6f) + 2.5;
            d = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f) + 0.20000000298023224;
            Sfx_SpawnDebris(&p, &v, a, c, d);
        }
        shadow_spawn_static_decal(fx, fx->scale * 6.0f, fx->scale * 10.0f, 12);
        break;
    case VEHICLE_MEDIUM:
        ion_spark_spawn(fx, fx->radius * 3.0f);
        break;
    case VEHICLE_HOVER:
        ion_spark_spawn(fx, fx->radius * 3.0f);
        break;
    case VEHICLE_LARGE:
        ion_spark_spawn(fx, fx->radius * 3.0f);
        break;
    }
}

s32 Vehicle_Handler(GameObj *obj, u16 msg, void *data) {
    GenvVars *genv = F5_PTR_GET(obj->data, GenvVars);

    switch (msg) {
        case MSG_CREATE: {
            VehicleActor *a = (VehicleActor *)data;
            u8 *pathName;
            VehicleShadowDef *sd;

            F5_PTR_SET(genv->actor, VehicleActor, a);
            F5_PTR_SET(genv->inst, ModelInst, hob_inst_create(F5_PTR_GET(a->modelName, void)));
            genv->kind = a->kind;
            genv->pos.x = a->pos.x;
            genv->pos.y = a->pos.y;
            genv->pos.z = a->pos.z;
            pose_set_euler(genv, a->euler.x, a->euler.y, a->euler.z);
            genv->vel.x = genv->vel.y = genv->vel.z = 0.0f;
            genv->scale = a->scale.x;
            hal_MtxSetScale(&F5_PTR_GET(genv->inst, ModelInst)->local, a->scale.x, a->scale.y, a->scale.z);
            sincos_rotate_buffer_scaled(&F5_PTR_GET(genv->inst, ModelInst)->local, a->euler.x);
            rot_matrix_angle_neg_call(&F5_PTR_GET(genv->inst, ModelInst)->local, a->euler.y);
            rot_matrix_angle_fill(&F5_PTR_GET(genv->inst, ModelInst)->local, a->euler.z);
            vec3_add_inplace(&F5_PTR_GET(genv->inst, ModelInst)->local, genv->pos.x, genv->pos.y, genv->pos.z);
            genv->radius = F5_PTR_GET(F5_PTR_GET(genv->inst, ModelInst)->def, ModelDef)->sphereScale * genv->scale;
            F5_PTR_SET(obj->frame, GenvVars, genv);
            F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(genv->inst, ModelInst));
            genv->farTicks = 0;
            genv->hoverPhase = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.064064f;
            genv->hoverRate = 1.0f;
            genv->objNode = actor_list_add(g_ObjListIds[0xE], obj);
            genv->targetNode = actor_list_add(g_ObjListIds[a->side == 1 ? 0x17 : (a->side == 0 ? 0x16 : 0x15)], obj);
            genv->sideNode = actor_list_add(g_ObjListIds[a->side == 1 ? 7 : 9], obj);
            if (a->inRadarList != 0) {
                genv->radarNode = actor_list_add(g_ObjListIds[a->side == 1 ? 0xD : 0xC], obj);
            } else {
                genv->radarNode = 0xFFFF;
            }
            actor_ai_create(&genv->ai, 0, obj, Vehicle_InitVars, 0);
            genv->engineOn = 0;
            pathName = F5_PTR(u8, a->pathNameOfs + F5_PTR_ADDR(a));
            if (*pathName != '-') {
                ai_path_attach_ex(F5_PTR_GET(genv->ai, void), Actor_Find(pathName), genv->moveSpeed, F5_PTR_GET(genv->actor, VehicleActor)->pathStart, F5_PTR_GET(genv->actor, VehicleActor)->liftDist, F5_PTR_GET(genv->actor, VehicleActor)->liftRoll, 0.0f);
                switch (genv->kind) {
                    case VEHICLE_LIGHT:
                    case VEHICLE_HEAVY:
                    case VEHICLE_HOVER:
                    case VEHICLE_LARGE:
                        ai_path_update_flags(F5_PTR_GET(genv->ai, void), 0x14, 0);
                        ai_path_set_hover_height(F5_PTR_GET(genv->ai, void), F5_PTR_GET(genv->actor, VehicleActor)->pathA4);
                        break;
                    default:
                        break;
                }
                switch (genv->kind) {
                    case VEHICLE_LIGHT:
                        genv->engineOn = 1;
                        genv->engineVolume = 0x78;
                        sndAddEmitterEx(genv->engine, genv, &genv->vel, 9.0f, 0.6f, 0xF, 0x51, 1, 0x78, 0);
                        break;
                    case VEHICLE_HEAVY:
                        genv->engineOn = 1;
                        genv->engineVolume = 0x7D;
                        sndAddEmitterEx(genv->engine, genv, &genv->vel, 18.0f, 0.8f, 0xF, 0x3C, 1, 0x7D, 0);
                        break;
                    case VEHICLE_MEDIUM:
                        genv->engineOn = 1;
                        genv->engineVolume = 0x78;
                        sndAddEmitterEx(genv->engine, genv, &genv->vel, 15.0f, 0.6f, 0xF, 0x6A, 1, 0x78, 0);
                        break;
                    case VEHICLE_HOVER:
                        genv->engineOn = 1;
                        genv->engineVolume = 0x7C;
                        sndAddEmitterEx(genv->engine, genv, &genv->vel, 15.0f, 0.6f, 0xF, 0x6B, 1, 0x7C, 0);
                        break;
                    default:
                        break;
                }
            }
            sd = g_VehicleShadowDefs;
            if (sd[genv->kind].enable != 0.0f) {
                F5_PTR_SET(genv->shadow, Shadow, shadow_mesh_alloc(sd[genv->kind].width * genv->scale, sd[genv->kind].length * genv->scale, sd[genv->kind].type));
                F5_PTR_GET(genv->shadow, Shadow)->fadeHeight = sd[genv->kind].enable;
                F5_PTR_GET(genv->shadow, Shadow)->offsFwd = sd[genv->kind].depth * genv->scale;
                F5_PTR_GET(genv->shadow, Shadow)->heightShift = sd[genv->kind].heightShift;
                F5_PTR_GET(genv->shadow, Shadow)->maxAlpha = sd[genv->kind].maxAlpha;
            } else {
                F5_PTR_SET(genv->shadow, Shadow, NULL);
            }
            break;
        }
        case MSG_DESTROY: {
            if (genv->engineOn == 1) {
                genv->engineOn = 0;
                _sndRemoveEmitter(genv->engine);
            }
            if (F5_PTR_GET(genv->shadow, Shadow) != NULL) {
                heap_free(F5_PTR_GET(genv->shadow, Shadow));
            }
            Ai_OnDestroyed(F5_PTR_GET(genv->ai, void), ai_get_hp(F5_PTR_GET(genv->ai, void)) <= 0, F5_PTR_GET(genv->actor, VehicleActor), 0, &F5_PTR_GET(genv->actor, VehicleActor)->ev70);
            actor_ai_destroy(&genv->ai);
            hob_inst_destroy(F5_PTR_GET(genv->inst, ModelInst));
            break;
        }
        case MSG_UPDATE: {
            f32 dt = *(f32 *)data;
            switch (genv->state) {
                case VEHICLE_NEW:
                    genv->state = 1;
                case VEHICLE_MOVING: {
                    Mat34 m;
                    Vec3 ofs;
                    Vec3 out;

                    L3d_CheckZone(genv, dt, F5_PTR_GET(genv->actor, VehicleActor)->zones);
                    AiMove_Update(F5_PTR_GET(genv->ai, void), dt);
                    pose_to_mtx34_scaled(&F5_PTR_GET(genv->inst, ModelInst)->local, genv, genv->scale);
                    genv->hoverPhase += dt * genv->hoverRate;
                    if (genv->hoverPhase > 1.0f) {
                        genv->hoverPhase -= 2.0f;
                    }
                    pose_to_mtx34_scaled(&m, genv, 1.0f);
                    m.m[11] = 0.0f;
                    m.m[10] = 0.0f;
                    m.m[9] = 0.0f;
                    ofs.z = 0.0f;
                    ofs.x = 0.0f;
                    ofs.y = __sinf(genv->hoverPhase * 3.1415927f) * F5_PTR_GET(genv->actor, VehicleActor)->hoverHeight * 0.25f;
                    hal_MtxTransformPoint(&m, &ofs, &out);
                    genv->pos.x += out.x;
                    genv->pos.y += out.y;
                    genv->pos.z += out.z;
                    break;
                }
                case VEHICLE_DYING:
                    Vehicle_SpawnEffects(genv);
                    switch (genv->kind) {
                        case VEHICLE_LIGHT:
                            sndAddEmitter(0, genv, &genv->vel, 20.0f, 0.8f, 0, 0x20, 0x7F, 0x50);
                            break;
                        case VEHICLE_HEAVY:
                            sndAddEmitter(0, genv, &genv->vel, 24.0f, 0.8f, 0, 0x22, 0x7F, 0x50);
                            break;
                        case VEHICLE_MEDIUM:
                            sndAddEmitter(0, genv, &genv->vel, 24.0f, 0.8f, 0, 0x21, 0x7F, 0x50);
                            break;
                        case VEHICLE_HOVER:
                            sndAddEmitter(0, genv, &genv->vel, 24.0f, 0.8f, 0, 0x20, 0x7F, 0x50);
                            break;
                        case VEHICLE_LARGE:
                            sndAddEmitter(0, genv, &genv->vel, 24.0f, 0.8f, 0, 0x23, 0x7F, 0x50);
                            break;
                        default:
                            break;
                    }
                    actor_destroy(obj->id);
                    return 1;
                default:
                    break;
            }
            if (F5_PTR_GET(genv->actor, VehicleActor)->removeWhenFar == 0 || level_obj_in_despawn_range(genv) != 0) {
                genv->farTicks = 0;
            } else {
                genv->farTicks++;
                if ((s16)genv->farTicks > 0x14) {
                    actor_destroy(obj->id);
                    return 1;
                }
            }
            actor_ai_despawn_if_flagged(F5_PTR_GET(genv->ai, void));
            break;
        }
        case MSG_DRAW: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            if (genv->engineOn != 0) {
                sndUpdateEmitter(genv->engine, genv, &genv->vel, genv->engineVolume);
            }
            Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(genv->inst, ModelInst), genv, genv->radius);
            if (F5_PTR_GET(genv->shadow, Shadow) != NULL) {
                shadow_mesh_submit(F5_PTR_GET(args->drawList, void), F5_PTR_GET(args->view, void), genv, F5_PTR_GET(genv->shadow, Shadow));
            }
            break;
        }
        case MSG_HIT: {
            HitMsg *hit = (HitMsg *)data;
            if (ai_get_hp(F5_PTR_GET(genv->ai, void)) > 0) {
                weapon_hit_fx_spawn(data);
                switch (genv->kind) {
                    case VEHICLE_HEAVY:
                        sndAddEmitter(0, genv, &genv->vel, 24.0f, 0.5f, 0, 0x29, 0x7D, 0x50);
                        break;
                    case VEHICLE_HOVER:
                        sndAddEmitter(0, genv, &genv->vel, 12.0f, 0.5f, 0, 0x29, 0x6E, 0x50);
                        break;
                    case VEHICLE_LIGHT:
                    case VEHICLE_MEDIUM:
                    case VEHICLE_LARGE:
                        sndAddEmitter(0, genv, &genv->vel, 24.0f, 0.5f, 0, 0x29, 0x6E, 0x50);
                        break;
                    default:
                        break;
                }
                if (ai_sub_hp(F5_PTR_GET(genv->ai, void), hit->damage) <= 0) {
                    genv->state = 2;
                    actor_list_remove(genv->objNode, obj);
                    if (genv->radarNode != 0xFFFF) {
                        actor_list_remove(genv->radarNode, obj);
                    }
                    Actor_ApplyFlags(F5_PTR_GET(genv->actor, VehicleActor)->ev78, F5_PTR_GET(genv->actor, VehicleActor)->ev7C, F5_PTR_GET(genv->actor, VehicleActor)->ev70, F5_PTR_GET(genv->actor, VehicleActor)->ev74, F5_PTR_GET(genv->actor, VehicleActor)->ev80, F5_PTR_GET(genv->actor, VehicleActor)->ev84);
                    Ai_CountMode1(obj);
                    ai_clear_target(F5_PTR_GET(genv->ai, void));
                    actor_entry_mark_dead(obj);
                    if (genv->engineOn == 1) {
                        genv->engineOn = 0;
                        _sndRemoveEmitter(genv->engine);
                    }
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
                    ai_path_set_trail_params(F5_PTR_GET(genv->ai, void), note->u.wait.waitTime, note->u.wait.flag, note->u.wait.flagValue, note->u.wait.counter, note->u.wait.count);
                    break;
                case NOTE_SPEED:
                    ai_path_set_speed(F5_PTR_GET(genv->ai, void), note->u.speed.speed, note->u.speed.minSpeed, note->u.speed.blendTime, note->u.speed.relative);
                    break;
                case NOTE_SIDE:
                    if (ai_get_hp(F5_PTR_GET(genv->ai, void)) > 0) {
                        actor_list_remove(genv->targetNode, obj);
                        genv->targetNode = actor_list_add(g_ObjListIds[note->u.side == 1 ? 0x17 : 0x16], obj);
                        actor_list_remove(genv->sideNode, obj);
                        genv->sideNode = actor_list_add(g_ObjListIds[note->u.side == 1 ? 7 : 9], obj);
                        if (genv->radarNode != 0xFFFF) {
                            actor_list_remove(genv->radarNode, obj);
                            if (F5_PTR_GET(genv->actor, VehicleActor)->inRadarList != 0) {
                                genv->radarNode = actor_list_add(g_ObjListIds[note->u.side == 1 ? 0xD : 0xC], obj);
                            }
                        }
                        Ai_SetMode(F5_PTR_GET(genv->ai, void), note->u.side);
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

void Vehicle_InitVars(GameObj *obj) {
    GenvVars *genv = F5_PTR_GET(obj->data, GenvVars);
    genv->state = 0;
    genv->moveSpeed = F5_PTR_GET(genv->actor, VehicleActor)->splineSpeed;
    Ai_InitHealth(F5_PTR_GET(genv->ai, void), &F5_PTR_GET(genv->actor, VehicleActor)->health, F5_PTR_GET(genv->actor, VehicleActor));
    Ai_SetMode(F5_PTR_GET(genv->ai, void), F5_PTR_GET(genv->actor, VehicleActor)->side);
}
