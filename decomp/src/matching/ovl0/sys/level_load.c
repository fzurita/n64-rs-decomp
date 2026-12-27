/* Merged Pure-C TU: ovl0/sys/level_load (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    u8 level;
    u8 craft;
    u8 difficulty;
    u8 pad3[9];
    s32 cheatFlags;
    s32 flags;
    u8 demoIndex;
    u8 pad15[3];
    s32 progressFlags;
    u8 pad1C[6];
    s16 field22;
    u8 pad24[0x14];
    s32 completionTime;
    s32 shotsFired;
    s32 hitCount;
    s16 kills;
    s8 techPickups;
    s8 bonusCount;
} GameInfo;
typedef struct {
    u16 pauseMask;
    u16 camToggleMask;
    u16 targetMask;
    u8 pad6[0x14];
    u16 fireMask;
    u8 pad1C[2];
    u16 secondaryMask;
    u16 specialMask;
    u16 auxWeaponMask;
} CtrlBindings;
typedef struct { u8 pad[0x2A0]; } CraftOrientMtx;
typedef struct { u16 flags; s16 mode; u8 pad4[0x70]; F5_PTR_CELL(void) targetMtx; u8 pad78[0x558]; } CameraSlot;
typedef struct { u8 active; u8 pad[0x143]; } ViewportSlot;
typedef struct { s32 completionTime; s32 shotsFired; s32 hitCount; s16 kills; s8 techPickups; s8 bonusCount; } MissionStats;
typedef struct { f32 x, y, z; } Vec3;
typedef s32 (*LoopEventFn)(u8, f32);
typedef struct {
    u8 id;
    u8 pad[3];
    F5_FPTR_CELL(LoopEventFn) fn;
} LoopEvent;
typedef struct {
    u8 pad0[0x28];
    u8 orientMtx;
} CamObj;
typedef struct HalNode HalNode;
struct HalNode {
    F5_PTR_CELL(HalNode) next;
    F5_PTR_CELL(HalNode) prev;
    F5_PTR_CELL(HalNode) parent;
    F5_PTR_CELL(HalNode) children;
    F5_PTR_CELL(void) objects;
    s32 nodeFlags;
    s32 glowFlags;
    f32 local[12];
};
typedef struct {
    F5_PTR_CELL(void) source;
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) next;
    u32 flags;
    F5_PTR_CELL(void) lights;
    s32 numNormals;
    s32 numVerts;
    s32 fogDist;
    F5_PTR_CELL(void) prims;
} HalObject;
typedef struct {
    F5_PTR_CELL(HalNode) root;
    F5_PTR_CELL(void) lights;
    F5_PTR_CELL(void) bitmaps;
    F5_PTR_CELL(void) backBitmaps;
    u8 pad10[0x4C];
} HalView;
typedef struct {
    u8 active;
    u8 pad1[3];
    F5_PTR_CELL(CamObj) camera;
    HalView view;
    F5_PTR_CELL(void) drawList[4];
    s32 clearCount;
    F5_PTR_CELL(void) clearRectsPtr;
    s32 clearRects[8];
    HalNode overlayNode;
    HalObject overlayObj;
    u8 pad114[0x38];
} Viewport;
typedef struct {
    u16 friendAir, player, playerAux, shotsA, shotsB, enemyAir, enemyBuilding, enemyGround, friendBuilding, friendGround, misc, hud;
    u8 pad18[0x1C];
    u16 fxList, triggerList, scriptList, reservedList, soundList, particleList;
} ObjLists;
typedef struct {
    f32 pad[7];
    f32 frameStep;
    f32 sinceLastCall;
} HalFrameTiming;
typedef struct {
    F5_PTR_CELL(HalView) view;
    F5_PTR_CELL(F5Ptr32) drawList[4];
    F5_PTR_CELL(s32) clear;
    Vec3 camPos;
    u8 pad24[0x24];
    F5_PTR_CELL(HalObject) overlay;
} DrawMsgArgs;
typedef struct {
    u8 active;
    u8 pad1[0x277];
    f32 posX;
    f32 posY;
    f32 posZ;
    u8 pad284[0x14];
    s32 fireTimer;
    s32 fireCooldown;
} PlayerState;
typedef struct {
    u16 buttons;
    u16 prevButtons;
    u16 pressed;
} PadState;
typedef struct { s8 lives[4]; u8 result; } GameState;
typedef struct { u8 pad[0x10]; Vec3 pos; } ActorPos;
typedef struct { u8 pad[0x14]; s32 viewHeight; u8 pad2[8]; f32 fov; } ViewportView;
typedef struct { u8 pad[0x180]; s32 statusFlags; } PlayerCraftVars;

extern s16 g_screen_bpp;
extern s32 k_cam_zero_vec;
extern u16 g_CtrlKeyLatch_ovl0[];
extern f32 g_MissionTime_ovl0;
extern s32 g_BlankFrames;
extern s32 g_LoopMode;
extern u8 g_SpeechVolume;
extern s32 g_CurrentLevelId;
extern MissionStats g_MissionStats;
extern f32 g_MissionTime;
extern s32 g_Difficulty;
extern CraftOrientMtx g_PlayerOrientMtx[];
extern s32 g_GameCounters;
extern CameraSlot g_Cameras[];
extern s8 g_OpkgResetFlag;
extern s8 g_LoopResetFlag;
extern s32 g_RenderFrameCount;
extern s32 g_ScriptFlags;
extern s8 g_LoopStateResetFlagB;
extern s8 g_LoopStateResetFlagA;
extern s32 g_FrameCount;
extern LoopEvent g_LoopEventTable[];
extern s32 g_GameInfoFlags;
extern u8 g_WorldFogColor[3];
extern s32 g_DrawPlayerList;
extern ObjLists g_ObjListIds;
extern u32 g_PlayerCtrlFlags;
extern char g_DebugPosText[];
extern u8 g_PauseKeepMenu;
extern u8 g_speech_ducking_active;
extern f32 g_LoopTimer;
extern u8 g_LoopSubState;
extern u8 g_CurPlayer;
extern u8 g_MissionResult;
extern F5_PTR_CELL(const char) g_CableCamName;
extern F5_PTR_CELL(const char) cut_scene_camera_name;
extern f32 g_HudAlpha;
extern Vec3 g_FixedCamPos;
extern ViewportView g_Viewport0View;
extern u8 g_SelectedCraft;
extern PlayerCraftVars g_PlayerCraftVars;

extern void Rand_Seed(s32);
extern void mem_fill_byte_fast(void *, s32, s32);
extern s32 tex_alt_state_flag_set(u8);
extern s32 hal_SetDefaultRenderMode(s32);
extern s32 hal_IsRenderReady(s32);
extern void actor_list_init(void);
extern void actor_pool_init(void);
extern s16 actor_create(void *, void *, s32, s32);
extern void particles_init(void);
extern s32 World_Handler(void *, u16, void *);
extern void World_Init(s32);
extern void TileTexCache_Init(s32);
extern void Camera_Init(void);
extern void Camera_SetPosEuler(void *, void *, void *);
extern void Camera_InitSlots(void);
extern void TexAnim_Init(s32);
extern void TexAnim_ClearSlots(void);
extern void GameLoop_ResetPlayerState(void);
extern s32 TextRes_LoadGame(void *);
extern void Subtitles_Init(void);
extern void Subtitles_SetPosition(s32, s32);
extern void hob_model_init(void);
extern void ObjLists_Create(void);
extern void weapons_init(void);
extern void sound_bank_init(void);
extern void sound_listener_init(void);
extern u8 Speech_Init(s32, s32);
extern s32 level_config_get_tile_cache_size(void);
extern void shadow_tex_table_init(void);
extern void Save_ResetMission(void);
extern void Cheat_SaveSessionFlags(void);
extern void fb_reinit_then_dc0_lock_sequence(void);
extern void sndVolume(s32, s32, s32);
extern void shadow_system_init(void);
extern void hud_craft_actor_create(void);
extern void hud_craft_actor_message(void);
extern void Level_CallInit(void);
extern void actor_ai_pool_init(void);
extern s32 SongMgr_LoadJingles(void);
extern s32 SongMgr_LoadLevel(void);
extern s32 AnimSystem_Init(void);
extern s32 GameEvents_Reset(void);
extern void GameLoop_CreatePlayerCraft(s32 *);
extern s32 pad_records_pump(void);
extern s32 ring_cursor_zeroer(void);
extern s32 dl_frame_seal(void);
extern s32 sample_frame_time_ratios(void *);
extern void present_barrier_and_frame_record_drain(void);
extern s32 frame_post_seal_gc(void);
extern u8 dl_segment_begin(void *);
extern s32 dc0_retry_wait(void);
extern s32 node_pending_pair_clear(void *);
extern s32 color_rgb_bytes_store(u8, u8, u8);
extern s32 Model_InitSystem(u8);
extern s32 dl_ushort_table_ptr_set(void *);
extern f32 float_fmod_wrap(f32, f32);
extern void cast_walk_rec_init_triple(f32 *, f32, f32, f32);
extern s32 actor_send_msg(u16, u32, void *);
extern void Water_Update(f32);
extern void World_UpdateTexAnims(f32);
extern void L3d_UpdateTriggers(void);
extern void Camera_Control(void);
extern void Camera_RenderViews(void);
extern void Camera_ResetDrawList(void);
extern void Camera_Frame(f32);
extern void TexAnim_Tick(f32);
extern void TexAnim_Update(f32);
extern void Subtitles_Draw(HalView *);
extern void Subtitles_Update(f32);
extern void matrix_scatter_copy_orthonormalize(Vec3 *, void *);
extern void sound_listener_update(f32);
extern void speech_update(f32);
extern void Ctrl_Update(f32);
extern void Demo_Start(u8);
extern f32 Demo_GetFrameTime(f32);
extern void Level_CallUpdate(f32);
extern void SongMgr_Update(f32);
extern s32 GameEvents_Update(f32);
extern void GameLoop_ModeEndingLose(f32);
extern void GameLoop_ModeEndingWin(f32);
extern void GameLoop_ModeNop(f32);
extern void GameLoop_ModeQuitFade(f32);
extern void GameLoop_ModeDeath(f32);
extern s32 sprintf(char *, const char *, ...);
extern void pad_controllers_reset_all(void);
extern s32 coldtbl_record_bytes_total(void);
extern void speech_pause(void);
extern void sndPauseVolume(s32, s32, s32);
extern s32 pad_record_flags_clear_by_channel(u8);
extern void Speech_EndHold(void);
extern void SongMgr_PlayJingleSong(s32, s32, s32, s32);
extern void hud_target_entry_update(void);
extern s32 hal_SetClearRect(s32, s32, u16, u16, u16, s32, s32, s32);
extern void World_SetViewAspect(f32);
extern void TileTexCache_Reset(void);
extern void Camera_StartCutscene(s32, const char *);
extern void hob_model_evict_chunks(void *);
extern u16 Subtitles_LayoutWidth(void);
extern u16 Subtitles_LayoutHeight(void);
extern void craft_contrail_stop_all(s32);
extern s32 hal_ClearRectOff(void);
extern void Camera_OnRespawn(s32);
extern void Craft_PlaceAtStart(void *, void *);
extern void hud_target_entry_reset(void);
void GameLoop_ModePlay(f32 dt);

extern CtrlBindings g_CtrlBindings[];
extern GameInfo g_GameInfo;
extern PadState g_PadStates[];
extern PlayerState g_Players[];
extern GameState g_GameState;
extern ActorPos *Actor_Find(const char *);
extern u32 g_LoopEvents;
extern f32 g_LevelTimers[8];
extern u32 g_LoopFlags;
extern u16 world_node_id;
extern u8 g_PauseActive;
extern u8 g_PlayerDying;
extern u8 g_PauseRequested;
extern Viewport g_Viewports[];

void level_load_init(void) {
    char unused[0x50];
    s32 crafts[1];
    s32 i;
    if (g_GameInfo.flags & 0x60) {
        Rand_Seed(1);
    }
    actor_list_init();
    actor_pool_init();
    ObjLists_Create();
    hob_model_init();
    tex_alt_state_flag_set(1);
    TexAnim_Init(0x10);
    TexAnim_ClearSlots();
    sound_bank_init();
    AnimSystem_Init();
    actor_ai_pool_init();
    GameEvents_Reset();
    particles_init();
    shadow_tex_table_init();
    hal_SetDefaultRenderMode(1);
    if (g_screen_bpp >= 0x11) {
        hal_SetDefaultRenderMode(0);
        hal_IsRenderReady(0);
    }
    TextRes_LoadGame("game_TXT");
    Subtitles_Init();
    Subtitles_SetPosition((g_GameInfo.craft != 4) ? 0x24 : 0, -10);
    g_LoopMode = 0;
    g_LoopFlags = 0;
    g_LoopEvents = 0;
    g_BlankFrames = 0;
    g_Difficulty = g_GameInfo.difficulty;
    g_CurrentLevelId = g_GameInfo.level;
    Save_ResetMission();
    Cheat_SaveSessionFlags();
    if (g_CurrentLevelId == 0xA) {
        g_LoopFlags |= 0x200;
    }
    if (g_CurrentLevelId == 0x14) {
        g_LoopFlags |= 0x800;
    }
    if (g_GameInfo.cheatFlags & 8) {
        g_LoopFlags &= ~0x80;
    } else {
        g_LoopFlags |= 0x80;
    }
    g_PauseActive = 0;
    g_LoopResetFlag = 0;
    g_PauseRequested = 0;
    g_PlayerDying = 0;
    g_OpkgResetFlag = 0;
    g_LoopStateResetFlagA = 0;
    g_LoopStateResetFlagB = 0;
    g_FrameCount = 0;
    g_RenderFrameCount = 0;
    mem_fill_byte_fast(&g_GameCounters, 0, 0x200);
    mem_fill_byte_fast(&g_ScriptFlags, 0, 0x80);
    GameLoop_ResetPlayerState();
    shadow_system_init();
    for (i = 0; i < 1; i++) {
        g_CtrlKeyLatch_ovl0[i] |= g_CtrlBindings[i].pauseMask;
        g_CtrlKeyLatch_ovl0[i] |= g_CtrlBindings[i].targetMask;
        g_CtrlKeyLatch_ovl0[i] |= g_CtrlBindings[i].camToggleMask;
        g_CtrlKeyLatch_ovl0[i] |= g_CtrlBindings[i].secondaryMask;
        if (g_GameInfo.craft != 1) {
            g_CtrlKeyLatch_ovl0[i] |= g_CtrlBindings[i].auxWeaponMask;
        }
    }
    Camera_InitSlots();
    Camera_Init();
    for (i = 0; i < 1; i++) {
        if (g_Viewports[i].active != 0) {
            g_Cameras[i].flags &= ~1;
            F5_PTR_SET(g_Cameras[i].targetMtx, void, &g_PlayerOrientMtx[i]);
            Camera_SetPosEuler(&g_Cameras[i], &k_cam_zero_vec, &k_cam_zero_vec);
            g_Cameras[i].mode = 2;
        }
    }
    weapons_init();
    World_Init(level_config_get_tile_cache_size());
    world_node_id = actor_create((void *)&World_Handler, NULL, 4, 0x64);
    for (i = 0; i < 1; i++) {
        crafts[i] = g_GameInfo.craft;
    }
    GameLoop_CreatePlayerCraft(crafts);
    hud_craft_actor_create();
    Speech_Init(0, g_SpeechVolume);
    sound_listener_init();
    SongMgr_LoadJingles();
    SongMgr_LoadLevel();
    sndVolume(0x7A, 0x3E8, 0xFE);
    g_MissionTime = 0.0f;
    g_MissionTime_ovl0 = 0.0f;
    for (i = 7; i >= 0; i--) {
        g_LevelTimers[i] = 0.0f;
    }
    g_MissionStats.completionTime = 0;
    g_MissionStats.shotsFired = 0;
    g_MissionStats.hitCount = 0;
    g_MissionStats.kills = 0;
    g_MissionStats.techPickups = 0;
    g_MissionStats.bonusCount = 0;
    hud_craft_actor_message();
    Actor_Find("player_StartPosition");
    Level_CallInit();
    fb_reinit_then_dc0_lock_sequence();
    if (g_CurrentLevelId != 0xA) {
        TileTexCache_Init(0x1000);
    }
}

void level_run_main_loop(void) {
    HalFrameTiming timing;
    DrawMsgArgs draw;
    f32 upd;
    g_BlankFrames = 3;
    if (g_GameInfo.flags & 0x20) {
        Demo_Start(g_GameInfo.demoIndex);
    }
    while (!(g_LoopFlags & 0x40)) {
        f32 dt;
        f32 rem;
        f32 zero = 0.0f;
        s32 i;
        sample_frame_time_ratios(&timing);
        dt = timing.sinceLastCall;
        rem = float_fmod_wrap(dt, timing.frameStep);
        if (rem > zero) {
            if ((rem / timing.frameStep) < 0.5f) {
                dt -= rem;
            } else {
                dt = (dt + timing.frameStep) - rem;
            }
        }
        if (dt <= zero) {
            dt = 0.033333335f;
        }
        if (dt > 0.1f) {
            dt = 0.1f;
        }
        if (g_GameInfoFlags & 0x20) {
            dt = Demo_GetFrameTime(dt);
        }
        upd = dt;
        pad_records_pump();
        Ctrl_Update(dt);
        for (i = 0; g_LoopEventTable[i].id != 0xFF; i++) {
            u8 id = g_LoopEventTable[i].id;
            if ((g_LoopEvents & (1U << id)) && F5_FPTR_GET(g_LoopEventTable[i].fn, LoopEventFn)(id, dt) != 0) {
                g_LoopEvents &= ~(1U << g_LoopEventTable[i].id);
            }
        }
        switch (g_LoopMode) {
        case LOOPMODE_PAUSED:
            GameLoop_ModeNop(dt);
            break;
        case LOOPMODE_QUIT_FADE:
            GameLoop_ModeQuitFade(dt);
            break;
        case LOOPMODE_DEATH:
            GameLoop_ModeDeath(dt);
            break;
        case LOOPMODE_ENDING_LOSE:
            GameLoop_ModeEndingLose(dt);
            break;
        case LOOPMODE_ENDING_WIN:
            GameLoop_ModeEndingWin(dt);
            break;
        case LOOPMODE_PLAY:
            GameLoop_ModePlay(dt);
            break;
        }
        if (!(g_LoopFlags & 1)) {
            g_MissionTime += dt;
            g_MissionTime_ovl0 += dt;
            for (i = 0; i < 8; i++) {
                g_LevelTimers[i] += dt;
            }
            if (g_LoopMode == 0) {
                Level_CallUpdate(dt);
            }
            actor_send_msg(g_ObjListIds.shotsA, 3, &upd);
            actor_send_msg(g_ObjListIds.shotsB, 3, &upd);
            actor_send_msg(g_ObjListIds.player, 3, &upd);
            actor_send_msg(g_ObjListIds.misc, 3, &upd);
            actor_send_msg(g_ObjListIds.enemyAir, 3, &upd);
            actor_send_msg(g_ObjListIds.friendAir, 3, &upd);
            actor_send_msg(g_ObjListIds.enemyBuilding, 3, &upd);
            actor_send_msg(g_ObjListIds.friendBuilding, 3, &upd);
            actor_send_msg(g_ObjListIds.enemyGround, 3, &upd);
            actor_send_msg(g_ObjListIds.friendGround, 3, &upd);
            actor_send_msg(g_ObjListIds.particleList, 3, &upd);
            actor_send_msg(g_ObjListIds.triggerList, 3, &upd);
            actor_send_msg(g_ObjListIds.scriptList, 3, &upd);
            actor_send_msg(g_ObjListIds.soundList, 3, &upd);
            Water_Update(dt);
            GameEvents_Update(dt);
        } else {
            Water_Update(0.0f);
        }
        speech_update(dt);
        Subtitles_Update(dt);
        actor_send_msg(g_ObjListIds.hud, 3, &upd);
        Camera_Control();
        Camera_Frame(dt);
        sound_listener_update(dt);
        SongMgr_Update(dt);
        L3d_UpdateTriggers();
        g_FrameCount++;
        dc0_retry_wait();
        ring_cursor_zeroer();
        Camera_ResetDrawList();
        for (i = 0; i < 1; i++) {
            Viewport *vp = &g_Viewports[i];
            if (vp->active != 0) {
                HalNode *head;
                F5_PTR_SET(draw.view, HalView, &vp->view);
                F5_PTR_SET(draw.drawList[0], F5Ptr32, (F5Ptr32 *)&vp->drawList[0]);
                F5_PTR_SET(draw.drawList[1], F5Ptr32, (F5Ptr32 *)&vp->drawList[1]);
                F5_PTR_SET(draw.drawList[2], F5Ptr32, (F5Ptr32 *)&vp->drawList[2]);
                F5_PTR_SET(draw.drawList[3], F5Ptr32, (F5Ptr32 *)&vp->drawList[3]);
                F5_PTR_SET(draw.clear, s32, &vp->clearCount);
                vp->clearCount = 0;
                F5_PTR_SET(vp->clearRectsPtr, void, vp->clearRects);
                matrix_scatter_copy_orthonormalize(&draw.camPos, &F5_PTR_GET(vp->camera, CamObj)->orientMtx);
                F5_PTR_SET(vp->overlayNode.children, HalNode, NULL);
                F5_PTR_SET(vp->overlayNode.parent, HalNode, NULL);
                F5_PTR_SET(vp->overlayNode.prev, HalNode, NULL);
                F5_PTR_SET(vp->overlayNode.next, HalNode, NULL);
                vp->overlayNode.nodeFlags = 0;
                F5_PTR_SET(vp->overlayNode.objects, void, &vp->overlayObj);
                cast_walk_rec_init_triple(vp->overlayNode.local, draw.camPos.x, draw.camPos.y, draw.camPos.z);
                F5_PTR_SET(vp->overlayObj.next, void, NULL);
                F5_PTR_SET(vp->overlayObj.prev, void, NULL);
                F5_PTR_SET(vp->overlayObj.source, void, NULL);
                vp->overlayObj.flags = 0x49000000;
                F5_PTR_SET(vp->overlayObj.lights, void, NULL);
                vp->overlayObj.numVerts = 0;
                vp->overlayObj.numNormals = 0;
                F5_PTR_SET(vp->overlayObj.prims, void, NULL);
                node_pending_pair_clear(&vp->overlayObj);
                F5_PTR_SET(draw.overlay, HalObject, &vp->overlayObj);
                actor_send_msg(g_ObjListIds.shotsA, 4, &draw);
                actor_send_msg(g_ObjListIds.shotsB, 4, &draw);
                actor_send_msg(g_ObjListIds.player, 4, &draw);
                actor_send_msg(g_ObjListIds.enemyAir, 4, &draw);
                actor_send_msg(g_ObjListIds.friendAir, 4, &draw);
                actor_send_msg(g_ObjListIds.enemyBuilding, 4, &draw);
                actor_send_msg(g_ObjListIds.friendBuilding, 4, &draw);
                actor_send_msg(g_ObjListIds.enemyGround, 4, &draw);
                actor_send_msg(g_ObjListIds.friendGround, 4, &draw);
                actor_send_msg(g_ObjListIds.misc, 4, &draw);
                actor_send_msg(g_ObjListIds.fxList, 4, &draw);
                actor_send_msg(g_ObjListIds.hud, 4, &draw);
                if (g_DrawPlayerList == 1 && world_node_id != 0xFFFF) {
                    actor_send_msg(world_node_id, 4, &draw);
                }
                Subtitles_Draw(&vp->view);
                head = F5_PTR_GET(vp->view.root, HalNode);
                F5_PTR_SET(vp->overlayNode.next, HalNode, head);
                if (head != NULL) {
                    F5_PTR_SET(head->prev, HalNode, &vp->overlayNode);
                }
                F5_PTR_SET(vp->overlayNode.prev, HalNode, NULL);
                F5_PTR_SET(vp->view.root, HalNode, &vp->overlayNode);
            }
        }
        if (!(g_LoopFlags & 1)) {
            TexAnim_Tick(dt);
            TexAnim_Update(dt);
        }
        World_UpdateTexAnims(dt);
        if (g_BlankFrames > 0) {
            color_rgb_bytes_store(0, 0, 0);
            for (i = 0; i < 1; i++) {
                Viewport *vp = &g_Viewports[i];
                if (vp->active != 0) {
                    F5_PTR_SET(vp->drawList[0], void, NULL);
                    F5_PTR_SET(vp->drawList[1], void, NULL);
                    F5_PTR_SET(vp->drawList[2], void, NULL);
                    F5_PTR_SET(vp->drawList[3], void, NULL);
                    vp->clearCount = 0;
                    F5_PTR_SET(vp->clearRectsPtr, void, vp->clearRects);
                    dl_ushort_table_ptr_set(0);
                    Model_InitSystem(1);
                    F5_PTR_SET(vp->view.root, HalNode, NULL);
                    F5_PTR_SET(vp->view.backBitmaps, void, NULL);
                    F5_PTR_SET(vp->view.bitmaps, void, NULL);
                    dl_segment_begin(&vp->view);
                }
            }
            g_BlankFrames--;
        } else {
            color_rgb_bytes_store(g_WorldFogColor[0], g_WorldFogColor[1], g_WorldFogColor[2]);
            Camera_RenderViews();
        }
        g_RenderFrameCount++;
        dl_frame_seal();
        frame_post_seal_gc();
    }
    present_barrier_and_frame_record_drain();
}

void GameLoop_ModePlay(f32 dt) {
    s32 i;

    for (i = 0; i < 1; i++) {
        if (g_Players[i].active != 0 && (g_PadStates[i].buttons & g_CtrlBindings[i].pauseMask) && g_PauseActive == 0 && g_PlayerDying == 0) {
            g_LoopEvents |= 0x10;
            g_PauseRequested = 1;
            g_Players[i].fireTimer = 0;
            g_Players[i].fireCooldown = 0x1D;
            g_CtrlKeyLatch_ovl0[i] |= g_CtrlBindings[i].fireMask;
        }
    }
    if (g_PlayerCtrlFlags & 0x04000000) {
        sprintf(g_DebugPosText, "\nX %.3f Y %.3f Z %.3f\n", (f64)g_Players[0].posX, (f64)g_Players[0].posY, (f64)g_Players[0].posZ);
    }
}

s32 level_pause_enter(void) {
    s32 i;

    if (coldtbl_record_bytes_total() < 0x3A98) {
        return 0;
    }
    if (g_LoopMode == 0) {
        g_LoopMode = 5;
        g_PauseActive = 1;
        g_PauseRequested = 1;
        g_LoopFlags |= 1;
        g_PauseKeepMenu = ((g_LoopFlags & 0x100) == 0);
        g_LoopFlags |= 0x100;
        pad_controllers_reset_all();
        sndPauseVolume(0x32, 0x1F4, 0xFD);
        sndPauseVolume(0, 0x1F4, 0xFE);
        speech_pause();
        g_speech_ducking_active = 0;
        for (i = 0; i < 1; i++) {
            if (g_Players[i].active != 0 && (g_PadStates[i].buttons & g_CtrlBindings[i].pauseMask) && g_PauseActive == 0 && g_PlayerDying == 0) {
                g_Players[i].fireTimer = 0;
                g_Players[i].fireCooldown = 0x1D;
                g_CtrlKeyLatch_ovl0[i] |= g_CtrlBindings[i].fireMask;
            }
        }
    }
    return 1;
}

s32 level_pause_exit(void) {
    s32 i;

    if (g_LoopMode == 5) {
        g_LoopMode = 0;
        g_LoopFlags &= ~1;
        if (g_PauseKeepMenu != 0) {
            g_LoopFlags &= ~0x100;
        }
        g_PauseActive = 0;
        g_PauseRequested = 0;
        sndPauseVolume(0x7F, 0x1F4, 0xFD);
        sndPauseVolume(0x7F, 0x1F4, 0xFE);
        Speech_EndHold();
        for (i = 0; i < 1; i++) {
            if (g_Players[i].active != 0 && g_PauseActive == 0 && g_PlayerDying == 0) {
                g_CtrlKeyLatch_ovl0[i] &= ~g_CtrlBindings[i].fireMask;
            }
            pad_record_flags_clear_by_channel(i);
        }
    }
    return 1;
}

s32 GameLoop_OnMissionEnd(s32 eventId) {
    if (g_LoopMode != 0) {
        return 0;
    }
    if (eventId == 3) {
        g_LoopMode = 3;
    } else if (eventId == 2) {
        g_LoopMode = 4;
    } else {
        if (g_GameInfo.flags & 0x20) {
            g_LoopEvents |= 1;
            g_MissionResult = 4;
            return 1;
        }
        hud_target_entry_update();
        if (g_CurrentLevelId == 0x10) {
            g_LoopEvents |= 4;
            return 1;
        }
        if (g_GameInfo.progressFlags & 0x400000) {
            g_GameState.lives[g_CurPlayer]++;
        }
        if (--g_GameState.lives[g_CurPlayer] == 0) {
            g_GameState.result = 3;
            g_LoopEvents |= 1;
        } else {
            SongMgr_PlayJingleSong(0x1D, 0x37, 0, 1);
            g_LoopMode = 1;
        }
    }
    g_LoopSubState = 0;
    g_LoopTimer = 0.0f;
    return 1;
}

s32 GameLoop_OnCutscene(void) {
    ViewportView *view;
    s32 y0;
    if (g_LoopMode != 7 && g_LoopMode != 0) {
        return 0;
    }
    if (F5_PTR_GET(cut_scene_camera_name, const char) != F5_PTR_GET(g_CableCamName, const char)) {
        ActorPos *actor = Actor_Find(F5_PTR_GET(cut_scene_camera_name, const char));
        g_FixedCamPos = actor->pos;
        g_LoopFlags |= 8;
        L3d_UpdateTriggers();
    }
    Camera_StartCutscene(0, F5_PTR_GET(cut_scene_camera_name, const char));
    view = &g_Viewport0View;
    World_SetViewAspect(1.3176471f);
    view->fov = 49.330357f;
    view->viewHeight = ((s32)Subtitles_LayoutHeight() * 0xAA) / 224;
    y0 = ((s32)Subtitles_LayoutHeight() - view->viewHeight) / 2;
    hal_SetClearRect(0, 0, (u16)y0, Subtitles_LayoutWidth(), (u16)(Subtitles_LayoutHeight() - 1 - y0), 0, 0, 0);
    Subtitles_SetPosition(0, -4);
    g_LoopFlags |= 4;
    g_LoopFlags |= 0x100;
    g_HudAlpha = 0.0f;
    g_LoopMode = 7;
    g_LoopSubState = 0;
    g_LoopTimer = 0.0f;
    g_BlankFrames = 3;
    TileTexCache_Reset();
    hob_model_evict_chunks(0);
    craft_contrail_stop_all(0);
    return 1;
}

s32 GameLoop_OnRespawn(void) {
    ViewportView *view;
    if (g_PlayerCraftVars.statusFlags & 0x380000) {
        if (--g_GameState.lives[g_CurPlayer] == 0) {
            g_GameState.result = 3;
            g_LoopEvents |= 1;
            return 1;
        }
    }
    if (g_LoopEvents & 0xC) {
        g_LoopMode = (g_LoopEvents & 4) ? 4 : 3;
        g_LoopEvents &= ~4;
        g_LoopEvents &= ~8;
        g_LoopSubState = 0;
        g_LoopTimer = 0.0f;
        return 1;
    }
    g_LoopFlags &= ~8;
    hud_target_entry_reset();
    craft_contrail_stop_all(0);
    Craft_PlaceAtStart(&g_PlayerCraftVars, (u8 *)&g_PlayerCraftVars + 4);
    Camera_OnRespawn(0);
    view = &g_Viewport0View;
    World_SetViewAspect(1.0f);
    view->viewHeight = Subtitles_LayoutHeight();
    view->fov = 65.0f;
    hal_ClearRectOff();
    Subtitles_SetPosition((g_SelectedCraft != 4) ? 0x24 : 0, -10);
    g_LoopFlags &= ~4;
    g_LoopFlags &= ~0x100;
    g_LoopMode = 0;
    g_LoopSubState = 0;
    g_LoopTimer = 0.0f;
    g_BlankFrames = 3;
    TileTexCache_Reset();
    hob_model_evict_chunks(0);
    if (g_PlayerCraftVars.statusFlags & 0x780000) {
        hud_target_entry_update();
        g_LoopMode = 1;
        g_LoopSubState = 1;
        g_LoopTimer = 0.0f;
        g_LoopEvents &= ~2;
    }
    return 1;
}
