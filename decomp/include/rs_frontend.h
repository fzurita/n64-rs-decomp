#ifndef RS_FRONTEND_H
#define RS_FRONTEND_H

/* Frontend, hangar, cutscenes, and mission script prototypes */
#include "types.h"
#include "rs_math.h"
#include "rs_types.h"

extern void Backdrop_CopyTileIds(void *, void *, u16);
extern void *Backdrop_GetLayer(void *);
extern void Backdrop_Release(void *);
extern void Backdrop_SetPosition(void *, s16, s16);
extern void Bridge_ApplyTransform(void *, void *, void *, void *, f32);
extern void Bridge_Init(s32, u32, u32);
extern u32 Bridge_Run(void);
extern void Bridge_Shutdown(void);
extern void Cheat_StartMedalCutscene(void *, s32);
extern u8 Craft_GetSecondaryWeapon(u8, u8, u8);
extern void *Cutscene_NoOp(void);
extern u8 Cutscene_SpawnTurretActor(char *, void *, Vec3f *, u8);
extern void Fade_Begin(void *, void *, f32);
extern void *Fade_CreateLayer(s16, s16);
extern void Fade_End(void *, void *);
extern void Fade_Init(void);
extern u8 Fade_IsActive(void);
extern u8 Fade_Update(void *, void *, f32);
extern void FettMain_FruteLoop(s32, s32, s32);
extern u8 Frontend_GetLastBiography(u8);
extern char *Frontend_GetTurretModelName(u8);
extern void Frontend_Run(void *, s32, s32);
extern void *Hangar_ExtractModelName(char *);
extern void Hangar_Init(u8, u8, u32, u8);
extern u32 Hangar_Run(u8);
extern void Hangar_Shutdown(void);
extern void Level_CallEnd(void);
extern void Level_CallInit(void);
extern void Level_CallStart(void);
extern void Level_CallUpdate(f32);
extern u32 Level_GetCraftMask(u8);
extern u32 Level_GetCraftMaskBasic(u8);
extern void Medals_UpdateCheatUnlocks(void *);
extern s32 Script_ActorFollowPathB(void *, void *);
extern s32 Script_AddCounter(s32, s32);
extern s32 Script_AddDeferredCall(void *, f32);
extern s32 Script_AddEvent(s32, u8, u8, u8, s32);
extern s32 Script_DamageActor(void *, s32);
extern f32 Script_DistanceToActor(void *);
extern void Script_FailMission(void);
extern void Script_ForceBoxSong(const char *, s32);
extern f32 Script_GetActorAiValue(s32);
extern s32 Script_GetActorHealth(void *);
extern s32 Script_GetCounter(s32);
extern s32 Script_GetDifficulty(void);
extern s32 Script_GetFlag(s32);
extern f32 Script_GetPlayerHeight(void);
extern f32 Script_GetTimer(s32);
extern s32 Script_IsRetry(void);
extern void Script_PlayCutscene(void *);
extern void Script_PlayJingle(s32);
extern void Script_QueueBoxSong(void *, s32);
extern s16 Script_Random(s32);
extern void Script_Say(s32);
extern void Script_SayDelayed(s32, f32);
extern void Script_SendToActor(void *, f32, s32, f32);
extern void Script_SetBonusBit(s32);
extern s32 Script_SetByte7041c0(s32, u8);
extern void Script_SetByte7041de(s32);
extern s32 Script_SetCounter(s32, s32);
extern s32 Script_SetFlag(s32, u8);
extern void Script_SetFlags(void *, s8);
extern void Script_SetObjectiveBit(s32, s32);
extern f32 Script_SetTimer(s32, f32);
extern void Script_SetVar70406c(f32);
extern void Script_StopSpeech(void);
extern void Script_WinMission(void);
extern void Scroller_RequestStop(void *);
extern void *SpeechQueue_Create(void *, f32, s8);
extern u8 SpeechQueue_Update(void *, f32);
extern void Title_MainRun(u8, u8);
extern void Title_Run(u8, void *, u8, u8);
extern void backdrop_gradient_tex_init(f32);
extern void *backdrop_jpeg_create(void *, s32, s16, s16, s32, s32);
extern void backdrop_shadow_create(void *, void *, f32, u8);
extern void backdrop_shadow_update(void *, void *, void *, f32);
extern f32 frame_timer_step_dt(void);
extern u8 jpeg_stream_is_done(u8 *);
extern u8 jpeg_stream_request(void *, void *);
extern void jpeg_stream_start(u8);
extern void jpeg_stream_stop(void);
extern u8 medal_calc_accuracy_pct(void *);
extern u8 medal_calc_rank_from_levels(u8 *);
extern u8 medal_eval_criteria_mask(void *, void *);
extern u8 medal_eval_level_tier(u8, void *);
extern void medal_info_load(void);
extern void ui_credits_run(u8);
extern void ui_hangar_viewer_run(u8, u8);
extern void ui_jukebox_run(u8);
extern void ui_layer_shadow_create(void *, void *, void *, u16, s32, f32, u8);
extern void ui_layer_shadow_update(void *, void *, void *, f32);
extern void ui_legal_screen_run(u8);

#endif /* RS_FRONTEND_H */
