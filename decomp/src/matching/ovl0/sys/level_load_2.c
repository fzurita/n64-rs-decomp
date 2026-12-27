/* Merged Pure-C TU: ovl0/sys/level_load_2 (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad[0x20]; f32 boxMinX, boxMaxX, pad28, boxMinZ, boxMaxZ; } WorldHmap;
typedef struct { u8 active; u8 pad[0x291]; s16 cockpitObjId; s32 craftType; u8 pad2[8]; } Player2A0;
typedef struct { u8 pad[0x18]; s32 unlockFlags; } GameInfo;
typedef struct { u8 pad0[0x1A]; u16 fireBtn; u8 pad1C[8]; } CtrlBindings;

extern F5_PTR_CELL(const char) g_CockpitModels[];
extern F5_PTR_CELL(const char) g_CraftNames[];
extern F5_PTR_CELL(void) g_CraftCreateFns[];
extern GameInfo g_GameInfo;
extern s32 g_CurrentLevelId;
extern WorldHmap world_hmap;
extern Vec3 g_LevelCentre;
extern Player2A0 g_Players[];
extern u32 g_MissionStats;
extern f32 g_MissionTime;
extern s32 g_LoopEvents;
extern u8 g_LoopSubState;
extern u8 g_MissionResult;
extern f32 g_LoopTimer;
extern s32 g_LoopFlags;
extern u8 g_CurPlayer;
extern s32 g_LoopMode;
extern CtrlBindings g_CtrlBindings[];
extern u16 g_CtrlKeyLatch_ovl0;

extern s32 sprintf(char *, const char *, ...);
extern s16 actor_create(void *, void *, s32, s32);
extern void hob_model_load(void *, void *, u16, u32);
extern u8 Model_Exists(const char *);
extern s32 Cockpit_Handler(void *, u16, void *);
extern s32 PlayerAtst_Handler(void *, u16, void *);
extern void actor_list_shutdown(void);
extern void actor_pool_shutdown(void);
extern void particles_shutdown(void);
extern void World_Shutdown(void);
extern void level_objects_unload(void);
extern void TexAnim_Shutdown(void);
extern void string_table_free(void);
extern void Subtitles_Shutdown(void);
extern void hob_model_shutdown(void);
extern void weapons_shutdown(void);
extern s32 Actor_ReturnTrue(void);
extern void sound_listener_remove(void);
extern void sound_bank_shutdown(void);
extern void speech_stop_and_lock(void);
extern s32 speech_shutdown(void);
extern void Level_CallEnd(void);
extern void actor_ai_pool_shutdown(void);
extern s32 SongMgr_Shutdown(void);
extern s32 AnimSystem_Shutdown(void);
extern s32 speech_is_idle(void);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void hud_craft_color_set(void *, f32);
extern s32 actor_send_msg(u16, u32, void *);
extern void speech_resume(void);
extern u16 Player_GetObjId(u8);
extern void hud_craft_actor_message(void);
extern void Level_CallStart(void);
extern void SoundBox_ResetAll(void);
extern s32 SongMgr_Restart(void);
extern void SongMgr_FadeOutAll(f32);
extern void sndVolume(s32, s32, s32);

void GameLoop_CreatePlayerCraft(s32 *craftTypes) {
    char buf[0x50];
    f32 id[8];
    s32 i;
    g_LevelCentre.y = 0.0f;
    g_LevelCentre.x = world_hmap.boxMinX + (world_hmap.boxMaxX - world_hmap.boxMinX) * 0.5f;
    g_LevelCentre.z = world_hmap.boxMinZ + (world_hmap.boxMaxZ - world_hmap.boxMinZ) * 0.5f;
    if (g_CurrentLevelId == 0x14) {
        g_Players[0].craftType = 0;
        sprintf(buf, "imp_stuff/atst_hi");
        hob_model_load(buf, 0, 0, 0);
        id[0] = 0.0f;
        actor_create((void *)&PlayerAtst_Handler, id, 2, 0x64);
        sprintf(buf, "pl_crafts/%s", F5_PTR_GET(g_CockpitModels[0], const char));
        hob_model_load(buf, 0, 0, 0);
        g_Players[0].cockpitObjId = actor_create((void *)&Cockpit_Handler, id, 4, 0x64);
        return;
    }
    for (i = 0; i < 1; i++) {
        Player2A0 *p = &g_Players[i];
        if (p->active != 0) {
            p->craftType = craftTypes[i];
            if (!Model_Exists(F5_PTR_GET(g_CraftNames[p->craftType], const char))) {
                sprintf(buf, "%s/%s", (p->craftType != 6) ? "pl_crafts" : "imp_stuff", F5_PTR_GET(g_CraftNames[p->craftType], const char));
                if (p->craftType == 3 && (g_GameInfo.unlockFlags & 2)) {
                    __builtin_memcpy(buf, "pl_crafts/rmobil", 17);
                }
                hob_model_load(buf, 0, 1, 0x10000);
            }
            id[0] = (f32)i;
            actor_create(F5_PTR_GET(g_CraftCreateFns[p->craftType], void), id, 4, 0x64);
            if (!Model_Exists(F5_PTR_GET(g_CockpitModels[p->craftType], const char))) {
                sprintf(buf, "pl_crafts/%s", F5_PTR_GET(g_CockpitModels[p->craftType], const char));
                hob_model_load(buf, 0, 1, 0x10000);
            }
            p->cockpitObjId = actor_create((void *)&Cockpit_Handler, id, 4, 0x64);
        }
    }
}

void level_unload_cleanup(void) {
    if ((g_MissionStats = (u32)g_MissionTime) >= 0x1735U) {
        g_MissionStats = 0x1734;
    }
    SongMgr_FadeOutAll(0.8f);
    speech_stop_and_lock();
    speech_shutdown();
    Subtitles_Shutdown();
    weapons_shutdown();
    Actor_ReturnTrue();
    string_table_free();
    actor_pool_shutdown();
    particles_shutdown();
    sound_listener_remove();
    sound_bank_shutdown();
    TexAnim_Shutdown();
    hob_model_shutdown();
    actor_list_shutdown();
    level_objects_unload();
    World_Shutdown();
    SongMgr_Shutdown();
    AnimSystem_Shutdown();
    Level_CallEnd();
    actor_ai_pool_shutdown();
}

void GameLoop_ModeEndingLose(f32 dt) {
    if ((g_LoopSubState == 0) && (speech_is_idle() != 0)) {
        g_MissionResult = 2;
        g_LoopEvents |= 1;
        g_LoopSubState += 1;
    }
}

void GameLoop_ModeEndingWin(f32 dt) {
    if ((g_LoopSubState == 0) && (speech_is_idle() != 0)) {
        g_MissionResult = 1;
        g_LoopEvents |= 1;
        g_LoopSubState += 1;
    }
}

void GameLoop_ModeNop(f32 dt) {

}

void GameLoop_ModeQuitFade(f32 dt) {
    u8 fadeColor[4];

    mem_fill_byte_fast(fadeColor, 0, 4);
    fadeColor[3] = 0xFF;
    if (g_LoopTimer > 0.5f) {
        if ((g_LoopTimer - dt) <= 0.5f) {
            hud_craft_color_set(fadeColor, 2.0f);
        }
    }
    g_LoopTimer -= dt;
    if (g_LoopTimer < 0.0f) {
        g_LoopFlags |= 0x40;
    }
}

void GameLoop_ModeDeath(f32 dt) {
    g_LoopTimer += dt;
    if (g_LoopSubState == 0) {
        if (g_LoopTimer > 7.0f) { g_LoopSubState = 1; return; }
    }
    if (g_LoopSubState == 1) {
        actor_send_msg(Player_GetObjId(g_CurPlayer), 0xC, 0);
        g_LoopTimer = 0.0f;
        g_LoopSubState = 2;
    } else if (g_LoopSubState == 2) {
        if (g_LoopTimer >= 1.0f) {
            hud_craft_actor_message(); Level_CallStart(); SongMgr_Restart();
            SoundBox_ResetAll(); speech_stop_and_lock(); speech_resume(); g_LoopMode = 0;
        }
    }
}

s32 GameLoop_OnQuitFade(void) {
    u16 *latch;
    CtrlBindings *bindings;
    s32 i;
    u16 mask;

    i = 0;
    latch = &g_CtrlKeyLatch_ovl0;
    bindings = g_CtrlBindings;
    do {
        mask = bindings->fireBtn;
        bindings += 1;
        i += 1;
        *latch = (u16)(*latch & ~mask);
        latch += 1;
    } while (i <= 0);
    if (g_LoopMode != 6) {
        g_LoopMode = 6;
        sndVolume(0, 0x3E8, 0xFF);
        g_LoopTimer = 1.1f;
    }
    return 1;
}

s32 GameLoop_OnEvent8(void) {
    if (g_LoopMode == 1) {
        SongMgr_FadeOutAll(0.75f);
        g_LoopSubState += 1;
    }
    return 1;
}
