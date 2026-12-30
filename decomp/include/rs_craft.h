#ifndef RS_CRAFT_H
#define RS_CRAFT_H

/* Player craft, cockpit, contrails, and towcable prototypes */
#include "types.h"
#include "rs_math.h"
#include "rs_types.h"

extern void *Cockpit_FindNamed(const char *);
extern void Cockpit_GetClipRange(f32 *, f32 *);
extern f32 Cockpit_GetHideTimer(void);
extern void Cockpit_GetMatrix(void *);
extern s32 Cockpit_Handler(void *, u16, void *);
extern void Cockpit_HitShake(void *, Vec3f *, f32);
extern u8 Craft_Collide(void *, f32, f32 *, f32 *, f32 *, u8 *);
extern u16 Craft_FindAimTargetW(void *, Vec3f *, u16, f32, f32, f32);
extern void Craft_Fly(void *, f32);
extern void Craft_FreeAttached(CraftVars *);
extern f32 Craft_GetMinHeight(void);
extern void Craft_InitSpeed(void *);
extern u8 Craft_IsBoosting(s32);
extern void Craft_OnHit(CraftVars *, void *);
extern void Craft_PlaceAtStart(void *, void *);
extern void Craft_ResetSayOnce(s32);
extern s32 Craft_SayOnce(s32, u16);
extern void Craft_SayWarning(s32, u16);
extern void Craft_SetKnockback(s32, Vec3f *);
extern void Craft_StopForceEffects(CraftVars *);
extern s32 EngineSound_Handler(void *, u16, void *);
extern void FF_PlayEffect(void *, void *, void *);
extern void Speeder_Control(void *, f32);
extern void Speeder_NotifyCableCut(void);
extern void TowCable_Attach(ObjFrame *, void *, u8 *);
extern void TowCable_CheckTarget(s32);
extern u8 TowCable_CheckWrap(Vec3f *, u8 *, ObjFrame *, f32, u8 *);
extern void TowCable_Create(void);
extern void TowCable_Draw(void *);
extern void TowCable_Free(void);
extern s32 TowCable_GetSerial(void);
extern u8 TowCable_IsIdle(void);
extern void TowCable_Release(void);
extern void TowCable_Reset(void);
extern void TowCable_Update(void *, void *, f32);
extern void TowCable_Wrap(void);
extern void Trails_Create(CraftVars *, s32, void *);
extern void craft_cfg_init_gian(void *, s32, u16);
extern void craft_contrail_disable(s32);
extern void craft_contrail_free(s32);
extern u8 craft_contrail_get_prev_trigger(s32);
extern f32 craft_contrail_get_timer(s32);
extern void craft_contrail_reset(s32);
extern void craft_contrail_set_trigger(s32, s32, f32);
extern void craft_contrail_stop_all(s32);
extern void craft_contrail_update(s32, f32);
extern void craft_play_force_effect(CraftVars *, s32);
extern u16 weapon_find_autoaim_target(void *, Vec3f *, u16, f32, f32, f32, u8);

#endif /* RS_CRAFT_H */
