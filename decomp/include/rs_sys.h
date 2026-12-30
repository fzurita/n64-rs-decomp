#ifndef RS_SYS_H
#define RS_SYS_H

/* Engine tasks, level loading, config, and cheat prototypes */
#include "types.h"
#include "rs_math.h"
#include "rs_types.h"

extern u8 Cheat_Apply(s32, s32, u8 *);
extern u8 Cheat_IsSavable(u8);
extern s32 Ctrl_ButtonBitIndex(u16);
extern void Ctrl_Update(f32);
extern f32 Demo_GetFrameTime(f32);
extern void Demo_RestoreSettings(void);
extern void Demo_Start(u8);
extern void Demo_UseHighRes(void);
extern void GameLoop_CreatePlayerCraft(s32 *);
extern void GameLoop_ModeDeath(f32);
extern void GameLoop_ModeEndingLose(f32);
extern void GameLoop_ModeEndingWin(f32);
extern void GameLoop_ModeNop(f32);
extern void GameLoop_ModeQuitFade(f32);
extern void GameLoop_ResetPlayerState(void);
extern u32 Level_GetFarTerrainFlags(void);
extern u32 Level_GetNearTerrainFlags(void);
extern u32 Level_GetSkyDomeFlags(void);
extern u32 Level_GetSkyStripFlags(void);
extern u16 Subtitles_LayoutHeight(void);
extern u16 Subtitles_LayoutWidth(void);
extern s32 drive_completion_release(s32, s32, void *, s32);
extern void *drive_sync_wait_result(s32);
extern s32 engine_task_alloc(u16, u32, u8, void *);
extern s32 engine_task_destroy(s32);
extern u8 engine_task_roster_and_id_counter_zero(void);
extern s32 engine_task_set_priority(s32, u8);
extern s32 engine_task_start(s32);
extern s32 engine_task_yield(s32);
extern u8 get_disk_complete_flag(void);
extern u8 gsys_GetMsgResult(u16 *);
extern u8 gsys_IsQuitRequested(void);
extern s32 gsys_PutbackMsg(s32, void *);
extern void level_config_apply_display(void);
extern s32 level_config_get_extra_map_nodes(void);
extern s32 level_config_get_flag(s32);
extern void level_config_get_sky_horizon_rgb(u8 *);
extern F5_RET_ABI(s16, s32) level_config_get_sky_skirt_height(void);
extern f32 level_config_get_sky_y_div(void);
extern f32 level_config_get_sky_y_off(void);
extern void level_config_get_sky_zenith_rgba(Color4 *);
extern s32 level_config_get_tile_cache_size(void);
extern s32 level_load_core_dispatch(void *, void *, void *);
extern void level_load_init(void);
extern void level_run_main_loop(void);
extern void level_unload_cleanup(void);
extern s32 motor_rumble_start(void *);
extern void overlay_load_by_id(s32);
extern void *prof_draw(void *, u32, s16, u8, u8, u8);
extern s32 prof_end(void);
extern u32 prof_get_time(void);
extern void prof_set_enabled(s32);
extern void prof_start(void);
extern void *queue_sync_acquire_gate(s32);
extern void shadow_system_init(void);
extern void timer_thread_start(s32, s32);
extern void tv_boot_flag_latch_apply(void);
extern f32 vi_time_ratio_sample(void);

#endif /* RS_SYS_H */
