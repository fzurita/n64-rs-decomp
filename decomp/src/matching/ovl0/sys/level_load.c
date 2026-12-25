/* Merged Pure-C TU: ovl0/sys/level_load (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[9];
    s32 fC;
    s32 f10;
    u8 pad14[0xE];
    s16 f22;
    u8 pad24[0x14];
    s32 f38;
    s32 f3C;
    s32 f40;
    s16 f44;
    s8 f46;
    s8 f47;
} S_121710;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 pad6[0x18];
    u16 f1E;
    u16 f20;
    u16 f22;
} Bind24;
typedef struct { u8 pad[0x2A0]; } Craft2A0;
typedef struct { u16 f0; s16 f2; u8 pad4[0x70]; void *f74; u8 pad78[0x558]; } Cam5D0;
typedef struct { u8 active; u8 pad[0x143]; } Vp144;
typedef struct { s32 f0; s32 f4; s32 f8; s16 fC; s8 fE; s8 fF; } Stats10;
typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 f14;
} S_121710_u1;
typedef struct {
    u8 id;
    u8 pad[3];
    s32 (*fn)(u8, f32);
} LoopEvent;
typedef struct {
    u8 pad0[0x28];
    u8 f28;
} CamObj;
typedef struct HalNode HalNode;
struct HalNode {
    HalNode *next;
    HalNode *prev;
    HalNode *parent;
    HalNode *children;
    void *objects;
    s32 unk14;
    s32 unk18;
    f32 local[12];
};
typedef struct {
    void *source;
    void *prev;
    void *next;
    u32 flags;
    void *lights;
    s32 numNormals;
    s32 numVerts;
    s32 unk1C;
    void *prims;
} HalObject;
typedef struct {
    HalNode *root;
    void *unk4;
    void *bitmaps;
    void *backBitmaps;
    u8 pad10[0x4C];
} HalView;
typedef struct {
    u8 active;
    u8 pad1[3];
    CamObj *camera;
    HalView view;
    void *drawList[4];
    s32 clearCount;
    void *clearRectsPtr;
    s32 clearRects[8];
    HalNode overlayNode;
    HalObject overlayObj;
    u8 pad114[0x38];
} Viewport;
typedef struct {
    u16 f0, f2, f4, f6, f8, fA, fC, fE, f10, f12, f14, f16;
    u8 pad18[0x1C];
    u16 f34, f36, f38, f3A, f3C, f3E;
} ObjLists;
typedef struct {
    f32 pad[7];
    f32 frameStep;
    f32 sinceLastCall;
} HalFrameTiming;
typedef struct {
    HalView *view;
    void **drawList[4];
    s32 *clear;
    Vec3 camPos;
    u8 pad24[0x24];
    HalObject *overlay;
} DrawMsgArgs;
typedef struct {
    u8 unk0;
    u8 pad1[0x277];
    f32 unk278;
    f32 unk27C;
    f32 unk280;
    u8 pad284[0x14];
    s32 unk298;
    s32 unk29C;
} Player_800ec9ac;
typedef struct {
    u16 unk0;
    u8 pad2[0x18];
    u16 unk1A;
    u8 pad1C[8];
} Cfg_800ec9ac;
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Pad_800ec9ac;
typedef struct {
    u8 unk0;
    u8 pad1[0x297];
    s32 unk298;
    s32 unk29C;
} Player_800ecacc;
typedef struct {
    u16 unk0;
    u8 pad2[0x18];
    u16 unk1A;
    u8 pad1C[8];
} Cfg_800ecacc;
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Pad_800ecacc;
typedef struct { u8 pad0[0x1A]; u16 f1A; u8 pad1[8]; } BindEC;
typedef struct { u8 f0; u8 pad[0x29F]; } CraftEC;
typedef struct { s8 f0[4]; u8 f4; } S_1216e0;
typedef struct { u8 pad[0x10]; s32 f10; s32 f14; s32 f18; } S_121710_u5;
typedef struct { u8 pad[0x10]; Vec3 pos; } Actor_eceb8;
typedef struct { u8 pad[0x14]; s32 f14; u8 pad2[8]; f32 f20; } Cam_801298f0;
typedef struct { s8 f0[4]; s8 f4; } S_1216e0_u7;
typedef struct { u8 pad[0x180]; s32 f180; } Craft_180;

extern s16 g_screen_bpp;
extern s32 k_cam_zero_vec;
extern u16 g_CtrlKeyLatch_ovl0[];
extern f32 g_MissionTime_ovl0;
extern s32 g_BlankFrames;
extern s32 g_LoopMode;
extern u8 g_SpeechVolume;
extern s32 g_CurrentLevelId;
extern Stats10 g_MissionStats;
extern f32 g_MissionTime;
extern s32 g_Difficulty;
extern Craft2A0 g_PlayerOrientMtx[];
extern s32 g_GameCounters;
extern Cam5D0 g_Cameras[];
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
extern const char *g_CableCamName;
extern const char *cut_scene_camera_name;
extern f32 g_HudAlpha;
extern Vec3 g_FixedCamPos;
extern Cam_801298f0 g_Viewport0View;
extern u8 g_SelectedCraft;
extern Craft_180 g_PlayerCraftVars;

extern void Rand_Seed(s32);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void tex_alt_state_flag_set(s32);
extern void hal_SetDefaultRenderMode(s32);
extern void hal_IsRenderReady(s32);
extern void actor_list_init(void);
extern void actor_pool_init(void);
extern s16 actor_create(void *, void *, s32, s32);
extern void particles_init(void);
extern void World_Handler(void);
extern void World_Init(s32);
extern void TileTexCache_Init(s32);
extern void Camera_Init(void);
extern void Camera_SetPosEuler(void *, void *, void *);
extern void Camera_InitSlots(void);
extern void TexAnim_Init(s32);
extern void TexAnim_ClearSlots(void);
extern void GameLoop_ResetPlayerState(void);
extern void TextRes_LoadGame(const char *);
extern void Subtitles_Init(void);
extern void Subtitles_SetPosition(s32, s32);
extern void hob_model_init(void);
extern void ObjLists_Create(void);
extern void weapons_init(void);
extern void sound_bank_init(void);
extern void sound_listener_init(void);
extern void Speech_Init(s32, u8);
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
extern void SongMgr_LoadJingles(void);
extern void SongMgr_LoadLevel(void);
extern void AnimSystem_Init(void);
extern void GameEvents_Reset(void);
extern void GameLoop_CreatePlayerCraft(s32 *);
extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void dl_frame_seal(void);
extern void sample_frame_time_ratios(HalFrameTiming *);
extern void present_barrier_and_frame_record_drain(void);
extern void frame_post_seal_gc(void);
extern void dl_segment_begin(HalView *);
extern void dc0_retry_wait(void);
extern void node_pending_pair_clear(HalObject *);
extern void color_rgb_bytes_store(u8, u8, u8);
extern void Model_InitSystem(s32);
extern void dl_ushort_table_ptr_set(s32);
extern f32 float_fmod_wrap(f32, f32);
extern void cast_walk_rec_init_triple(f32 *, f32, f32, f32);
extern void actor_send_msg(u16, s32, void *);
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
extern void GameEvents_Update(f32);
extern void GameLoop_ModeEndingLose(f32);
extern void GameLoop_ModeEndingWin(f32);
extern void GameLoop_ModeNop(f32);
extern void GameLoop_ModeQuitFade(f32);
extern void GameLoop_ModeDeath(f32);
extern s32 sprintf(char *, const char *, ...);
extern s32 pad_controllers_reset_all(void);
extern s32 coldtbl_record_bytes_total(void);
extern s32 speech_pause(void);
extern s32 sndPauseVolume(s32, s32, s32);
extern s32 pad_record_flags_clear_by_channel(u8);
extern s32 Speech_EndHold(void);
extern void SongMgr_PlayJingleSong(s32, s32, s32, s32);
extern void hud_target_entry_update(void);
extern void hal_SetClearRect(s32, s32, u16, u16, u16, s32, s32, s32);
extern void World_SetViewAspect(f32);
extern void TileTexCache_Reset(void);
extern void Camera_StartCutscene(s32, const char *);
extern void hob_model_evict_chunks(s32);
extern u16 Subtitles_LayoutWidth(void);
extern u16 Subtitles_LayoutHeight(void);
extern void craft_contrail_stop_all(s32);
extern void hal_ClearRectOff(void);
extern void Camera_OnRespawn(s32);
extern void Craft_PlaceAtStart(void *, void *);
extern void hud_target_entry_reset(void);
void GameLoop_ModePlay(f32 arg0);

void level_load_init(void) {
    extern void Actor_Find(const char *);
    extern Bind24 g_CtrlBindings[];
    extern s32 g_LoopEvents;
    extern s32 g_LevelTimers[8];
    extern s32 g_LoopFlags;
    extern S_121710 g_GameInfo;
    extern s16 world_node_id;
    extern s8 g_PauseActive;
    extern s8 g_PlayerDying;
    extern s8 g_PauseRequested;
    extern Vp144 g_Viewports[];

    char unused[0x50];
    s32 crafts[1];
    s32 i;
    if (g_GameInfo.f10 & 0x60) {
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
    Subtitles_SetPosition((g_GameInfo.f1 != 4) ? 0x24 : 0, -10);
    g_LoopMode = 0;
    g_LoopFlags = 0;
    g_LoopEvents = 0;
    g_BlankFrames = 0;
    g_Difficulty = g_GameInfo.f2;
    g_CurrentLevelId = g_GameInfo.f0;
    Save_ResetMission();
    Cheat_SaveSessionFlags();
    if (g_CurrentLevelId == 0xA) {
        g_LoopFlags |= 0x200;
    }
    if (g_CurrentLevelId == 0x14) {
        g_LoopFlags |= 0x800;
    }
    if (g_GameInfo.fC & 8) {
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
        g_CtrlKeyLatch_ovl0[i] |= g_CtrlBindings[i].f0;
        g_CtrlKeyLatch_ovl0[i] |= g_CtrlBindings[i].f4;
        g_CtrlKeyLatch_ovl0[i] |= g_CtrlBindings[i].f2;
        g_CtrlKeyLatch_ovl0[i] |= g_CtrlBindings[i].f1E;
        if (g_GameInfo.f1 != 1) {
            g_CtrlKeyLatch_ovl0[i] |= g_CtrlBindings[i].f22;
        }
    }
    Camera_InitSlots();
    Camera_Init();
    for (i = 0; i < 1; i++) {
        if (g_Viewports[i].active != 0) {
            g_Cameras[i].f0 &= ~1;
            g_Cameras[i].f74 = &g_PlayerOrientMtx[i];
            Camera_SetPosEuler(&g_Cameras[i], &k_cam_zero_vec, &k_cam_zero_vec);
            g_Cameras[i].f2 = 2;
        }
    }
    weapons_init();
    World_Init(level_config_get_tile_cache_size());
    world_node_id = actor_create((void *)&World_Handler, NULL, 4, 0x64);
    for (i = 0; i < 1; i++) {
        crafts[i] = g_GameInfo.f1;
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
        g_LevelTimers[i] = 0;
    }
    g_MissionStats.f0 = 0;
    g_MissionStats.f4 = 0;
    g_MissionStats.f8 = 0;
    g_MissionStats.fC = 0;
    g_MissionStats.fE = 0;
    g_MissionStats.fF = 0;
    hud_craft_actor_message();
    Actor_Find("player_StartPosition");
    Level_CallInit();
    fb_reinit_then_dc0_lock_sequence();
    if (g_CurrentLevelId != 0xA) {
        TileTexCache_Init(0x1000);
    }
}

void level_run_main_loop(void) {
    extern u32 g_LoopEvents;
    extern f32 g_LevelTimers[8];
    extern s32 g_LoopFlags;
    extern S_121710_u1 g_GameInfo;
    extern u16 world_node_id;
    extern Viewport g_Viewports[];

    HalFrameTiming timing;
    DrawMsgArgs draw;
    f32 upd;
    g_BlankFrames = 3;
    if (g_GameInfo.f10 & 0x20) {
        Demo_Start(g_GameInfo.f14);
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
            if ((g_LoopEvents & (1U << id)) && g_LoopEventTable[i].fn(id, dt) != 0) {
                g_LoopEvents &= ~(1U << g_LoopEventTable[i].id);
            }
        }
        switch (g_LoopMode) {
        case 5:
            GameLoop_ModeNop(dt);
            break;
        case 6:
            GameLoop_ModeQuitFade(dt);
            break;
        case 1:
            GameLoop_ModeDeath(dt);
            break;
        case 4:
            GameLoop_ModeEndingLose(dt);
            break;
        case 3:
            GameLoop_ModeEndingWin(dt);
            break;
        case 0:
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
            actor_send_msg(g_ObjListIds.f6, 3, &upd);
            actor_send_msg(g_ObjListIds.f8, 3, &upd);
            actor_send_msg(g_ObjListIds.f2, 3, &upd);
            actor_send_msg(g_ObjListIds.f14, 3, &upd);
            actor_send_msg(g_ObjListIds.fA, 3, &upd);
            actor_send_msg(g_ObjListIds.f0, 3, &upd);
            actor_send_msg(g_ObjListIds.fC, 3, &upd);
            actor_send_msg(g_ObjListIds.f10, 3, &upd);
            actor_send_msg(g_ObjListIds.fE, 3, &upd);
            actor_send_msg(g_ObjListIds.f12, 3, &upd);
            actor_send_msg(g_ObjListIds.f3E, 3, &upd);
            actor_send_msg(g_ObjListIds.f36, 3, &upd);
            actor_send_msg(g_ObjListIds.f38, 3, &upd);
            actor_send_msg(g_ObjListIds.f3C, 3, &upd);
            Water_Update(dt);
            GameEvents_Update(dt);
        } else {
            Water_Update(0.0f);
        }
        speech_update(dt);
        Subtitles_Update(dt);
        actor_send_msg(g_ObjListIds.f16, 3, &upd);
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
                draw.view = &vp->view;
                draw.drawList[0] = &vp->drawList[0];
                draw.drawList[1] = &vp->drawList[1];
                draw.drawList[2] = &vp->drawList[2];
                draw.drawList[3] = &vp->drawList[3];
                draw.clear = &vp->clearCount;
                vp->clearCount = 0;
                vp->clearRectsPtr = vp->clearRects;
                matrix_scatter_copy_orthonormalize(&draw.camPos, &vp->camera->f28);
                vp->overlayNode.children = NULL;
                vp->overlayNode.parent = NULL;
                vp->overlayNode.prev = NULL;
                vp->overlayNode.next = NULL;
                vp->overlayNode.unk14 = 0;
                vp->overlayNode.objects = &vp->overlayObj;
                cast_walk_rec_init_triple(vp->overlayNode.local, draw.camPos.x, draw.camPos.y, draw.camPos.z);
                vp->overlayObj.next = NULL;
                vp->overlayObj.prev = NULL;
                vp->overlayObj.source = NULL;
                vp->overlayObj.flags = 0x49000000;
                vp->overlayObj.lights = NULL;
                vp->overlayObj.numVerts = 0;
                vp->overlayObj.numNormals = 0;
                vp->overlayObj.prims = NULL;
                node_pending_pair_clear(&vp->overlayObj);
                draw.overlay = &vp->overlayObj;
                actor_send_msg(g_ObjListIds.f6, 4, &draw);
                actor_send_msg(g_ObjListIds.f8, 4, &draw);
                actor_send_msg(g_ObjListIds.f2, 4, &draw);
                actor_send_msg(g_ObjListIds.fA, 4, &draw);
                actor_send_msg(g_ObjListIds.f0, 4, &draw);
                actor_send_msg(g_ObjListIds.fC, 4, &draw);
                actor_send_msg(g_ObjListIds.f10, 4, &draw);
                actor_send_msg(g_ObjListIds.fE, 4, &draw);
                actor_send_msg(g_ObjListIds.f12, 4, &draw);
                actor_send_msg(g_ObjListIds.f14, 4, &draw);
                actor_send_msg(g_ObjListIds.f34, 4, &draw);
                actor_send_msg(g_ObjListIds.f16, 4, &draw);
                if (g_DrawPlayerList == 1 && world_node_id != 0xFFFF) {
                    actor_send_msg(world_node_id, 4, &draw);
                }
                Subtitles_Draw(&vp->view);
                head = vp->view.root;
                vp->overlayNode.next = head;
                if (head != NULL) {
                    head->prev = &vp->overlayNode;
                }
                vp->overlayNode.prev = NULL;
                vp->view.root = &vp->overlayNode;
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
                    vp->drawList[0] = NULL;
                    vp->drawList[1] = NULL;
                    vp->drawList[2] = NULL;
                    vp->drawList[3] = NULL;
                    vp->clearCount = 0;
                    vp->clearRectsPtr = vp->clearRects;
                    dl_ushort_table_ptr_set(0);
                    Model_InitSystem(1);
                    vp->view.root = NULL;
                    vp->view.backBitmaps = NULL;
                    vp->view.bitmaps = NULL;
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

void GameLoop_ModePlay(f32 arg0) {
    extern Cfg_800ec9ac g_CtrlBindings[];
    extern Pad_800ec9ac g_PadStates[];
    extern Player_800ec9ac g_Players[];
    extern u8 g_PauseActive;
    extern u8 g_PlayerDying;
    extern u8 g_PauseRequested;
    extern u32 g_LoopEvents;

    s32 i;

    for (i = 0; i < 1; i++) {
        if (g_Players[i].unk0 != 0 && (g_PadStates[i].unk0 & g_CtrlBindings[i].unk0) && g_PauseActive == 0 && g_PlayerDying == 0) {
            g_LoopEvents |= 0x10;
            g_PauseRequested = 1;
            g_Players[i].unk298 = 0;
            g_Players[i].unk29C = 0x1D;
            g_CtrlKeyLatch_ovl0[i] |= g_CtrlBindings[i].unk1A;
        }
    }
    if (g_PlayerCtrlFlags & 0x04000000) {
        sprintf(g_DebugPosText, "\nX %.3f Y %.3f Z %.3f\n", (f64)g_Players[0].unk278, (f64)g_Players[0].unk27C, (f64)g_Players[0].unk280);
    }
}

s32 level_pause_enter(void) {
    extern Cfg_800ecacc g_CtrlBindings[];
    extern u32 g_LoopFlags;
    extern Pad_800ecacc g_PadStates[];
    extern u8 g_PauseActive;
    extern Player_800ecacc g_Players[];
    extern u8 g_PlayerDying;
    extern u8 g_PauseRequested;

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
            if (g_Players[i].unk0 != 0 && (g_PadStates[i].unk0 & g_CtrlBindings[i].unk0) && g_PauseActive == 0 && g_PlayerDying == 0) {
                g_Players[i].unk298 = 0;
                g_Players[i].unk29C = 0x1D;
                g_CtrlKeyLatch_ovl0[i] |= g_CtrlBindings[i].unk1A;
            }
        }
    }
    return 1;
}

s32 level_pause_exit(void) {
    extern BindEC g_CtrlBindings[];
    extern s32 g_LoopFlags;
    extern u8 g_PauseActive;
    extern CraftEC g_Players[];
    extern u8 g_PlayerDying;
    extern u8 g_PauseRequested;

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
            if (g_Players[i].f0 != 0 && g_PauseActive == 0 && g_PlayerDying == 0) {
                g_CtrlKeyLatch_ovl0[i] &= ~g_CtrlBindings[i].f1A;
            }
            pad_record_flags_clear_by_channel(i);
        }
    }
    return 1;
}

s32 GameLoop_OnMissionEnd(s32 arg0) {
    extern s32 g_LoopEvents;
    extern S_1216e0 g_GameState;
    extern S_121710_u5 g_GameInfo;

    if (g_LoopMode != 0) {
        return 0;
    }
    if (arg0 == 3) {
        g_LoopMode = 3;
    } else if (arg0 == 2) {
        g_LoopMode = 4;
    } else {
        if (g_GameInfo.f10 & 0x20) {
            g_LoopEvents |= 1;
            g_MissionResult = 4;
            return 1;
        }
        hud_target_entry_update();
        if (g_CurrentLevelId == 0x10) {
            g_LoopEvents |= 4;
            return 1;
        }
        if (g_GameInfo.f18 & 0x400000) {
            g_GameState.f0[g_CurPlayer]++;
        }
        if (--g_GameState.f0[g_CurPlayer] == 0) {
            g_GameState.f4 = 3;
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
    extern Actor_eceb8 *Actor_Find(const char *);
    extern s32 g_LoopFlags;

    Cam_801298f0 *view;
    s32 y0;
    if (g_LoopMode != 7 && g_LoopMode != 0) {
        return 0;
    }
    if (cut_scene_camera_name != g_CableCamName) {
        Actor_eceb8 *actor = Actor_Find(cut_scene_camera_name);
        g_FixedCamPos = actor->pos;
        g_LoopFlags |= 8;
        L3d_UpdateTriggers();
    }
    Camera_StartCutscene(0, cut_scene_camera_name);
    view = &g_Viewport0View;
    World_SetViewAspect(1.3176471f);
    view->f20 = 49.330357f;
    view->f14 = ((s32)Subtitles_LayoutHeight() * 0xAA) / 224;
    y0 = ((s32)Subtitles_LayoutHeight() - view->f14) / 2;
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
    extern s32 g_LoopEvents;
    extern s32 g_LoopFlags;
    extern S_1216e0_u7 g_GameState;

    Cam_801298f0 *view;
    if (g_PlayerCraftVars.f180 & 0x380000) {
        if (--g_GameState.f0[g_CurPlayer] == 0) {
            g_GameState.f4 = 3;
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
    view->f14 = Subtitles_LayoutHeight();
    view->f20 = 65.0f;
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
    if (g_PlayerCraftVars.f180 & 0x780000) {
        hud_target_entry_update();
        g_LoopMode = 1;
        g_LoopSubState = 1;
        g_LoopTimer = 0.0f;
        g_LoopEvents &= ~2;
    }
    return 1;
}
