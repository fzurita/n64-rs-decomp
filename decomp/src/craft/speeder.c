/* Merged Pure-C TU: ovl0/rs3d/camera_core (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
#include "rs_enums.h"

typedef struct {
    CraftVars craft;
    u32 nextHeader;
} PlayerCraftSlot;
typedef struct {
    f32 q[4];
} Quat;
typedef struct {
    s32 player;
    f32 brakeT[2];
    F5_PTR_CELL(ModelNode) partNode[4];
    F5_PTR_CELL(void) partInfo[4];
    u8 towing;
    u8 slow;
    u8 wrap_said;
    u8 cables_left;
    ObjFrame anchor[4];
    u16 leg_id;
    u32 leg_corner;
    f32 wrap_time;
    Vec3f attach_pos;
    u8 cable_state[2];
    u8 laps;
    u16 aim_id;
    Vec3f aim_pos;
    u8 secondary_latch;
} SpeederVars;
typedef struct {
    u16 obj_id;
    s32 serial;
    u8 pad8[0x10];
    u8 kind;
} TowMsg;
typedef struct { u8 pad[0x18]; s8 kind; u8 pad2[7]; } Msg20;
extern s32 g_speeder_laser_params;
extern Vec3f g_speeder_cockpit_gun_offsets[];
extern f32 g_WarningTimer;
extern u16 g_CtrlBindings[][18];
extern s32 g_LoopFlags;
extern GameInfo g_GameInfo;
extern PadState g_PadStates[];
extern PlayerCraftSlot g_PlayerCraftVars[];
extern u8 g_CameraTracking;
extern s32 g_speeder_trail_params;
extern PlayerEntry g_Players[];
extern u16 g_ObjListIds[];
extern F5_PTR_CELL(SpeederVars) g_SpeederVars;
extern PlayerView g_Viewports[];

extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern F5_RET_ABI(u16, s32) weapon_fire_projectile(s32, u16, ObjFrame *, void *, u16, f32, f32);
extern void sndAddEmitter(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void FF_PlayEffect(void *, void *, void *);
extern f64 fabs(f64);
extern s32 Rand_Next(void);
extern void Camera_SetMode(s32, s32, u8);
extern void Camera_UpdateTowView(s32, f32);
extern void Camera_TrackObject(s32, u16);
extern void Camera_StartTowCutscene(s32);
extern s32 sndFXStart(s32, s32, s32);
extern u8 TowCable_CheckWrap(Vec3f *, u8 *, ObjFrame *, f32, u8 *);
extern s32 TowCable_GetSerial(void);
extern void TowCable_Attach(ObjFrame *, void *, u8 *);
extern void TowCable_Release(void);
extern void TowCable_Wrap(void);
extern u8 TowCable_IsIdle(void);
extern void craft_play_force_effect(CraftVars *, s32);
extern void Craft_SayWarning(s32, u16);
extern s32 Craft_SayOnce(s32, u16);
extern void Craft_ResetSayOnce(s32);
extern u16 Craft_FindAimTargetW(Vec3f *, Vec3f *, u16, f32, f32, f32);
extern u16 TowCable_FindNearestLeg(f32, f32 *, ObjFrame *, u32 *);
extern u8 hud_target_update(s32, f32, Vec3f *, void *, s32, u16 *, u16);
extern void craft_contrail_update(s32, f32);
extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern u16 actor_list_add(u16, void *);
extern void actor_destroy(u16);
extern u16 actor_create(void *, void *, s32, s32);
extern s32 Glow_Handler(void *, u16, void *);
extern void *hob_inst_create(void *);
extern void hob_inst_destroy(void *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void hob_inst_release_slot(void *);
extern void *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, void *, void *);
extern void craft_cfg_init_gian(SpeederVars *, s32, u16);
extern void Speeder_Control(SpeederVars *, f32);
extern void TowCable_Draw(void *);
extern void TowCable_Create(void);
extern void TowCable_Free(void);
extern void TowCable_CheckTarget(s32);
extern void Craft_PlaceAtStart(CraftVars *, void *);
extern void Craft_OnHit(CraftVars *, void *);
extern void Craft_StopForceEffects(CraftVars *);
extern void Craft_FreeAttached(CraftVars *);
extern s32 EngineSound_Handler(void *, u16, void *);
extern void hud_target_reticle_update(s32, void *, void *);
extern void hud_target_emitter_cleanup(void);
extern u8 hud_target_craft_state(s32);
extern void hud_target_entry_reset(void);
extern void Trails_Create(CraftVars *, s32, void *);
extern void craft_contrail_free(s32);
extern void craft_contrail_reset(s32);
extern s32 Player_GetCraftType(s32);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern s32 actor_send_msg(u16, u32, void *);
extern void TowCable_Update(void *, void *, f32);

static __inline__ void speeder_aim_dir(SpeederVars *vars, ObjFrame *shot) {
    if (vars->aim_id != 0xFFFF) {
        Vec3f dir;
        Vec3f axis;
        Quat rot;
        f32 ang;
        dir.x = vars->aim_pos.x - shot->pos.x;
        dir.y = vars->aim_pos.y - shot->pos.y;
        dir.z = vars->aim_pos.z - shot->pos.z;
        hal_VecNormalize(&dir);
        ang = math_acos_via_asin_complement(three_component_dot_product(&shot->fwd, &dir)) * 57.295776f;
        hal_VecCross(&axis, &shot->fwd, &dir);
        drive_trig_pair_step(&rot, &axis, ang * 0.6f);
        dir = shot->fwd;
        quat_rotate_vector(&rot, &dir, &shot->fwd);
        dir = shot->up;
        quat_rotate_vector(&rot, &dir, &shot->up);
    }
}

void camera_slerp_look_at_leveled(SpeederVars *vars, CraftVars *craft, f32 dt) {
    ObjFrame shot;
    ObjFrame mtx;
    Vec3f mid;

    if (F5_PTR_GET(g_Viewports[craft->player].cam, CamMode)->mode == 3) {
        hob_inst_get_hardpoint(F5_PTR_GET(craft->inst, void), "ab", 0, &shot, &mtx, 0);
        FF_PlayEffect(&shot, &g_speeder_cockpit_gun_offsets[0], craft);
        speeder_aim_dir(vars, &shot);
        weapon_fire_projectile(0, craft->objId, &shot, &g_speeder_laser_params, 1, 12.5f, craft->damageScale);
        mid = shot.pos;
        hob_inst_get_hardpoint(F5_PTR_GET(craft->inst, void), "ab", 1, &shot, &mtx, 1);
        FF_PlayEffect(&shot, &g_speeder_cockpit_gun_offsets[1], craft);
        speeder_aim_dir(vars, &shot);
        weapon_fire_projectile(0, craft->objId, &shot, &g_speeder_laser_params, 1, 12.5f, craft->damageScale);
    } else {
        hob_inst_get_hardpoint(F5_PTR_GET(craft->inst, void), "ab", 0, &shot, &mtx, 0);
        weapon_fire_projectile(0, craft->objId, &shot, &g_speeder_laser_params, 1, 12.5f, craft->damageScale);
        mid = shot.pos;
        hob_inst_get_hardpoint(F5_PTR_GET(craft->inst, void), "ab", 1, &shot, &mtx, 1);
        weapon_fire_projectile(0, craft->objId, &shot, &g_speeder_laser_params, 1, 12.5f, craft->damageScale);
    }
    mid.x = (shot.pos.x + mid.x) * 0.5f;
    mid.y = (shot.pos.y + mid.y) * 0.5f;
    mid.z = (shot.pos.z + mid.z) * 0.5f;
    sndAddEmitter(NULL, &mid, &craft->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
}

void Speeder_Update(SpeederVars *vars, f32 dt) {
    ObjFrame hook;
    TowMsg msg;
    f32 dist;
    u16 target;
    CraftVars *cv = &g_PlayerCraftVars[vars->player].craft;

    if ((*(&g_PlayerCraftVars[cv->player].craft.statusFlags) & 1) != 0) {
        if (cv->refireTimer > 0.0f) {
            cv->refireTimer -= dt;
        } else if ((g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player][13]) != 0) {
            cv->refireTimer += cv->refireDelay;
            camera_slerp_look_at_leveled(vars, cv, cv->refireDelay);
        }
        hob_inst_get_hardpoint(F5_PTR_GET(cv->inst, void), "scnd", 0, &hook, 0, 0);
        if (vars->towing == 0 && g_WarningTimer <= 0.0f) {
            vars->leg_id = TowCable_FindNearestLeg(2.5f, &dist, vars->anchor, &vars->leg_corner);
            if (vars->leg_id != 0xFFFF) {
                Craft_SayOnce(g_GameInfo.level != 0xF ? 0x125 : 0x209, 9);
            } else {
                Craft_ResetSayOnce(g_GameInfo.level != 0xF ? 0x125 : 0x209);
            }
        }

        if ((g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player][14]) != 0) {
            if (vars->secondary_latch == 0) {
                vars->secondary_latch = 1;
                if (vars->towing == 0 && TowCable_IsIdle() != 0) {
                    if (vars->cables_left != 0) {
                        vars->leg_id = TowCable_FindNearestLeg(2.5f, &dist, vars->anchor, &vars->leg_corner);
                        if (vars->leg_id != 0xFFFF && fabs((f64)(vars->anchor[0].pos.y - cv->pos.y)) <= 1.5) {
                            TowCable_Attach(&hook, NULL, vars->cable_state);
                            vars->towing = 1;
                            vars->slow = 1;
                            vars->wrap_said = 0;
                            vars->wrap_time = 0.0f;
                            vars->laps = 0;
                            vars->attach_pos = cv->pos;
                            sndAddEmitter(NULL, &vars->anchor[0].pos, &vars->anchor[0].vel, 20.0f, 0.2f, 0, 0x69, 0x78, 0x3C);
                            craft_play_force_effect(cv, 9);
                            Camera_TrackObject(cv->player, vars->leg_id);
                            msg.kind = 0xC;
                            actor_send_msg(vars->leg_id, 9, &msg);
                            if (vars->cables_left != 0xFF) {
                                vars->cables_left--;
                            }
                        } else {
                            vars->slow = 0;
                        }
                    }
                    sndFXStart(0x66, 0x5A, 0xFF);
                } else if (vars->towing != 0) {
                    goto release;
                }
            }
        } else {
            vars->secondary_latch = 0;
        }

        if (0) {
        release:
            if (vars->slow != 0) {
                msg.kind = 0xD;
                actor_send_msg(vars->leg_id, 9, &msg);
                craft_play_force_effect(cv, 0xA);
            }
            TowCable_Release();
            vars->towing = 0;
            vars->slow = 0;
            Camera_SetMode(cv->player, (s32)cv->cameraMode, 1);
            g_LoopFlags &= ~0x100;
        }
        if (vars->towing != 0) {
            Camera_UpdateTowView(cv->player, dt);
        }
        TowCable_Update(&hook, vars->anchor, dt);
        if (vars->slow != 0) {
            if (TowCable_CheckWrap(&cv->pos, vars->cable_state, vars->anchor, 3.2f, &vars->laps) == 0 ||
                fabs((f64)(vars->attach_pos.y - cv->pos.y)) > (f64)2.6f) {
                goto release;
            }
            if (vars->laps >= 3) {
                vars->wrap_time += dt;
            }
            if (vars->laps == 2 && vars->wrap_said == 0) {
                vars->wrap_said = 1;
                Craft_SayWarning(g_GameInfo.level != 0xF ? 0x12A : 0x20E, 9);
            }
            if (vars->wrap_time > 0.5f) {
                msg.kind = 0xE;
                msg.obj_id = cv->objId;
                msg.serial = TowCable_GetSerial();
                actor_send_msg(vars->leg_id, 9, &msg);
                TowCable_Wrap();
                vars->towing = 0;
                vars->slow = 0;
                if ((Rand_Next() & 7) == 0) {
                    Craft_SayWarning(g_GameInfo.level != 0xF ? 0x128 : 0x20C, 9);
                } else {
                    Craft_SayWarning(g_GameInfo.level != 0xF ? 0x128 : 0x20C, 9);
                }
                craft_play_force_effect(cv, 0xA);
                Camera_StartTowCutscene(cv->player);
                g_LoopFlags &= ~0x100;
            }
        }
    }
    hud_target_update(0, dt, &cv->pos, F5_PTR_GET(cv->inst, void), 0, &target, cv->objId);
    target = Craft_FindAimTargetW(&cv->pos, &vars->aim_pos, vars->aim_id, 10.0f, 0.987f, 12.5f);
    if (target != 0xFFFF) {
        vars->aim_id = target;
    } else {
        vars->aim_id = 0xFFFF;
    }
    craft_contrail_update(0, dt);
}

s32 Speeder_Handler(GameObj *obj, u16 msg, void *param) {
    SpeederVars *vars = F5_PTR_GET(obj->data, SpeederVars);
    CraftVars *cv;

    if (g_CameraTracking != 0) {
        switch (msg) {
            case MSG_DESTROY:
                cv = &g_Players[vars->player].craft;
                Craft_FreeAttached(cv);
                heap_free(F5_PTR_GET(cv->shadow, void));
                hob_inst_destroy(F5_PTR_GET(cv->inst, void));
                hud_target_emitter_cleanup();
                craft_contrail_free(0);
                TowCable_Free();
                break;
            case MSG_UPDATE: {
                Mat3x4 mat;
                cv = &g_Players[vars->player].craft;
                hob_inst_get_hardpoint(F5_PTR_GET(cv->inst, void), "scnd", 0, &mat, 0, 0);
                TowCable_Update(&mat, vars->anchor, *(f32 *)param);
                craft_contrail_update(0, *(f32 *)param);
                break;
            }
            case MSG_DRAW:
                cv = &g_Players[vars->player].craft;
                hob_inst_release_slot(F5_PTR_GET(cv->inst, void));
                TowCable_Draw(param);
                break;
            case MSG_NOTE:
                if (((TowMsg *)param)->kind == 14) {
                    TowCable_CheckTarget(((TowMsg *)param)->serial);
                }
                break;
        }
    } else {
        if (msg != 2 && (g_LoopFlags & 4) != 0) {
            return 1;
        }
    switch (msg) {
        case MSG_CREATE: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)param;

            vars = (SpeederVars *)heap_alloc(0x120, 0);
            F5_PTR_SET(obj->data, SpeederVars, vars);
            cv = &g_Players[(s32)params[0]].craft;
            F5_PTR_SET(g_SpeederVars, SpeederVars, vars);
            F5_PTR_SET(cv->inst, void, hob_inst_create("snowspeeder"));
            cv->objId = obj->id;
            F5_PTR_SET(obj->inst, void, F5_PTR_GET(cv->inst, void));
            F5_PTR_SET(obj->frame, void, &cv->pos);
            if (params[0] >= 0.0f) {
                g_Players[(s32)params[0]].playerObjId = obj->id;
                cv->player = (s32)params[0];
                status = 1;
            } else {
                status = 0;
            }
            Craft_PlaceAtStart(cv, NULL);
            craft_cfg_init_gian(vars, (s32)params[0], status);
            cv->secondaryType = hud_target_craft_state(0);
            TowCable_Create();
            Trails_Create(cv, 0, &g_speeder_trail_params);
            actor_list_add(g_ObjListIds[1], obj);
            actor_list_add(g_ObjListIds[14], obj);
            F5_PTR_SET(cv->shadow, void, shadow_mesh_alloc(0.125f, 0.125f, 4));
            sound_params[0] = obj->id;
            sound_params[1] = cv->craftType;
            actor_create(EngineSound_Handler, sound_params, 1, 100);
            actor_create(Glow_Handler, &obj->id, 1, 100);
            break;
        }
        case MSG_RESET:
            cv = &g_Players[vars->player].craft;
            cv->invulnTimer = 2.0f;
            cv->statusFlags = (cv->statusFlags & ~0x20) | 0x40;
            Craft_PlaceAtStart(cv, &cv->pos);
            craft_cfg_init_gian(vars, cv->player, 0x40);
            hud_target_entry_reset();
            craft_contrail_reset(0);
            break;
        case MSG_DESTROY:
            cv = &g_Players[vars->player].craft;
            Craft_StopForceEffects(cv);
            Craft_FreeAttached(cv);
            heap_free(F5_PTR_GET(cv->shadow, void));
            hob_inst_destroy(F5_PTR_GET(cv->inst, void));
            hud_target_emitter_cleanup();
            craft_contrail_free(0);
            TowCable_Free();
            break;
        case MSG_UPDATE:
            Speeder_Control(vars, *(f32 *)param);
            Speeder_Update(vars, *(f32 *)param);
            break;
        case MSG_NOTE:
            if (((TowMsg *)param)->kind == 14) {
                TowCable_CheckTarget(((TowMsg *)param)->serial);
            }
            break;
        case MSG_HIT: {
            HitMsg *hit = (HitMsg *)param;
            Craft_OnHit(&g_Players[vars->player].craft, hit);
            if (hit->sourceId != 0xFFFF) {
                actor_destroy(hit->sourceId);
            }
            break;
        }
        case MSG_DRAW: {
            DrawMsgArgs *da = (DrawMsgArgs *)param;
            cv = &g_Players[vars->player].craft;
            hob_inst_release_slot(F5_PTR_GET(cv->inst, void));
            if ((cv->statusFlags & 0x100) == 0) {
                if (F5_PTR_GET(g_Viewports[cv->player].cam, CamMode)->mode != 3) {
                    Model_Draw(F5_PTR_GET(da->view, void), F5_PTR_GET(cv->inst, void), &cv->pos, 1.0f);
                    if ((cv->statusFlags & 0x80) == 0) {
                        shadow_mesh_submit(F5_PTR_GET(da->drawList[1], void), F5_PTR_GET(da->view, void), &cv->pos, F5_PTR_GET(cv->shadow, void));
                    }
                }
                hud_target_reticle_update(0, da, &cv->pos);
                TowCable_Draw(da);
            }
            break;
        }
    }
    }
    return 1;
}

void Speeder_NotifyCableCut(void) {
    Msg20 msg;

    if (Player_GetCraftType(0) == 4 && F5_PTR_GET(g_SpeederVars, SpeederVars)->towing != 0 && F5_PTR_GET(g_SpeederVars, SpeederVars)->slow != 0) {
        msg.kind = 0xD;
        actor_send_msg(F5_PTR_GET(g_SpeederVars, SpeederVars)->leg_id, 9, &msg);
    }
}
