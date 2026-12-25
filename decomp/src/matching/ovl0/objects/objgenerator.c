/* @rodata_f32 0x40000000=ovl0_D_800999d0 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800de8d0;

typedef struct {
    Vec3_800de8d0 pos;
    Vec3_800de8d0 fwd;
    Vec3_800de8d0 up;
    Vec3_800de8d0 vel;
} ObjBody_800de8d0;

typedef struct {
    u8 pad0[2];
    u8 category;
    u8 pad3[3];
    u16 objId;
    u8 pad8[8];
    Vec3_800de8d0 pos;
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
} ObjGenActor_800de8d0;

typedef struct {
    ObjGenActor_800de8d0 *l3dParam;
    ObjBody_800de8d0 body;
    f32 timer;
    s32 unseen;
} ObjGenVars_800de8d0;

typedef struct {
    u8 pad0[4];
    ObjGenVars_800de8d0 *data;
    void *frame;
    u8 padC[0xA];
    u16 id;
} GameObj_800de8d0;

typedef struct {
    char *name;
    ObjGenActor_800de8d0 *appearObj;
    Vec3_800de8d0 *appearPos;
    void *l3dCloneParam;
    s32 *killed;
    s32 *alive;
} SpawnAltParams_800de8d0;

extern s32 actor_list_add(u16, GameObj_800de8d0 *);
extern s32 actor_destroy(u16);
extern void Map_AllocNode(void *, Vec3_800de8d0 *);
extern ObjGenActor_800de8d0 *Actor_Find(void *);
extern s32 level_obj_in_despawn_range(Vec3_800de8d0 *);
extern s32 Actor_SpawnAlt(SpawnAltParams_800de8d0 *);
extern s32 Ai_ForwardHit(GameObj_800de8d0 *, void *);
extern u8 Ai_IsVisible(Vec3_800de8d0 *, f32);
extern s32 Ai_GetChoice(void *, s32, char *);
extern s32 Ai_GetRandomChoice(void *, char *);
extern s32 g_GameCounters[];
extern u8 g_ScriptFlags[];
extern u16 g_ObjListIds[];

s32 ObjGen_Handler(GameObj_800de8d0 *obj, u16 msg, void *data) {
    ObjGenVars_800de8d0 *gen = obj->data;

    switch (msg) {
    case 1: {
        ObjGenActor_800de8d0 *a = (ObjGenActor_800de8d0 *)data;
        gen->l3dParam = a;
        gen->body.pos.x = a->pos.x;
        gen->body.pos.y = a->pos.y;
        gen->body.pos.z = a->pos.z;
        gen->body.fwd.x = gen->body.fwd.y = gen->body.fwd.z = 0.0f;
        gen->body.vel.x = gen->body.vel.y = gen->body.vel.z = 0.0f;
        obj->frame = &gen->body.pos;
        actor_list_add(g_ObjListIds[10], obj);
        gen->unseen = 0;
        gen->timer = 0.0f;
        break;
    }
    case 2:
        gen->l3dParam->objId = 0xFFFF;
        if (gen->l3dParam->killed < gen->l3dParam->maxTotal || gen->l3dParam->maxTotal <= 0) {
            Map_AllocNode(gen->l3dParam, &gen->l3dParam->pos);
        }
        break;
    case 3: {
        f32 dt = *(f32 *)data;
        if (gen->l3dParam->validateFlag != 0) {
            if (g_ScriptFlags[gen->l3dParam->validateFlag - 1] == 0) {
                return 1;
            }
        }
        if (gen->l3dParam->validateCounter != 0) {
            if (g_GameCounters[gen->l3dParam->validateCounter - 1] < gen->l3dParam->counterMin) {
                return 1;
            }
        }
        if (gen->l3dParam->killed >= gen->l3dParam->maxTotal && gen->l3dParam->maxTotal > 0) {
            actor_destroy(obj->id);
            return 1;
        }
        if (gen->l3dParam->alive < gen->l3dParam->maxAlive &&
            (gen->l3dParam->alive + gen->l3dParam->killed < gen->l3dParam->maxTotal || gen->l3dParam->maxTotal <= 0)) {
            if (gen->timer <= 0.0f) {
                char name[256];
                SpawnAltParams_800de8d0 nm;
                char *targets = (char *)((u32)gen->l3dParam->targetsOfs + (u32)gen->l3dParam);
                ObjGenActor_800de8d0 *appear;

                if (gen->l3dParam->randomChoice != 0) {
                    Ai_GetRandomChoice(targets, name);
                } else {
                    gen->l3dParam->choice = Ai_GetChoice(targets, gen->l3dParam->choice, name);
                }
                appear = Actor_Find(name);
                switch (appear->category) {
                case 3:
                    nm.appearObj = appear;
                    nm.appearPos = &appear->pos;
                    break;
                case 7:
                    nm.appearObj = appear;
                    nm.appearPos = &appear->pos;
                    break;
                case 6:
                    nm.appearObj = appear;
                    nm.appearPos = &appear->pos;
                    break;
                default:
                    nm.appearObj = NULL;
                    break;
                }
                if (nm.appearObj != NULL && Ai_IsVisible(nm.appearPos, 2.0f) == 0) {
                    nm.name = name;
                    nm.l3dCloneParam = Actor_Find((char *)((u32)gen->l3dParam->cloneOfs + (u32)gen->l3dParam));
                    nm.killed = &gen->l3dParam->killed;
                    nm.alive = &gen->l3dParam->alive;
                    gen->l3dParam->alive++;
                    Actor_SpawnAlt(&nm);
                    gen->timer = gen->l3dParam->interval;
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
    case 7:
        Ai_ForwardHit(obj, data);
        break;
    default:
        return 1;
    }
    return 1;
}
