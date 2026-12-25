/* Merged Pure-C TU: ovl0/rs3d/camera_core (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
} Mat3x4;
typedef struct {
    f32 q[4];
} Quat;
typedef struct {
    s32 player;
    u8 pad4[0x28];
    u8 towing;
    u8 slow;
    u8 wrap_said;
    u8 cables_left;
    Vec3f anchor;
    u8 pad3C[0x18];
    Vec3f anchor_vel;
    u8 pad60[0xF0 - 0x60];
    u16 leg_id;
    u16 padF2;
    u32 leg_corner;
    f32 wrap_time;
    Vec3f attach_pos;
    u8 cable_flags;
    u8 pad109;
    u8 laps;
    u8 pad10B;
    u16 aim_id;
    u16 pad10E;
    Vec3f aim_pos;
    u8 secondary_latch;
} SpeederVars;
typedef struct {
    F5_PTR_CELL(void) model;
    Vec3f pos;
    u8 pad10[0x28 - 0x10];
    Vec3f vel;
    u8 pad34[0xB6 - 0x34];
    u16 obj_id;
    s32 player;
    u8 padBC[0x160 - 0xBC];
    f32 refire_timer;
    f32 refire_delay;
    u8 pad168[0x16C - 0x168];
    f32 damage_scale;
    u8 pad170[0x180 - 0x170];
    u16 status_flags;
    u8 pad182[0x1C8 - 0x182];
    s32 camera_mode;
    u8 pad1CC[0x2A0 - 0x1CC];
} CraftSlot;
typedef struct {
    u32 pad0;
    u16 mode;
} CamMode;
typedef struct {
    u32 pad0;
    F5_PTR_CELL(CamMode) cam;
    u8 pad8[0x144 - 8];
} PlayerView;
typedef struct {
    u16 obj_id;
    u16 pad2;
    s32 serial;
    u8 pad8[0x10];
    u8 kind;
    u8 pad19[3];
} TowMsg;
typedef struct {
    u16 buttons;
    u8 pad2[4];
} PadState;
typedef struct {
    f32 m[12];
} Mat3x4Flat;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(s32) vars;
    F5_PTR_CELL(void) frame;
    F5_PTR_CELL(void) inst;
    u8 pad10[6];
    u16 id;
} GameObj;
typedef struct {
    F5_PTR_CELL(void) inst;
    u8 body[0xB0];
    u16 craft_type;
    u16 obj_id;
    s32 player;
    F5_PTR_CELL(void) shadow;
    u8 padC0[0x178 - 0xC0];
    s32 secondary_type;
    s32 pad17C;
    u16 status_flags;
    u16 pad182;
    f32 invuln_timer;
    u8 pad188[0x29C - 0x188];
} PlayerCraftSlot;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    PlayerCraftSlot craft;
} PlayerEntry;
typedef struct {
    F5_PTR_CELL(void) view;
    s32 pad4;
    F5_PTR_CELL(void) draw_list;
} DrawArgs;
typedef struct {
    u16 source_id;
} HitMsg;
typedef struct {
    s32 pad0;
    s32 f4;
    u8 pad8[0x10];
    u8 f18;
} Msg9;
typedef struct { u8 pad[0x18]; s8 f18; u8 pad2[7]; } Msg20;
extern s32 g_speeder_laser_params;
extern Vec3f g_speeder_cockpit_gun_offsets[];
extern f32 g_WarningTimer;
extern u16 g_CtrlBindings[][18];
extern s32 g_LoopFlags;
extern u8 g_GameInfo;
extern PadState g_PadStates[];
extern CraftSlot g_PlayerCraftVars[];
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
extern F5_RET_ABI(u16, s32) weapon_fire_projectile(s32, u16, Mat3x4 *, void *, u16, f32, f32);
extern void sndAddEmitter(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern void FF_PlayEffect(void *, void *, void *);
extern f64 fabs(f64);
extern s32 Rand_Next(void);
extern void Camera_SetMode(s32, s32, u8);
extern void Camera_UpdateTowView(s32, f32);
extern void Camera_TrackObject(s32, u16);
extern void Camera_StartTowCutscene(s32);
extern s32 sndFXStart(s32, s32, s32);
extern u8 TowCable_CheckWrap(Vec3f *, u8 *, Vec3f *, f32, u8 *);
extern s32 TowCable_GetSerial(void);
extern void TowCable_Attach(Mat3x4 *, void *, u8 *);
extern void TowCable_Release(void);
extern void TowCable_Wrap(void);
extern u8 TowCable_IsIdle(void);
extern void craft_play_force_effect(CraftSlot *, s32);
extern void Craft_SayWarning(s32, u16);
extern s32 Craft_SayOnce(s32, u16);
extern void Craft_ResetSayOnce(s32);
extern u16 Craft_FindAimTargetW(Vec3f *, Vec3f *, u16, f32, f32, f32);
extern u16 TowCable_FindNearestLeg(f32, f32 *, Vec3f *, u32 *);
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
extern void craft_cfg_init_gian(s32 *, s32, u16);
extern void Speeder_Control(s32 *, f32);
extern void TowCable_Draw(void *);
extern void TowCable_Create(void);
extern void TowCable_Free(void);
extern void TowCable_CheckTarget(s32);
extern void Craft_PlaceAtStart(PlayerCraftSlot *, void *);
extern void Craft_OnHit(PlayerCraftSlot *, void *);
extern void Craft_StopForceEffects(PlayerCraftSlot *);
extern void Craft_FreeAttached(PlayerCraftSlot *);
extern s32 EngineSound_Handler(void *, u16, void *);
extern void hud_target_reticle_update(s32, void *, void *);
extern void hud_target_emitter_cleanup(void);
extern u8 hud_target_craft_state(s32);
extern void hud_target_entry_reset(void);
extern void Trails_Create(PlayerCraftSlot *, s32, void *);
extern void craft_contrail_free(s32);
extern void craft_contrail_reset(s32);
extern s32 Player_GetCraftType(s32);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern s32 actor_send_msg(u16, u32, void *);
extern void TowCable_Update(void *, void *, f32);

static __inline__ void speeder_aim_dir(SpeederVars *vars, Mat3x4 *shot) {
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

void camera_slerp_look_at_leveled(SpeederVars *arg0, CraftSlot *arg1, f32 arg2) {
    Mat3x4 shot;
    Mat3x4 mtx;
    Vec3f mid;

    if (F5_PTR_GET(g_Viewports[arg1->player].cam, CamMode)->mode == 3) {
        hob_inst_get_hardpoint(F5_PTR_GET(arg1->model, void), "ab", 0, &shot, &mtx, 0);
        FF_PlayEffect(&shot, &g_speeder_cockpit_gun_offsets[0], arg1);
        speeder_aim_dir(arg0, &shot);
        weapon_fire_projectile(0, arg1->obj_id, &shot, &g_speeder_laser_params, 1, 12.5f, arg1->damage_scale);
        mid = shot.pos;
        hob_inst_get_hardpoint(F5_PTR_GET(arg1->model, void), "ab", 1, &shot, &mtx, 1);
        FF_PlayEffect(&shot, &g_speeder_cockpit_gun_offsets[1], arg1);
        speeder_aim_dir(arg0, &shot);
        weapon_fire_projectile(0, arg1->obj_id, &shot, &g_speeder_laser_params, 1, 12.5f, arg1->damage_scale);
    } else {
        hob_inst_get_hardpoint(F5_PTR_GET(arg1->model, void), "ab", 0, &shot, &mtx, 0);
        weapon_fire_projectile(0, arg1->obj_id, &shot, &g_speeder_laser_params, 1, 12.5f, arg1->damage_scale);
        mid = shot.pos;
        hob_inst_get_hardpoint(F5_PTR_GET(arg1->model, void), "ab", 1, &shot, &mtx, 1);
        weapon_fire_projectile(0, arg1->obj_id, &shot, &g_speeder_laser_params, 1, 12.5f, arg1->damage_scale);
    }
    mid.x = (shot.pos.x + mid.x) * 0.5f;
    mid.y = (shot.pos.y + mid.y) * 0.5f;
    mid.z = (shot.pos.z + mid.z) * 0.5f;
    sndAddEmitter(NULL, &mid, &arg1->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
}

void Speeder_Update(SpeederVars *arg0, f32 arg1) {
    Mat3x4 hook;
    TowMsg msg;
    f32 dist;
    u16 target;
    CraftSlot *cv = &g_PlayerCraftVars[arg0->player];

    if ((*(u16 *)((u8 *)g_PlayerCraftVars + (u32)(cv->player * 0x2A0) + 0x180) & 1) != 0) {
        if (cv->refire_timer > 0.0f) {
            cv->refire_timer -= arg1;
        } else if ((g_PadStates[arg0->player].buttons & g_CtrlBindings[arg0->player][13]) != 0) {
            cv->refire_timer += cv->refire_delay;
            camera_slerp_look_at_leveled(arg0, cv, cv->refire_delay);
        }
        hob_inst_get_hardpoint(F5_PTR_GET(cv->model, void), "scnd", 0, &hook, 0, 0);
        if (arg0->towing == 0 && g_WarningTimer <= 0.0f) {
            arg0->leg_id = TowCable_FindNearestLeg(2.5f, &dist, &arg0->anchor, &arg0->leg_corner);
            if (arg0->leg_id != 0xFFFF) {
                Craft_SayOnce(g_GameInfo != 0xF ? 0x125 : 0x209, 9);
            } else {
                Craft_ResetSayOnce(g_GameInfo != 0xF ? 0x125 : 0x209);
            }
        }

        if ((g_PadStates[arg0->player].buttons & g_CtrlBindings[arg0->player][14]) != 0) {
            if (arg0->secondary_latch == 0) {
                arg0->secondary_latch = 1;
                if (arg0->towing == 0 && TowCable_IsIdle() != 0) {
                    if (arg0->cables_left != 0) {
                        arg0->leg_id = TowCable_FindNearestLeg(2.5f, &dist, &arg0->anchor, &arg0->leg_corner);
                        if (arg0->leg_id != 0xFFFF && fabs((f64)(arg0->anchor.y - cv->pos.y)) <= 1.5) {
                            TowCable_Attach(&hook, NULL, &arg0->cable_flags);
                            arg0->towing = 1;
                            arg0->slow = 1;
                            arg0->wrap_said = 0;
                            arg0->wrap_time = 0.0f;
                            arg0->laps = 0;
                            arg0->attach_pos = cv->pos;
                            sndAddEmitter(NULL, &arg0->anchor, &arg0->anchor_vel, 20.0f, 0.2f, 0, 0x69, 0x78, 0x3C);
                            craft_play_force_effect(cv, 9);
                            Camera_TrackObject(cv->player, arg0->leg_id);
                            msg.kind = 0xC;
                            actor_send_msg(arg0->leg_id, 9, &msg);
                            if (arg0->cables_left != 0xFF) {
                                arg0->cables_left--;
                            }
                        } else {
                            arg0->slow = 0;
                        }
                    }
                    sndFXStart(0x66, 0x5A, 0xFF);
                } else if (arg0->towing != 0) {
                    goto release;
                }
            }
        } else {
            arg0->secondary_latch = 0;
        }

        if (0) {
        release:
            if (arg0->slow != 0) {
                msg.kind = 0xD;
                actor_send_msg(arg0->leg_id, 9, &msg);
                craft_play_force_effect(cv, 0xA);
            }
            TowCable_Release();
            arg0->towing = 0;
            arg0->slow = 0;
            Camera_SetMode(cv->player, cv->camera_mode, 1);
            g_LoopFlags &= ~0x100;
        }
        if (arg0->towing != 0) {
            Camera_UpdateTowView(cv->player, arg1);
        }
        TowCable_Update(&hook, &arg0->anchor, arg1);
        if (arg0->slow != 0) {
            if (TowCable_CheckWrap(&cv->pos, &arg0->cable_flags, &arg0->anchor, 3.2f, &arg0->laps) == 0 ||
                fabs((f64)(arg0->attach_pos.y - cv->pos.y)) > (f64)2.6f) {
                goto release;
            }
            if (arg0->laps >= 3) {
                arg0->wrap_time += arg1;
            }
            if (arg0->laps == 2 && arg0->wrap_said == 0) {
                arg0->wrap_said = 1;
                Craft_SayWarning(g_GameInfo != 0xF ? 0x12A : 0x20E, 9);
            }
            if (arg0->wrap_time > 0.5f) {
                msg.kind = 0xE;
                msg.obj_id = cv->obj_id;
                msg.serial = TowCable_GetSerial();
                actor_send_msg(arg0->leg_id, 9, &msg);
                TowCable_Wrap();
                arg0->towing = 0;
                arg0->slow = 0;
                if ((Rand_Next() & 7) == 0) {
                    Craft_SayWarning(g_GameInfo != 0xF ? 0x128 : 0x20C, 9);
                } else {
                    Craft_SayWarning(g_GameInfo != 0xF ? 0x128 : 0x20C, 9);
                }
                craft_play_force_effect(cv, 0xA);
                Camera_StartTowCutscene(cv->player);
                g_LoopFlags &= ~0x100;
            }
        }
    }
    hud_target_update(0, arg1, &cv->pos, F5_PTR_GET(cv->model, void), 0, &target, cv->obj_id);
    target = Craft_FindAimTargetW(&cv->pos, &arg0->aim_pos, arg0->aim_id, 10.0f, 0.987f, 12.5f);
    if (target != 0xFFFF) {
        arg0->aim_id = target;
    } else {
        arg0->aim_id = 0xFFFF;
    }
    craft_contrail_update(0, arg1);
}

s32 Speeder_Handler(GameObj *arg0, u16 arg1, void *arg2) {
    s32 *vars = F5_PTR_GET(arg0->vars, s32);
    PlayerCraftSlot *cv;

    if (g_CameraTracking != 0) {
        switch (arg1) {
            case MSG_DESTROY:
                cv = &g_Players[*vars].craft;
                Craft_FreeAttached(cv);
                heap_free(F5_PTR_GET(cv->shadow, void));
                hob_inst_destroy(F5_PTR_GET(cv->inst, void));
                hud_target_emitter_cleanup();
                craft_contrail_free(0);
                TowCable_Free();
                break;
            case MSG_UPDATE: {
                Mat3x4Flat mat;
                cv = &g_Players[*vars].craft;
                hob_inst_get_hardpoint(F5_PTR_GET(cv->inst, void), "scnd", 0, &mat, 0, 0);
                TowCable_Update(&mat, vars + 0xC, *(f32 *)arg2);
                craft_contrail_update(0, *(f32 *)arg2);
                break;
            }
            case MSG_DRAW:
                cv = &g_Players[*vars].craft;
                hob_inst_release_slot(F5_PTR_GET(cv->inst, void));
                TowCable_Draw(arg2);
                break;
            case MSG_NOTE:
                if (((Msg9 *)arg2)->f18 == 14) {
                    TowCable_CheckTarget(((Msg9 *)arg2)->f4);
                }
                break;
        }
    } else {
        if (arg1 != 2 && (g_LoopFlags & 4) != 0) {
            return 1;
        }
    switch (arg1) {
        case MSG_CREATE: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)arg2;

            vars = (s32 *)heap_alloc(0x120, 0);
            F5_PTR_SET(arg0->vars, s32, vars);
            cv = &g_Players[(s32)params[0]].craft;
            F5_PTR_SET(g_SpeederVars, SpeederVars, (SpeederVars *)vars);
            F5_PTR_SET(cv->inst, void, hob_inst_create("snowspeeder"));
            cv->obj_id = arg0->id;
            F5_PTR_SET(arg0->inst, void, F5_PTR_GET(cv->inst, void));
            F5_PTR_SET(arg0->frame, void, cv->body);
            if (params[0] >= 0.0f) {
                g_Players[(s32)params[0]].player_obj_id = arg0->id;
                cv->player = (s32)params[0];
                status = 1;
            } else {
                status = 0;
            }
            Craft_PlaceAtStart(cv, NULL);
            craft_cfg_init_gian(vars, (s32)params[0], status);
            cv->secondary_type = hud_target_craft_state(0);
            TowCable_Create();
            Trails_Create(cv, 0, &g_speeder_trail_params);
            actor_list_add(g_ObjListIds[1], arg0);
            actor_list_add(g_ObjListIds[14], arg0);
            F5_PTR_SET(cv->shadow, void, shadow_mesh_alloc(0.125f, 0.125f, 4));
            sound_params[0] = arg0->id;
            sound_params[1] = cv->craft_type;
            actor_create(EngineSound_Handler, sound_params, 1, 100);
            actor_create(Glow_Handler, &arg0->id, 1, 100);
            break;
        }
        case MSG_RESET:
            cv = &g_Players[*vars].craft;
            cv->invuln_timer = 2.0f;
            cv->status_flags = (cv->status_flags & ~0x20) | 0x40;
            Craft_PlaceAtStart(cv, cv->body);
            craft_cfg_init_gian(vars, cv->player, 0x40);
            hud_target_entry_reset();
            craft_contrail_reset(0);
            break;
        case MSG_DESTROY:
            cv = &g_Players[*vars].craft;
            Craft_StopForceEffects(cv);
            Craft_FreeAttached(cv);
            heap_free(F5_PTR_GET(cv->shadow, void));
            hob_inst_destroy(F5_PTR_GET(cv->inst, void));
            hud_target_emitter_cleanup();
            craft_contrail_free(0);
            TowCable_Free();
            break;
        case MSG_UPDATE:
            Speeder_Control(vars, *(f32 *)arg2);
            Speeder_Update(vars, *(f32 *)arg2);
            break;
        case MSG_NOTE:
            if (((Msg9 *)arg2)->f18 == 14) {
                TowCable_CheckTarget(((Msg9 *)arg2)->f4);
            }
            break;
        case MSG_HIT: {
            HitMsg *hit = (HitMsg *)arg2;
            Craft_OnHit(&g_Players[*vars].craft, hit);
            if (hit->source_id != 0xFFFF) {
                actor_destroy(hit->source_id);
            }
            break;
        }
        case MSG_DRAW: {
            DrawArgs *da = (DrawArgs *)arg2;
            cv = &g_Players[*vars].craft;
            hob_inst_release_slot(F5_PTR_GET(cv->inst, void));
            if ((cv->status_flags & 0x100) == 0) {
                if (F5_PTR_GET(g_Viewports[cv->player].cam, CamMode)->mode != 3) {
                    Model_Draw(F5_PTR_GET(da->view, void), F5_PTR_GET(cv->inst, void), cv->body, 1.0f);
                    if ((cv->status_flags & 0x80) == 0) {
                        shadow_mesh_submit(F5_PTR_GET(da->draw_list, void), F5_PTR_GET(da->view, void), cv->body, F5_PTR_GET(cv->shadow, void));
                    }
                }
                hud_target_reticle_update(0, da, cv->body);
                TowCable_Draw(da);
            }
            break;
        }
    }
    }
    return 1;
}

void Speeder_NotifyCableCut(void) {
    Msg20 sp10;

    if (Player_GetCraftType(0) == 4 && F5_PTR_GET(g_SpeederVars, SpeederVars)->towing != 0 && F5_PTR_GET(g_SpeederVars, SpeederVars)->slow != 0) {
        sp10.f18 = 0xD;
        actor_send_msg(F5_PTR_GET(g_SpeederVars, SpeederVars)->leg_id, 9, &sp10);
    }
}
