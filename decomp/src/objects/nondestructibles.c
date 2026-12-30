/* @rodata_f32 0x3f4ccccd=k_nondest_hit_snd_min_dist */
#include "types.h"
#include "rs_types.h"
#include "rs_enums.h"
#include "rs_math_api.h"
#include "rs_audio.h"
#include "rs_fx.h"
#include "rs_objects.h"
#include "rs_globals.h"
#include "rs_gfx.h"

typedef struct {
    LevelActor hdr;
    Vec3 scale;
    u16 zones[12];
    u32 flags;
    u32 reserved50;
    u32 stateFlags;
    u32 reserved58;
    F5_PTR_CELL(void) modelName;
    u8 pad60[0x10];
    s32 skipTargetList;
    s32 hitCounter, hitCounterDelta, hitFlag, hitFlagState, hitExtraArg0, hitExtraArg1;
} ActorDef;
typedef struct {
    F5_PTR_CELL(ModelInst) model;
    ObjFrame frame;
    F5_PTR_CELL(ActorDef) def;
    f32 boundRadius;
    u8 despawnTimer;
    u8 hitSpeechDone;
    u8 isSpecialType;
    u8 visible;
    u8 glowSlot;
} NonDest;

s32 NonDestructible_Handler_ovl0(GameObj *obj, u16 msg_id, void *msg_data) {
    NonDest *s1 = F5_PTR_GET(obj->data, NonDest);
    switch (msg_id) {
    case MSG_CREATE: {
        ActorDef *def = (ActorDef *)msg_data;
        f32 maxScale;
        F5_PTR_SET(obj->frame, void, &s1->frame.pos);
        pose_set_euler(&s1->frame.pos, def->hdr.euler.x, def->hdr.euler.y, def->hdr.euler.z);
        s1->frame.pos.x = def->hdr.pos.x;
        s1->frame.pos.y = def->hdr.pos.y;
        s1->frame.pos.z = def->hdr.pos.z;
        s1->frame.vel.x = s1->frame.vel.y = s1->frame.vel.z = 0.0f;
        s1->despawnTimer = 0;
        F5_PTR_SET(s1->def, ActorDef, def);
        F5_PTR_SET(s1->model, ModelInst, (ModelInst *)hob_inst_create(F5_PTR_GET(def->modelName, void)));
        F5_PTR_GET(s1->model, ModelInst)->flags |= 0x20;
        pose_to_mtx34_vec_scale(F5_PTR_GET(s1->model, ModelInst)->local, &s1->frame.pos, &def->scale);
        F5_PTR_SET(obj->inst, void, F5_PTR_GET(s1->model, ModelInst));
        if (F5_PTR_GET(s1->def, ActorDef)->scale.y > F5_PTR_GET(s1->def, ActorDef)->scale.x) {
            if (F5_PTR_GET(s1->def, ActorDef)->scale.y > F5_PTR_GET(s1->def, ActorDef)->scale.z) {
                F5_PTR_GET(s1->model, ModelInst)->flags |= 0x400;
                maxScale = F5_PTR_GET(s1->def, ActorDef)->scale.y;
            } else {
                goto use_z;
            }
        } else if (F5_PTR_GET(s1->def, ActorDef)->scale.z > F5_PTR_GET(s1->def, ActorDef)->scale.x) {
        use_z:
            F5_PTR_GET(s1->model, ModelInst)->flags |= 0x800;
            maxScale = F5_PTR_GET(s1->def, ActorDef)->scale.z;
        } else {
            maxScale = F5_PTR_GET(s1->def, ActorDef)->scale.x;
        }
        s1->boundRadius = F5_PTR_GET(F5_PTR_GET(s1->model, ModelInst)->def, ModelDef)->boundRadius * maxScale;
        actor_list_add(g_ObjListIds[14], obj);
        if (def->hdr.baseType != 0x4F) {
            obj->flags |= 0x100;
            s1->isSpecialType = 0;
            if (def->skipTargetList == 0) {
                actor_list_add(g_ObjListIds[21], obj);
            }
            actor_list_add(g_ObjListIds[10], obj);
        } else {
            s1->isSpecialType = 1;
            if (def->skipTargetList == 0) {
                actor_list_add(g_ObjListIds[19], obj);
            }
            actor_list_add(g_ObjListIds[6], obj);
        }
        Sfx_AttachCraftGlows(&s1->glowSlot, F5_PTR_GET(s1->model, ModelInst));
        s1->visible = 1;
        s1->hitSpeechDone = 0;
        break;
    }
    case MSG_DESTROY:
        F5_PTR_GET(s1->def, ActorDef)->hdr.objId = 0xFFFF;
        Map_AllocNode(F5_PTR_GET(s1->def, ActorDef), &s1->frame.pos);
        Sfx_FreeGlows(&s1->glowSlot, F5_PTR_GET(s1->model, ModelInst));
        hob_inst_destroy(F5_PTR_GET(s1->model, ModelInst));
        return 1;
    case MSG_UPDATE:
        if (level_obj_in_despawn_range(&s1->frame.pos) != 0) {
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
                Sfx_AnimateGlows(&s1->glowSlot, F5_PTR_GET(s1->model, ModelInst), *(f32 *)msg_data);
            }
            return 1;
        }
        break;
    case MSG_DRAW:
        s1->visible = Model_Draw(F5_PTR_LOAD(msg_data, void), F5_PTR_GET(s1->model, ModelInst), &s1->frame.pos, s1->boundRadius);
        if (s1->visible != 0 && s1->glowSlot != 0xFF) {
            model_flares_submit(&s1->glowSlot, F5_PTR_GET(s1->model, ModelInst), msg_data);
        }
        break;
    case MSG_HIT: {
        HitMsg *msg = (HitMsg *)msg_data;
        if (msg->type != 7) {
            if (msg->type == 0xD && s1->isSpecialType == 1) {
                ActorDef *def = F5_PTR_GET(s1->def, ActorDef);
                Actor_ApplyFlags(def->hitFlag, def->hitFlagState, def->hitCounter, def->hitCounterDelta, def->hitExtraArg0, def->hitExtraArg1);
            } else {
                weapon_hit_fx_spawn(msg);
                sndAddEmitter(0, &s1->frame.pos, &s1->frame.vel, 24.0f, 0.8f, 0, 0xB, 0x7F, 0x50);
                if (F5_PTR_GET(s1->def, ActorDef)->hdr.baseType == 0x33 && msg->shooterId == Player_GetObjId(0) && s1->hitSpeechDone == 0) {
                    s1->hitSpeechDone = 1;
                    Speech_Queue(0x15B, 0x73, 0, 8);
                }
            }
        }
        if (msg->sourceId != 0xFFFF) {
            actor_destroy(msg->sourceId);
        }
        break;
    }
    }
    return 1;
}
