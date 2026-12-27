/* @rodata_f32 0x3f4ccccd=k_nondest_hit_snd_min_dist */
#include "types.h"
#include "rs_enums.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0x44]; f32 boundRadius; } ModelSrc;
typedef struct {
    F5_PTR_CELL(ModelSrc) def;
    u8 pad4[4];
    u16 flags;
    u8 padA[0x1E];
    u8 localMtx;
} ModelObj;
typedef struct {
    u16 type;
    u8 pad2[4];
    u16 objId;
    u8 pad8[8];
    f32 posX, posY, posZ;
    f32 rotX, rotY, rotZ;
    Vec3 scale;
    u8 pad34[0x28];
    F5_PTR_CELL(void) modelName;
    u8 pad60[0x10];
    s32 skipTargetList;
    s32 hitCounter, hitCounterDelta, hitFlag, hitFlagState, hitExtraArg0, hitExtraArg1;
} ActorDef;
typedef struct {
    F5_PTR_CELL(ModelObj) model;
    f32 posX, posY, posZ;
    u8 pad10[0x18];
    f32 velX, velY, velZ;
    F5_PTR_CELL(ActorDef) def;
    f32 boundRadius;
    u8 despawnTimer;
    u8 hitSpeechDone;
    u8 isSpecialType;
    u8 visible;
    u8 glowSlot;
} NonDest;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(NonDest) data;
    F5_PTR_CELL(void) posPtr;
    F5_PTR_CELL(ModelObj) modelPtr;
    u8 pad10[4];
    u16 flags;
    u16 id;
} ObjNode;
typedef struct {
    u16 projObjId;
    u16 ownerObjId;
    u16 weaponType;
} MsgArg;
typedef struct {
    u8 pad0[0xC];
    u16 listSpecial;
    u8 padE[6];
    u16 listDefault;
    u8 pad16[6];
    u16 listAll;
    u8 pad1E[8];
    u16 listSpecialTarget;
    u8 pad28[2];
    u16 listDefaultTarget;
} ObjLists;

extern u16 actor_list_add(u16, void *);
extern void actor_destroy(u16);
extern void Map_AllocNode(ActorDef *, void *);
extern s32 level_obj_in_despawn_range(void *);
extern void * hob_inst_create(void *);
extern void hob_inst_destroy(ModelObj *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void pose_to_mtx34_vec_scale(void *, void *, Vec3 *);
extern void pose_set_euler(void *, f32, f32, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void Speech_Queue(s32, u8, f32, s16);
extern u16 Player_GetObjId(s32);
extern s32 Sfx_AttachCraftGlows(void *, void *);
extern void model_flares_submit(u8 *, ModelObj *, void *);
extern void Sfx_FreeGlows(u8 *, ModelObj *);
extern void Sfx_AnimateGlows(u8 *, ModelObj *, f32);
extern void weapon_hit_fx_spawn(void *);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern ObjLists g_ObjListIds;

s32 NonDestructible_Handler_ovl0(ObjNode *obj, u16 msg_id, void *msg_data) {
    NonDest *s1 = F5_PTR_GET(obj->data, NonDest);
    switch (msg_id) {
    case MSG_CREATE: {
        ActorDef *def = (ActorDef *)msg_data;
        f32 maxScale;
        F5_PTR_SET(obj->posPtr, void, &s1->posX);
        pose_set_euler(&s1->posX, def->rotX, def->rotY, def->rotZ);
        s1->posX = def->posX;
        s1->posY = def->posY;
        s1->posZ = def->posZ;
        s1->velX = s1->velY = s1->velZ = 0.0f;
        s1->despawnTimer = 0;
        F5_PTR_SET(s1->def, ActorDef, def);
        F5_PTR_SET(s1->model, ModelObj, (ModelObj *)hob_inst_create(F5_PTR_GET(def->modelName, void)));
        F5_PTR_GET(s1->model, ModelObj)->flags |= 0x20;
        pose_to_mtx34_vec_scale(&F5_PTR_GET(s1->model, ModelObj)->localMtx, &s1->posX, &def->scale);
        F5_PTR_SET(obj->modelPtr, ModelObj, F5_PTR_GET(s1->model, ModelObj));
        if (F5_PTR_GET(s1->def, ActorDef)->scale.y > F5_PTR_GET(s1->def, ActorDef)->scale.x) {
            if (F5_PTR_GET(s1->def, ActorDef)->scale.y > F5_PTR_GET(s1->def, ActorDef)->scale.z) {
                F5_PTR_GET(s1->model, ModelObj)->flags |= 0x400;
                maxScale = F5_PTR_GET(s1->def, ActorDef)->scale.y;
            } else {
                goto use_z;
            }
        } else if (F5_PTR_GET(s1->def, ActorDef)->scale.z > F5_PTR_GET(s1->def, ActorDef)->scale.x) {
        use_z:
            F5_PTR_GET(s1->model, ModelObj)->flags |= 0x800;
            maxScale = F5_PTR_GET(s1->def, ActorDef)->scale.z;
        } else {
            maxScale = F5_PTR_GET(s1->def, ActorDef)->scale.x;
        }
        s1->boundRadius = F5_PTR_GET(F5_PTR_GET(s1->model, ModelObj)->def, ModelSrc)->boundRadius * maxScale;
        actor_list_add(g_ObjListIds.listAll, obj);
        if (def->type != 0x4F) {
            obj->flags |= 0x100;
            s1->isSpecialType = 0;
            if (def->skipTargetList == 0) {
                actor_list_add(g_ObjListIds.listDefaultTarget, obj);
            }
            actor_list_add(g_ObjListIds.listDefault, obj);
        } else {
            s1->isSpecialType = 1;
            if (def->skipTargetList == 0) {
                actor_list_add(g_ObjListIds.listSpecialTarget, obj);
            }
            actor_list_add(g_ObjListIds.listSpecial, obj);
        }
        Sfx_AttachCraftGlows(&s1->glowSlot, F5_PTR_GET(s1->model, ModelObj));
        s1->visible = 1;
        s1->hitSpeechDone = 0;
        break;
    }
    case MSG_DESTROY:
        F5_PTR_GET(s1->def, ActorDef)->objId = 0xFFFF;
        Map_AllocNode(F5_PTR_GET(s1->def, ActorDef), &s1->posX);
        Sfx_FreeGlows(&s1->glowSlot, F5_PTR_GET(s1->model, ModelObj));
        hob_inst_destroy(F5_PTR_GET(s1->model, ModelObj));
        return 1;
    case MSG_UPDATE:
        if (level_obj_in_despawn_range(&s1->posX) != 0) {
            s1->despawnTimer = 0;
        } else {
            s1->despawnTimer++;
            if (s1->despawnTimer >= 0x15) {
                actor_destroy(obj->id);
                break;
            }
        }
        if (s1->visible != 0) {
            if (s1->glowSlot != 0xFF) {
                Sfx_AnimateGlows(&s1->glowSlot, F5_PTR_GET(s1->model, ModelObj), *(f32 *)msg_data);
            }
            return 1;
        }
        break;
    case MSG_DRAW:
        s1->visible = Model_Draw(F5_PTR_LOAD(msg_data, void), F5_PTR_GET(s1->model, ModelObj), &s1->posX, s1->boundRadius);
        if (s1->visible != 0 && s1->glowSlot != 0xFF) {
            model_flares_submit(&s1->glowSlot, F5_PTR_GET(s1->model, ModelObj), msg_data);
        }
        break;
    case MSG_HIT: {
        MsgArg *msg = (MsgArg *)msg_data;
        if (msg->weaponType != 7) {
            if (msg->weaponType == 0xD && s1->isSpecialType == 1) {
                ActorDef *def = F5_PTR_GET(s1->def, ActorDef);
                Actor_ApplyFlags(def->hitFlag, def->hitFlagState, def->hitCounter, def->hitCounterDelta, def->hitExtraArg0, def->hitExtraArg1);
            } else {
                weapon_hit_fx_spawn(msg);
                sndAddEmitter(0, &s1->posX, &s1->velX, 24.0f, 0.8f, 0, 0xB, 0x7F, 0x50);
                if (F5_PTR_GET(s1->def, ActorDef)->type == 0x33 && msg->ownerObjId == Player_GetObjId(0) && s1->hitSpeechDone == 0) {
                    s1->hitSpeechDone = 1;
                    Speech_Queue(0x15B, 0x73, 0, 8);
                }
            }
        }
        if (msg->projObjId != 0xFFFF) {
            actor_destroy(msg->projObjId);
        }
        break;
    }
    }
    return 1;
}
