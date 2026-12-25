/* Merged Pure-C TU: ovl0/objects/stormtrooper (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum TrooperState {
    TROOPER_NEW      = 0,
    TROOPER_WALKING  = 1,
    TROOPER_DYING    = 2,
    TROOPER_STOPPING = 3,
    TROOPER_SHOOTING = 4
} TrooperState;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    f32 m[12];
} Mat34;
typedef struct {
    u8 pad0[0x34];
    f32 radius;
    u8 pad38[0xC];
    f32 sphereScale;
} ModelDef;
typedef struct {
    ModelDef *def;
    u8 pad4[0x24];
    Mat34 local;
} ModelInst;
typedef struct {
    u8 pad0[0x10];
    f32 heightShift;
    f32 fadeHeight;
    f32 maxAlpha;
} Shadow;
typedef struct {
    u8 pad0[0x198];
    u16 myId;
} AiRec;
typedef struct {
    u16 baseType;
    u8 pad2[0xE];
    Vec3 pos;
    Vec3 euler;
    Vec3 scale;
    u8 zones[0x2C];
    s32 condFlag;
    s32 condCounter;
    s32 condCount;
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
    s32 pathStart;
    s32 side;
    s32 inRadarList;
    s32 targetMode;
    s32 cone;
    s32 range;
    s32 playerCone;
    f32 playerRange;
} TrooperActor;
typedef struct {
    u8 *name;
    u8 *appearObj;
    Vec3 *appearPos;
    TrooperActor *cloneParam;
} SpawnAltParams;
typedef struct {
    u8 pad0[2];
    u8 shape;
    u8 pad3[0xD];
    Vec3 pos;
    f32 radius;
    u8 pad20[8];
    f32 sizeX;
    u8 pad2C[4];
    f32 sizeZ;
} AreaActor;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    u8 pad18[0xC];
    Vec3 vel;
    ModelInst *inst;
    TrooperActor *actor;
    AiRec *ai;
    Shadow *shadow;
    f32 radius;
    f32 scale;
    f32 yaw;
    f32 pitch;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    f32 moveSpeed;
    f32 trackSpeed;
    s16 kind;
    s16 animFrame;
    s16 state;
    u8 hasShot;
    s8 farTicks;
    f32 dustTimer;
} TrooperVars;
typedef struct {
    u8 pad0[4];
    TrooperVars *data;
    TrooperVars *frame;
    ModelInst *inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} GameObj;
typedef struct {
    void *view;
    u8 pad4[4];
    void *drawList;
} DrawMsgArgs;
typedef struct {
    u16 sourceId;
    u8 pad2[4];
    u16 damage;
} HitMsg;
typedef struct {
    union {
        f32 waitTime;
        s32 side;
    } u;
    s32 count;
    u8 counter;
    u8 flag;
    u8 flagValue;
    u8 padB;
    u8 padC[0xC];
    u8 kind;
} NoteMsg;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad[0x24];
} TrooperGunFrame;
typedef struct {
    TrooperGunFrame tf;
    u8 pad30[8];
    AiRec *ai;
    u8 pad3C[8];
    f32 scale;
} TrooperGunVars;

extern u8 g_InFrontend;
extern u8 g_ExpansionPakPresent;
extern s32 g_CurrentLevelId;
extern u8 g_HeightCache;
extern s32 g_GameCounters[];
extern u8 g_ScriptFlags[];
extern u16 g_ObjListIds[];
extern u16 g_TrooperAnimIds[];
extern s32 g_trooper_shot_spread;
extern s32 g_Difficulty;

extern void heap_free(void *);
extern s32 Rand_Next(void);
extern void vec3_add_inplace(Mat34 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat34 *, f32);
extern void rot_matrix_angle_neg_call(Mat34 *, f32);
extern void rot_matrix_angle_fill(Mat34 *, f32);
extern void hal_MtxSetScale(Mat34 *, f32, f32, f32);
extern f32 vec3_length(Vec3 *);
extern void hal_VecNormalize(Vec3 *);
extern u16 actor_list_add(u16, GameObj *);
extern void actor_list_remove(u16, GameObj *);
extern void actor_destroy(u16);
extern GameObj *Obj_Get(u16);
extern AreaActor *Actor_Find(const u8 *);
extern s32 level_obj_in_despawn_range(TrooperVars *);
extern void TexAnim_SetSpeed(u16, f32);
extern s16 TexAnim_GetFrame(u16);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern void Model_Draw(void *, ModelInst *, TrooperVars *, f32);
extern void pose_to_mtx34_scaled(Mat34 *, TrooperVars *, f32);
extern void pose_set_euler(TrooperVars *, f32, f32, f32);
extern void ion_spark_spawn(TrooperVars *, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern f32 World_GetHeight(f32, f32, void *, s32);
extern Shadow *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, TrooperVars *, Shadow *);
extern void shadow_spawn_static_decal(TrooperVars *, f32, f32, s32);
extern void L3d_CheckZone(TrooperVars *, f32, u8 *);
extern void Trooper_UpdateFollowLeader(TrooperVars *, f32);
extern void Trooper_UpdateMove(TrooperVars *, f32);
extern void actor_ai_create(AiRec **, s32, GameObj *, void (*)(GameObj *), void *);
extern void actor_ai_destroy(AiRec **);
extern void actor_ai_despawn_if_flagged(AiRec *);
extern void Speech_Stub(s32);
extern void Ai_ForwardHit(GameObj *, void *);
extern u8 ai_acquire_target(AiRec *, s32, s32, f32);
extern u8 ai_has_valid_target(AiRec *);
extern u8 ai_is_target_in_alt_cone(AiRec *);
extern void Ai_OnDestroyed(AiRec *, s32, TrooperActor *, s32, s32 *);
extern s32 ai_get_hp(AiRec *);
extern s32 ai_sub_hp(AiRec *, u16);
extern s32 ai_get_faction(AiRec *);
extern void ai_clear_target(AiRec *);
extern void actor_entry_mark_dead(GameObj *);
extern void ai_update_weapon(AiRec *, f32, f32, s32);
extern void Ai_CountMode1(GameObj *);
extern void ai_path_attach_ex(AiRec *, AreaActor *, f32, s32, f32, f32, s32);
extern void ai_wander_sphere_init(AiRec *, AreaActor *, f32, f32);
extern void ai_wander_sphere_set_random(AiRec *, f32, f32, f32, f32, f32);
extern void ai_wander_box_init(AiRec *, AreaActor *, f32, f32);
extern void ai_wander_box_set_random(AiRec *, f32, f32, f32, f32, f32);
extern void AiMove_Update(AiRec *, f32);
extern void ai_path_set_trail_params(AiRec *, f32, u8, u8, u8, s32);
extern void ai_path_update_flags(AiRec *, s32, s32);
extern f64 fabs(f64);
extern void ai_turn_toward_lead_target(void *, void *, f32, f32);
extern s32 ai_check_line_of_fire(void *, void *, s32, f32 *);
extern u16 ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
extern s32 Ai_InitHealth(AiRec *, void *, void *);
extern s32 ai_target_cone_init(AiRec *, s32, s32, s32, f32);
s32 Trooper_GunCallback(GameObj *arg0);
void Trooper_OnAiReset(GameObj *arg0);

static __inline__ void call_4674(TrooperVars *obj, f32 a, f32 b, f32 c, f32 d, s32 (*fn)(GameObj *), s32 e, f32 f, f32 g, f32 k) {
    extern void ai_set_weapon_slot(AiRec *, f32, f32, f32, f32, s32 (*)(GameObj *), s32, f32, f32, f32);

    ai_set_weapon_slot(obj->ai, a, b, c, d, fn, e, f, g, k);
}

static __inline__ void call_4824(TrooperVars *obj, f32 t, f32 x, s32 y) {
    ai_update_weapon(obj->ai, t, x, y);
}

static inline void Trooper_SwapModel(TrooperVars *trooper, s32 run) {
    hob_inst_destroy(trooper->inst);
    trooper->inst = hob_inst_create(run ? "gt_strun" : "gt_stsht");
    Obj_Get(trooper->ai->myId)->inst = trooper->inst;
    pose_to_mtx34_scaled(&trooper->inst->local, trooper, trooper->scale);
}

s32 Trooper_Handler(GameObj *obj, u16 msg, void *data) {
    extern void sndAddEmitter(s32, TrooperVars *, Vec3 *, f32, f32, s32, s32, s32, s32);
    extern void Ai_SetMode(AiRec *, s32);

    TrooperVars *trooper = obj->data;

    switch (msg) {
        case MSG_CREATE:
        case MSG_CREATE_ALT: {
            TrooperActor *a = (TrooperActor *)data;
            SpawnAltParams *alt = (SpawnAltParams *)data;
            void *altData = (void *)((u32)data | (((u32)data << 1) & 1U));
            const u8 *pathName;
            const char *modelName;
            f32 animRate;
            f32 inv;

            obj->flags |= 0x100;
            {
                u8 fast = g_ExpansionPakPresent;
                do {
                    if (fast != 0) {
                        animRate = 12.0f;
                    } else {
                        animRate = 2.4f;
                    }
                } while (0);
            }
            if ((obj->flags & 0x20) == 0) {
                trooper->actor = a;
                trooper->pos.x = a->pos.x;
                trooper->pos.y = a->pos.y;
                trooper->pos.z = a->pos.z;
                pathName = (u8 *)(a->pathNameOfs + (u32)a);
            } else {
                a = alt->cloneParam;
                trooper->actor = a;
                switch (alt->appearObj[2]) {
                    case ACTORCAT_PATH:
                    case ACTORCAT_BOX:
                    case ACTORCAT_SPHERE:
                        trooper->pos = *alt->appearPos;
                        pathName = alt->name;
                        break;
                    default:
                        trooper->pos.x = 0.0f;
                        trooper->pos.y = 0.0f;
                        trooper->pos.z = 0.0f;
                        pathName = (const u8 *)"-";
                        break;
                }
            }
            switch (a->baseType) {
                case ACTORTYPE_STORMTROOPER:
                    trooper->kind = 0;
                    modelName = "gt_strun";
                    TexAnim_SetSpeed(g_TrooperAnimIds[0], animRate * a->splineSpeed);
                    TexAnim_SetSpeed(g_TrooperAnimIds[1], animRate * a->splineSpeed);
                    break;
                case ACTORTYPE_REBEL_PILOT:
                    trooper->kind = 1;
                    modelName = "gt_rprun";
                    TexAnim_SetSpeed(g_TrooperAnimIds[2], animRate * a->splineSpeed);
                    break;
                case ACTORTYPE_CIVILIAN:
                default:
                    trooper->kind = 2;
                    modelName = "gt_civrun";
                    TexAnim_SetSpeed(g_TrooperAnimIds[4], animRate * a->splineSpeed);
                    break;
                case ACTORTYPE_BLACK_TROOPER:
                    trooper->kind = 3;
                    modelName = "gt_iburun";
                    TexAnim_SetSpeed(g_TrooperAnimIds[6], animRate * a->splineSpeed);
                    break;
            }
            trooper->inst = hob_inst_create(modelName);
            pose_set_euler(trooper, a->euler.x, a->euler.y, a->euler.z);
            trooper->vel.x = trooper->vel.y = trooper->vel.z = 0.0f;
            inv = 1.0f / trooper->inst->def->radius;
            trooper->scale = inv * a->scale.x;
            hal_MtxSetScale(&trooper->inst->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
            sincos_rotate_buffer_scaled(&trooper->inst->local, a->euler.x);
            rot_matrix_angle_neg_call(&trooper->inst->local, a->euler.y);
            rot_matrix_angle_fill(&trooper->inst->local, a->euler.z);
            vec3_add_inplace(&trooper->inst->local, trooper->pos.x, trooper->pos.y, trooper->pos.z);
            obj->frame = trooper;
            obj->inst = trooper->inst;
            trooper->objNode = actor_list_add(g_ObjListIds[0xE], obj);
            trooper->targetNode = actor_list_add(g_ObjListIds[a->side == 1 ? 0x17 : 0x16], obj);
            trooper->sideNode = actor_list_add(g_ObjListIds[a->side == 1 ? 7 : 9], obj);
            if (a->inRadarList != 0) {
                trooper->radarNode = actor_list_add(g_ObjListIds[a->side == 1 ? 0xD : 0xC], obj);
            } else {
                trooper->radarNode = 0xFFFF;
            }
            actor_list_add(g_ObjListIds[0x11], obj);
            trooper->radius = trooper->inst->def->sphereScale * trooper->scale;
            trooper->yaw = 0.0f;
            trooper->pitch = 0.0f;
            trooper->animFrame = 0;
            trooper->farTicks = 0;
            trooper->dustTimer = 0.0f;
            actor_ai_create(&trooper->ai, 0, obj, Trooper_OnAiReset, msg != 1 ? altData : NULL);
            if (*pathName != '-') {
                AreaActor *linkObj = Actor_Find(pathName);
                switch (linkObj->shape) {
                    case ACTORCAT_PATH:
                        ai_path_attach_ex(trooper->ai, linkObj, trooper->moveSpeed, trooper->actor->pathStart, trooper->actor->liftDist, trooper->actor->liftRoll, 0);
                        ai_path_update_flags(trooper->ai, 4, 0);
                        break;
                    case ACTORCAT_SPHERE:
                        ai_wander_sphere_init(trooper->ai, linkObj, trooper->moveSpeed, 5.0f);
                        ai_wander_sphere_set_random(trooper->ai, 4.0f, 3.0f, 22.5f, 180.0f, 1.0f);
                        if (obj->flags & 0x20) {
                            Vec3 off;
                            f32 len;

                            trooper->pos.x = linkObj->pos.x + (((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / linkObj->radius));
                            trooper->pos.y = linkObj->pos.y;
                            trooper->pos.z = linkObj->pos.z + (((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / linkObj->radius));
                            off.x = trooper->pos.x - linkObj->pos.x;
                            off.y = trooper->pos.y - linkObj->pos.y;
                            off.z = trooper->pos.z - linkObj->pos.z;
                            len = vec3_length(&off);
                            if (len > linkObj->radius) {
                                trooper->pos.x = linkObj->pos.x + (off.x * (linkObj->radius / len));
                                trooper->pos.z = linkObj->pos.z + (off.z * (linkObj->radius / len));
                            }
                            trooper->pos.y = World_GetHeight(trooper->pos.x, trooper->pos.z, &g_HeightCache, 0);
                            trooper->fwd.x = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
                            trooper->fwd.y = 0.0f;
                            trooper->fwd.z = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
                            hal_VecNormalize(&trooper->fwd);
                        }
                        break;
                    case ACTORCAT_BOX:
                        ai_wander_box_init(trooper->ai, linkObj, trooper->moveSpeed, 5.0f);
                        ai_wander_box_set_random(trooper->ai, 4.0f, 3.0f, 22.5f, 180.0f, 1.0f);
                        if (obj->flags & 0x20) {
                            trooper->pos.x = (f32)((f64)linkObj->pos.x + fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / linkObj->sizeX))));
                            trooper->pos.z = (f32)((f64)linkObj->pos.z + fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / linkObj->sizeZ))));
                            trooper->pos.y = World_GetHeight(trooper->pos.x, trooper->pos.z, &g_HeightCache, 0);
                            trooper->fwd.x = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
                            trooper->fwd.y = 0.0f;
                            trooper->fwd.z = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f;
                            hal_VecNormalize(&trooper->fwd);
                        }
                        break;
                    default:
                        break;
                }
                ai_path_update_flags(trooper->ai, 4, 0);
            }
            trooper->shadow = shadow_mesh_alloc(trooper->scale, trooper->scale, 0xA);
            trooper->shadow->fadeHeight = 1.0f;
            trooper->shadow->heightShift = 0.0f;
            trooper->shadow->maxAlpha = 0.8f;
            break;
        }
        case MSG_DESTROY: {
            if (trooper->shadow != NULL) {
                heap_free(trooper->shadow);
            }
            Ai_OnDestroyed(trooper->ai, ai_get_hp(trooper->ai) <= 0, trooper->actor, 0, &trooper->actor->ev70);
            actor_ai_destroy(&trooper->ai);
            hob_inst_destroy(trooper->inst);
            break;
        }
        case MSG_UPDATE: {
            f32 dt = *(f32 *)data;
            if (g_CurrentLevelId == 0x14) {
                TrooperActor *a = trooper->actor;
                if ((a->condFlag != 0 && g_ScriptFlags[a->condFlag - 1] == 0) || (a->condCounter != 0 && g_GameCounters[a->condCounter - 1] < a->condCount)) {
                    actor_destroy(obj->id);
                    return 1;
                }
            }
            switch (trooper->state) {
                case TROOPER_NEW:
                    trooper->state = 1;
                case TROOPER_WALKING:
                    trooper->animFrame = TexAnim_GetFrame(g_TrooperAnimIds[trooper->kind * 2]);
                    L3d_CheckZone(trooper, dt, trooper->actor->zones);
                    AiMove_Update(trooper->ai, dt);
                    if (trooper->kind == 0) {
                        if (g_ExpansionPakPresent != 0) {
                            if (trooper->animFrame >= 2) {
                                if (ai_acquire_target(trooper->ai, trooper->actor->targetMode, 6, dt) != 0) {
                                    trooper->state = 1;
                                }
                                Trooper_UpdateMove(trooper, dt);
                                Trooper_UpdateFollowLeader(trooper, dt);
                            }
                        } else {
                            trooper->dustTimer += dt;
                            if (trooper->dustTimer >= 1.0f) {
                                trooper->dustTimer -= 1.0f;
                                if (ai_acquire_target(trooper->ai, trooper->actor->targetMode, 6, dt) != 0) {
                                    trooper->state = 1;
                                }
                                Trooper_UpdateMove(trooper, dt);
                                Trooper_UpdateFollowLeader(trooper, dt);
                            }
                        }
                    }
                    break;
                case TROOPER_STOPPING:
                    trooper->animFrame = TexAnim_GetFrame(g_TrooperAnimIds[0]);
                    if (trooper->animFrame == 0) {
                        Trooper_SwapModel(trooper, 0);
                        trooper->state = 4;
                        trooper->hasShot = 0;
                    } else {
                        L3d_CheckZone(trooper, dt, trooper->actor->zones);
                        AiMove_Update(trooper->ai, dt);
                    }
                    break;
                case TROOPER_SHOOTING:
                    trooper->animFrame = TexAnim_GetFrame(g_TrooperAnimIds[1]);
                    if (trooper->animFrame == 0 && trooper->hasShot == 1) {
                        Trooper_SwapModel(trooper, 1);
                        trooper->state = 1;
                    } else if (trooper->animFrame == 4) {
                        if (ai_has_valid_target(trooper->ai) == 1 && ai_is_target_in_alt_cone(trooper->ai) == 1) {
                            call_4674(trooper, 1.0f, 0.0f, 1.0f, 0.0f, Trooper_GunCallback, 0, 10.0f, 15.0f, 0.0f);
                            call_4824(trooper, dt, 0.0f, 0);
                        }
                        trooper->hasShot = 1;
                    }
                    break;
                case TROOPER_DYING:
                    ion_spark_spawn(trooper, trooper->radius * 3.0f);
                    sndAddEmitter(0, trooper, &trooper->vel, 24.0f, 0.5f, 0, 0x4D, 0x78, 0x3C);
                    actor_destroy(obj->id);
                    return 1;
                default:
                    break;
            }
            if (trooper->actor->removeWhenFar == 0 || level_obj_in_despawn_range(trooper) != 0) {
                trooper->farTicks = 0;
            } else {
                trooper->farTicks++;
                if (trooper->farTicks > 0x14) {
                    actor_destroy(obj->id);
                    return 1;
                }
            }
            actor_ai_despawn_if_flagged(trooper->ai);
            break;
        }
        case MSG_DRAW: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            pose_to_mtx34_scaled(&trooper->inst->local, trooper, trooper->scale);
            Model_Draw(args->view, trooper->inst, trooper, trooper->radius);
            if (trooper->shadow != NULL) {
                shadow_mesh_submit(args->drawList, args->view, trooper, trooper->shadow);
            }
            break;
        }
        case MSG_HIT: {
            HitMsg *hit = (HitMsg *)data;
            if (ai_get_hp(trooper->ai) > 0) {
                sndAddEmitter(0, trooper, &trooper->vel, 24.0f, 0.5f, 0, 0xB, 0x78, 0x3C);
                if (ai_get_faction(trooper->ai) == 1 && g_InFrontend == 0) {
                    Speech_Stub(0x1F4);
                }
                if (ai_sub_hp(trooper->ai, hit->damage) <= 0) {
                    trooper->state = 2;
                    actor_list_remove(trooper->objNode, obj);
                    actor_list_remove(trooper->targetNode, obj);
                    actor_list_remove(trooper->sideNode, obj);
                    if (trooper->radarNode != 0xFFFF) {
                        actor_list_remove(trooper->radarNode, obj);
                    }
                    actor_list_add(g_ObjListIds[0xA], obj);
                    Actor_ApplyFlags(trooper->actor->ev78, trooper->actor->ev7C, trooper->actor->ev70, trooper->actor->ev74, trooper->actor->ev80, trooper->actor->ev84);
                    Ai_CountMode1(obj);
                    ai_clear_target(trooper->ai);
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
                    ai_path_set_trail_params(trooper->ai, note->u.waitTime, note->flag, note->flagValue, note->counter, note->count);
                    break;
                case NOTE_SIDE:
                    if (ai_get_hp(trooper->ai) > 0) {
                        actor_list_remove(trooper->targetNode, obj);
                        trooper->targetNode = actor_list_add(g_ObjListIds[note->u.side == 1 ? 0x17 : 0x16], obj);
                        actor_list_remove(trooper->sideNode, obj);
                        trooper->sideNode = actor_list_add(g_ObjListIds[note->u.side == 1 ? 7 : 9], obj);
                        if (trooper->radarNode != 0xFFFF) {
                            actor_list_remove(trooper->radarNode, obj);
                            if (trooper->actor->inRadarList != 0) {
                                trooper->radarNode = actor_list_add(g_ObjListIds[note->u.side == 1 ? 0xD : 0xC], obj);
                            }
                        }
                        Ai_SetMode(trooper->ai, note->u.side);
                    }
                    break;
                case NOTE_STOMP:
                    sndAddEmitter(0, trooper, &trooper->vel, 24.0f, 0.5f, 0, 0x4D, 0x78, 0x3C);
                    Actor_ApplyFlags(trooper->actor->ev78, trooper->actor->ev7C, trooper->actor->ev70, trooper->actor->ev74, trooper->actor->ev80, trooper->actor->ev84);
                    shadow_spawn_static_decal(trooper, trooper->scale, trooper->scale, 0xC);
                    actor_destroy(obj->id);
                    return 1;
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

s32 Trooper_GunCallback(GameObj *arg0) {
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);

    TrooperGunVars *s0 = (TrooperGunVars *)arg0->data;
    TrooperGunFrame sp28;
    f32 sp58;
    u8 res;

    sp28 = s0->tf;
    sp28.y -= s0->scale * 2.4f;
    ai_turn_toward_lead_target(s0->ai, &sp28, 10.0f, 45.0f);
    res = ai_check_line_of_fire(s0->ai, &sp28, 0, &sp58);
    if (res == 1) {
        ai_fire_projectile(s0->ai, 6, &sp28, &g_trooper_shot_spread, res, 10.0f, sp58);
        sndAddEmitter(0, s0, (u8 *)s0 + 0x24, 12.0f, 0.8f, 0, 0x1C, 0x6E, 0x28);
    }
    return 0;
}

void Trooper_OnAiReset(GameObj *arg0) {
    extern void Ai_SetMode(AiRec *, s32);
    extern s32 ai_set_weapon_slot(AiRec *, f32, f32, f32, f32, void *, s32, f32, f32, f32);

    TrooperVars *s0 = arg0->data;

    s0->state = 0;
    s0->moveSpeed = s0->actor->splineSpeed;
    s0->trackSpeed = 10.0f;
    Ai_InitHealth(s0->ai, &s0->actor->health, s0->actor);
    Ai_SetMode(s0->ai, s0->actor->side);
    if (s0->kind == 0) {
        TrooperActor *p = (TrooperActor *)((u32)(g_Difficulty * 4) + (u32)s0->actor);
        ai_target_cone_init(s0->ai, p->cone, p->range, p->playerCone, p->playerRange);
        ai_set_weapon_slot(s0->ai, 1.0f, 0.0f, 1.0f, 0.0f, (void *)&Trooper_GunCallback, 0, 10.0f, 15.0f, 0.0f);
    }
}
