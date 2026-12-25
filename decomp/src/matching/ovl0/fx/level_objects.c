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
    F5_FPTR_CELL(LevelVoidFn) f0;
    F5_FPTR_CELL(LevelVoidFn) f4;
    F5_FPTR_CELL(LevelVoidFn) f8;
    F5_FPTR_CELL(LevelUpdateFn) fc;
} LevelFuncs;
typedef struct { u16 f0; u16 f2; s16 f4; u16 f6; s32 f8; u8 pad[4]; } MsgDmg;
typedef struct { u16 f0; s16 f2; s32 f4; } MsgHealth;
typedef struct {
    u16 f0;
    u8 pad2[4];
    u16 f6;
    u8 pad8[0x64];
    s32 f6C[1];
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 f84;
} ObjRef;
typedef struct { u8 pad[6]; u16 f6; } ObjBase;
typedef struct { u8 pad[0x4C]; f32 f4C; f32 f50; u8 pad2[0xBE]; u8 f112; } AiActor;
typedef struct { u8 pad[0x10]; F5_PTR_CELL(AiActor) f10; u8 pad14[2]; u16 f16; } ObjWrap;
typedef struct { u8 pad[5]; u8 bonusBits; u8 objectiveBits; } MissionGameState;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct { s32 f0; f32 f4; s32 f8; f32 fC; s8 f10; u8 pad[7]; s8 f18; u8 pad2[7]; } Msg20;
typedef struct { u8 pad[2]; u8 f2; u8 pad3[3]; u16 f6; u8 pad8[0x64]; s32 f6C[4]; } ActorHealthRef;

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
    F5_FPTR_GET(g_LevelFuncs[g_CurrentLevelId].f0, LevelVoidFn)();
}

void Level_CallStart(void) {
    F5_FPTR_GET(g_LevelFuncs[g_CurrentLevelId].f4, LevelVoidFn)();
}

void Level_CallEnd(void) {
    F5_FPTR_GET(g_LevelFuncs[g_CurrentLevelId].f8, LevelVoidFn)();
}

void Level_CallUpdate(f32 arg0) {
    F5_FPTR_GET(g_LevelFuncs[g_CurrentLevelId].fc, LevelUpdateFn)(arg0);
}

s32 Script_DamageActor(const char *arg0, s32 arg1) {
    s32 res = 0;
    ObjBase *obj = Actor_Find(arg0);
    if (obj != NULL) {
        if (obj->f6 != 0xFFFF) {
            MsgDmg dmg;
            ObjWrap *w;
            dmg.f4 = 7;
            dmg.f0 = 0xFFFF;
            dmg.f2 = 0xFFFF;
            dmg.f6 = (arg1 <= 0xFFFF) ? (u16)arg1 : 0xFFFF;
            dmg.f8 = 0;
            actor_send_msg(obj->f6, 5, &dmg);
            w = Obj_Get(obj->f6);
            if (F5_PTR_GET(w->f10, AiActor) != NULL) {
                res = ai_get_hp(F5_PTR_GET(Obj_Get(obj->f6)->f10, AiActor));
            } else {
                MsgHealth h;
                h.f0 = 0xFFFF;
                h.f2 = -1;
                actor_send_msg(w->f16, 0xB, &h);
                if (h.f2 != -1) {
                    res = h.f4;
                } else {
                    res = *(s32 *)((u8 *)obj + g_Difficulty * 4 + 0x6C);
                }
            }
        } else {
            ObjRef *a = F5_PTR(ObjRef, F5_PTR_ADDR(obj) | ((F5_PTR_ADDR(obj) << 1) & 1U));
            *(s32 *)((u8 *)a + g_Difficulty * 4 + 0x6C) -= arg1;
            res = *(s32 *)((u8 *)a + g_Difficulty * 4 + 0x6C);
            if (a->f0 == 0x14) {
                Actor_ApplyFlags(a->f78, a->f7C, a->f70, a->f74, a->f80, a->f84);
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

s32 Script_SetFlag(s32 arg0, u8 arg1) {
    if (arg0 != 0) {
        s32 old = g_ScriptFlags[arg0 - 1];
        g_ScriptFlags[arg0 - 1] = arg1;
        return old;
    }
    return 1;
}

void Script_SetFlags(u8 *arg0, s8 arg1) {
    while (*arg0 != 0) {
        g_ScriptFlags[*arg0++ - 1] = arg1;
    }
}

s32 Script_GetFlag(s32 arg0) {
    if (arg0 != 0) {
        return g_ScriptFlags[arg0 - 1];
    }
    return 1;
}

s32 Script_SetCounter(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        s32 old = g_GameCounters[arg0 - 1];
        g_GameCounters[arg0 - 1] = arg1;
        return old;
    }
    return 0;
}

s32 Script_AddCounter(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        g_GameCounters[arg0 - 1] += arg1;
        return g_GameCounters[arg0 - 1];
    }
    return 0;
}

s32 Script_GetCounter(s32 arg0) {
    if (arg0 != 0) {
        return g_GameCounters[arg0 - 1];
    }
    return 0;
}

s32 Script_SetByte7041c0(s32 arg0, u8 arg1) {
    s32 old = g_ScriptBytes[arg0];
    g_ScriptBytes[arg0] = arg1;
    return old;
}

void Script_SetObjectiveBit(s32 arg0, s32 arg1) {

    if (arg1 >= 1 && arg1 <= 8) {
        MissionGameState *p = &g_GameState;
        if (arg0 != 0) {
            p->objectiveBits |= 1 << (arg1 - 1);
        } else {
            p->objectiveBits &= ~(1 << (arg1 - 1));
        }
    }
}

void Script_SetBonusBit(s32 arg0) {

    u32 bit = arg0 - 1;
    if (bit < 8U) {
        g_GameState.bonusBits |= (1 << bit);
    }
}

f32 Script_GetTimer(s32 arg0) {
    return g_LevelTimers[arg0];
}

f32 Script_SetTimer(s32 arg0, f32 arg1) {
    f32 old = g_LevelTimers[arg0];
    g_LevelTimers[arg0] = arg1;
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

void Script_SetByte7041de(s32 arg0) {
    s32 var_a0;

    var_a0 = arg0;
    if (var_a0 < 0) {
        var_a0 = 0;
    }
    if (var_a0 >= 0x100) {
        var_a0 = 0xFF;
    }
    g_ScriptMissionByte = (u8) var_a0;
}

s16 Script_Random(s32 arg0) {
    return Rand_Next() % arg0;
}

s32 Script_AddEvent(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4) {
    return GameEvents_Add(arg0, arg1, arg2, arg3, arg4, 0) & 0xFF;
}

s32 Script_AddDeferredCall(void *arg0, f32 arg1) {
    return GameLoop_AddDeferredCall((s32)F5_PTR_ADDR(arg0), arg1) & 0xFF;
}

void Script_PlayCutscene(const char *arg0) {
    F5_PTR_SET(cut_scene_camera_name, const char, arg0);
    g_LoopEvents |= 0x40;
}

f32 Script_DistanceToActor(void *arg0) {
    ObjBase *p;
    Vec3f *a;
    Vec3f *b;
    Vec3f d;

    p = Actor_Find(arg0);
    if (p != NULL && p->f6 != 0xFFFF) {
        a = Obj_GetFrame(p->f6);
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

void Script_SendToActor(const char *arg0, f32 arg1, s8 arg2, f32 arg3) {
    Msg20 msg;
    ObjBase *obj = Actor_Find(arg0);
    if (obj != NULL && obj->f6 != 0xFFFF) {
        msg.f18 = 5;
        msg.f4 = arg1;
        msg.f8 = 0;
        msg.fC = arg3;
        msg.f10 = arg2;
        actor_send_msg(obj->f6, 9, &msg);
    }
}

s32 Script_ActorFollowPathA(s32 arg0, s32 arg1) {
    f32 var_f2;
    f32 var_f4;
    AiActor *temp_a0;
    ObjBase *temp_v0;
    ObjBase *temp_v0_2;

    temp_v0_2 = Actor_Find(F5_PTR(const void, arg0));
    if (temp_v0_2 != NULL && temp_v0_2->f6 != 0xFFFF) {
        temp_v0 = Actor_Find(F5_PTR(const void, arg1));
        if (temp_v0 != NULL) {
            temp_a0 = F5_PTR_GET(Obj_Get(temp_v0_2->f6)->f10, AiActor);
            if (temp_a0 != NULL) {
                if (temp_a0->f112 == 1) {
                    var_f4 = temp_a0->f4C;
                    var_f2 = temp_a0->f50;
                } else {
                    var_f2 = 0.0f;
                    var_f4 = 0.0f;
                }
                return ai_path_attach_ex(temp_a0, temp_v0, var_f2, 0.0f, 0.0f, 0.0f, var_f4) & 0xFF;
            }
        }
    }
    return 0;
}

s32 Script_ActorFollowPathB(const char *arg0, const char *arg1) {
    ObjBase *a = Actor_Find(arg0);
    if (a != NULL && a->f6 != 0xFFFF) {
        ObjBase *b = Actor_Find(arg1);
        if (b != NULL) {
            AiActor *p = F5_PTR_GET(Obj_Get(a->f6)->f10, AiActor);
            if (p != NULL && p->f112 == 1) {
                f32 t = p->f4C;
                f32 s = p->f50;
                return ai_path_attach_keep_state(p, b, s, 0.0f, 0.0f, 0.0f, t);
            }
        }
    }
    return 0;
}

s32 Script_GetActorHealth(const char *arg0) {
    MsgHealth msg;
    ActorHealthRef *obj = Actor_Find(arg0);
    if (obj != NULL) {
        if (obj->f6 != 0xFFFF) {
            void *ai = F5_PTR_GET(Obj_Get(obj->f6)->f10, AiActor);
            if (ai != NULL) {
                return ai_get_hp(ai);
            }
            msg.f0 = 0xFFFF;
            msg.f2 = -1;
            actor_send_msg(obj->f6, 0xB, &msg);
            if (msg.f2 != -1) {
                return msg.f4;
            }
            return 0x7FFFFFFF;
        }
        if (obj->f2 == 0) {
            return *(s32 *)((u8 *)obj + g_Difficulty * 4 + 0x6C);
        }
    }
    return 0x7FFFFFFF;
}

f32 Script_GetActorAiValue(s32 arg0) {
    ObjBase *p = Actor_Find(F5_PTR(const void, arg0));
    if (p != NULL && p->f6 != 0xFFFF) {
        void *ai = F5_PTR_GET(Obj_Get(p->f6)->f10, AiActor);
        if (ai != NULL) {
            return ai_get_hp_percent(ai);
        }
    }
    return 100.0f;
}

void Script_SetActorMode(const char *arg0, s32 arg1) {
    Msg20 msg;
    ObjBase *obj = Actor_Find(arg0);
    if (obj != NULL && obj->f6 != 0xFFFF && arg1 >= 0 && arg1 < 3) {
        msg.f18 = 8;
        msg.f0 = arg1;
        actor_send_msg(obj->f6, 9, &msg);
    }
}

void Script_SetVar70406c(f32 arg0) {
    g_ScriptValue = arg0;
}

void Script_Say(s32 arg0) {
    Speech_Queue(arg0, 0x73, 0.0f, 0x43);
}

void Script_SayDelayed(s32 arg0, f32 arg1) {
    Speech_Queue(arg0, 0x73, arg1, 0x43);
}

void Script_StopSpeech(void) {
    speech_fade_out_and_lock();
}

void Script_QueueBoxSong(const char *arg0, s32 arg1) {
    SongMgr_QueueBoxSong(arg0, arg1);
}

void Script_ForceBoxSong(const char *arg0, s32 arg1) {
    SongMgr_ForceBoxSong(arg0, arg1);
}

void Script_PlayJingle(s32 arg0) {
    SongMgr_PlayJingle(arg0);
}
