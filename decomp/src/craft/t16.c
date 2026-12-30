/* Merged Pure-C TU: craft/t16 (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
#include "rs_enums.h"
#include "rs_io.h"
#include "rs_sys.h"
#include "rs_ui.h"
#include "rs_audio.h"
#include "rs_craft.h"
#include "rs_objects.h"
#include "rs_globals.h"
#include "rs_gfx.h"

extern s32 g_GameProgressFlags;
extern s32 g_LoopFlags;

typedef struct {
    s32 craft_idx;
    f32 speed_scale;
} CtrlVars;
typedef struct {
    s16 kind;
    u8 pad2[0x16];
    f32 value;
    u8 pad1C[0x04];
} Msg58;

extern s32 g_t16_laser_params;
extern s32 g_t16_trail_params;

extern void Camera_UpdateCraft(s32, f32, f32, void *, f32, f32);
extern u16 weapon_fire_projectile(s32, u16, Mat3x4 *, void *, u16, f32, f32);
extern s32 Glow_Handler(void *, u16, void *);
extern void *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, void *, void *);

static const char s_ro_glwa[] = "glwa";
static const char s_ro_trl[] = "trl";

void T16_Init(CtrlVars *t16Vars, s32 craftIdx, s16 statusFlags) {
    f32 health;
    CraftVars *cv;

    cv = &g_Players[craftIdx].craft;
    cv->statusFlags = statusFlags;
    t16Vars->craft_idx = craftIdx;
    cv->craftType = 7;
    Craft_InitSpeed(cv);
    health = 80.0f;
    if (g_GameProgressFlags & 0x40) {
        health = 40.0f;
    }
    cv->health = health;
    cv->maxHealth = health;
    cv->speed = 3.0f;
    cv->targetSpeed = 3.0f;
    t16Vars->speed_scale = 1.0f;
    cv->accelStep = 0.2f;
    cv->decelStep = 0.1f;
    cv->turnScale = 1.8f;
    cv->bankTurnGain = 2.0f;
    cv->altCeiling = 15.0f;
    cv->hoverHeight = 10.0f;
    cv->rollImpulse = 0.0f;
    cv->pitchImpulse = 0.0f;
    cv->rollGain = -30.0f;
    cv->pitchGain = -35.0f;
    cv->yawGain = 30.0f;
    cv->bankLimit = 60.0f;
    cv->pitchLimit = 180.0f;
    cv->pitchRecoverRate = 0.75f;
    cv->levelRate = 2.0f;
    cv->hitRollKick = 20.0f;
    cv->rollImpulseDecay = 10.0f;
    cv->rollImpulseLimit = 60.0f;
    cv->hitPitchKick = 10.0f;
    cv->pitchImpulseDecay = 5.0f;
    cv->yawImpulse = 0.0f;
    cv->deadzoneX = 0.1f;
    cv->deadzoneY = 0.1f;
    cv->yawRate = 0.0f;
    cv->pitchRate = 0.0f;
    cv->rollRate = 0.0f;
    cv->gunIndex = 0;
    cv->pitchImpulseLimit = 40.0f;
    cv->refireTimer = 0.0f;
    cv->refireDelay = 0.3f;
    cv->refireDelayMulti = 0.5f;
    cv->secRefireTimer = 0.0f;
    cv->secRefireDelay = 0.3f;
    g_CtrlHeldTime[t16Vars->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[t16Vars->craft_idx][12])] = 0.0f;
}

void T16_Control(CtrlVars *t16Vars, f32 dt) {
    CraftVars *cv = &g_Players[t16Vars->craft_idx].craft;
    f32 cam_dist;
    f32 zoom;

    if ((*(&g_Players[cv->player].craft.statusFlags) & 1) != 0) {
        f32 target = cv->targetSpeed;
        cam_dist = 0.375f;

        if (((g_PadStates[t16Vars->craft_idx].buttons & g_CtrlBindings[t16Vars->craft_idx][9]) != 0) &&
            ((g_PadStates[t16Vars->craft_idx].buttons & g_CtrlBindings[t16Vars->craft_idx][12]) == 0)) {
            target -= 0.3f;
            cam_dist -= 0.375f;
        }
        if (target < 1.875f * t16Vars->speed_scale) {
            target = 1.875f * t16Vars->speed_scale;
        }
        target += g_CtrlHeldTime[t16Vars->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[t16Vars->craft_idx][12])] * 0.6f;
        {
            f32 unused = g_CtrlHeldTime[t16Vars->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[t16Vars->craft_idx][12])];
            if (unused > 1.0f) {
                unused = 1.0f;
            }
        }
        if ((g_PadStates[t16Vars->craft_idx].buttons & g_CtrlBindings[t16Vars->craft_idx][12]) != 0) {
            if (craft_contrail_get_prev_trigger(0) == 0) {
                craft_contrail_set_trigger(0, 1, 0.0f);
            }
        } else if ((craft_contrail_get_prev_trigger(0) == 1) && (craft_contrail_get_timer(0) == 0.0f)) {
            craft_contrail_set_trigger(0, 1, 0.5f);
        }

        if (((g_PadStates[t16Vars->craft_idx].buttons & g_CtrlBindings[t16Vars->craft_idx][9]) == 0) &&
            ((g_PadStates[t16Vars->craft_idx].buttons & g_CtrlBindings[t16Vars->craft_idx][12]) == 0) &&
            (cv->speed < 3.0f)) {
            target += 0.3f;
            if (target > 3.0f * t16Vars->speed_scale) {
                target = 3.0f * t16Vars->speed_scale;
            }
        }
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (cv->speed >= t16Vars->speed_scale * 6.0f) {
            cam_dist = 0.0f;
        }
        if (target > t16Vars->speed_scale * 6.0f) {
            target = t16Vars->speed_scale * 6.0f;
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
        t16Vars->speed_scale = 1.0f;
    }
    Craft_Fly(cv, dt);
    zoom = (cv->speed - 1.875f * t16Vars->speed_scale) / (4.125f * t16Vars->speed_scale) + 1.0f;
    cam_dist = 0.375f;
    Camera_UpdateCraft(t16Vars->craft_idx, cam_dist, cam_dist, (u8 *)g_Players[0].craft.orient + t16Vars->craft_idx * sizeof(PlayerEntry), zoom, dt);
}

static __inline__ void fire_gun(CtrlVars *t16Vars, s32 gun) {
    Mat3x4 mat;
    Msg58 msg;
    CraftVars *c = &g_Players[t16Vars->craft_idx].craft;
    u16 id;

    hob_inst_get_hardpoint(F5_PTR_GET(c->inst, void), "a_b", gun & 1, &mat, 0, 0);
    id = weapon_fire_projectile(0, c->objId, &mat, &g_t16_laser_params, 1, 12.5f, c->damageScale);
    msg.kind = 1;
    msg.value = 0.7f;
    actor_send_msg(id, 10, &msg);
    sndAddEmitter(NULL, &mat, &c->vel, 20.0f, 0.2f, 0, 0x30, 0x64, 0x32);
}

void T16_Update(CtrlVars *t16Vars, f32 dt) {
    u16 target;
    CraftVars *cv = &g_Players[t16Vars->craft_idx].craft;

    if ((g_Players[cv->player].craft.statusFlags & 1) != 0) {
        if (cv->refireTimer > 0.0f) {
            cv->refireTimer -= dt;
        } else if ((g_PadStates[t16Vars->craft_idx].buttons & g_CtrlBindings[t16Vars->craft_idx][13]) != 0) {
            cv->refireTimer += cv->refireDelay;
            fire_gun(t16Vars, cv->gunIndex);
            cv->gunIndex ^= 1;
        }
        if (hud_target_update(0, dt, &cv->pos, F5_PTR_GET(cv->inst, void), g_PadStates[t16Vars->craft_idx].buttons & g_CtrlBindings[t16Vars->craft_idx][14], &target, cv->objId) != 0) {
            hud_target_fire(0, cv->objId, &cv->pos, F5_PTR_GET(cv->inst, void), cv->secondaryType, cv->gunIndex, target);
        }
        if ((g_PadStates[t16Vars->craft_idx].buttons & g_CtrlBindings[t16Vars->craft_idx][15]) != 0) {
            cv->gunIndex = 0;
            cv->fireMode = (cv->fireMode + 1) & 3;
        }
    }
    craft_contrail_update(0, dt);
}

s32 T16_Handler(GameObj *obj, u16 msg, void *data) {
    CtrlVars *vars = F5_PTR_GET(obj->data, CtrlVars);
    CraftVars *cv;

    if (msg != 2 && (g_LoopFlags & 4) != 0) {
        return 1;
    }
    switch (msg) {
        case MSG_CREATE: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)data;

            vars = (CtrlVars *)heap_alloc(8, 0);
            F5_PTR_SET(obj->data, CtrlVars, vars);
            cv = &g_Players[(s32)params[0]].craft;
            F5_PTR_SET(cv->inst, void, hob_inst_create("t16"));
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
            T16_Init(vars, (s32)params[0], status);
            cv->secondaryType = hud_target_craft_state(0);
            Trails_Create(cv, 0, &g_t16_trail_params);
            actor_list_add(g_ObjListIds[1], obj);
            actor_list_add(g_ObjListIds[14], obj);
            F5_PTR_SET(cv->shadow, void, shadow_mesh_alloc(0.25f, 0.25f, 6));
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
            T16_Init(vars, cv->player, 0x40);
            hud_target_entry_reset();
            craft_contrail_reset(0);
            break;
        case MSG_DESTROY:
            cv = &g_Players[vars->craft_idx].craft;
            Craft_StopForceEffects(cv);
            Craft_FreeAttached(cv);
            heap_free(F5_PTR_GET(cv->shadow, void));
            hob_inst_destroy(F5_PTR_GET(cv->inst, void));
            hud_target_emitter_cleanup();
            craft_contrail_free(0);
            break;
        case MSG_UPDATE:
            T16_Control(vars, *(f32 *)data);
            T16_Update(vars, *(f32 *)data);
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

void T16_FireLasers(s32 *craftIdxPtr, s32 gunIdx) {
    Mat3x4 mat;
    Msg58 msg;
    CraftVars *c = &g_Players[*craftIdxPtr].craft;
    u16 id;

    hob_inst_get_hardpoint(F5_PTR_GET(c->inst, void), "a_b", gunIdx & 1, &mat, 0, 0);
    id = weapon_fire_projectile(0, c->objId, &mat, &g_t16_laser_params, 1, 12.5f, c->damageScale);
    msg.kind = 1;
    msg.value = 0.7f;
    actor_send_msg(id, 10, &msg);
    sndAddEmitter(NULL, &mat, &c->vel, 20.0f, 0.2f, 0, 0x30, 0x64, 0x32);
}
