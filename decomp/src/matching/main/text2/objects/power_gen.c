/* Merged Pure-C TU: main/text2/objects/power_gen (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum PowerGenState {
    PGEN_INTACT     = 0,
    PGEN_COLLAPSING = 1
} PowerGenState;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} ObjFrame;
typedef struct {
    ObjFrame frame;
    Vec3 vel;
} ObjBody;
typedef struct {
    f32 m[9];
    Vec3 t;
} Mat34;
typedef struct {
    u8 pad0[0x34];
    f32 radius;
    u8 pad38[0xC];
    f32 sphereScale;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    u8 pad4[0x24];
    Mat34 local;
} ModelInst;
typedef struct {
    u8 pad0[0x1C];
    Mat34 local;
} ModelNode;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3 pivot;
    Vec3 scale;
    f32 rot[4];
    Vec3 offset;
} NodeInfo;
typedef struct {
    u8 pad0[0x10];
    Vec3 pos;
    Vec3 euler;
    Vec3 scale;
    u8 pad34[0x28];
    F5_PTR_CELL(void) modelName;
    u8 pad60[0x10];
    s32 evt0;
    s32 evt1;
    s32 evt2;
    s32 evt3;
    s32 evt4;
    s32 evt5;
    s32 removeWhenFar;
    s32 side;
    s32 inRadarList;
    f32 spinSpeed;
} PowerGenActor;
typedef struct {
    ObjBody body;
    F5_PTR_CELL(ModelInst) inst;
    ObjBody beamBody;
    F5_PTR_CELL(ModelInst) binst;
    F5_PTR_CELL(PowerGenActor) actor;
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(ModelNode) bottom;
    F5_PTR_CELL(ModelNode) middle;
    F5_PTR_CELL(ModelNode) top;
    F5_PTR_CELL(ModelNode) plate[8];
    F5_PTR_CELL(NodeInfo) bottomInfo;
    F5_PTR_CELL(NodeInfo) middleInfo;
    F5_PTR_CELL(NodeInfo) topInfo;
    F5_PTR_CELL(NodeInfo) plateInfo[8];
    Vec3 beamSize;
    s32 plateHealth[8];
    u16 plateTarget[8];
    u16 flying[2];
    u16 landed[2];
    Vec3 landedAt[2];
    u8 numLanded;
    u8 state;
    s16 platesGone;
    f32 radius;
    f32 scale;
    f32 middleAngle;
    f32 bottomAngle;
    f32 plateAngle;
    f32 liftTime;
    f32 lift;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    s32 farTicks;
    u8 hum[0x88];
    u8 humOn;
    u8 pad1D9[3];
    u8 glowsType;
    u8 glowsRest[0x37];
} PowerGenVars;
typedef struct {
    F5_PTR_CELL(void) pad0;
    F5_PTR_CELL(PowerGenVars) data;
    F5_PTR_CELL(ObjFrame) frame;
    F5_PTR_CELL(ModelInst) inst;
    u32 pad10;
    u16 flags;
    u16 id;
} GameObj;
typedef struct {
    F5_PTR_CELL(void) view;
} DrawMsg;
typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(u8) partName;
} WorldHit;
typedef struct {
    u16 sourceId;
    u16 pad2;
    u16 pad4;
    u16 damage;
    F5_PTR_CELL(WorldHit) pos;
} HitMsg;
typedef struct {
    u16 objId;
    u16 pad2;
    Vec3 pos;
} LandedMsg;
typedef struct {
    u8 c[4];
} Col4;
typedef struct {
    u8 pad_0x00[0x104];
    u16 flying[2];
    u16 landed[2];
    Vec3 landedAt[2];
    u8 numLanded;
} PowerGenFxVars;
typedef struct { u8 pad0[0x6C]; s32 health[8]; s32 side; } PowerGenActorReset;
typedef struct { u8 pad0[0x68]; F5_PTR_CELL(PowerGenActorReset) actor; F5_PTR_CELL(void) ai; u8 pad70[0x64]; s32 plateHealth[8]; u8 padF4[0x31]; s8 state; } PowerGenResetVars;
typedef struct { u32 pad; F5_PTR_CELL(PowerGenResetVars) obj; } PowerGenResetObj;

extern u8 g_InFrontend;
extern u8 l3d_HideType32;
extern u16 g_ObjListIds[];
extern s32 g_Difficulty;

extern void *memcpy(void *, const void *, u32);
extern void *heap_alloc(s32, s32);
extern f32 float_fmod_wrap(f32, f32);
extern void hal_MtxIdentity(Mat34 *);
extern void vec3_add_inplace(Mat34 *, f32, f32, f32);
extern void matrix_scale_mul(Mat34 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat34 *, f32);
extern void rot_matrix_angle_neg_call(Mat34 *, f32);
extern void rot_matrix_angle_fill(Mat34 *, f32);
extern void hal_MtxSetScale(Mat34 *, f32, f32, f32);
extern void quat_to_matrix_convert_b(Mat34 *, f32 *);
extern s32 sprintf(u8 *, const void *, ...);
extern u16 actor_list_add(u16, GameObj *);
extern void actor_list_remove(u16, GameObj *);
extern s32 actor_send_msg(u16, u32, void *);
extern void actor_destroy(u16);
extern u16 Attach_CreateAtLocator(u16, u8 *, void *);
extern s32 level_obj_in_despawn_range(Vec3 *);
extern ModelInst *hob_inst_create(void *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, ModelInst *, ObjFrame *, f32);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern ModelNode *hob_inst_find_node_by_name(ModelInst *, void *, void *);
extern void Model_SetDrawFlags(void *, void *, s32, s32);
extern void pose_to_mtx34_scaled(Mat34 *, ObjFrame *, f32);
extern void pose_to_mtx34_vec_scale(Mat34 *, ObjFrame *, Vec3 *);
extern void pose_set_euler(ObjFrame *, f32, f32, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern f32 math_ease_in_out_quad(f32);
extern s32 Sfx_AttachCraftGlows(void *, void *);
extern void model_flares_submit(void *, ModelInst *, void *);
extern void Sfx_FreeGlows(void *, ModelInst *);
extern void Sfx_AnimateGlows(void *, ModelInst *, f32);
extern void weapon_hit_fx_spawn(HitMsg *);
extern void Sfx_UpdateLevelStrikes(void);
extern void SfxObj_InitDetachParams(f32 *);
extern u16 SfxObj_Detach(f32 *, GameObj *, void *);
extern void sndAddEmitter(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern void sndAddEmitterEx(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
extern s32 _sndRemoveEmitter(void *);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(void *);
extern s32 Ai_ForwardHit(void *, void *);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern s32 ai_get_hp(void *);
extern void actor_entry_mark_dead(GameObj *);
extern void Ai_CountMode1(GameObj *);
extern void random_cone_dir(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3 *, f32, f32);
extern s32 Rand_Next(void);
extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);
extern double fabs(double);
extern s32 Ai_InitHealth(void *, void *, void *);
extern void Ai_SetMode(void *, s32);
void PowerGen_SpawnEffects(PowerGenFxVars *obj, u8 idx);
void PowerGen_OnAiReset(PowerGenResetObj *resetObj);

extern void ion_spark_spawn(Vec3 *, f32);
extern void shockwave_spawn(s32, Vec3 *, Vec3 *, void *, f32, f32, f32, f32);

static __inline__ void Obj_NodeMatrixBegin(Mat34 *m, NodeInfo *info) {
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
}

static __inline__ void Obj_NodeMatrixEnd(Mat34 *m, NodeInfo *info) {
    if ((info->flags & 9) == 9) {
        vec3_add_inplace(m, info->offset.x + info->pivot.x, info->offset.y + info->pivot.y, info->offset.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        vec3_add_inplace(m, info->offset.x, info->offset.y, info->offset.z);
    } else if (info->flags & 1) {
        vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

s32 PowerGen_Handler(GameObj *obj, u16 msg, void *data) {
    PowerGenVars *pgen = F5_PTR_GET(obj->data, PowerGenVars);
    switch (msg) {
    case MSG_CREATE: {
        PowerGenActor *a = (PowerGenActor *)data;
        f32 inv;
        u8 name[12];
        s32 i;
        pgen = (PowerGenVars *)heap_alloc(sizeof(PowerGenVars), 0);
        F5_PTR_SET(obj->data, PowerGenVars, pgen);
        obj->flags |= 0x100;
        F5_PTR_SET(pgen->actor, PowerGenActor, a);
        F5_PTR_SET(pgen->inst, ModelInst, hob_inst_create(F5_PTR_GET(a->modelName, void)));
        F5_PTR_SET(pgen->binst, ModelInst, hob_inst_create("engybeam"));
        Model_SetDrawFlags(F5_PTR_GET(pgen->binst, ModelInst), 0, 0x10000, 0);
        pgen->body.frame.pos.x = a->pos.x;
        pgen->body.frame.pos.y = a->pos.y;
        pgen->body.frame.pos.z = a->pos.z;
        pose_set_euler(&pgen->body.frame, a->euler.x, a->euler.y, a->euler.z);
        pgen->body.vel.x = pgen->body.vel.y = pgen->body.vel.z = 0.0f;
        inv = 1.0f / F5_PTR_GET(F5_PTR_GET(pgen->inst, ModelInst)->def, ModelDef)->radius;
        pgen->scale = inv * a->scale.x;
        hal_MtxSetScale(&F5_PTR_GET(pgen->inst, ModelInst)->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        sincos_rotate_buffer_scaled(&F5_PTR_GET(pgen->inst, ModelInst)->local, a->euler.x);
        rot_matrix_angle_neg_call(&F5_PTR_GET(pgen->inst, ModelInst)->local, a->euler.y);
        rot_matrix_angle_fill(&F5_PTR_GET(pgen->inst, ModelInst)->local, a->euler.z);
        vec3_add_inplace(&F5_PTR_GET(pgen->inst, ModelInst)->local, pgen->body.frame.pos.x, pgen->body.frame.pos.y, pgen->body.frame.pos.z);
        F5_PTR_SET(obj->frame, ObjFrame, &pgen->body.frame);
        F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(pgen->inst, ModelInst));
        F5_PTR_SET(pgen->bottom, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(pgen->inst, ModelInst), "base", &pgen->bottomInfo));
        F5_PTR_SET(pgen->middle, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(pgen->inst, ModelInst), "maintrns", &pgen->middleInfo));
        F5_PTR_SET(pgen->top, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(pgen->inst, ModelInst), "top_top", &pgen->topInfo));
        memcpy(name, "cb_trns1", 9);
        for (i = 0; i < 8; i++) {
            F5_PTR_SET(pgen->plate[i], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(pgen->inst, ModelInst), name, &pgen->plateInfo[i]));
            name[7]++;
        }
        memcpy(name, "cb1", 4);
        for (i = 0; i < 8; i++) {
            pgen->plateTarget[i] = Attach_CreateAtLocator(obj->id, name, NULL);
            name[2]++;
        }
        hob_inst_get_hardpoint(F5_PTR_GET(pgen->inst, ModelInst), "03", 0, &pgen->beamBody.frame, 0, 0);
        pgen->beamBody.frame.up.x = -pgen->beamBody.frame.up.x;
        pgen->beamBody.frame.up.y = -pgen->beamBody.frame.up.y;
        pgen->beamBody.frame.up.z = -pgen->beamBody.frame.up.z;
        pgen->beamSize.x = pgen->scale * 1.8f;
        pgen->beamSize.y = 1.5f;
        pgen->beamSize.z = pgen->scale * 1.8f;
        pgen->sideNode = actor_list_add(g_ObjListIds[(a->side == 1) ? 7 : 9], obj);
        if (a->inRadarList != 0) {
            pgen->radarNode = actor_list_add(g_ObjListIds[(a->side == 1) ? 13 : 12], obj);
        } else {
            pgen->radarNode = 0xFFFF;
        }
        pgen->objNode = actor_list_add(g_ObjListIds[14], obj);
        pgen->targetNode = actor_list_add(g_ObjListIds[(a->side == 1) ? 19 : ((a->side == 0) ? 20 : 21)], obj);
        pgen->radius = F5_PTR_GET(F5_PTR_GET(pgen->inst, ModelInst)->def, ModelDef)->sphereScale * pgen->scale;
        pgen->middleAngle = 0.0f;
        pgen->bottomAngle = 0.0f;
        pgen->plateAngle = 0.0f;
        pgen->liftTime = 0.0f;
        pgen->lift = 0.0f;
        pgen->flying[1] = 0xFFFF;
        pgen->flying[0] = 0xFFFF;
        pgen->landed[1] = 0xFFFF;
        pgen->landed[0] = 0xFFFF;
        pgen->numLanded = 0;
        pgen->platesGone = 0;
        pgen->farTicks = 0;
        pgen->humOn = 1;
        sndAddEmitterEx(pgen->hum, &pgen->body.frame.pos, &pgen->body.vel, 14.0f, 0.6f, 7, 0x13, 1, 0x7F, 0x3C);
        if (g_InFrontend == 0) {
            actor_ai_create(&pgen->ai, 0, obj, PowerGen_OnAiReset, 0);
        } else {
            pgen->state = 0;
            if (l3d_HideType32 != 0) {
                for (i = 0; i < 7; i++) {
                    f32 p[12];
                    u8 loc[4];
                    u8 node[16];
                    pgen->plateHealth[i] = -1;
                    loc[0] = 'c';
                    loc[1] = 'b';
                    loc[2] = i + '1';
                    loc[3] = 0;
                    SfxObj_InitDetachParams(p);
                    p[6] = 0.0f;
                    sprintf(node, "cb_trns%d", i + 1);
                    SfxObj_Detach(p, obj, node);
                    actor_destroy(pgen->plateTarget[i]);
                    pgen->plateTarget[i] = 0xFFFF;
                }
                pgen->plateHealth[7] = 1;
                pgen->platesGone = 7;
            }
        }
        Sfx_AttachCraftGlows(&pgen->glowsType, F5_PTR_GET(pgen->inst, ModelInst));
        break;
    }
    case MSG_DESTROY:
        if (pgen->humOn == 1) {
            pgen->humOn = 0;
            _sndRemoveEmitter(pgen->hum);
        }
        if (g_InFrontend == 0) {
            Ai_OnDestroyed(F5_PTR_GET(pgen->ai, void), pgen->state == 1, F5_PTR_GET(pgen->actor, PowerGenActor), 0, &F5_PTR_GET(pgen->actor, PowerGenActor)->evt0);
            actor_ai_destroy(&pgen->ai);
        }
        Sfx_FreeGlows(&pgen->glowsType, F5_PTR_GET(pgen->inst, ModelInst));
        hob_inst_destroy(F5_PTR_GET(pgen->inst, ModelInst));
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        f32 rot;
        Sfx_UpdateLevelStrikes();
        switch (pgen->state) {
        case PGEN_INTACT:
            rot = F5_PTR_GET(pgen->actor, PowerGenActor)->spinSpeed * dt * 30.0f;
            pgen->bottomAngle = float_fmod_wrap(pgen->bottomAngle + rot, 360.0f);
            pgen->middleAngle = float_fmod_wrap(pgen->middleAngle - rot, 360.0f);
            pgen->plateAngle = float_fmod_wrap(pgen->plateAngle + 2.0f * rot, 360.0f);
            break;
        case PGEN_COLLAPSING:
            pgen->liftTime += dt / 1.5f;
            if (pgen->liftTime > 1.0f) {
                pgen->liftTime = 1.0f;
            }
            pgen->lift = math_ease_in_out_quad(pgen->liftTime);
            rot = F5_PTR_GET(pgen->actor, PowerGenActor)->spinSpeed * dt * 30.0f * (1.0f - pgen->lift);
            pgen->bottomAngle = float_fmod_wrap(pgen->bottomAngle + rot, 360.0f);
            pgen->middleAngle = float_fmod_wrap(pgen->middleAngle - rot, 360.0f);
            if (pgen->landed[0] != 0xFFFF) {
                pgen->landedAt[0].y -= 6.0f;
                PowerGen_SpawnEffects(pgen, 0);
            }
            if (pgen->landed[1] != 0xFFFF) {
                PowerGen_SpawnEffects(pgen, 1);
            }
            if (pgen->numLanded == 2) {
                actor_destroy(obj->id);
                return 1;
            }
            break;
        }
        if (F5_PTR_GET(pgen->actor, PowerGenActor)->removeWhenFar == 0 || level_obj_in_despawn_range(&pgen->body.frame.pos) != 0) {
            pgen->farTicks = 0;
        } else {
            pgen->farTicks++;
            if (pgen->farTicks > 0x14) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        if (pgen->glowsType != 0xFF) {
            Sfx_AnimateGlows(&pgen->glowsType, F5_PTR_GET(pgen->inst, ModelInst), *(f32 *)data);
        }
        if (g_InFrontend == 0) {
            actor_ai_despawn_if_flagged(F5_PTR_GET(pgen->ai, void));
        }
        break;
    }
    case MSG_DRAW: {
        DrawMsg *args = (DrawMsg *)data;
        Mat34 *m;
        NodeInfo *info;
        Vec3 beam;
        s32 i;
        m = &F5_PTR_GET(pgen->bottom, ModelNode)->local;
        info = F5_PTR_GET(pgen->bottomInfo, NodeInfo);
        Obj_NodeMatrixBegin(m, info);
        rot_matrix_angle_neg_call(m, pgen->bottomAngle);
        Obj_NodeMatrixEnd(m, info);
        m = &F5_PTR_GET(pgen->middle, ModelNode)->local;
        info = F5_PTR_GET(pgen->middleInfo, NodeInfo);
        Obj_NodeMatrixBegin(m, info);
        rot_matrix_angle_neg_call(m, pgen->middleAngle);
        Obj_NodeMatrixEnd(m, info);
        m = &F5_PTR_GET(pgen->top, ModelNode)->local;
        info = F5_PTR_GET(pgen->topInfo, NodeInfo);
        Obj_NodeMatrixBegin(m, info);
        vec3_add_inplace(m, 0.0f, 2.0f * pgen->lift, 0.0f);
        Obj_NodeMatrixEnd(m, info);
        for (i = 0; i < 8; i++) {
            if (pgen->plateHealth[i] > 0) {
                m = &F5_PTR_GET(pgen->plate[i], ModelNode)->local;
                info = F5_PTR_GET(pgen->plateInfo[i], NodeInfo);
                Obj_NodeMatrixBegin(m, info);
                rot_matrix_angle_neg_call(m, pgen->plateAngle);
                Obj_NodeMatrixEnd(m, info);
            }
        }
        pose_to_mtx34_scaled(&F5_PTR_GET(pgen->inst, ModelInst)->local, &pgen->body.frame, pgen->scale);
        if (Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(pgen->inst, ModelInst), &pgen->body.frame, pgen->radius) != 0 && pgen->glowsType != 0xFF) {
            model_flares_submit(&pgen->glowsType, F5_PTR_GET(pgen->inst, ModelInst), args);
        }
        hob_inst_get_hardpoint(F5_PTR_GET(pgen->inst, ModelInst), "03", 0, &pgen->beamBody.frame, 0, 0);
        pgen->beamBody.frame.up.x = -pgen->beamBody.frame.up.x;
        pgen->beamBody.frame.up.y = -pgen->beamBody.frame.up.y;
        pgen->beamBody.frame.up.z = -pgen->beamBody.frame.up.z;
        beam.x = pgen->beamSize.x * (1.0f - pgen->lift);
        beam.y = pgen->beamSize.y * (1.0f - pgen->lift);
        beam.z = pgen->beamSize.z * (1.0f - pgen->lift);
        if (beam.y > 0.0f) {
            pose_to_mtx34_vec_scale(&F5_PTR_GET(pgen->binst, ModelInst)->local, &pgen->beamBody.frame, &beam);
            Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(pgen->binst, ModelInst), &pgen->beamBody.frame, pgen->radius);
        }
        for (i = 0; i < 2; i++) {
            if (pgen->flying[i] != 0xFFFF) {
                actor_send_msg(pgen->flying[i], 0xE, data);
            }
        }
        if (pgen->humOn != 0) {
            sndUpdateEmitter(pgen->hum, &pgen->body.frame.pos, &pgen->body.vel, 0x7F);
        }
        break;
    }
    case MSG_HIT: {
        HitMsg *hit = (HitMsg *)data;
        s32 i;
        u8 alive;
        if (g_InFrontend == 0) {
            alive = ai_get_hp(F5_PTR_GET(pgen->ai, void)) > 0;
        } else {
            alive = 1;
        }
        if (alive == 1) {
            u8 *part;
            weapon_hit_fx_spawn(hit);
            if (F5_PTR_GET(hit->pos, WorldHit) != NULL && (part = F5_PTR_GET(F5_PTR_GET(hit->pos, WorldHit)->partName, u8)) != NULL && part[0] == 'c' && part[1] == 'b' && part[2] == '_') {
                i = part[7] - '1';
                if (pgen->plateHealth[i] > 0) {
                    sndAddEmitter(NULL, &pgen->body.frame.pos, &pgen->body.vel, 24.0f, 0.4f, 0, 0x29, 0x78, 0x3C);
                    pgen->plateHealth[i] -= hit->damage;
                    if (pgen->plateHealth[i] <= 0) {
                        f32 p[12];
                        ObjBody at;
                        u8 locator[4];
                        locator[0] = 'c';
                        locator[1] = 'b';
                        locator[2] = i + '1';
                        locator[3] = 0;
                        hob_inst_get_hardpoint(F5_PTR_GET(pgen->inst, ModelInst), locator, 0, &at.frame, 0, 0);
                        shockwave_spawn(2, &at.frame.pos, 0, NULL, pgen->scale * 1.3f, pgen->scale * 1.9f, 0.8f, 0.6f);
                        shockwave_spawn(2, &at.frame.pos, 0, NULL, pgen->scale * 1.1f, pgen->scale * 2.0f, 0.8f, 0.5f);
                        shockwave_spawn(3, &at.frame.pos, 0, NULL, pgen->scale * 0.9f, pgen->scale * 2.2f, 0.8f, 0.45f);
                        ion_spark_spawn(&at.frame.pos, pgen->scale * 4.0f);
                        sndAddEmitter(NULL, &pgen->body.frame.pos, &pgen->body.vel, 24.0f, 0.6f, 0, 0x22, 0x7D, 0x50);
                        if (pgen->plateTarget[i] != 0xFFFF) {
                            actor_destroy(pgen->plateTarget[i]);
                        }
                        pgen->plateTarget[i] = 0xFFFF;
                        SfxObj_InitDetachParams(p);
                        p[6] = 0.0f;
                        SfxObj_Detach(p, obj, part);
                        pgen->platesGone++;
                        if (pgen->platesGone == 8) {
                            pgen->state = 1;
                            SfxObj_InitDetachParams(p);
                            p[8] = 0.0f;
                            p[9] = 0.0f;
                            p[10] = 0.0f;
                            p[2] = -0.5f;
                            p[3] = -2.8f;
                            p[4] = 0.5f;
                            p[5] = 2.4f;
                            p[11] = 5.0f;
                            p[6] = 2.5f;
                            pgen->flying[0] = SfxObj_Detach(p, obj, "maintrns");
                            p[2] = 0.2f;
                            p[3] = 0.2f;
                            p[4] = 0.9f;
                            p[5] = 1.3f;
                            p[11] = 45.0f;
                            p[6] = 3.4f;
                            pgen->flying[1] = SfxObj_Detach(p, obj, "base");
                            if (g_InFrontend == 0) {
                                actor_list_remove(pgen->targetNode, obj);
                                actor_list_remove(pgen->sideNode, obj);
                                if (pgen->radarNode != 0xFFFF) {
                                    actor_list_remove(pgen->radarNode, obj);
                                }
                                actor_list_add(g_ObjListIds[10], obj);
                                Actor_ApplyFlags(F5_PTR_GET(pgen->actor, PowerGenActor)->evt2, F5_PTR_GET(pgen->actor, PowerGenActor)->evt3, F5_PTR_GET(pgen->actor, PowerGenActor)->evt0, F5_PTR_GET(pgen->actor, PowerGenActor)->evt1, F5_PTR_GET(pgen->actor, PowerGenActor)->evt4, F5_PTR_GET(pgen->actor, PowerGenActor)->evt5);
                                Ai_CountMode1(obj);
                                actor_entry_mark_dead(obj);
                            }
                            if (pgen->humOn == 1) {
                                pgen->humOn = 0;
                                _sndRemoveEmitter(pgen->hum);
                            }
                        }
                    }
                }
            } else {
                sndAddEmitter(NULL, &pgen->body.frame.pos, &pgen->body.vel, 18.0f, 0.4f, 0, 0x29, 0x78, 0x3C);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    case MSG_PIECE_LANDED: {
        LandedMsg *landed = (LandedMsg *)data;
        s32 i;
        for (i = 0; i < 2; i++) {
            if (pgen->flying[i] == landed->objId) {
                pgen->landed[i] = pgen->flying[i];
                pgen->landedAt[i] = landed->pos;
                landed->objId = 0xFFFF;
                return 1;
            }
        }
        break;
    }
    case MSG_FORWARD_HIT:
        if (g_InFrontend == 0) {
            Ai_ForwardHit(obj, data);
        }
        break;
    }
    return 1;
}

void PowerGen_SpawnEffects(PowerGenFxVars *obj, u8 idx) {
    Vec3 v0;
    Vec3 v1;
    Vec3 up = {0.0f, 1.0f, 0.0f};
    Col4 col = {{0xFF, 0xFF, 0xFF, 0x80}};
    u8 i;

    for (i = 0; i < 12; i++) {
        f32 a, b, c;
        random_cone_dir(&v0, &v1, 1.5f, 120, 0, 0);
        v0.x = (&obj->landedAt[idx])->x + v0.x;
        v0.y = (&obj->landedAt[idx])->y + v0.y;
        v0.z = (&obj->landedAt[idx])->z + v0.z;
        vec3_scale_random_range(&v1, 2.0f, 4.0f);
        a = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
        b = (f32)((fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.0078125f)) + 1.0) * 3.0 + 6.0);
        c = (f32)((fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + (f64)0.6f) * 1.5);
        Sfx_SpawnDebris(&v0, &v1, a, b, c);
        if (i & 1) {
            random_cone_dir(&v0, &v1, 5.0f, 120, 0, 0);
            vec3_scale_random_range(&v0, 0.25f, 1.5f);
            v0.x = (&obj->landedAt[idx])->x + v0.x;
            v0.y = (&obj->landedAt[idx])->y + v0.y;
            v0.z = (&obj->landedAt[idx])->z + v0.z;
            ion_spark_spawn(&v0, ((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.0625f + 10.0f);
        }
    }

    shockwave_spawn(0, &obj->landedAt[idx], &up, &col, 0.5f, 15.0f, 1.5f, 0.5f);
    shockwave_spawn(0, &obj->landedAt[idx], &up, &col, 0.5f, 14.0f, 1.5f, 1.0f);
    shockwave_spawn(0, &obj->landedAt[idx], &up, &col, 0.5f, 13.0f, 1.5f, 1.5f);
    shockwave_spawn(2, &obj->landedAt[idx], &up, &col, 0.5f, 12.0f, 0.75f, 0.25f);
    actor_destroy(obj->landed[idx]);
    obj->landed[idx] = 0xFFFF;
    obj->flying[idx] = 0xFFFF;
    obj->numLanded++;
}

void PowerGen_OnAiReset(PowerGenResetObj *resetObj) {
    PowerGenResetVars *vars = F5_PTR_GET(resetObj->obj, PowerGenResetVars);
    s32 i;
    vars->state = 0;
    for (i = 0; i < 8; i++) {
        vars->plateHealth[i] = *(F5_PTR_GET(vars->actor, PowerGenActorReset)->health + g_Difficulty);
    }
    Ai_InitHealth(F5_PTR_GET(vars->ai, void), F5_PTR_GET(vars->actor, PowerGenActorReset)->health, F5_PTR_GET(vars->actor, PowerGenActorReset));
    Ai_SetMode(F5_PTR_GET(vars->ai, void), F5_PTR_GET(vars->actor, PowerGenActorReset)->side);
}
