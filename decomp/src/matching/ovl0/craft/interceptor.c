/* Merged Pure-C TU: ovl0/craft/interceptor (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    F5_PTR_CELL(void) inst;
    u8 body[0x24];
    f32 vel[3];
    u8 pad34[0x80];
    s16 craftType;
    u16 objId;
    s32 player;
    F5_PTR_CELL(void) shadow;
    f32 health;
    f32 maxHealth;
    f32 crashGrace;
    f32 yaw;
    f32 pitch;
    f32 roll;
    f32 yawRate;
    f32 pitchRate;
    f32 rollRate;
    f32 flipPitchRate;
    f32 speed;
    f32 targetSpeed;
    f32 accelStep;
    f32 decelStep;
    f32 turnScale;
    f32 bankTurnGain;
    f32 altitude;
    f32 ceilingHeight;
    f32 hoverHeight;
    f32 groundFollowScale;
    f32 rollGain;
    f32 pitchGain;
    f32 yawGain;
    f32 turnDamping;
    f32 bankLimit;
    f32 pitchLimit;
    f32 deadzoneX;
    f32 deadzoneY;
    f32 pitchRecoverRate;
    f32 levelRate;
    f32 hitRollKick;
    f32 rollImpulse;
    f32 rollImpulseDecay;
    f32 rollImpulseLimit;
    f32 hitPitchKick;
    f32 pitchImpulse;
    f32 pitchImpulseDecay;
    f32 pitchImpulseLimit;
    s16 gunIndex;
    u16 pad15A;
    s32 fireMode;
    f32 refireTimer;
    f32 refireDelay;
    f32 refireDelayMulti;
    f32 damageScale;
    f32 secondaryTimer;
    f32 secondaryRefireDelay;
    s32 secondaryType;
    s32 secondaryCharge;
    u16 statusFlags;
    u16 pad182;
    f32 invulnTimer;
    u8 pad188[0xC8];
    u8 orient[0x50];
} CraftInitVars;
typedef struct {
    s32 craft_idx;
    f32 speed_scale;
    u16 aim_id;
    u16 padA;
    f32 aim_pos[3];
} InterceptorInitVars;
typedef struct {
    s32 craft_idx;
    f32 speed_scale;
} CtrlVars;
typedef struct {
    u16 buttons;
    u8 stickX;
    u8 stickY;
    u16 status;
} PadState;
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
    s32 craft_idx;
    s32 pad4;
    u16 target_id;
    u16 padA;
    Vec3f target_pos;
} LaserArg;
typedef struct {
    u8 pad0[4];
    u16 mode;
} CamMode;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(CamMode) cam;
    u8 pad8[0x13C];
} PlayerView;
typedef struct {
    s32 craft_idx;
    s32 pad4;
    u16 aim_id;
    u16 padA;
    Vec3f aim_pos;
} CraftObjVars;
typedef struct {
    F5_PTR_CELL(void) inst;
    u8 body[0xB0];
    u16 craft_type;
    u16 obj_id;
    s32 player;
    F5_PTR_CELL(void) shadow;
    u8 padC0[0x158 - 0xC0];
    u16 gun_idx;
    u16 pad15A;
    s32 fire_mode;
    f32 refire_timer;
    f32 refire_delay;
    f32 refire_delay_multi;
    f32 damage_scale;
    u8 pad170[8];
    s32 secondary_type;
    s32 pad17C;
    u16 status_flags;
    u16 pad182;
    f32 invuln_timer;
    u8 pad188[0x29C - 0x188];
} CraftUpdateSlot;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftUpdateSlot craft;
} PlayerEntry;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(s32) vars;
    F5_PTR_CELL(void) frame;
    F5_PTR_CELL(void) inst;
    u8 pad10[6];
    u16 id;
} GameObj;
typedef struct {
    F5_PTR_CELL(void) view;
    s32 pad4;
    F5_PTR_CELL(void) draw_list;
} DrawArgs;
typedef struct {
    u16 source_id;
} HitMsg;

extern s32 g_GameProgressFlags;
extern PadState g_PadStates[];
extern s32 g_interceptor_laser_params;
extern Vec3f g_interceptor_cockpit_gun_offsets[];
extern PlayerView g_Viewports[];
extern s32 g_interceptor_trail_params;
extern s32 g_LoopFlags;
extern u16 g_ObjListIds[];
extern u16 g_CtrlBindings[][18];
extern f32 g_CtrlHeldTime[][16];
extern CraftInitVars g_PlayerCraftVars[];
extern PlayerEntry g_Players[];

extern void Craft_InitSpeed(void *);
extern s32 Ctrl_ButtonBitIndex(u16);
extern void Craft_Fly(CraftInitVars *, f32);
extern void Camera_UpdateCraft(s32, f32, f32, void *, f32, f32);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern F5_RET_ABI(u16, s32) weapon_fire_projectile(s32, u16, Mat3x4 *, void *, u16, f32, f32);
extern void FF_PlayEffect(void *, void *, void *);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern u16 Craft_FindAimTargetW(void *, Vec3f *, u16, f32, f32, f32);
extern u8 hud_target_update(s32, f32, void *, void *, u8, u16 *, u16);
extern void hud_target_fire(s32, u16, void *, void *, s32, u16, u16);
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
extern void Craft_PlaceAtStart(CraftUpdateSlot *, void *);
extern void Craft_OnHit(CraftUpdateSlot *, void *);
extern void Craft_StopForceEffects(CraftUpdateSlot *);
extern void Craft_FreeAttached(CraftUpdateSlot *);
extern s32 EngineSound_Handler(void *, u16, void *);
extern void hud_target_reticle_update(s32, void *, void *);
extern void hud_target_emitter_cleanup(void);
extern u8 hud_target_craft_state(s32);
extern void hud_target_entry_reset(void);
extern void Trails_Create(CraftUpdateSlot *, s32, void *);
extern void craft_contrail_free(s32);
extern void craft_contrail_reset(s32);

void Interceptor_Init(InterceptorInitVars *vars, s32 craftIdx, s16 statusFlags) {
    f32 maxHealth;
    CraftInitVars *cv;

    cv = &g_PlayerCraftVars[craftIdx];
    cv->statusFlags = statusFlags;
    vars->craft_idx = craftIdx;
    cv->craftType = 6;
    Craft_InitSpeed(cv);
    maxHealth = 50.0f;
    if (g_GameProgressFlags & 0x40) {
        maxHealth = 40.0f;
    }
    cv->health = maxHealth;
    cv->maxHealth = maxHealth;
    cv->speed = 3.375f;
    cv->targetSpeed = 3.375f;
    vars->speed_scale = 1.0f;
    cv->accelStep = 0.14999999f;
    cv->decelStep = 0.074999996f;
    cv->turnScale = 1.6f;
    cv->bankTurnGain = 2.0f;
    cv->ceilingHeight = 15.0f;
    cv->hoverHeight = 10.0f;
    cv->rollImpulse = 0.0f;
    cv->pitchImpulse = 0.0f;
    cv->rollGain = -35.0f;
    cv->pitchGain = -45.0f;
    cv->yawGain = 40.0f;
    cv->bankLimit = 60.0f;
    cv->pitchLimit = 180.0f;
    cv->pitchRecoverRate = 0.75f;
    cv->levelRate = 2.0f;
    cv->hitRollKick = 20.0f;
    cv->rollImpulseDecay = 10.0f;
    cv->rollImpulseLimit = 60.0f;
    cv->hitPitchKick = 10.0f;
    cv->pitchImpulseLimit = 40.0f;
    cv->turnDamping = 0.0f;
    cv->deadzoneX = 0.1f;
    cv->deadzoneY = 0.1f;
    cv->yawRate = 0.0f;
    cv->pitchRate = 0.0f;
    cv->rollRate = 0.0f;
    cv->gunIndex = 0;
    cv->pitchImpulseDecay = 5.0f;
    cv->refireTimer = 0.0f;
    cv->refireDelay = 0.08f;
    cv->refireDelayMulti = 0.32f;
    cv->secondaryTimer = 0.0f;
    cv->secondaryRefireDelay = 0.08f;
    g_CtrlHeldTime[vars->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[vars->craft_idx][12])] = 0.0f;
    vars->aim_id = 0xFFFF;
}

void Interceptor_Control(CtrlVars *vars, f32 dt) {
    CraftInitVars *cv = &g_PlayerCraftVars[vars->craft_idx];
    f32 cam_dist;
    f32 zoom;

    if ((*(&g_PlayerCraftVars[cv->player].statusFlags) & 1) != 0) {
        f32 target = cv->targetSpeed;
        cam_dist = 0.375f;

        if (((g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx][9]) != 0) &&
            ((g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx][12]) == 0)) {
            target -= 0.225f;
            cam_dist -= 0.375f;
        }
        if (target < 2.25f * vars->speed_scale) {
            target = 2.25f * vars->speed_scale;
        }
        target += g_CtrlHeldTime[vars->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[vars->craft_idx][12])] * 0.45f;
        {
            f32 unused = g_CtrlHeldTime[vars->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[vars->craft_idx][12])];
            if (unused > 1.0f) {
                unused = 1.0f;
            }
        }

        if (((g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx][9]) == 0) &&
            ((g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx][12]) == 0) &&
            (cv->speed < 3.375f)) {
            target += 0.225f;
            if (target > 3.375f * vars->speed_scale) {
                target = 3.375f * vars->speed_scale;
            }
        }
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (cv->speed >= vars->speed_scale * 4.5f) {
            cam_dist = 0.0f;
        }
        if (target > vars->speed_scale * 4.5f) {
            target = vars->speed_scale * 4.5f;
        }
        cv->targetSpeed = target;
        if (target - cv->speed > cv->accelStep) {
            cv->speed = cv->speed + cv->accelStep;
        } else {
            cv->speed = target;
        }
        if (-cv->decelStep > target - cv->speed) {
            cv->speed = cv->speed - cv->decelStep;
        } else {
            cv->speed = target;
        }
        vars->speed_scale = 1.0f;
    }
    Craft_Fly(cv, dt);
    zoom = (cv->speed - 2.25f * vars->speed_scale) / (2.25f * vars->speed_scale) + 1.0f;
    cam_dist = 0.375f;
    Camera_UpdateCraft(vars->craft_idx, cam_dist, cam_dist, g_PlayerCraftVars[vars->craft_idx].orient, zoom, dt);
}

void Interceptor_FireLasers(LaserArg *vars, s32 gunIdx) {
    Mat3x4 mat;
    Vec3f dir;
    Vec3f axis;
    Quat rot;
    CraftInitVars *c = &g_PlayerCraftVars[vars->craft_idx];
    f32 ang;

    if ((gunIdx & 2) != 0) {
        hob_inst_get_hardpoint(F5_PTR_GET(c->inst, void), "c_d", gunIdx & 1, &mat, 0, 0);
    } else {
        hob_inst_get_hardpoint(F5_PTR_GET(c->inst, void), "a_b", gunIdx & 1, &mat, 0, 0);
    }
    if (F5_PTR_GET(g_Viewports[vars->craft_idx].cam, CamMode)->mode == 3) {
        FF_PlayEffect(&mat, &g_interceptor_cockpit_gun_offsets[gunIdx & 3], c);
        if (vars->target_id != 0xFFFF) {
            dir.x = vars->target_pos.x - mat.pos.x;
            dir.y = vars->target_pos.y - mat.pos.y;
            dir.z = vars->target_pos.z - mat.pos.z;
            hal_VecNormalize(&dir);
            ang = math_acos_via_asin_complement(three_component_dot_product(&mat.fwd, &dir)) * 57.295776f;
            hal_VecCross(&axis, &mat.fwd, &dir);
            drive_trig_pair_step(&rot, &axis, ang * 0.8f);
            dir = mat.fwd;
            quat_rotate_vector(&rot, &dir, &mat.fwd);
            dir = mat.up;
            quat_rotate_vector(&rot, &dir, &mat.up);
        }
    }
    weapon_fire_projectile(2, c->objId, &mat, &g_interceptor_laser_params, 1, 12.5f, c->damageScale);
    sndAddEmitter(NULL, &mat, c->vel, 15.0f, 0.2f, 0, 10, 110, 60);
}

void Interceptor_Update(CraftObjVars *vars, f32 dt) {
    u16 target;
    CraftUpdateSlot *cv = &g_Players[vars->craft_idx].craft;

    if ((g_Players[cv->player].craft.status_flags & 1) != 0) {
        if (cv->refire_timer > 0.0f) {
            cv->refire_timer -= dt;
        } else if ((g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx][13]) != 0) {
            if (g_Players[vars->craft_idx].craft.fire_mode == 1) {
                cv->refire_timer += cv->refire_delay_multi;
                Interceptor_FireLasers(vars, cv->gun_idx);
                Interceptor_FireLasers(vars, cv->gun_idx + 1);
                cv->gun_idx ^= 2;
            } else if (g_Players[vars->craft_idx].craft.fire_mode == 2) {
                cv->refire_timer = (f32)(cv->refire_timer + cv->refire_delay_multi * 1.5);
                Interceptor_FireLasers(vars, 0);
                Interceptor_FireLasers(vars, 1);
                Interceptor_FireLasers(vars, 2);
                Interceptor_FireLasers(vars, 3);
            } else {
                cv->refire_timer += cv->refire_delay;
                Interceptor_FireLasers(vars, cv->gun_idx);
                cv->gun_idx = (cv->gun_idx + 1) & 3;
            }
        }
        if (hud_target_update(0, dt, cv->body, F5_PTR_GET(cv->inst, void), g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx][14], &target, cv->obj_id) != 0) {
            hud_target_fire(0, cv->obj_id, cv->body, F5_PTR_GET(cv->inst, void), cv->secondary_type, cv->gun_idx, target);
        }
        if ((g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx][15]) != 0) {
            cv->fire_mode++;
            if (cv->fire_mode >= 3) {
                cv->fire_mode = 0;
            }
            cv->gun_idx = 0;
        }
    }
    target = Craft_FindAimTargetW(cv->body, &vars->aim_pos, vars->aim_id, 8.0f, 0.992f, 12.5f);
    if (target != 0xFFFF) {
        vars->aim_id = target;
    } else {
        vars->aim_id = 0xFFFF;
    }
    craft_contrail_update(0, dt);
}

s32 Interceptor_Handler(GameObj *obj, u16 msg, void *data) {
    s32 *vars = F5_PTR_GET(obj->vars, s32);
    CraftUpdateSlot *cv;

    if (msg != 2 && (g_LoopFlags & 4) != 0) {
        return 1;
    }
    switch (msg) {
        case MSG_CREATE: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)data;

            vars = (s32 *)heap_alloc(0x18, 0);
            F5_PTR_SET(obj->vars, s32, vars);
            cv = &g_Players[(s32)params[0]].craft;
            F5_PTR_SET(cv->inst, void, hob_inst_create("tie_inter"));
            cv->obj_id = obj->id;
            F5_PTR_SET(obj->inst, void, F5_PTR_GET(cv->inst, void));
            F5_PTR_SET(obj->frame, void, cv->body);
            if (params[0] >= 0.0f) {
                g_Players[(s32)params[0]].player_obj_id = obj->id;
                cv->player = (s32)params[0];
                status = 1;
            } else {
                status = 0;
            }
            Craft_PlaceAtStart(cv, NULL);
            Interceptor_Init(vars, (s32)params[0], status);
            cv->secondary_type = hud_target_craft_state(0);
            Trails_Create(cv, 0, &g_interceptor_trail_params);
            actor_list_add(g_ObjListIds[1], obj);
            actor_list_add(g_ObjListIds[14], obj);
            F5_PTR_SET(cv->shadow, void, shadow_mesh_alloc(0.125f, 0.125f, 7));
            sound_params[0] = obj->id;
            sound_params[1] = cv->craft_type;
            actor_create(EngineSound_Handler, sound_params, 1, 100);
            actor_create(Glow_Handler, &obj->id, 1, 100);
            break;
        }
        case MSG_RESET:
            cv = &g_Players[*vars].craft;
            cv->invuln_timer = 2.0f;
            cv->status_flags = (cv->status_flags & ~0x20) | 0x40;
            Craft_PlaceAtStart(cv, cv->body);
            Interceptor_Init(vars, cv->player, 0x40);
            hud_target_entry_reset();
            craft_contrail_reset(0);
            break;
        case MSG_DESTROY:
            cv = &g_Players[*vars].craft;
            Craft_FreeAttached(cv);
            Craft_StopForceEffects(cv);
            heap_free(F5_PTR_GET(cv->shadow, void));
            hob_inst_destroy(F5_PTR_GET(cv->inst, void));
            hud_target_emitter_cleanup();
            craft_contrail_free(0);
            break;
        case MSG_UPDATE:
            Interceptor_Control(vars, *(f32 *)data);
            Interceptor_Update(vars, *(f32 *)data);
            break;
        case MSG_HIT: {
            HitMsg *hit = (HitMsg *)data;
            Craft_OnHit(&g_Players[*vars].craft, hit);
            if (hit->source_id != 0xFFFF) {
                actor_destroy(hit->source_id);
            }
            break;
        }
        case MSG_DRAW: {
            DrawArgs *da = (DrawArgs *)data;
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
            }
            break;
        }
    }
    return 1;
}
