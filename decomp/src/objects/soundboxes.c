/* Merged Pure-C TU: ovl0/objects/soundboxes (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjFrame;
typedef struct {
    u8 pad0[4];
    u16 index;
    u8 pad6[0x22];
    f32 sizeX;
    f32 sizeY;
    f32 sizeZ;
    u8 pad34[8];
    s32 enterMusic;
    s32 choice1;
    s32 fallback;
    s32 leaveMusic;
    f32 innerScale;
    f32 enterFadeIn;
    f32 enterFadeOut;
    f32 leaveFadeIn;
    f32 leaveFadeOut;
    f32 enterDelay;
    s32 loops;
    s32 maxLoops;
    s32 leaveCountdown;
    f32 cooldown;
    s32 interruptLoops;
    f32 choiceDelay;
    u8 pad7C[0x18];
    s32 condFlag;
    s32 condFlagValue;
    s32 condCounter;
    s32 condCounterValue;
} SoundBoxActor;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(SoundBoxActor) actor;
    Vec3f pos;
    u8 pad14[0x24];
    f32 innerLeft;
    f32 innerBottom;
    f32 innerRight;
    f32 innerTop;
    f32 timer;
    u8 timerActive;
    u8 inside;
    u8 hasInner;
} SoundBoxVars;
typedef struct {
    f32 enterDelay;
    f32 choiceDelay;
    s32 loops;
    s32 maxLoops;
    s32 unused10_0;
    s32 unused10_1;
    s32 unused10_2;
    s32 unused10_3;
    u16 enterSong;
    u16 fallbackSong;
    u16 choiceSong;
    u16 songFlag26;
    u16 fadeIn;
    u16 fadeOut;
    u16 boxId;
    u8 pushCurrent;
    u8 stopOld;
    u8 enterFlag;
    u8 interruptLoops;
    u8 startMuted;
    u8 condFlag;
    u8 condFlagValue;
    u8 condCounter;
    s32 condCounterValue;
} SoundBoxSongParams;
typedef struct {
    s32 a, b;
} ObjListIter;
typedef struct {
    u8 pad0[0x10];
    f32 posX;
    u8 pad14[4];
    f32 posZ;
    u8 pad1C[0xC];
    f32 scaleX;
    u8 pad2C[4];
    f32 scaleZ;
} SoundBoxArea;
typedef struct {
    u8 pad0[0x34];
    F5_PTR_CELL(F5Ptr32) areas;
} LevelActors;
typedef struct {
    u16 cat;
    u16 actor;
} ActorLink;
typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C[0x68];
    s32 flagIdx;
    s32 flagVal;
    s32 cntIdx;
    s32 cntVal;
    u8 pad94[0x10];
    s32 linkCount;
    s32 linkOffset;
} SoundBoxDef;
typedef struct {
    s32 state;
    F5_PTR_CELL(SoundBoxDef) def;
    f32 x;
    f32 y;
    f32 z;
    u8 pad14[0x24];
    f32 innerLeft;
    f32 innerBottom;
    f32 innerRight;
    f32 innerTop;
    s32 timerBits;
    s8 timerActive;
    s8 inside;
    s8 hasInner;
    u8 pad4F;
} SoundBoxInst;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(SoundBoxInst) vars;
    F5_PTR_CELL(void) frame;
    u8 padC[0xA];
    u16 id;
} SoundBoxObj;

extern u16 g_ObjListIds[];
extern F5_PTR_CELL(LevelActors) g_TrigGrid;
extern s32 g_GameCounters[];
extern u8 g_ScriptFlags[];
extern u16 g_ObjListSoundBoxes;

extern u16 actor_list_iter_begin(u16, ObjListIter *);
extern ObjFrame *Obj_GetFrame(u16);
extern u8 SongMgr_EnterBox(SoundBoxSongParams *);
extern F5_RET_ABI(u16, s32) actor_list_add(u16, void *);
extern void actor_destroy(u16);
extern s32 actor_send_msg(u16, u32, void *);

u8 SoundBox_UpdateTrigger(SoundBoxVars *boxVars, f32 dt) {
    ObjListIter iter;
    Vec3f maxPt;
    Vec3f nextPos;
    SoundBoxSongParams req;
    Vec3f minPt;
    u8 ret = 0;
    u16 id;
    Vec3f *pos;

    if (boxVars->timerActive != 0) {
        boxVars->timer += dt;
        if (boxVars->timer >= F5_PTR_GET(boxVars->actor, SoundBoxActor)->cooldown) {
            boxVars->timer = 0.0f;
            boxVars->timerActive = 0;
        } else {
            return 0;
        }
    }

    pos = &boxVars->pos;
    maxPt.x = pos->x + F5_PTR_GET(boxVars->actor, SoundBoxActor)->sizeX;
    maxPt.z = pos->z + F5_PTR_GET(boxVars->actor, SoundBoxActor)->sizeZ;
    id = actor_list_iter_begin(g_ObjListIds[1], &iter);
    if (id != 0xFFFF) {
        ObjFrame *body = Obj_GetFrame(id);
        nextPos.x = body->pos.x + body->vel.x * dt;
        nextPos.y = body->pos.y + body->vel.y * dt;
        nextPos.z = body->pos.z + body->vel.z * dt;
        if (body->pos.x < pos->x || body->pos.x > maxPt.x || body->pos.z < pos->z || body->pos.z > maxPt.z) {
            if (boxVars->inside == 1) {
                SoundBoxActor *a;
                boxVars->inside = 0;
                if (F5_PTR_GET(boxVars->actor, SoundBoxActor)->cooldown != 0.0f) {
                    boxVars->timerActive = 1;
                    boxVars->timer = 0.0f;
                }
                a = F5_PTR_GET(boxVars->actor, SoundBoxActor);
                req.enterSong = a->leaveMusic;
                req.choiceSong = a->choice1;
                req.songFlag26 = 1;
                req.fallbackSong = a->fallback;
                req.fadeIn = (u16)(a->leaveFadeIn * 1000.0f);
                req.fadeOut = (u16)(a->leaveFadeOut * 1000.0f);
                req.enterDelay = 0.0f;
                req.loops = 1;
                req.maxLoops = 1;
                req.interruptLoops = 0;
                req.startMuted = 0;
                req.stopOld = 0;
                req.pushCurrent = 0;
                req.boxId = a->index;
                req.unused10_0 = 0x7FFFFFFF;
                req.unused10_1 = 0x7FFFFFFF;
                req.unused10_2 = 0x7FFFFFFF;
                req.unused10_3 = 0x7FFFFFFF;
                req.choiceDelay = a->choiceDelay;
                req.condFlag = a->condFlag;
                req.condFlagValue = a->condFlagValue;
                req.condCounter = a->condCounter;
                req.condCounterValue = a->condCounterValue;
                req.enterFlag = 0;
                if (F5_PTR_GET(boxVars->actor, SoundBoxActor)->leaveCountdown != 0) {
                    if (--F5_PTR_GET(boxVars->actor, SoundBoxActor)->leaveCountdown == 0) {
                        ret = 1;
                        req.stopOld = 1;
                    }
                }
                if (SongMgr_EnterBox(&req) == 1) {
                    ret = 1;
                }
            }
        } else {
            if (boxVars->hasInner == 0) {
                f32 s = F5_PTR_GET(boxVars->actor, SoundBoxActor)->innerScale;
                minPt.x = pos->x + (F5_PTR_GET(boxVars->actor, SoundBoxActor)->sizeX - F5_PTR_GET(boxVars->actor, SoundBoxActor)->sizeX * s) * 0.5f;
                minPt.z = pos->z + (F5_PTR_GET(boxVars->actor, SoundBoxActor)->sizeX - F5_PTR_GET(boxVars->actor, SoundBoxActor)->sizeX * s) * 0.5f;
                maxPt.x = pos->x + F5_PTR_GET(boxVars->actor, SoundBoxActor)->sizeX * s;
                maxPt.z = pos->z + F5_PTR_GET(boxVars->actor, SoundBoxActor)->sizeZ * s;
            } else {
                minPt.x = boxVars->innerLeft;
                minPt.z = boxVars->innerBottom;
                maxPt.x = boxVars->innerRight;
                maxPt.z = boxVars->innerTop;
            }
            if (body->pos.x >= minPt.x && body->pos.x <= maxPt.x && body->pos.z >= minPt.z && body->pos.z <= maxPt.z) {
                if (boxVars->inside == 0) {
                    SoundBoxActor *a = F5_PTR_GET(boxVars->actor, SoundBoxActor);
                    boxVars->inside = 1;
                    req.enterSong = a->enterMusic;
                    req.choiceSong = a->choice1;
                    req.songFlag26 = 1;
                    req.fallbackSong = a->fallback;
                    req.fadeIn = (u16)(a->enterFadeIn * 1000.0f);
                    req.fadeOut = (u16)(a->enterFadeOut * 1000.0f);
                    req.enterDelay = a->enterDelay;
                    req.loops = a->loops;
                    req.maxLoops = a->maxLoops;
                    req.interruptLoops = a->interruptLoops;
                    req.startMuted = 0;
                    req.stopOld = 0;
                    req.pushCurrent = 1;
                    req.boxId = a->index;
                    req.choiceDelay = a->choiceDelay;
                    req.condFlag = a->condFlag;
                    req.condFlagValue = a->condFlagValue;
                    req.condCounter = a->condCounter;
                    req.condCounterValue = a->condCounterValue;
                    req.enterFlag = 1;
                    if (SongMgr_EnterBox(&req) == 1) {
                        ret = 1;
                    }
                }
            }
        }
    }
    return ret;
}

s32 SoundBox_Handler(SoundBoxObj *obj, u16 msg, void *param) {
    SoundBoxInst *gen = F5_PTR_GET(obj->vars, SoundBoxInst);

    switch (msg) {
    case MSG_CREATE: {
        SoundBoxDef *def = (SoundBoxDef *)param;
        F5_PTR_SET(obj->frame, void, &gen->x);
        F5_PTR_SET(gen->def, SoundBoxDef, def);
        gen->x = def->x;
        gen->y = def->y;
        gen->z = def->z;
        gen->inside = 0;
        gen->timerBits = 0;
        gen->timerActive = 0;
        gen->state = 0;
        if (F5_PTR_GET(gen->def, SoundBoxDef)->linkCount != 0) {
            ActorLink *ref = F5_PTR(ActorLink, (u32)F5_PTR_GET(gen->def, SoundBoxDef)->linkOffset + F5_PTR_ADDR(F5_PTR_GET(gen->def, SoundBoxDef)) + 0xA4);
            SoundBoxArea *box = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(g_TrigGrid, LevelActors)->areas, F5Ptr32), ref->actor, SoundBoxArea);
            gen->innerLeft = box->posX;
            gen->innerBottom = box->posZ;
            gen->innerRight = gen->innerLeft + box->scaleX;
            gen->innerTop = gen->innerBottom + box->scaleZ;
            gen->hasInner = 1;
        } else {
            gen->hasInner = 0;
        }
        actor_list_add(g_ObjListSoundBoxes, obj);
        return 1;
    }
    case MSG_DESTROY:
        break;
    case MSG_UPDATE: {
        SoundBoxDef *def = F5_PTR_GET(gen->def, SoundBoxDef);
        f32 dt = *(f32 *)param;
        if ((def->flagIdx == 0 || g_ScriptFlags[def->flagIdx - 1] == def->flagVal) &&
            (def->cntIdx == 0 || g_GameCounters[def->cntIdx - 1] >= def->cntVal)) {
            if (SoundBox_UpdateTrigger(gen, dt) == 1) {
                actor_destroy(obj->id);
            }
        }
        return 1;
    }
    case MSG_RESET:
        gen->inside = 0;
        gen->timerBits = 0;
        gen->timerActive = 0;
        break;
    default:
        return 1;
    }
    return 1;
}

void SoundBox_ResetAll(void) {
    actor_send_msg(g_ObjListSoundBoxes, 0xC, 0);
}
