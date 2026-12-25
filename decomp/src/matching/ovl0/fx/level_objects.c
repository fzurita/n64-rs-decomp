/* Merged Pure-C TU: ovl0/fx/level_objects (44 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"

typedef struct {
    void (*fn)(void);
    u8 pad[0x0C];
} FnEntry;
typedef struct {
    void (*f0)(void);
    void (*f4)(void);
    void (*f8)(void);
    void (*fc)(void);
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
typedef struct { u8 pad[0x10]; void *f10; u8 pad14[2]; u16 f16; } ObjWrap;
typedef struct { u8 pad[6]; u8 f6; } S_1216e0;
typedef struct { u8 pad[5]; u8 f5; } S_801216e0;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    u8 pad0[6];
    u16 idx;
} ObjRef_u29;
typedef struct { s32 f0; f32 f4; s32 f8; f32 fC; s8 f10; u8 pad[7]; s8 f18; u8 pad2[7]; } Msg20;
typedef struct { u8 pad[6]; u16 f6; } ObjRef_u31;
typedef struct { u8 pad[0x4C]; f32 f4C; f32 f50; u8 pad2[0xBE]; u8 f112; } AiActor;
typedef struct { u8 pad[6]; u16 f6; } ObjRef_u33;
typedef struct { u8 pad[0x10]; AiActor *f10; } ObjWrap_u33;
typedef struct { u8 pad[2]; u8 f2; u8 pad3[3]; u16 f6; u8 pad8[0x64]; s32 f6C[4]; } ObjRef_u34;
typedef struct { u8 pad[0x10]; void *f10; } ObjWrap_u34;
typedef struct { s32 f0; u8 pad[0x14]; s8 f18; u8 pad2[7]; } Msg20_u36;
typedef struct { u8 pad[6]; u16 f6; } ObjRef_u36;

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
extern s32 cut_scene_camera_name;
extern f32 g_ScriptValue;

extern void actor_send_msg(u16, s32, void *);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern s32 ai_get_hp(void *);
extern s32 Player_GetCraftType();
extern s32 speech_fade_out_and_lock();
extern s16 Rand_Next(void);
extern s32 GameEvents_Add(s32, u8, u8, u8, s32, s32);
extern s32 GameLoop_AddDeferredCall();
extern Vec3f *Obj_GetFrame(u16);
extern s32 Player_GetObjId(s32);
extern s32 Player_GetFrame();
extern s32 ai_path_attach_ex(void *, void *, f32, f32, f32, f32, f32);
extern u8 ai_path_attach_keep_state(void *, void *, f32, f32, f32, f32, f32);
extern f32 ai_get_hp_percent(s32);
extern s32 SongMgr_QueueBoxSong();
extern s32 SongMgr_ForceBoxSong();
extern s32 SongMgr_PlayJingle();

void Level_CallInit(void) {
    extern FnEntry g_LevelFuncs[];

    g_LevelFuncs[g_CurrentLevelId].fn();
}

void Level_CallStart(void) {
    extern LevelFuncs g_LevelFuncs[];

    g_LevelFuncs[g_CurrentLevelId].f4();
}

void Level_CallEnd(void) {
    extern LevelFuncs g_LevelFuncs[];

    g_LevelFuncs[g_CurrentLevelId].f8();
}

void Level_CallUpdate(void) {
    extern LevelFuncs g_LevelFuncs[];

    g_LevelFuncs[g_CurrentLevelId].fc();
}

s32 Script_DamageActor(const char *arg0, s32 arg1) {
    extern ObjWrap *Obj_Get(u16);
    extern ObjBase *Actor_Find(const char *);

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
            if (w->f10 != NULL) {
                res = ai_get_hp(Obj_Get(obj->f6)->f10);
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
            ObjRef *a = (ObjRef *)((u32)obj | (((u32)obj << 1) & 1U));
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
    extern S_1216e0 g_GameState;

    if (arg1 >= 1 && arg1 <= 8) {
        S_1216e0 *p = &g_GameState;
        if (arg0 != 0) {
            p->f6 |= 1 << (arg1 - 1);
        } else {
            p->f6 &= ~(1 << (arg1 - 1));
        }
    }
}

void Script_SetBonusBit(s32 arg0) {
    extern S_801216e0 g_GameState;

    u32 bit = arg0 - 1;
    if (bit < 8U) {
        g_GameState.f5 |= (1 << bit);
    }
}

f32 Script_GetTimer(s32 arg0) {
    extern s32 g_LevelTimers;

    return *(f32 *) &((&g_LevelTimers)[arg0]);
}

f32 Script_SetTimer(s32 arg0, f32 arg1) {
    extern f32 g_LevelTimers[];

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

s32 Script_AddDeferredCall(void) {
    return GameLoop_AddDeferredCall() & 0xFF;
}

void Script_PlayCutscene(s32 arg0) {
    cut_scene_camera_name = arg0;
    g_LoopEvents |= 0x40;
}

f32 Script_DistanceToActor(void *arg0) {
    extern ObjRef_u29 *Actor_Find(void *);

    ObjRef_u29 *p;
    Vec3f *a;
    Vec3f *b;
    Vec3f d;

    p = Actor_Find(arg0);
    if (p != NULL && p->idx != 0xFFFF) {
        a = Obj_GetFrame(p->idx);
        b = Obj_GetFrame((u16)Player_GetObjId(0));
        d.x = a->x - b->x;
        d.y = a->y - b->y;
        d.z = a->z - b->z;
        return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    }
    return 10000000.0f;
}

f32 Script_GetPlayerHeight(void) {
    return (*(f32 *)((s8 *)(Player_GetFrame(0)) + (4))) * 4.0f;
}

void Script_SendToActor(const char *arg0, f32 arg1, s8 arg2, f32 arg3) {
    extern ObjRef_u31 *Actor_Find(const char *);

    Msg20 msg;
    ObjRef_u31 *obj = Actor_Find(arg0);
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
    extern s32 Obj_Get();
    extern s32 Actor_Find();

    f32 var_f2;
    f32 var_f4;
    void *temp_a0;
    void *temp_v0;
    void *temp_v0_2;

    temp_v0_2 = Actor_Find();
    if (temp_v0_2 != NULL) {
        if ((*(u16 *)((s8 *)(temp_v0_2) + (6))) != 0xFFFF) {
            temp_v0 = Actor_Find(arg1);
            if (temp_v0 != NULL) {
                temp_a0 = (*(s32 **)((s8 *)(Obj_Get((*(u16 *)((s8 *)(temp_v0_2) + (6))))) + (0x10)));
                if (temp_a0 != NULL) {
                    if ((*(u8 *)((s8 *)(temp_a0) + (0x112))) == 1) {
                        var_f4 = (*(f32 *)((s8 *)(temp_a0) + (0x4C)));
                        var_f2 = (*(f32 *)((s8 *)(temp_a0) + (0x50)));
                    } else {
                        var_f2 = 0.0f;
                        var_f4 = 0.0f;
                    }
                    return ai_path_attach_ex(temp_a0, temp_v0, var_f2, 0.0f, 0.0f, 0.0f, var_f4) & 0xFF;
                }
                goto block_8;
            }
        }
        return 0;
    }
block_8:
    return 0;
}

s32 Script_ActorFollowPathB(const char *arg0, const char *arg1) {
    extern ObjRef_u33 *Actor_Find(const char *);
    extern ObjWrap_u33 *Obj_Get(u16);

    ObjRef_u33 *a = Actor_Find(arg0);
    if (a != NULL && a->f6 != 0xFFFF) {
        ObjRef_u33 *b = Actor_Find(arg1);
        if (b != NULL) {
            AiActor *p = Obj_Get(a->f6)->f10;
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
    extern ObjRef_u34 *Actor_Find(const char *);
    extern ObjWrap_u34 *Obj_Get(u16);

    MsgHealth msg;
    ObjRef_u34 *obj = Actor_Find(arg0);
    if (obj != NULL) {
        if (obj->f6 != 0xFFFF) {
            void *ai = Obj_Get(obj->f6)->f10;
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
    extern void *Obj_Get(s32);
    extern void *Actor_Find(s32);

    void *p = Actor_Find(arg0);
    if (p != NULL && *(u16 *)((s8 *)p + 6) != 0xFFFF) {
        s32 x = *(s32 *)((s8 *)Obj_Get(*(u16 *)((s8 *)p + 6)) + 0x10);
        if (x != 0) return ai_get_hp_percent(x);
    }
    return 100.0f;
}

void Script_SetActorMode(const char *arg0, s32 arg1) {
    extern ObjRef_u36 *Actor_Find(const char *);

    Msg20_u36 msg;
    ObjRef_u36 *obj = Actor_Find(arg0);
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
    extern void Speech_Queue(s32, s32, s32, s32);

    Speech_Queue(arg0, 0x73, 0, 0x43);
}

void Script_SayDelayed(s32 arg0, f32 arg1) {
    extern s32 Speech_Queue(s32, s32, f32, s32);

    Speech_Queue(arg0, 0x73, arg1, 0x43);
}

void Script_StopSpeech(void) {
    speech_fade_out_and_lock();
}

void Script_QueueBoxSong(void) {
    SongMgr_QueueBoxSong();
}

void Script_ForceBoxSong(void) {
    SongMgr_ForceBoxSong();
}

void Script_PlayJingle(void) {
    SongMgr_PlayJingle();
}
