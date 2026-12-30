#ifndef RS_FX_H
#define RS_FX_H

/* FX, explosions, particles, weapons, and camera prototypes */
#include "types.h"
#include "rs_math.h"
#include "rs_types.h"

extern void Camera_Control(void);
extern void Camera_Frame(f32);
extern void Camera_Init(void);
extern void Camera_InitSlots(void);
extern void Camera_OnRespawn(s32);
extern void Camera_RenderViews(void);
extern void Camera_ResetDrawList(void);
extern void Camera_SetMode(s32, s32, u8);
extern void Camera_SetPosEuler(void *, void *, void *);
extern void Camera_Setup(s32, s32, s32);
extern void Camera_StartCutscene(s32, const char *);
extern void Camera_StartDeathView(CraftVars *);
extern void Camera_StartExplodeView(CraftVars *);
extern void Camera_StartTowCutscene(s32);
extern void Camera_TrackObject(s32, u16);
extern void Camera_UpdateCraft(s32, f32, f32, void *, f32, f32);
extern void Camera_UpdateTowView(s32, f32);
extern void *Glow_Create(ModelInst *);
extern void Glow_Draw(void *, void *, f32);
extern s32 Glow_Handler(void *, u16, void *);
extern u16 Glow_LoadTexture(void *);
extern void Glow_MapCanopy(void *, void *, Vec3f *);
extern s32 Laser_Create(void *, u32, void *);
extern void Particle_AttachEmitter(u16, u16, void *, f32);
extern u16 SfxObj_Detach(void *, void *, void *);
extern void SfxObj_GetWorldMatrix(void *, Mat3x4 *);
extern void SfxObj_InitDetachParams(void *);
extern void Sfx_AnimateGlows(void *, void *, f32);
extern s32 Sfx_AttachCraftGlows(void *, void *);
extern void Sfx_FreeGlows(void *, ModelInst *);
extern void Sfx_Init(void);
extern void Sfx_SpawnDebris(void *, void *, f32, f32, f32);
extern u16 Sfx_SpawnSmokePuff(void *, f32, f32);
extern void Sfx_UpdateLevelStrikes(void);
extern void Shadow_LoadMaterial(s32);
extern void Shockwave_Spawn(void *);
extern void Shockwave_SpawnType(void *, s32);
extern u16 Weapon_FindTargetNear(void *, u16, f32, u16, u16, void *);
extern s32 actor_debris_chunk_handler(void *, u16, void *);
extern void actor_local_to_world_pos(u16, void *, void *);
extern s32 actor_ribbon_trail_handler(void *, u16, void *);
extern s32 actor_scorch_decal_handler(void *, u16, void *);
extern s32 actor_shockwave_handler(void *, u16, void *);
extern s32 actor_water_spray_handler(void *, u16, void *);
extern s32 bomb_actor_handler(void *, u32, void *);
extern void craft_wake_spawn(u16, void *, f32, f32, f32, f32, f32, Vec3f *, f32);
extern void craft_wake_spawn_alt(u16, Vec3f *, f32, f32, f32, f32, f32, Vec3f *, f32);
extern u16 debris_chunk_spawn(f32, f32, f32, f32, s16);
extern u16 debris_trail_emitter_create(u16, void *, f32, f32, f32);
extern u16 dust_cloud_emitter_spawn(void *, u16, f32, f32, f32, f32);
extern void explosion_spawn(Vec3f *);
extern void explosion_spawn_tiny(Vec3f *, f32);
extern void explosions_init(void);
extern void fb_reinit_then_dc0_lock_sequence(void);
extern void fx_predict_position(void *, void *, void *, f32);
extern void fx_random_dir_toward_camera(void *, void *, f32, s32, s32, u8);
extern u16 glow_pulse_spawn(Vec3f *, u16, f32, f32, f32, f32, f32, f32, f32, f32);
extern u16 glow_pulse_spawn_simple(Vec3f *, u16, f32, f32, f32);
extern void ground_shockwave_spawn(Vec3f *, f32);
extern void ion_flash_spawn(void *, f32, f32, void *);
extern void ion_spark_spawn(void *, f32);
extern s32 missile_actor_handler(void *, u32, void *);
extern void missile_sound_pool_init(void);
extern void model_flares_submit(void *, ModelInst *, void *);
extern void particle_emitter_add_force_field(u16, void *);
extern void particle_emitter_cfg_init(void *, void *, s32);
extern u16 particle_emitter_create(void *);
extern void particle_emitter_destroy(u16);
extern void particle_emitter_set_pos(u16, Vec3f *);
extern void particles_init(void);
extern void particles_shutdown(void);
extern void quad_particle_palettes_init(void);
extern void random_cone_dir(void *, void *, f32, s32, s32, s32);
extern u16 ribbon_trail_spawn(u16, f32, s32, Vec3f *, u8 *, s32, s32);
extern F5_RET_ABI(u16, s32) ribbon_trail_spawn_hardpoint(u16, f32, u8, void *, u8, u32 *, s32);
extern void ribbon_trail_stop(u16);
extern Shadow *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, void *, void *);
extern void shadow_spawn_static_decal(void *, f32, f32, s32);
extern void shadow_tex_table_init(void);
extern void shockwave_spawn(s32, void *, void *, void *, f32, f32, f32, f32);
extern void shockwave_spawn_flat(void *, void *, void *, f32, f32);
extern void shockwave_spawn_oriented(void *, void *, void *, f32, f32, f32);
extern void shockwave_spawn_raw(s32, void *, void *, f32, f32, f32);
extern void smoke_puff_spawn(Vec3f *, f32, void *);
extern u16 smoke_trail_emitter_spawn(void *, u16, f32, f32, f32, f32);
extern void spark_arc_actor_spawn(void *, u16, f32, u8);
extern void spark_arc_spawn_between(u16, void *, void *, void *, f32);
extern void vec3_scale_random_range(void *, f32, f32);
extern void water_splash_spawn(void *, f32, f32, f32, f32, f32);
extern u16 water_spray_spawn_at_actor(u16, f32 *);
extern F5_RET_ABI(u16, s32) weapon_fire_projectile(s32, u16, ObjFrame *, void *, u16, f32, f32);
extern void weapon_hit_fx_spawn(void *);
extern s32 weapon_impact_fx_spawn(Vec3f *, Vec3f *, u16, s32);
extern void weapons_init(void);
extern void weapons_shutdown(void);

#endif /* RS_FX_H */
