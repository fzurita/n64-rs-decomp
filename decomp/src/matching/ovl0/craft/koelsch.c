/* Merged Pure-C TU: ovl0/craft/koelsch (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    F5_PTR_CELL(void) inst;
    u8 body[0xB0];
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
    f32 altCeiling;
    f32 hoverHeight;
    f32 hoverSlope;
    f32 rollGain;
    f32 pitchGain;
    f32 yawGain;
    f32 extraGain;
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
    f32 secRefireTimer;
    f32 secRefireDelay;
    s32 secondaryType;
    f32 secChargeTimer;
    u16 statusFlags;
    u16 pad182;
    u8 pad184[0x250 - 0x184];
    u8 orient[0x50];
} CraftVars;
typedef struct { u8 pad[0x18]; u16 button_mask; u8 pad2[0xA]; } Bind24;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    u8 pad0[0x1C];
    f32 local[12];
} ModelNode;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 rot[4];
    Vec3f trans;
} NodeAnimInfo;
typedef struct {
    s32 craft_idx;
    u8 sec_gun;
    u8 pad5;
    u16 aim_id;
    Vec3f aim_pos;
    F5_PTR_CELL(NodeAnimInfo) flap_info[2];
    F5_PTR_CELL(ModelNode) flap_node[2];
} NabooVars;
typedef struct {
    u8 pad0[0xB8];
    s32 player;
    u8 padBC[0xE8 - 0xBC];
    f32 speed;
    f32 target_speed;
    f32 accel_step;
    f32 decel_step;
    u8 padF8[0x120 - 0xF8];
    f32 bank_limit;
    u8 pad124[0x180 - 0x124];
    u16 status_flags;
    u8 pad182[0x250 - 0x182];
    u8 orient[0x50];
} CraftSlot;
typedef struct {
    u16 buttons;
    u8 stick_x;
    u8 stick_y;
    u16 prev_buttons;
} PadState;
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
    u16 pad4;
    u16 target_id;
    Vec3f target_pos;
} LaserArg;
typedef struct {
    s32 model;
    u8 pad4[0x24];
    Vec3f vel;
    u8 pad34[0xB6 - 0x34];
    u16 obj_id;
    u8 padB8[0x16C - 0xB8];
    f32 speed;
    u8 pad170[0x2A0 - 0x170];
} NabooFireSlot;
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
    u8 pad4;
    u8 pad5;
    u16 aim_id;
    Vec3f aim_pos;
} CraftObjVars;
typedef struct {
    s32 model;
    Vec3f pos;
    u8 pad10[0x28 - 0x10];
    Vec3f vel;
    u8 pad34[0xB6 - 0x34];
    u16 obj_id;
    s32 player;
    u8 padBC[0x158 - 0xBC];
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
    u8 pad182[0x29C - 0x182];
} NabooUpdateSlot;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    NabooUpdateSlot craft;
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
    F5_PTR_CELL(void) inst;
    union {
        u8 body[0xB0];
        struct {
            Vec3f pos;
            u8 pad10[0x28 - 0x10];
            Vec3f vel;
        } p;
    } u;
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
} NabooPlayerSlot;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    NabooPlayerSlot craft;
} NabooPlayerEntry;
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
extern f32 g_CtrlAxes[][2];
extern s32 g_koelsch_laser_params;
extern Vec3f g_koelsch_cockpit_gun_offsets[];
extern PlayerView g_Viewports[];
extern s32 g_koelsch_trail_params;
extern s32 g_LoopFlags;
extern u16 g_ObjListIds[];
extern u16 g_CtrlBindings[][18];
extern f32 g_CtrlHeldTime[][16];
extern CraftVars g_PlayerCraftVars[];
extern NabooPlayerEntry g_Players[];

extern void * hob_inst_find_node_by_name(void *, void *, void *);
extern void Craft_InitSpeed(void *);
extern s32 Ctrl_ButtonBitIndex(u16);
extern void Craft_Fly(CraftVars *, f32);
extern void Camera_UpdateCraft(s32, f32, f32, void *, f32, f32);
extern void hal_MtxIdentity(void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void quat_to_matrix_convert_b(void *, f32 *);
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
extern void Craft_PlaceAtStart(NabooPlayerSlot *, void *);
extern void Craft_OnHit(NabooPlayerSlot *, void *);
extern void Craft_StopForceEffects(NabooPlayerSlot *);
extern void Craft_FreeAttached(NabooPlayerSlot *);
extern s32 EngineSound_Handler(void *, u16, void *);
extern void hud_target_reticle_update(s32, void *, void *);
extern void hud_target_emitter_cleanup(void);
extern u8 hud_target_craft_state(s32);
extern void hud_target_entry_reset(void);
extern void Trails_Create(NabooPlayerSlot *, s32, void *);
extern void craft_contrail_free(s32);
extern void craft_contrail_reset(s32);

static const char s_ro_glwa[] = "glwa";
static const char s_ro_trl[] = "trl";

void craft_cfg_init_stap(NabooVars *naboo, s32 craftIdx, s16 statusFlags) {
    f32 health;
    CraftVars *cv;

    cv = &g_PlayerCraftVars[craftIdx];
    cv->statusFlags = statusFlags;
    naboo->craft_idx = craftIdx;
    cv->craftType = 8;
    Craft_InitSpeed(cv);
    health = 150.0f;
    if (g_GameProgressFlags & 0x40) {
        health = 40.0f;
    }
    cv->health = health;
    cv->maxHealth = health;
    cv->rollImpulse = 0.0f;
    cv->pitchImpulse = 0.0f;
    cv->extraGain = 0.0f;
    cv->yawRate = 0.0f;
    cv->pitchRate = 0.0f;
    cv->rollRate = 0.0f;
    cv->speed = 3.0f;
    cv->targetSpeed = 3.0f;
    cv->accelStep = 0.1f;
    cv->decelStep = 0.1f;
    cv->turnScale = 1.6f;
    cv->bankTurnGain = 3.0f;
    cv->altCeiling = 15.0f;
    cv->hoverHeight = 10.0f;
    cv->rollGain = -40.0f;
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
    cv->pitchImpulseDecay = 5.0f;
    cv->pitchImpulseLimit = 40.0f;
    cv->deadzoneX = 0.1f;
    cv->deadzoneY = 0.1f;
    cv->gunIndex = 0;
    cv->refireTimer = 0.0f;
    cv->refireDelay = 0.08f;
    cv->refireDelayMulti = 0.32f;
    cv->secRefireTimer = 0.0f;
    cv->secRefireDelay = 0.08f;
    g_CtrlHeldTime[naboo->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[naboo->craft_idx][12])] = 0.0f;
    naboo->sec_gun = 0;
    naboo->aim_id = 0xFFFF;
    F5_PTR_SET(naboo->flap_node[0], ModelNode, (ModelNode *)hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), "f_trns_l", &naboo->flap_info[0]));
    F5_PTR_SET(naboo->flap_node[1], ModelNode, (ModelNode *)hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), "f_trns_r", &naboo->flap_info[1]));
}

static __inline__ void anim_flap(ModelNode *node, NodeAnimInfo *info, f32 pitch) {
    f32 *m = node->local;
    hal_MtxIdentity(m);
    if ((info->flags & 1) != 0) {
        vec3_add_inplace(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
    }
    if ((info->flags & 2) != 0) {
        matrix_scale_mul(m, info->scale.x, info->scale.y, info->scale.z);
    }
    sincos_rotate_buffer_scaled(m, pitch);
    if ((info->flags & 4) != 0) {
        quat_to_matrix_convert_b(m, info->rot);
    }
    if ((info->flags & 9) == 9) {
        vec3_add_inplace(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        vec3_add_inplace(m, info->trans.x, info->trans.y, info->trans.z);
    } else if ((info->flags & 1) != 0) {
        vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

void Naboo_Control(NabooVars *naboo, f32 dt) {
    CraftVars *cv = &g_PlayerCraftVars[naboo->craft_idx];
    f32 cam_dist;
    f32 zoom;

    if ((*(&g_PlayerCraftVars[cv->player].statusFlags) & 1) != 0) {
        f32 target = cv->targetSpeed;
        cam_dist = 0.375f;

        if (((g_PadStates[naboo->craft_idx].buttons & g_CtrlBindings[naboo->craft_idx][9]) != 0) &&
            ((g_PadStates[naboo->craft_idx].buttons & g_CtrlBindings[naboo->craft_idx][12]) == 0)) {
            target -= 0.3f;
            cam_dist -= 0.375f;
        }
        cv->bankLimit = 60.0f;
        if (target < 1.6875f) {
            target = 1.6875f;
        }
        target += g_CtrlHeldTime[naboo->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[naboo->craft_idx][12])] * 0.3f;
        {
            f32 unused = g_CtrlHeldTime[naboo->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[naboo->craft_idx][12])];
            if (unused > 1.0f) {
                unused = 1.0f;
            }
        }

        if (((g_PadStates[naboo->craft_idx].buttons & g_CtrlBindings[naboo->craft_idx][9]) == 0) &&
            ((g_PadStates[naboo->craft_idx].buttons & g_CtrlBindings[naboo->craft_idx][12]) == 0) &&
            (cv->speed < 3.0f)) {
            target += 0.3f;
            if (target > 3.0f) {
                target = 3.0f;
            }
        }
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (cv->speed >= 6.0f) {
            cam_dist = 0.0f;
        }
        if (target > 6.0f) {
            target = 6.0f;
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
    }
    Craft_Fly(cv, dt);
    zoom = (cv->speed - 1.6875f) / 4.3125f + 1.0f;
    cam_dist = 0.375f;
    Camera_UpdateCraft(naboo->craft_idx, cam_dist, cam_dist, g_PlayerCraftVars[naboo->craft_idx].orient, zoom, dt);
    anim_flap(F5_PTR_GET(naboo->flap_node[0], ModelNode), F5_PTR_GET(naboo->flap_info[0], NodeAnimInfo), g_CtrlAxes[cv->player][0] * 45.0f);
    anim_flap(F5_PTR_GET(naboo->flap_node[1], ModelNode), F5_PTR_GET(naboo->flap_info[1], NodeAnimInfo), g_CtrlAxes[cv->player][0] * -45.0f);
}

void Naboo_FireLasers(LaserArg *laserArg, s32 gunIdx, Vec3f *outMuzzle) {
    Mat3x4 mat;
    Vec3f dir;
    Vec3f axis;
    Quat rot;
    NabooFireSlot *c = (NabooFireSlot *)&g_PlayerCraftVars[laserArg->craft_idx];
    f32 ang;

    hob_inst_get_hardpoint(F5_PTR(void, c->model), "a_b", gunIdx & 1, &mat, 0, 0);
    if (F5_PTR_GET(g_Viewports[laserArg->craft_idx].cam, CamMode)->mode == 3) {
        FF_PlayEffect(&mat, &g_koelsch_cockpit_gun_offsets[gunIdx & 1], c);
    }
    if (laserArg->target_id != 0xFFFF) {
        dir.x = laserArg->target_pos.x - mat.pos.x;
        dir.y = laserArg->target_pos.y - mat.pos.y;
        dir.z = laserArg->target_pos.z - mat.pos.z;
        hal_VecNormalize(&dir);
        ang = math_acos_via_asin_complement(three_component_dot_product(&mat.fwd, &dir)) * 57.295776f;
        hal_VecCross(&axis, &mat.fwd, &dir);
        if (F5_PTR_GET(g_Viewports[laserArg->craft_idx].cam, CamMode)->mode != 3) {
            ang *= 0.4f;
            drive_trig_pair_step(&rot, &axis, ang);
        } else {
            ang *= 0.8f;
            drive_trig_pair_step(&rot, &axis, ang);
        }
        dir = mat.fwd;
        quat_rotate_vector(&rot, &dir, &mat.fwd);
        dir = mat.up;
        quat_rotate_vector(&rot, &dir, &mat.up);
    }
    weapon_fire_projectile(2, c->obj_id, &mat, &g_koelsch_laser_params, 1, 15.0f, c->speed);
    if (outMuzzle != NULL) {
        *outMuzzle = mat.pos;
    }
}

void Naboo_Update(CraftObjVars *objVars, f32 dt) {
    Vec3f muzzle;
    u16 target;
    NabooPlayerSlot *cv = &g_Players[objVars->craft_idx].craft;

    if ((g_Players[cv->player].craft.status_flags & 1) != 0) {
        if (cv->refire_timer > 0.0f) {
            cv->refire_timer -= dt;
        } else if ((g_PadStates[objVars->craft_idx].buttons & g_CtrlBindings[objVars->craft_idx][13]) != 0) {
            if (g_Players[objVars->craft_idx].craft.fire_mode == 1) {
                cv->refire_timer += cv->refire_delay_multi;
                Naboo_FireLasers(objVars, cv->gun_idx, NULL);
                Naboo_FireLasers(objVars, cv->gun_idx + 1, NULL);
                sndAddEmitter(NULL, &cv->u.p.pos, &cv->u.p.vel, 20.0f, 0.2f, 0, 0x70, 0x5A, 0x28);
            } else {
                cv->refire_timer += cv->refire_delay;
                Naboo_FireLasers(objVars, cv->gun_idx, &muzzle);
                cv->gun_idx ^= 1;
                sndAddEmitter(NULL, &muzzle, &cv->u.p.vel, 20.0f, 0.2f, 0, 0x70, 0x5A, 0x28);
            }
        }
        if (hud_target_update(0, dt, &cv->u.p.pos, F5_PTR_GET(cv->inst, void), g_PadStates[objVars->craft_idx].buttons & g_CtrlBindings[objVars->craft_idx][14], &target, cv->obj_id) != 0) {
            hud_target_fire(0, cv->obj_id, &cv->u.p.pos, F5_PTR_GET(cv->inst, void), cv->secondary_type, objVars->pad4, target);
            objVars->pad4 ^= 1;
        }
        if ((g_PadStates[objVars->craft_idx].buttons & g_CtrlBindings[objVars->craft_idx][15]) != 0) {
            cv->fire_mode ^= 1;
            cv->gun_idx = 0;
        }
    }
    target = Craft_FindAimTargetW(&cv->u.p.pos, &objVars->aim_pos, objVars->aim_id, 8.0f, 0.992f, 15.0f);
    if (target != 0xFFFF) {
        objVars->aim_id = target;
    } else {
        objVars->aim_id = 0xFFFF;
    }
    craft_contrail_update(0, dt);
}

s32 Naboo_Handler(GameObj *obj, u16 msg, void *data) {
    s32 *vars = F5_PTR_GET(obj->vars, s32);
    NabooPlayerSlot *cv;

    if (msg != 2 && (g_LoopFlags & 4) != 0) {
        return 1;
    }
    switch (msg) {
        case MSG_CREATE: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)data;

            vars = (s32 *)heap_alloc(0x24, 0);
            F5_PTR_SET(obj->vars, s32, vars);
            cv = &g_Players[(s32)params[0]].craft;
            F5_PTR_SET(cv->inst, void, hob_inst_create("koelsch"));
            cv->obj_id = obj->id;
            F5_PTR_SET(obj->inst, void, F5_PTR_GET(cv->inst, void));
            F5_PTR_SET(obj->frame, void, cv->u.body);
            if (params[0] >= 0.0f) {
                g_Players[(s32)params[0]].player_obj_id = obj->id;
                cv->player = (s32)params[0];
                status = 1;
            } else {
                status = 0;
            }
            Craft_PlaceAtStart(cv, NULL);
            craft_cfg_init_stap(vars, (s32)params[0], status);
            cv->secondary_type = hud_target_craft_state(0);
            Trails_Create(cv, 0, &g_koelsch_trail_params);
            actor_list_add(g_ObjListIds[1], obj);
            actor_list_add(g_ObjListIds[14], obj);
            F5_PTR_SET(cv->shadow, void, shadow_mesh_alloc(0.15f, 0.25f, 8));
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
            Craft_PlaceAtStart(cv, cv->u.body);
            craft_cfg_init_stap(vars, cv->player, 0x40);
            hud_target_entry_reset();
            craft_contrail_reset(0);
            break;
        case MSG_DESTROY:
            cv = &g_Players[*vars].craft;
            Craft_FreeAttached(cv);
            Craft_StopForceEffects(cv);
            hud_target_emitter_cleanup();
            craft_contrail_free(0);
            heap_free(F5_PTR_GET(cv->shadow, void));
            hob_inst_destroy(F5_PTR_GET(cv->inst, void));
            break;
        case MSG_UPDATE:
            Naboo_Control(vars, *(f32 *)data);
            Naboo_Update(vars, *(f32 *)data);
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
                    Model_Draw(F5_PTR_GET(da->view, void), F5_PTR_GET(cv->inst, void), cv->u.body, 1.0f);
                    if ((cv->status_flags & 0x80) == 0) {
                        shadow_mesh_submit(F5_PTR_GET(da->draw_list, void), F5_PTR_GET(da->view, void), cv->u.body, F5_PTR_GET(cv->shadow, void));
                    }
                }
                hud_target_reticle_update(0, da, cv->u.body);
            }
            break;
        }
    }
    return 1;
}
