/* Merged Pure-C TU: craft/interceptor (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
#include "rs_enums.h"
#include "rs_libc.h"
#include "rs_math_api.h"
#include "rs_io.h"
#include "rs_sys.h"
#include "rs_ui.h"
#include "rs_audio.h"
#include "rs_craft.h"
#include "rs_objects.h"
#include "rs_globals.h"
#include "rs_gfx.h"
#include "rs_fx.h"

extern s32 g_GameProgressFlags;
extern s32 g_LoopFlags;

typedef struct {
    CraftVars craft;
    u32 nextHeader;
} PlayerCraftSlot;
typedef struct {
    s32 craft_idx;
    f32 speed_scale;
    u16 aim_id;
    Vec3f aim_pos;
} InterceptorVars;
typedef struct {
    f32 q[4];
} Quat;

extern s32 g_interceptor_laser_params;
extern Vec3f g_interceptor_cockpit_gun_offsets[];
extern s32 g_interceptor_trail_params;
extern PlayerCraftSlot g_PlayerCraftVars[];

void Interceptor_Init(InterceptorVars *vars, s32 craftIdx, s16 statusFlags) {
    f32 maxHealth;
    CraftVars *cv;

    cv = &g_PlayerCraftVars[craftIdx].craft;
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
    cv->altCeiling = 15.0f;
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
    cv->yawImpulse = 0.0f;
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
    cv->secRefireTimer = 0.0f;
    cv->secRefireDelay = 0.08f;
    g_CtrlHeldTime[vars->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[vars->craft_idx][12])] = 0.0f;
    vars->aim_id = 0xFFFF;
}

void Interceptor_Control(InterceptorVars *vars, f32 dt) {
    CraftVars *cv = &g_PlayerCraftVars[vars->craft_idx].craft;
    f32 cam_dist;
    f32 zoom;

    if ((*(&g_PlayerCraftVars[cv->player].craft.statusFlags) & 1) != 0) {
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
    Camera_UpdateCraft(vars->craft_idx, cam_dist, cam_dist, g_PlayerCraftVars[vars->craft_idx].craft.orient, zoom, dt);
}

void Interceptor_FireLasers(InterceptorVars *vars, s32 gunIdx) {
    ObjFrame mat;
    Vec3f dir;
    Vec3f axis;
    Quat rot;
    CraftVars *c = &g_PlayerCraftVars[vars->craft_idx].craft;
    f32 ang;

    if ((gunIdx & 2) != 0) {
        hob_inst_get_hardpoint(F5_PTR_GET(c->inst, void), "c_d", gunIdx & 1, &mat, 0, 0);
    } else {
        hob_inst_get_hardpoint(F5_PTR_GET(c->inst, void), "a_b", gunIdx & 1, &mat, 0, 0);
    }
    if (F5_PTR_GET(g_Viewports[vars->craft_idx].cam, CamMode)->mode == 3) {
        FF_PlayEffect(&mat, &g_interceptor_cockpit_gun_offsets[gunIdx & 3], c);
        if (vars->aim_id != 0xFFFF) {
            dir.x = vars->aim_pos.x - mat.pos.x;
            dir.y = vars->aim_pos.y - mat.pos.y;
            dir.z = vars->aim_pos.z - mat.pos.z;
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
    sndAddEmitter(NULL, &mat, &c->vel, 15.0f, 0.2f, 0, 10, 110, 60);
}

void Interceptor_Update(InterceptorVars *vars, f32 dt) {
    u16 target;
    CraftVars *cv = &g_Players[vars->craft_idx].craft;

    if ((g_Players[cv->player].craft.statusFlags & 1) != 0) {
        if (cv->refireTimer > 0.0f) {
            cv->refireTimer -= dt;
        } else if ((g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx][13]) != 0) {
            if (g_Players[vars->craft_idx].craft.fireMode == 1) {
                cv->refireTimer += cv->refireDelayMulti;
                Interceptor_FireLasers(vars, cv->gunIndex);
                Interceptor_FireLasers(vars, cv->gunIndex + 1);
                cv->gunIndex ^= 2;
            } else if (g_Players[vars->craft_idx].craft.fireMode == 2) {
                cv->refireTimer = (f32)(cv->refireTimer + cv->refireDelayMulti * 1.5);
                Interceptor_FireLasers(vars, 0);
                Interceptor_FireLasers(vars, 1);
                Interceptor_FireLasers(vars, 2);
                Interceptor_FireLasers(vars, 3);
            } else {
                cv->refireTimer += cv->refireDelay;
                Interceptor_FireLasers(vars, cv->gunIndex);
                cv->gunIndex = (cv->gunIndex + 1) & 3;
            }
        }
        if (hud_target_update(0, dt, &cv->pos, F5_PTR_GET(cv->inst, void), g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx][14], &target, cv->objId) != 0) {
            hud_target_fire(0, cv->objId, &cv->pos, F5_PTR_GET(cv->inst, void), cv->secondaryType, cv->gunIndex, target);
        }
        if ((g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx][15]) != 0) {
            cv->fireMode++;
            if (cv->fireMode >= 3) {
                cv->fireMode = 0;
            }
            cv->gunIndex = 0;
        }
    }
    target = Craft_FindAimTargetW(&cv->pos, &vars->aim_pos, vars->aim_id, 8.0f, 0.992f, 12.5f);
    if (target != 0xFFFF) {
        vars->aim_id = target;
    } else {
        vars->aim_id = 0xFFFF;
    }
    craft_contrail_update(0, dt);
}

s32 Interceptor_Handler(GameObj *obj, u16 msg, void *data) {
    InterceptorVars *vars = F5_PTR_GET(obj->data, InterceptorVars);
    CraftVars *cv;

    if (msg != 2 && (g_LoopFlags & 4) != 0) {
        return 1;
    }
    switch (msg) {
        case MSG_CREATE: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)data;

            vars = (InterceptorVars *)heap_alloc(0x18, 0);
            F5_PTR_SET(obj->data, InterceptorVars, vars);
            cv = &g_Players[(s32)params[0]].craft;
            F5_PTR_SET(cv->inst, void, hob_inst_create("tie_inter"));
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
            Interceptor_Init(vars, (s32)params[0], status);
            cv->secondaryType = hud_target_craft_state(0);
            Trails_Create(cv, 0, &g_interceptor_trail_params);
            actor_list_add(g_ObjListIds[1], obj);
            actor_list_add(g_ObjListIds[14], obj);
            F5_PTR_SET(cv->shadow, void, shadow_mesh_alloc(0.125f, 0.125f, 7));
            sound_params[0] = obj->id;
            sound_params[1] = cv->craftType;
            actor_create(EngineSound_Handler, sound_params, 1, 100);
            actor_create(Glow_Handler, &obj->id, 1, 100);
            break;
        }
        case MSG_RESET:
            cv = &g_Players[vars->craft_idx].craft;
            cv->invulnTimer = 2.0f;
            cv->statusFlags = (cv->statusFlags & ~0x20) | 0x40;
            Craft_PlaceAtStart(cv, &cv->pos);
            Interceptor_Init(vars, cv->player, 0x40);
            hud_target_entry_reset();
            craft_contrail_reset(0);
            break;
        case MSG_DESTROY:
            cv = &g_Players[vars->craft_idx].craft;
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
            Craft_OnHit(&g_Players[vars->craft_idx].craft, hit);
            if (hit->sourceId != 0xFFFF) {
                actor_destroy(hit->sourceId);
            }
            break;
        }
        case MSG_DRAW: {
            DrawMsgArgs *da = (DrawMsgArgs *)data;
            cv = &g_Players[vars->craft_idx].craft;
            hob_inst_release_slot(F5_PTR_GET(cv->inst, void));
            if ((cv->statusFlags & 0x100) == 0) {
                if (F5_PTR_GET(g_Viewports[cv->player].cam, CamMode)->mode != 3) {
                    Model_Draw(F5_PTR_GET(da->view, void), F5_PTR_GET(cv->inst, void), &cv->pos, 1.0f);
                    if ((cv->statusFlags & 0x80) == 0) {
                        shadow_mesh_submit(F5_PTR_GET(da->drawList[1], void), F5_PTR_GET(da->view, void), &cv->pos, F5_PTR_GET(cv->shadow, void));
                    }
                }
                hud_target_reticle_update(0, da, &cv->pos);
            }
            break;
        }
    }
    return 1;
}
