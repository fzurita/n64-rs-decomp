/* Merged Pure-C TU: ovl0/craft/engine_sound (1 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"
#include "f5_fpu_intrinsics.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    Vec3f pos;
    f32 fwd_x;
    f32 fwd_y;
    u8 pad14[0x24 - 0x14];
    Vec3f vel;
} ObjBody;
typedef struct {
    u16 fx_id;
    u8 prio;
    u8 vol;
    f32 max_dist;
    f32 emit_dist;
    f32 min_speed;
    f32 max_speed;
    u16 speed_bend;
    u16 pitch_bend;
} EngineDef;
typedef struct {
    u16 target_id;
    u16 link_id;
    u16 def_idx;
    u8 state;
    u8 pad7;
    u8 emitter[0x44];
    F5_PTR_CELL(EngineDef) def;
} EngineData;
typedef struct {
    u32 pad0;
    F5_PTR_CELL(EngineData) data;
    u8 pad8[0x16 - 8];
    u16 id;
} GameObj;
typedef struct {
    u16 target_id;
    u16 def_idx;
} CreateMsg;

extern EngineDef g_EngineSoundDefs[];
extern u32 g_GameProgressFlags;
extern u16 g_ObjListEngineSounds;
extern u16 g_PlayerStatusFlags;

extern ObjBody *Obj_GetFrame(u16);
extern void actor_destroy(u16);
extern u16 Obj_MakeRef(u16, u16);
extern u16 Player_GetObjId(s32);
extern void sndAddEmitter(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern u16 actor_list_add(u16, void *);
extern void List_Free(u16);
extern s32 _sndRemoveEmitter(void *);
extern u16 Ref_GetId(u16);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern s32 sndEmitterVoiceID(void *);
extern void sndFXPitchbend(s32, u16);

s32 EngineSound_Handler(GameObj *obj, u16 msg, CreateMsg *createMsg) {
    EngineData *s = F5_PTR_GET(obj->data, EngineData);
    EngineDef *def = F5_PTR_GET(s->def, EngineDef);
    ObjBody *body;
    u16 owner;
    s32 bend;

    switch (msg) {
        case MSG_CREATE:
            {
                u16 fx_id;
                s->target_id = createMsg->target_id;
                s->def_idx = createMsg->def_idx;
                s->state = 0;
                def = &g_EngineSoundDefs[s->def_idx];
                F5_PTR_SET(s->def, EngineDef, def);
                body = Obj_GetFrame(s->target_id);
                if (body == NULL) {
                    actor_destroy(obj->id);
                    return 1;
                }
                do {
                    s->link_id = Obj_MakeRef(obj->id, s->target_id);
                } while (0);
                fx_id = ((g_GameProgressFlags & 2) != 0 && s->def_idx == 3 && s->target_id == Player_GetObjId(0)) ? 0x77 : def->fx_id;
                sndAddEmitter(s->emitter, &body->pos, &body->vel, def->emit_dist, def->max_dist, 0xF, fx_id, def->vol, def->prio);
                actor_list_add(g_ObjListEngineSounds, obj);
            }
            break;
        case MSG_DESTROY:
            List_Free(s->link_id);
            _sndRemoveEmitter(s->emitter);
            break;
        case MSG_UPDATE:
            owner = Ref_GetId(s->link_id);
            if (owner == 0xFFFF) {
                actor_destroy(obj->id);
                return 1;
            }
            body = Obj_GetFrame(owner);
            if (body == NULL) {
                actor_destroy(obj->id);
                return 1;
            }
            if (owner == Player_GetObjId(0) && (g_PlayerStatusFlags & 0x100) != 0) {
                sndUpdateEmitter(s->emitter, &body->pos, &body->vel, 0);
                return 1;
            }
            sndUpdateEmitter(s->emitter, &body->pos, &body->vel, def->vol);
            bend = (s32)(-body->fwd_y * (f32)def->pitch_bend + 8192.0f);
            bend = (s32)((f32)bend + ((sqrtf(body->vel.x * body->vel.x + body->vel.y * body->vel.y + body->vel.z * body->vel.z) + 0.5f) - def->min_speed) / (def->max_speed - def->min_speed) * (f32)def->speed_bend);
            bend = (bend < 0) ? 0 : ((bend >= 0x4000) ? 0x3FFF : bend);
            sndFXPitchbend(sndEmitterVoiceID(s->emitter), (u16)bend);
            break;
    }
    return 1;
}
