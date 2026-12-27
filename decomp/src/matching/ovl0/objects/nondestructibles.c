/* @rodata_f32 0x3f4ccccd=k_nondest_hit_snd_min_dist */
#include "types.h"
#include "rs_enums.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0x44]; f32 f44; } ModelSrc;
typedef struct {
    F5_PTR_CELL(ModelSrc) f0;
    u8 pad4[4];
    u16 f8;
    u8 padA[0x1E];
    u8 f28;
} ModelObj;
typedef struct {
    u16 f0;
    u8 pad2[4];
    u16 f6;
    u8 pad8[8];
    f32 f10, f14, f18;
    f32 f1C, f20, f24;
    Vec3 f28;
    u8 pad34[0x28];
    F5_PTR_CELL(void) f5C;
    u8 pad60[0x10];
    s32 f70;
    s32 f74, f78, f7C, f80, f84, f88;
} ActorDef;
typedef struct {
    F5_PTR_CELL(ModelObj) f0;
    f32 f4, f8, fC;
    u8 pad10[0x18];
    f32 f28, f2C, f30;
    F5_PTR_CELL(ActorDef) f34;
    f32 f38;
    u8 f3C;
    u8 f3D;
    u8 f3E;
    u8 f3F;
    u8 f40;
} NonDest;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(NonDest) f4;
    F5_PTR_CELL(void) f8;
    F5_PTR_CELL(ModelObj) fC;
    u8 pad10[4];
    u16 f14;
    u16 f16;
} ObjNode;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
} MsgArg;
typedef struct {
    u8 pad0[0xC];
    u16 fC;
    u8 padE[6];
    u16 f14;
    u8 pad16[6];
    u16 f1C;
    u8 pad1E[8];
    u16 f26;
    u8 pad28[2];
    u16 f2A;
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
    NonDest *s1 = F5_PTR_GET(obj->f4, NonDest);
    switch (msg_id) {
    case MSG_CREATE: {
        ActorDef *def = (ActorDef *)msg_data;
        f32 maxScale;
        F5_PTR_SET(obj->f8, void, &s1->f4);
        pose_set_euler(&s1->f4, def->f1C, def->f20, def->f24);
        s1->f4 = def->f10;
        s1->f8 = def->f14;
        s1->fC = def->f18;
        s1->f28 = s1->f2C = s1->f30 = 0.0f;
        s1->f3C = 0;
        F5_PTR_SET(s1->f34, ActorDef, def);
        F5_PTR_SET(s1->f0, ModelObj, (ModelObj *)hob_inst_create(F5_PTR_GET(def->f5C, void)));
        F5_PTR_GET(s1->f0, ModelObj)->f8 |= 0x20;
        pose_to_mtx34_vec_scale(&F5_PTR_GET(s1->f0, ModelObj)->f28, &s1->f4, &def->f28);
        F5_PTR_SET(obj->fC, ModelObj, F5_PTR_GET(s1->f0, ModelObj));
        if (F5_PTR_GET(s1->f34, ActorDef)->f28.y > F5_PTR_GET(s1->f34, ActorDef)->f28.x) {
            if (F5_PTR_GET(s1->f34, ActorDef)->f28.y > F5_PTR_GET(s1->f34, ActorDef)->f28.z) {
                F5_PTR_GET(s1->f0, ModelObj)->f8 |= 0x400;
                maxScale = F5_PTR_GET(s1->f34, ActorDef)->f28.y;
            } else {
                goto use_z;
            }
        } else if (F5_PTR_GET(s1->f34, ActorDef)->f28.z > F5_PTR_GET(s1->f34, ActorDef)->f28.x) {
        use_z:
            F5_PTR_GET(s1->f0, ModelObj)->f8 |= 0x800;
            maxScale = F5_PTR_GET(s1->f34, ActorDef)->f28.z;
        } else {
            maxScale = F5_PTR_GET(s1->f34, ActorDef)->f28.x;
        }
        s1->f38 = F5_PTR_GET(F5_PTR_GET(s1->f0, ModelObj)->f0, ModelSrc)->f44 * maxScale;
        actor_list_add(g_ObjListIds.f1C, obj);
        if (def->f0 != 0x4F) {
            obj->f14 |= 0x100;
            s1->f3E = 0;
            if (def->f70 == 0) {
                actor_list_add(g_ObjListIds.f2A, obj);
            }
            actor_list_add(g_ObjListIds.f14, obj);
        } else {
            s1->f3E = 1;
            if (def->f70 == 0) {
                actor_list_add(g_ObjListIds.f26, obj);
            }
            actor_list_add(g_ObjListIds.fC, obj);
        }
        Sfx_AttachCraftGlows(&s1->f40, F5_PTR_GET(s1->f0, ModelObj));
        s1->f3F = 1;
        s1->f3D = 0;
        break;
    }
    case MSG_DESTROY:
        F5_PTR_GET(s1->f34, ActorDef)->f6 = 0xFFFF;
        Map_AllocNode(F5_PTR_GET(s1->f34, ActorDef), &s1->f4);
        Sfx_FreeGlows(&s1->f40, F5_PTR_GET(s1->f0, ModelObj));
        hob_inst_destroy(F5_PTR_GET(s1->f0, ModelObj));
        return 1;
    case MSG_UPDATE:
        if (level_obj_in_despawn_range(&s1->f4) != 0) {
            s1->f3C = 0;
        } else {
            s1->f3C++;
            if (s1->f3C >= 0x15) {
                actor_destroy(obj->f16);
                break;
            }
        }
        if (s1->f3F != 0) {
            if (s1->f40 != 0xFF) {
                Sfx_AnimateGlows(&s1->f40, F5_PTR_GET(s1->f0, ModelObj), *(f32 *)msg_data);
            }
            return 1;
        }
        break;
    case MSG_DRAW:
        s1->f3F = Model_Draw(F5_PTR_LOAD(msg_data, void), F5_PTR_GET(s1->f0, ModelObj), &s1->f4, s1->f38);
        if (s1->f3F != 0 && s1->f40 != 0xFF) {
            model_flares_submit(&s1->f40, F5_PTR_GET(s1->f0, ModelObj), msg_data);
        }
        break;
    case MSG_HIT: {
        MsgArg *msg = (MsgArg *)msg_data;
        if (msg->f4 != 7) {
            if (msg->f4 == 0xD && s1->f3E == 1) {
                ActorDef *def = F5_PTR_GET(s1->f34, ActorDef);
                Actor_ApplyFlags(def->f7C, def->f80, def->f74, def->f78, def->f84, def->f88);
            } else {
                weapon_hit_fx_spawn(msg);
                sndAddEmitter(0, &s1->f4, &s1->f28, 24.0f, 0.8f, 0, 0xB, 0x7F, 0x50);
                if (F5_PTR_GET(s1->f34, ActorDef)->f0 == 0x33 && msg->f2 == Player_GetObjId(0) && s1->f3D == 0) {
                    s1->f3D = 1;
                    Speech_Queue(0x15B, 0x73, 0, 8);
                }
            }
        }
        if (msg->f0 != 0xFFFF) {
            actor_destroy(msg->f0);
        }
        break;
    }
    }
    return 1;
}
