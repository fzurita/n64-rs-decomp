/* Merged Pure-C TU: ovl0/actors/actor_aat (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum DishState {
    DISH_IDLE  = 0,
    DISH_ALIVE = 1,
    DISH_DYING = 2
} DishState;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    u8 pad0[0x34];
    f32 radius_inv_base;
    u8 pad38[0xC];
    f32 bound_radius;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    u8 pad4[0x24];
    Mat3x4 mat;
} ModelInst;
typedef struct {
    u8 pad0[0x1C];
    Mat3x4 mat;
} PartInst;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 rot[4];
    Vec3f trans;
} PartDef;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    u8 pad34[0x6C - 0x34];
    s32 health;
    s32 destroyCounter;
    s32 destroyCounterDelta;
    s32 destroyFlag;
    s32 destroyFlagState;
    s32 destroyExtraArg0;
    s32 destroyExtraArg1;
    u8 pad88[4];
    s32 team;
    s32 isPriorityTarget;
    f32 track_speed;
    s32 spin_mode;
    s32 target_arg;
    f32 cone;
    f32 range;
} SpawnCfg;
typedef struct {
    u16 obj_id;
    u16 pad2;
    u16 pad4;
    u16 dmg;
} HitArg;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    F5_PTR_CELL(ModelInst) model;
    F5_PTR_CELL(SpawnCfg) cfg;
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(PartInst) part1;
    F5_PTR_CELL(PartInst) part2;
    F5_PTR_CELL(PartDef) part1_def;
    F5_PTR_CELL(PartDef) part2_def;
    f32 bound_r;
    f32 scale;
    f32 yaw;
    f32 pitch;
    f32 pivot_y;
    f32 spin_speed;
    u16 g0;
    u16 g1;
    u16 g2;
    u16 g3;
    s32 snd_handle;
    u8 pad70[0xB0 - 0x70];
    u8 snd_active;
    u8 state;
    u16 timer;
    u8 fire_fx[0x20];
} TurretData;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(TurretData) data;
    F5_PTR_CELL(TurretData) pos_ptr;
    F5_PTR_CELL(ModelInst) model_ptr;
    u8 pad10[6];
    u16 id;
} ObjHandle;

extern const char k_radardish_model_name[];
extern const char k_radardish_node_top_tran[];
extern const char k_radardish_node_dish[];
extern u8 g_InFrontend;
extern u16 g_ObjListIds[];
extern u16 g_ObjListMisc;
extern u8 g_ScriptByteTurret3;

extern f64 fabs(f64);
extern s32 Rand_Next(void);
extern f32 float_fmod_wrap(f32, f32);
extern void hal_MtxIdentity(Mat3x4 *);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void matrix_scale_mul(Mat3x4 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat3x4 *, f32);
extern void rot_matrix_angle_neg_call(Mat3x4 *, f32);
extern void rot_matrix_angle_fill(Mat3x4 *, f32);
extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);
extern void quat_to_matrix_convert_b(Mat3x4 *, f32 *);
extern u16 actor_list_add(u16, ObjHandle *);
extern void actor_list_remove(u16, ObjHandle *);
extern void actor_destroy(u16);
extern s32 level_obj_in_despawn_range(TurretData *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern PartInst *hob_inst_find_node_by_name(ModelInst *, const char *, void *);
extern void pose_to_mtx34_scaled(Mat3x4 *, TurretData *, f32);
extern void pose_set_euler(TurretData *, f32, f32, f32);
extern void Shockwave_Spawn(TurretData *);
extern void ion_spark_spawn(Vec3f *, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void coll_model_world_center_get(ModelInst *, Vec3f *);
extern void shadow_spawn_static_decal(TurretData *, f32, f32, s32);
extern s32 Sfx_AttachCraftGlows(void *, void *);
extern void model_flares_submit(void *, ModelInst *, void *);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void Sfx_SpawnDebris(Vec3f *, Vec3f *, f32, f32, f32);
extern void shockwave_spawn(s32, void *, void *, void *, f32, f32, f32, f32);
extern void Sfx_FreeGlows(void *, ModelInst *);
extern void Sfx_AnimateGlows(void *, ModelInst *, f32);
extern u16 dust_cloud_emitter_spawn(void *, u16, f32, f32, f32, f32);
extern void weapon_hit_fx_spawn(void *);
extern void sndAddEmitter(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern s32 _sndRemoveEmitter(void *);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern void RadarDish_UpdateMove(TurretData *, f32);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(void *);
extern void Speech_Stub(s32);
extern s32 Ai_ForwardHit(void *, void *);
extern s32 ai_acquire_target(void *, s32, s32, f32);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern s32 ai_get_hp(void *);
extern s32 ai_sub_hp(void *, s32);
extern F5_RET_ABI(s16, s32) ai_get_faction(void *);
extern void ai_clear_target(void *);
extern void actor_entry_mark_dead(ObjHandle *);
extern void Ai_CountMode1(ObjHandle *);
extern s32 Ai_InitHealth(void *, void *, void *);
extern void Ai_SetMode(void *, s32);
extern void ai_target_cone_init(void *, f32, f32, f32, f32);
void RadarDish_InitVars(ObjHandle *obj);

s32 RadarDish_Handler(ObjHandle *obj, u16 msg, void *msg_data) {
    TurretData *data = F5_PTR_GET(obj->data, TurretData);

    switch (msg) {
    case MSG_CREATE: {
        SpawnCfg *cfg = (SpawnCfg *)msg_data;
        f32 inv_r;
        F5_PTR_SET(data->cfg, SpawnCfg, cfg);
        F5_PTR_SET(data->model, ModelInst, hob_inst_create(k_radardish_model_name));
        data->pos.x = cfg->pos.x;
        data->pos.y = cfg->pos.y;
        data->pos.z = cfg->pos.z;
        pose_set_euler(data, cfg->rot.x, cfg->rot.y + 180.0f, cfg->rot.z);
        data->vel.x = data->vel.y = data->vel.z = 0.0f;
        inv_r = 1.0f / F5_PTR_GET(F5_PTR_GET(data->model, ModelInst)->def, ModelDef)->radius_inv_base;
        data->scale = inv_r * cfg->scale.x;
        hal_MtxSetScale(&F5_PTR_GET(data->model, ModelInst)->mat, inv_r * cfg->scale.x, inv_r * cfg->scale.y, inv_r * cfg->scale.z);
        sincos_rotate_buffer_scaled(&F5_PTR_GET(data->model, ModelInst)->mat, cfg->rot.x);
        rot_matrix_angle_neg_call(&F5_PTR_GET(data->model, ModelInst)->mat, cfg->rot.y + 180.0f);
        rot_matrix_angle_fill(&F5_PTR_GET(data->model, ModelInst)->mat, cfg->rot.z);
        vec3_add_inplace(&F5_PTR_GET(data->model, ModelInst)->mat, data->pos.x, data->pos.y, data->pos.z);
        F5_PTR_SET(obj->pos_ptr, TurretData, data);
        F5_PTR_SET(obj->model_ptr, ModelInst, F5_PTR_GET(data->model, ModelInst));
        data->g0 = actor_list_add(g_ObjListIds[0x1C / 2], obj);
        data->g1 = actor_list_add(g_ObjListIds[(cfg->team == 1) ? (0x26 / 2) : ((cfg->team == 0) ? (0x28 / 2) : (0x2A / 2))], obj);
        data->pivot_y = (data->scale / 0.05f) * -4.0f;
        F5_PTR_SET(data->part1, PartInst, hob_inst_find_node_by_name(F5_PTR_GET(data->model, ModelInst), k_radardish_node_top_tran, &data->part1_def));
        F5_PTR_SET(data->part2, PartInst, hob_inst_find_node_by_name(F5_PTR_GET(data->model, ModelInst), k_radardish_node_dish, &data->part2_def));
        data->g2 = actor_list_add(g_ObjListIds[(cfg->team == 1) ? (0xE / 2) : (0x12 / 2)], obj);
        if (cfg->isPriorityTarget != 0) {
            data->g3 = actor_list_add(g_ObjListIds[(cfg->team == 1) ? (0x1A / 2) : (0x18 / 2)], obj);
        } else {
            data->g3 = 0xFFFF;
        }
        data->bound_r = F5_PTR_GET(F5_PTR_GET(data->model, ModelInst)->def, ModelDef)->bound_radius * data->scale;
        data->yaw = 0.0f;
        data->pitch = 0.0f;
        data->timer = 0;
        data->snd_active = 0;
        actor_ai_create(&data->ai, 0, obj, RadarDish_InitVars, 0);
        Sfx_AttachCraftGlows(data->fire_fx, F5_PTR_GET(data->model, ModelInst));
        return 1;
    }
    case MSG_DESTROY:
        if (data->snd_active == 1) {
            data->snd_active = 0;
            _sndRemoveEmitter(&data->snd_handle);
        }
        Ai_OnDestroyed(F5_PTR_GET(data->ai, void), ai_get_hp(F5_PTR_GET(data->ai, void)) <= 0, F5_PTR_GET(data->cfg, SpawnCfg), 0, &F5_PTR_GET(data->cfg, SpawnCfg)->destroyCounter);
        actor_ai_destroy(&data->ai);
        Sfx_FreeGlows(data->fire_fx, F5_PTR_GET(data->model, ModelInst));
        hob_inst_destroy(F5_PTR_GET(data->model, ModelInst));
        return 1;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)msg_data;
        switch (data->state) {
        case DISH_IDLE:
            break;
        case DISH_ALIVE:
            if (g_ScriptByteTurret3 == 1) {
                if (F5_PTR_GET(data->cfg, SpawnCfg)->spin_mode != 0) {
                    data->yaw = float_fmod_wrap(data->yaw + data->spin_speed * (dt * 30.0f), 360.0f);
                } else {
                    ai_acquire_target(F5_PTR_GET(data->ai, void), F5_PTR_GET(data->cfg, SpawnCfg)->target_arg, 6, dt);
                    RadarDish_UpdateMove(data, dt);
                }
            }
            break;
        case DISH_DYING: {
            Vec3f center;
            Vec3f ppos;
            Vec3f pvel;
            f32 sc20;
            s32 i;
            s32 n;
            coll_model_world_center_get(F5_PTR_GET(data->model, ModelInst), &center);
            sc20 = data->scale * 20.0f;
            ion_spark_spawn(&center, data->bound_r * 3.0f);
            Shockwave_Spawn(data);
            shockwave_spawn(0x8002, &center, 0, 0, sc20 * 0.75f, sc20 * 1.2f, 1.0f, 0.4f);
            dust_cloud_emitter_spawn(&center, 0xFFFF, 1.6f, sc20 * 2.5f, 1.5f, 1.0f);
            n = (s16)Rand_Next() % 3 + 7;
            for (i = 0; i < n; i++) {
                f32 a, b, c;
                random_cone_dir(&ppos, &pvel, data->bound_r / 3.0f, 0x3C, 0, 0);
                ppos.x += center.x;
                ppos.y += center.y;
                ppos.z += center.z;
                vec3_scale_random_range(&pvel, 1.5f, 3.0f);
                a = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                b = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 42.666668f)) + 2.5);
                c = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + 0.2f);
                Sfx_SpawnDebris(&ppos, &pvel, a, b, c);
            }
            shadow_spawn_static_decal(data, data->scale * 35.0f, data->scale * 35.0f, 0xC);
            sndAddEmitter(0, &data->pos, &data->vel, 24.0f, 0.5f, 0, 0x25, 0x7F, 0x50);
            actor_destroy(obj->id);
            return 1;
        }
        }
        if (level_obj_in_despawn_range(data) != 0) {
            data->timer = 0;
        } else {
            data->timer++;
            if ((s16)data->timer >= 0x15) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        actor_ai_despawn_if_flagged(F5_PTR_GET(data->ai, void));
        if (data->fire_fx[0] != 0xFF) {
            Sfx_AnimateGlows(data->fire_fx, F5_PTR_GET(data->model, ModelInst), *(f32 *)msg_data);
        }
        return 1;
    }
    case MSG_DRAW: {
        PartDef *pd;
        Mat3x4 *pm;

        pd = F5_PTR_GET(data->part1_def, PartDef);
        pm = &F5_PTR_GET(data->part1, PartInst)->mat;
        hal_MtxIdentity(pm);
        if (pd->flags & 1) {
            vec3_add_inplace(pm, -pd->pivot.x, -pd->pivot.y, -pd->pivot.z);
        }
        if (pd->flags & 2) {
            matrix_scale_mul(pm, pd->scale.x, pd->scale.y, pd->scale.z);
        }
        if (pd->flags & 4) {
            quat_to_matrix_convert_b(pm, pd->rot);
        }
        rot_matrix_angle_neg_call(pm, data->yaw);
        if ((pd->flags & 9) == 9) {
            vec3_add_inplace(pm, pd->trans.x + pd->pivot.x, pd->trans.y + pd->pivot.y, pd->trans.z + pd->pivot.z);
        } else if ((pd->flags & 9) == 8) {
            vec3_add_inplace(pm, pd->trans.x, pd->trans.y, pd->trans.z);
        } else if (pd->flags & 1) {
            vec3_add_inplace(pm, pd->pivot.x, pd->pivot.y, pd->pivot.z);
        }

        pd = F5_PTR_GET(data->part2_def, PartDef);
        pm = &F5_PTR_GET(data->part2, PartInst)->mat;
        hal_MtxIdentity(pm);
        if (pd->flags & 1) {
            vec3_add_inplace(pm, -pd->pivot.x, -pd->pivot.y, -pd->pivot.z);
        }
        if (pd->flags & 2) {
            matrix_scale_mul(pm, pd->scale.x, pd->scale.y, pd->scale.z);
        }
        if (pd->flags & 4) {
            quat_to_matrix_convert_b(pm, pd->rot);
        }
        sincos_rotate_buffer_scaled(pm, data->pitch);
        if ((pd->flags & 9) == 9) {
            vec3_add_inplace(pm, pd->trans.x + pd->pivot.x, pd->trans.y + pd->pivot.y, pd->trans.z + pd->pivot.z);
        } else if ((pd->flags & 9) == 8) {
            vec3_add_inplace(pm, pd->trans.x, pd->trans.y, pd->trans.z);
        } else if (pd->flags & 1) {
            vec3_add_inplace(pm, pd->pivot.x, pd->pivot.y, pd->pivot.z);
        }

        pose_to_mtx34_scaled(&F5_PTR_GET(data->model, ModelInst)->mat, data, data->scale);
        if (Model_Draw(F5_PTR_LOAD(msg_data, void), F5_PTR_GET(data->model, ModelInst), data, data->bound_r) != 0 && data->fire_fx[0] != 0xFF) {
            model_flares_submit(data->fire_fx, F5_PTR_GET(data->model, ModelInst), msg_data);
        }
        if (data->snd_active != 0) {
            sndUpdateEmitter(&data->snd_handle, &data->pos, &data->vel, 0x64);
        }
        return 1;
    }
    case MSG_HIT: {
        HitArg *hit = (HitArg *)msg_data;
        if (ai_get_hp(F5_PTR_GET(data->ai, void)) > 0) {
            weapon_hit_fx_spawn(msg_data);
            sndAddEmitter(0, &data->pos, &data->vel, 20.0f, 0.5f, 0, 0x29, 0x7F, 0x50);
            if (ai_get_faction(F5_PTR_GET(data->ai, void)) == 1 && g_InFrontend == 0) {
                Speech_Stub(0x1F4);
            }
            if (ai_sub_hp(F5_PTR_GET(data->ai, void), hit->dmg) <= 0) {
                data->state = 2;
                actor_list_remove(data->g0, obj);
                actor_list_remove(data->g1, obj);
                actor_list_remove(data->g2, obj);
                if (data->g3 != 0xFFFF) {
                    actor_list_remove(data->g3, obj);
                }
                actor_list_add(g_ObjListMisc, obj);
                Actor_ApplyFlags(F5_PTR_GET(data->cfg, SpawnCfg)->destroyFlag, F5_PTR_GET(data->cfg, SpawnCfg)->destroyFlagState, F5_PTR_GET(data->cfg, SpawnCfg)->destroyCounter, F5_PTR_GET(data->cfg, SpawnCfg)->destroyCounterDelta, F5_PTR_GET(data->cfg, SpawnCfg)->destroyExtraArg0, F5_PTR_GET(data->cfg, SpawnCfg)->destroyExtraArg1);
                Ai_CountMode1(obj);
                ai_clear_target(F5_PTR_GET(data->ai, void));
                actor_entry_mark_dead(obj);
                if (data->snd_active == 1) {
                    data->snd_active = 0;
                    _sndRemoveEmitter(&data->snd_handle);
                }
            }
        }
        if (hit->obj_id != 0xFFFF) {
            actor_destroy(hit->obj_id);
        }
        return 1;
    }
    case MSG_FORWARD_HIT:
        Ai_ForwardHit(obj, msg_data);
        return 1;
    }
    return 1;
}

void RadarDish_InitVars(ObjHandle *obj) {
    TurretData *rdish = F5_PTR_GET(obj->data, TurretData);
    rdish->state = 1;
    rdish->spin_speed = F5_PTR_GET(rdish->cfg, SpawnCfg)->track_speed;
    Ai_InitHealth(F5_PTR_GET(rdish->ai, void), &F5_PTR_GET(rdish->cfg, SpawnCfg)->health, F5_PTR_GET(rdish->cfg, SpawnCfg));
    ai_target_cone_init(F5_PTR_GET(rdish->ai, void), F5_PTR_GET(rdish->cfg, SpawnCfg)->cone, F5_PTR_GET(rdish->cfg, SpawnCfg)->range, 0.0f, 0.0f);
    Ai_SetMode(F5_PTR_GET(rdish->ai, void), F5_PTR_GET(rdish->cfg, SpawnCfg)->team);
}
