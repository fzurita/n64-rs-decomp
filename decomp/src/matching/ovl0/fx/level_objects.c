/* Merged Pure-C TU: ovl0/fx/level_objects (44 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"

typedef void (*LevelVoidFn)(void);
typedef void (*LevelUpdateFn)(f32);
typedef struct {
    F5_FPTR_CELL(LevelVoidFn) fn;
    u8 pad[0x0C];
} FnEntry;
typedef struct {
    F5_FPTR_CELL(LevelVoidFn) init;
    F5_FPTR_CELL(LevelVoidFn) start;
    F5_FPTR_CELL(LevelVoidFn) end;
    F5_FPTR_CELL(LevelUpdateFn) update;
} LevelFuncs;
typedef struct { u16 sourceId; u16 targetId; s16 shotType; u16 damage; s32 hitPos; u8 pad[4]; } MsgDmg;
typedef struct { u16 queryId; s16 type; s32 health; } MsgHealth;
typedef struct {
    u16 baseType;
    u8 pad2[4];
    u16 objId;
    u8 pad8[0x64];
    s32 health[1];
    s32 evt0;
    s32 evt1;
    s32 evt2;
    s32 evt3;
    s32 evt4;
    s32 evt5;
} ObjRef;
typedef struct { u8 pad[6]; u16 objId; u8 pad8[0x64]; s32 health[1]; } ObjBase;
typedef struct { u8 pad[0x4C]; f32 pathStart; f32 pathSpeed; u8 pad2[0xBE]; u8 pathState; } AiActor;
typedef struct { u8 pad[0x10]; F5_PTR_CELL(AiActor) ai; u8 pad14[2]; u16 id; } ObjWrap;
typedef struct { u8 pad[5]; u8 bonusBits; u8 objectiveBits; } MissionGameState;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct { s32 side; f32 speed; s32 reserved; f32 accel; s8 flags; u8 pad[7]; s8 kind; u8 pad2[7]; } Msg20;
typedef struct { u8 pad[2]; u8 noHealth; u8 pad3[3]; u16 objId; u8 pad8[0x64]; s32 health[4]; } ActorHealthRef;

extern s32 g_CurrentLevelId;
extern s32 g_Difficulty;
extern u8 g_ScriptFlags[];
extern s32 g_GameCounters[];
extern u8 g_ScriptBytes[];
extern f32 g_MissionTime;
extern f32 g_MissionTime_ovl0;
extern s32 g_LoopEvents;
extern s32 g_LoopMode;
extern u8 g_FirstAttempt;
extern u8 g_ScriptMissionByte;
extern F5_PTR_CELL(const char) cut_scene_camera_name;
extern f32 g_ScriptValue;
extern LevelFuncs g_LevelFuncs[];
extern f32 g_LevelTimers[];

extern s32 actor_send_msg(u16, u32, void *);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern s32 ai_get_hp(void *);
extern s32 Player_GetCraftType(s32);
extern void speech_fade_out_and_lock(void);
extern s16 Rand_Next(void);
extern s32 GameEvents_Add(s32, u8, u8, u8, s32, s32);
extern s32 GameLoop_AddDeferredCall(s32, f32);
extern Vec3f *Obj_GetFrame(u16);
extern F5_RET_ABI(u16, s32) Player_GetObjId(s32);
extern Vec3f *Player_GetFrame(s32);
extern s32 ai_path_attach_ex(void *, void *, f32, f32, f32, f32, f32);
extern u8 ai_path_attach_keep_state(void *, void *, f32, f32, f32, f32, f32);
extern f32 ai_get_hp_percent(void *);
extern void SongMgr_QueueBoxSong(const char *, s32);
extern void SongMgr_ForceBoxSong(const char *, s32);
extern void SongMgr_PlayJingle(s32);
extern ObjWrap *Obj_Get(u16);
extern void *Actor_Find(const void *);
extern void Speech_Queue(s32, u8, f32, s16);

extern MissionGameState g_GameState;

void Level_CallInit(void) {
    F5_FPTR_GET(g_LevelFuncs[g_CurrentLevelId].init, LevelVoidFn)();
}

void Level_CallStart(void) {
    F5_FPTR_GET(g_LevelFuncs[g_CurrentLevelId].start, LevelVoidFn)();
}

void Level_CallEnd(void) {
    F5_FPTR_GET(g_LevelFuncs[g_CurrentLevelId].end, LevelVoidFn)();
}

void Level_CallUpdate(f32 dt) {
    F5_FPTR_GET(g_LevelFuncs[g_CurrentLevelId].update, LevelUpdateFn)(dt);
}

s32 Script_DamageActor(const char *actorName, s32 damage) {
    s32 res = 0;
    ObjBase *obj = Actor_Find(actorName);
    if (obj != NULL) {
        if (obj->objId != 0xFFFF) {
            MsgDmg dmg;
            ObjWrap *w;
            dmg.shotType = 7;
            dmg.sourceId = 0xFFFF;
            dmg.targetId = 0xFFFF;
            dmg.damage = (damage <= 0xFFFF) ? (u16)damage : 0xFFFF;
            dmg.hitPos = 0;
            actor_send_msg(obj->objId, 5, &dmg);
            w = Obj_Get(obj->objId);
            if (F5_PTR_GET(w->ai, AiActor) != NULL) {
                res = ai_get_hp(F5_PTR_GET(Obj_Get(obj->objId)->ai, AiActor));
            } else {
                MsgHealth h;
                h.queryId = 0xFFFF;
                h.type = -1;
                actor_send_msg(w->id, 0xB, &h);
                if (h.type != -1) {
                    res = h.health;
                } else {
                    res = *(obj->health + g_Difficulty);
                }
            }
        } else {
            ObjRef *a = F5_PTR(ObjRef, F5_PTR_ADDR(obj) | ((F5_PTR_ADDR(obj) << 1) & 1U));
            *(a->health + g_Difficulty) -= damage;
            res = *(a->health + g_Difficulty);
            if (a->baseType == 0x14) {
                Actor_ApplyFlags(a->evt2, a->evt3, a->evt0, a->evt1, a->evt4, a->evt5);
            }
        }
    }
    return res;
}

s32 Script_GetLevel(void) {
    return g_CurrentLevelId;
}

s32 Script_GetDifficulty(void) {
    return g_Difficulty;
}

void Script_GetCraftType(void) {
    Player_GetCraftType(0);
}

s32 Script_SetFlag(s32 flagIdx, u8 value) {
    if (flagIdx != 0) {
        s32 old = g_ScriptFlags[flagIdx - 1];
        g_ScriptFlags[flagIdx - 1] = value;
        return old;
    }
    return 1;
}

void Script_SetFlags(u8 *flagList, s8 value) {
    while (*flagList != 0) {
        g_ScriptFlags[*flagList++ - 1] = value;
    }
}

s32 Script_GetFlag(s32 flagIdx) {
    if (flagIdx != 0) {
        return g_ScriptFlags[flagIdx - 1];
    }
    return 1;
}

s32 Script_SetCounter(s32 counterIdx, s32 value) {
    if (counterIdx != 0) {
        s32 old = g_GameCounters[counterIdx - 1];
        g_GameCounters[counterIdx - 1] = value;
        return old;
    }
    return 0;
}

s32 Script_AddCounter(s32 counterIdx, s32 delta) {
    if (counterIdx != 0) {
        g_GameCounters[counterIdx - 1] += delta;
        return g_GameCounters[counterIdx - 1];
    }
    return 0;
}

s32 Script_GetCounter(s32 counterIdx) {
    if (counterIdx != 0) {
        return g_GameCounters[counterIdx - 1];
    }
    return 0;
}

s32 Script_SetByte7041c0(s32 idx, u8 value) {
    s32 old = g_ScriptBytes[idx];
    g_ScriptBytes[idx] = value;
    return old;
}

void Script_SetObjectiveBit(s32 enabled, s32 bitNum) {

    if (bitNum >= 1 && bitNum <= 8) {
        MissionGameState *p = &g_GameState;
        if (enabled != 0) {
            p->objectiveBits |= 1 << (bitNum - 1);
        } else {
            p->objectiveBits &= ~(1 << (bitNum - 1));
        }
    }
}

void Script_SetBonusBit(s32 bitNum) {

    u32 bit = bitNum - 1;
    if (bit < 8U) {
        g_GameState.bonusBits |= (1 << bit);
    }
}

f32 Script_GetTimer(s32 timerIdx) {
    return g_LevelTimers[timerIdx];
}

f32 Script_SetTimer(s32 timerIdx, f32 value) {
    f32 old = g_LevelTimers[timerIdx];
    g_LevelTimers[timerIdx] = value;
    return old;
}

f32 Script_GetMissionTime(void) {
    return g_MissionTime;
}

f32 Script_GetMissionTime2(void) {
    return g_MissionTime_ovl0;
}

void Script_FailMission(void) {
    if (g_LoopMode == 0) {
        g_LoopEvents |= 4;
        speech_fade_out_and_lock();
    }
}

void Script_WinMission(void) {
    if (g_LoopMode == 0) {
        g_LoopEvents |= 8;
        speech_fade_out_and_lock();
    }
}

s32 Script_IsRetry(void) {
    return g_FirstAttempt == 0;
}

void Script_SetByte7041de(s32 value) {
    s32 clamped;

    clamped = value;
    if (clamped < 0) {
        clamped = 0;
    }
    if (clamped >= 0x100) {
        clamped = 0xFF;
    }
    g_ScriptMissionByte = (u8) clamped;
}

s16 Script_Random(s32 modulus) {
    return Rand_Next() % modulus;
}

s32 Script_AddEvent(s32 eventId, u8 flagA, u8 flagB, u8 flagC, s32 param) {
    return GameEvents_Add(eventId, flagA, flagB, flagC, param, 0) & 0xFF;
}

s32 Script_AddDeferredCall(void *callback, f32 delay) {
    return GameLoop_AddDeferredCall((s32)F5_PTR_ADDR(callback), delay) & 0xFF;
}

void Script_PlayCutscene(const char *cameraName) {
    F5_PTR_SET(cut_scene_camera_name, const char, cameraName);
    g_LoopEvents |= 0x40;
}

f32 Script_DistanceToActor(void *actorName) {
    ObjBase *p;
    Vec3f *a;
    Vec3f *b;
    Vec3f d;

    p = Actor_Find(actorName);
    if (p != NULL && p->objId != 0xFFFF) {
        a = Obj_GetFrame(p->objId);
        b = Obj_GetFrame((u16)Player_GetObjId(0));
        d.x = a->x - b->x;
        d.y = a->y - b->y;
        d.z = a->z - b->z;
        return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    }
    return 10000000.0f;
}

f32 Script_GetPlayerHeight(void) {
    return Player_GetFrame(0)->y * 4.0f;
}

void Script_SendToActor(const char *actorName, f32 paramA, s8 paramB, f32 paramC) {
    Msg20 msg;
    ObjBase *obj = Actor_Find(actorName);
    if (obj != NULL && obj->objId != 0xFFFF) {
        msg.kind = 5;
        msg.speed = paramA;
        msg.reserved = 0;
        msg.accel = paramC;
        msg.flags = paramB;
        actor_send_msg(obj->objId, 9, &msg);
    }
}

s32 Script_ActorFollowPathA(s32 actorNameAddr, s32 pathNameAddr) {
    f32 pathSpeed;
    f32 pathStart;
    AiActor *ai;
    ObjBase *pathObj;
    ObjBase *actorObj;

    actorObj = Actor_Find(F5_PTR(const void, actorNameAddr));
    if (actorObj != NULL && actorObj->objId != 0xFFFF) {
        pathObj = Actor_Find(F5_PTR(const void, pathNameAddr));
        if (pathObj != NULL) {
            ai = F5_PTR_GET(Obj_Get(actorObj->objId)->ai, AiActor);
            if (ai != NULL) {
                if (ai->pathState == 1) {
                    pathStart = ai->pathStart;
                    pathSpeed = ai->pathSpeed;
                } else {
                    pathSpeed = 0.0f;
                    pathStart = 0.0f;
                }
                return ai_path_attach_ex(ai, pathObj, pathSpeed, 0.0f, 0.0f, 0.0f, pathStart) & 0xFF;
            }
        }
    }
    return 0;
}

s32 Script_ActorFollowPathB(const char *actorName, const char *pathName) {
    ObjBase *a = Actor_Find(actorName);
    if (a != NULL && a->objId != 0xFFFF) {
        ObjBase *b = Actor_Find(pathName);
        if (b != NULL) {
            AiActor *p = F5_PTR_GET(Obj_Get(a->objId)->ai, AiActor);
            if (p != NULL && p->pathState == 1) {
                f32 t = p->pathStart;
                f32 s = p->pathSpeed;
                return ai_path_attach_keep_state(p, b, s, 0.0f, 0.0f, 0.0f, t);
            }
        }
    }
    return 0;
}

s32 Script_GetActorHealth(const char *actorName) {
    MsgHealth msg;
    ActorHealthRef *obj = Actor_Find(actorName);
    if (obj != NULL) {
        if (obj->objId != 0xFFFF) {
            void *ai = F5_PTR_GET(Obj_Get(obj->objId)->ai, AiActor);
            if (ai != NULL) {
                return ai_get_hp(ai);
            }
            msg.queryId = 0xFFFF;
            msg.type = -1;
            actor_send_msg(obj->objId, 0xB, &msg);
            if (msg.type != -1) {
                return msg.health;
            }
            return 0x7FFFFFFF;
        }
        if (obj->noHealth == 0) {
            return *(obj->health + g_Difficulty);
        }
    }
    return 0x7FFFFFFF;
}

f32 Script_GetActorAiValue(s32 actorNameAddr) {
    ObjBase *p = Actor_Find(F5_PTR(const void, actorNameAddr));
    if (p != NULL && p->objId != 0xFFFF) {
        void *ai = F5_PTR_GET(Obj_Get(p->objId)->ai, AiActor);
        if (ai != NULL) {
            return ai_get_hp_percent(ai);
        }
    }
    return 100.0f;
}

void Script_SetActorMode(const char *actorName, s32 mode) {
    Msg20 msg;
    ObjBase *obj = Actor_Find(actorName);
    if (obj != NULL && obj->objId != 0xFFFF && mode >= 0 && mode < 3) {
        msg.kind = 8;
        msg.side = mode;
        actor_send_msg(obj->objId, 9, &msg);
    }
}

void Script_SetVar70406c(f32 value) {
    g_ScriptValue = value;
}

void Script_Say(s32 speechId) {
    Speech_Queue(speechId, 0x73, 0.0f, 0x43);
}

void Script_SayDelayed(s32 speechId, f32 delay) {
    Speech_Queue(speechId, 0x73, delay, 0x43);
}

void Script_StopSpeech(void) {
    speech_fade_out_and_lock();
}

void Script_QueueBoxSong(const char *songName, s32 param) {
    SongMgr_QueueBoxSong(songName, param);
}

void Script_ForceBoxSong(const char *songName, s32 param) {
    SongMgr_ForceBoxSong(songName, param);
}

void Script_PlayJingle(s32 jingleId) {
    SongMgr_PlayJingle(jingleId);
}
