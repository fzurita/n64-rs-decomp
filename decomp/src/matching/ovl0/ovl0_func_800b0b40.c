/* @rodata_f32 0x3f000000=ovl0_D_80097270 */
/* @rodata_f32 0x46000000=ovl0_D_80097274 */
#include "f5_fpu_intrinsics.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    Vec3f pos;
    f32 fC;
    f32 f10;
    u8 pad14[0x24 - 0x14];
    Vec3f vel;
} ObjBody;

typedef struct {
    u16 fx_id;
    u8 prio;
    u8 vol;
    f32 max_dist;
    f32 f8;
    f32 min_speed;
    f32 max_speed;
    u16 speed_bend;
    u16 pitch_bend;
} EngineDef;

typedef struct {
    u16 target_id;
    u16 link_id;
    u16 def_idx;
    u8 f6;
    u8 pad7;
    u8 emitter[0x44];
    EngineDef *def;
} EngineData;

typedef struct {
    u32 pad0;
    EngineData *data;
    u8 pad8[0x16 - 8];
    u16 id;
} GameObj;

typedef struct {
    u16 target_id;
    u16 def_idx;
} CreateMsg;

extern ObjBody *func_8003752c(u16);
extern void func_80036144(u16);
extern u16 func_80037558(u16, u16);
extern u16 func_800613c4(s32);
extern void func_800864bc(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void func_80035a54(u16, GameObj *);
extern void func_80036498(u16);
extern void func_800868bc(void *);
extern u16 func_800375e8(u16);
extern void sndUpdateEmitter(void *, Vec3f *, Vec3f *, s32);
extern s32 func_80086458(void *);
extern void sndFXPitchbend(s32, u16);

extern EngineDef ovl0_D_800fb6f0[];
extern u32 D_80121728;
extern u16 D_8012a168;
extern u16 D_80128b0c;

s32 ovl0_func_800b0b40(GameObj *arg0, u16 msg, CreateMsg *arg2) {
    EngineData *s = arg0->data;
    EngineDef *def = s->def;
    ObjBody *body;
    u16 owner;
    s32 bend;

    switch (msg) {
        case 1:
            {
                u16 fx_id;
                s->target_id = arg2->target_id;
                s->def_idx = arg2->def_idx;
                s->f6 = 0;
                def = &ovl0_D_800fb6f0[s->def_idx];
                s->def = def;
                body = func_8003752c(s->target_id);
                if (body == NULL) {
                    func_80036144(arg0->id);
                    return 1;
                }
                do {
                    s->link_id = func_80037558(arg0->id, s->target_id);
                } while (0);
                fx_id = ((D_80121728 & 2) != 0 && s->def_idx == 3 && s->target_id == func_800613c4(0)) ? 0x77 : def->fx_id;
                func_800864bc(s->emitter, &body->pos, &body->vel, def->f8, def->max_dist, 0xF, fx_id, def->vol, def->prio);
                func_80035a54(D_8012a168, arg0);
            }
            break;
        case 2:
            func_80036498(s->link_id);
            func_800868bc(s->emitter);
            break;
        case 3:
            owner = func_800375e8(s->link_id);
            if (owner == 0xFFFF) {
                func_80036144(arg0->id);
                return 1;
            }
            body = func_8003752c(owner);
            if (body == NULL) {
                func_80036144(arg0->id);
                return 1;
            }
            if (owner == func_800613c4(0) && (D_80128b0c & 0x100) != 0) {
                sndUpdateEmitter(s->emitter, &body->pos, &body->vel, 0);
                return 1;
            }
            sndUpdateEmitter(s->emitter, &body->pos, &body->vel, def->vol);
            bend = (s32)(-body->f10 * (f32)def->pitch_bend + 8192.0f);
            bend = (s32)((f32)bend + ((sqrtf(body->vel.x * body->vel.x + body->vel.y * body->vel.y + body->vel.z * body->vel.z) + 0.5f) - def->min_speed) / (def->max_speed - def->min_speed) * (f32)def->speed_bend);
            bend = (bend < 0) ? 0 : ((bend >= 0x4000) ? 0x3FFF : bend);
            sndFXPitchbend(func_80086458(s->emitter), (u16)bend);
            break;
    }
    return 1;
}
