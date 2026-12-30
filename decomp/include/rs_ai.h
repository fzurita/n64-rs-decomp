#ifndef RS_AI_H
#define RS_AI_H

/* AI lifecycle, flight path, and targeting prototypes */
#include "types.h"
#include "rs_math.h"
#include "rs_types.h"

extern f32 AiMove_AvoidTerrain(Vec3f *, Vec3f *, u16, u16 *, f32, f32, f32 *, Vec3f *, u8, u8 *);
extern s32 AiMove_StartFollow(void *, const u8 *, f32, f32, s32);
extern void AiMove_Update(void *, f32);
extern void Ai_CountMode1(GameObj *);
extern u8 Ai_FindTargetNear(void *, f32, s32);
extern s32 Ai_ForwardHit(void *, void *);
extern s32 Ai_GetChoice(void *, s32, void *);
extern s32 Ai_GetRandomChoice(void *, void *);
extern s32 Ai_InitHealth(void *, void *, void *);
extern u8 Ai_IsVisible(Vec3f *, f32);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern u8 Ai_ReturnFalse(void *, s32);
extern void Ai_SaveState(void *, void *);
extern void Ai_SetMode(void *, s32);
extern u8 Ai_TargetInCone(void *, f32, f32);
extern s32 AnimSystem_Init(void);
extern void *AnimSystem_Load(void *);
extern s32 AnimSystem_Shutdown(void);
extern s32 GameEvents_Add(s32, u8, u8, u8, s32, s32);
extern s32 GameEvents_Reset(void);
extern s32 GameEvents_Update(f32);
extern s32 GameLoop_AddDeferredCall(s32, f32);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern void actor_ai_despawn_if_flagged(void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_pool_init(void);
extern void actor_ai_pool_shutdown(void);
extern void actor_entry_clear_dead(void *);
extern void actor_entry_mark_dead(void *);
extern s32 ai_acquire_target(void *, s32, s32, f32);
extern void ai_apply_aim_spread(void *, void *, s32);
extern u8 ai_check_line_of_fire(void *, void *, void *, f32 *);
extern u8 ai_check_line_of_fire_offset(void *, void *, f32, s32, f32 *);
extern void ai_clear_target(void *);
extern u16 ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
extern F5_RET_ABI(s16, s32) ai_get_faction(void *);
extern s32 ai_get_hp(void *);
extern f32 ai_get_hp_percent(void *);
extern s16 ai_get_target_id(void *);
extern void *ai_get_target_pose(void *, void *);
extern f32 ai_get_weapon_rate_scale(void *);
extern u8 ai_has_valid_target(void *);
extern u8 ai_is_target_in_alt_cone(void *);
extern u8 ai_is_target_in_cone(void *);
extern void ai_movement_stop(void *);
extern void ai_path_apply_impulse(void *, void *);
extern s32 ai_path_attach_ex(void *, void *, f32, f32, f32, f32, f32);
extern u8 ai_path_attach_keep_state(void *, void *, f32, f32, f32, f32, f32);
extern f32 ai_path_get_speed(void *);
extern f32 ai_path_set_hover_height(void *, f32);
extern void ai_path_set_speed(void *, f32, f32, f32, u8);
extern s32 ai_path_set_trail_params(void *, f32, u8, u8, u8, s32);
extern s32 ai_path_set_turbulence(void *, f32, f32, f32);
extern void ai_path_trigger_pitch_up(void *);
extern void ai_path_update_flags(void *, s32, s32);
extern void ai_predict_target_pos(void *, void *, f32, Vec3f *);
extern s32 ai_set_weapon_rate_scale(void *, f32);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern void ai_set_weapon_sub_delay(void *, f32, s32);
extern s32 ai_sub_hp(void *, s32);
extern void ai_target_cone_init(void *, f32, f32, f32, f32);
extern void ai_turn_toward_lead_target(void *, void *, f32, f32);
extern void ai_update_weapon(void *, f32, f32, s32);
extern u8 ai_wander_box_init(void *, void *, f32, f32);
extern s32 ai_wander_box_set_random(void *, f32, f32, f32, f32, f32);
extern u8 ai_wander_sphere_init(void *, void *, f32, f32);
extern s32 ai_wander_sphere_set_random(void *, f32, f32, f32, f32, f32);
extern void ai_weapon_burst_update(void *, void *, f32, f32);
extern void ai_weapon_slot_init(void *, f32, f32, f32, f32, void *, f32, f32, f32);
extern f32 pose_angle_and_axis_to_point(ObjFrame *, ObjFrame *, Vec3f *);
extern s32 spatial_cone_query_entities(void *);

#endif /* RS_AI_H */
