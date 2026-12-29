/* Object generator handler (ovl0/objects/objgenerator) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjBody;

typedef struct {
    u8 pad0[2];
    u8 category;
    u8 pad3[3];
    u16 objId;
    u8 pad8[8];
    Vec3f pos;
    u8 pad1C[0xC];
    s32 choice;
    s32 alive;
    s32 killed;
    s32 validateFlag;
    s32 validateCounter;
    s32 counterMin;
    u8 pad40[0x2C];
    s32 maxTotal;
    s32 maxAlive;
    f32 interval;
    s32 targetsOfs;
    s32 randomChoice;
    s32 cloneOfs;
} ObjGenActor;

typedef struct {
    F5_PTR_CELL(ObjGenActor) l3dParam;
    ObjBody body;
    f32 timer;
    s32 unseen;
} ObjGenVars;

typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(ObjGenVars) data;
    F5_PTR_CELL(void) frame;
    u8 padC[0xA];
    u16 id;
} GameObj;

typedef struct {
    F5_PTR_CELL(char) name;
    F5_PTR_CELL(ObjGenActor) appearObj;
    F5_PTR_CELL(Vec3f) appearPos;
    F5_PTR_CELL(void) l3dCloneParam;
    F5_PTR_CELL(s32) killed;
    F5_PTR_CELL(s32) alive;
} SpawnAltParams;

extern F5_RET_ABI(u16, s32) actor_list_add(u16, GameObj *);
extern void actor_destroy(u16);
extern void Map_AllocNode(void *, Vec3f *);
extern ObjGenActor *Actor_Find(void *);
extern s32 level_obj_in_despawn_range(Vec3f *);
extern F5_RET_ABI(u16, s32) Actor_SpawnAlt(SpawnAltParams *);
extern s32 Ai_ForwardHit(GameObj *, void *);
extern u8 Ai_IsVisible(Vec3f *, f32);
extern s32 Ai_GetChoice(void *, s32, char *);
extern s32 Ai_GetRandomChoice(void *, char *);
extern s32 g_GameCounters[];
extern u8 g_ScriptFlags[];
extern u16 g_ObjListIds[];

s32 ObjGen_Handler(GameObj *obj, u16 msg, void *data) {
    ObjGenVars *gen = F5_PTR_GET(obj->data, ObjGenVars);

    switch (msg) {
    case MSG_CREATE: {
        ObjGenActor *a = (ObjGenActor *)data;
        F5_PTR_SET(gen->l3dParam, ObjGenActor, a);
        gen->body.pos.x = a->pos.x;
        gen->body.pos.y = a->pos.y;
        gen->body.pos.z = a->pos.z;
        gen->body.fwd.x = gen->body.fwd.y = gen->body.fwd.z = 0.0f;
        gen->body.vel.x = gen->body.vel.y = gen->body.vel.z = 0.0f;
        F5_PTR_SET(obj->frame, void, &gen->body.pos);
        actor_list_add(g_ObjListIds[10], obj);
        gen->unseen = 0;
        gen->timer = 0.0f;
        break;
    }
    case MSG_DESTROY:
        F5_PTR_GET(gen->l3dParam, ObjGenActor)->objId = 0xFFFF;
        if (F5_PTR_GET(gen->l3dParam, ObjGenActor)->killed < F5_PTR_GET(gen->l3dParam, ObjGenActor)->maxTotal || F5_PTR_GET(gen->l3dParam, ObjGenActor)->maxTotal <= 0) {
            Map_AllocNode(F5_PTR_GET(gen->l3dParam, ObjGenActor), &F5_PTR_GET(gen->l3dParam, ObjGenActor)->pos);
        }
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        if (F5_PTR_GET(gen->l3dParam, ObjGenActor)->validateFlag != 0) {
            if (g_ScriptFlags[F5_PTR_GET(gen->l3dParam, ObjGenActor)->validateFlag - 1] == 0) {
                return 1;
            }
        }
        if (F5_PTR_GET(gen->l3dParam, ObjGenActor)->validateCounter != 0) {
            if (g_GameCounters[F5_PTR_GET(gen->l3dParam, ObjGenActor)->validateCounter - 1] < F5_PTR_GET(gen->l3dParam, ObjGenActor)->counterMin) {
                return 1;
            }
        }
        if (F5_PTR_GET(gen->l3dParam, ObjGenActor)->killed >= F5_PTR_GET(gen->l3dParam, ObjGenActor)->maxTotal && F5_PTR_GET(gen->l3dParam, ObjGenActor)->maxTotal > 0) {
            actor_destroy(obj->id);
            return 1;
        }
        if (F5_PTR_GET(gen->l3dParam, ObjGenActor)->alive < F5_PTR_GET(gen->l3dParam, ObjGenActor)->maxAlive &&
            (F5_PTR_GET(gen->l3dParam, ObjGenActor)->alive + F5_PTR_GET(gen->l3dParam, ObjGenActor)->killed < F5_PTR_GET(gen->l3dParam, ObjGenActor)->maxTotal || F5_PTR_GET(gen->l3dParam, ObjGenActor)->maxTotal <= 0)) {
            if (gen->timer <= 0.0f) {
                char name[256];
                SpawnAltParams nm;
                char *targets = F5_PTR(char, (u32)F5_PTR_GET(gen->l3dParam, ObjGenActor)->targetsOfs + F5_PTR_ADDR(F5_PTR_GET(gen->l3dParam, ObjGenActor)));
                ObjGenActor *appear;

                if (F5_PTR_GET(gen->l3dParam, ObjGenActor)->randomChoice != 0) {
                    Ai_GetRandomChoice(targets, name);
                } else {
                    F5_PTR_GET(gen->l3dParam, ObjGenActor)->choice = Ai_GetChoice(targets, F5_PTR_GET(gen->l3dParam, ObjGenActor)->choice, name);
                }
                appear = Actor_Find(name);
                switch (appear->category) {
                case ACTORCAT_PATH:
                    F5_PTR_SET(nm.appearObj, ObjGenActor, appear);
                    F5_PTR_SET(nm.appearPos, Vec3f, &appear->pos);
                    break;
                case ACTORCAT_SPHERE:
                    F5_PTR_SET(nm.appearObj, ObjGenActor, appear);
                    F5_PTR_SET(nm.appearPos, Vec3f, &appear->pos);
                    break;
                case ACTORCAT_BOX:
                    F5_PTR_SET(nm.appearObj, ObjGenActor, appear);
                    F5_PTR_SET(nm.appearPos, Vec3f, &appear->pos);
                    break;
                default:
                    F5_PTR_SET(nm.appearObj, ObjGenActor, NULL);
                    break;
                }
                if (F5_PTR_GET(nm.appearObj, ObjGenActor) != NULL && Ai_IsVisible(F5_PTR_GET(nm.appearPos, Vec3f), 2.0f) == 0) {
                    F5_PTR_SET(nm.name, char, name);
                    F5_PTR_SET(nm.l3dCloneParam, void, Actor_Find(F5_PTR(char, (u32)F5_PTR_GET(gen->l3dParam, ObjGenActor)->cloneOfs + F5_PTR_ADDR(F5_PTR_GET(gen->l3dParam, ObjGenActor)))));
                    F5_PTR_SET(nm.killed, s32, &F5_PTR_GET(gen->l3dParam, ObjGenActor)->killed);
                    F5_PTR_SET(nm.alive, s32, &F5_PTR_GET(gen->l3dParam, ObjGenActor)->alive);
                    F5_PTR_GET(gen->l3dParam, ObjGenActor)->alive++;
                    Actor_SpawnAlt(&nm);
                    gen->timer = F5_PTR_GET(gen->l3dParam, ObjGenActor)->interval;
                }
            } else {
                gen->timer -= dt;
            }
        }
        if (level_obj_in_despawn_range(&gen->body.pos) != 0) {
            gen->unseen = 0;
        } else {
            gen->unseen++;
            if (gen->unseen > 20) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        break;
    }
    case MSG_FORWARD_HIT:
        Ai_ForwardHit(obj, data);
        break;
    default:
        return 1;
    }
    return 1;
}
