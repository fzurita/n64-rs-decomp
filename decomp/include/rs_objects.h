#ifndef RS_OBJECTS_H
#define RS_OBJECTS_H

/* Actor manager and world object prototypes */
#include "types.h"
#include "rs_math.h"
#include "rs_types.h"
#include "rs_actor_mgr.h"

extern void Actor_ApplyEventResult(void *, s32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void *Actor_Find(void *);
extern s32 Actor_GetStageCount(void *, s32);
extern s32 Actor_LoadModels(void);
extern s32 Actor_ReturnTrue(void);
extern u16 Actor_Spawn(void *);
extern F5_RET_ABI(u16, s32) Actor_SpawnAlt(void *);
extern void Atpt_ResetLevel(void);
extern void Convoy_ResetLevel(void);
extern s32 Destroyable_Handler(void *, u16, void *);
extern void Devastator_OnAiReset_B(void *);
extern void Devastator_ResetLevel(void);
extern s32 Devastator_ShieldGenActorHandler(void *, u16, void *);
extern void Devastator_ShieldGenHandler(void *);
extern void Devastator_SplitDebris(void *, void *);
extern s32 Devastator_TurretHandler(void *, u16, void *);
extern void Devastator_UpdateDebrisFall(void *, f32);
extern void Devastator_UpdateMove(void *, f32);
extern void Devastator_UpdateState(void *, f32);
extern void Devastator_UpdateTilt(void *, f32);
extern s32 Devastator_VortexHandler(void *, u16, void *);
extern void L3d_UpdateTriggers(void);
extern void L3d_UpdateTriggersAt(void *);
extern void Map_AllocNode(void *, void *);
extern s32 NonDestructible_Handler(void *, u16, void *);
extern void ObjLists_Create(void);
extern s32 PlayerAtst_Handler(void *, u16, void *);
extern s32 Player_GetCraftType(s32);
extern Vec3f *Player_GetFrame(s32);
extern ObjFrame *Player_GetFrame2(s32);
extern u16 Player_GetObjId(s32);
extern u16 *Player_GetZoneList(s32);
extern s32 PowerGen_Handler(void *, u16, void *);
extern void RadarDish_UpdateMove(void *, f32);
extern u16 Ref_GetId(u16);
extern s32 Shield_FxHandler(void *, u16, void *);
extern s32 Shield_Handler(void *, u16, void *);
extern void Shield_LoadPalette(void);
extern void SoundBox_ResetAll(void);
extern u16 TowCable_FindNearestLeg(f32, f32 *, ObjFrame *, u32 *);
extern s32 Trooper_GunCallback(void *);
extern void Trooper_UpdateFollowLeader(void *, f32);
extern void Trooper_UpdateMove(void *, f32);
extern s32 actor_comm_tower_handler(void *, u16, void *);
extern void actor_delayed_fx_handler(void *);
extern s32 level_obj_check_spawn_cond(void *);
extern s32 level_obj_in_despawn_range(void *);
extern void *level_objects_load(void *);
extern void level_objects_unload(void);

#endif /* RS_OBJECTS_H */
