/* Merged Pure-C TU: ovl0/craft/falcon (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
#include "rs_enums.h"

typedef struct {
    CraftVars craft;
    u32 nextHeader;
} PlayerCraftSlot;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 rot[4];
    Vec3f trans;
} NodeAnimInfo;
typedef struct {
    s32 player;
    f32 speed_scale;
    F5_PTR_CELL(NodeAnimInfo) info[4];
    F5_PTR_CELL(ModelNode) node[4];
    u16 target[2];
    Mat3x4 base_mtx[2];
    Vec3f pivot[2];
    f32 yaw_target[2];
    f32 yaw[2];
    f32 pitch_target[2];
    f32 pitch[2];
} FalconVars;

extern s32 g_GameProgressFlags;
extern F5_PTR_CELL(char) g_falcon_gun_locator_names[];
extern s32 g_falcon_laser_params;
extern GameInfo g_GameInfo;
extern s32 g_falcon_trail_params;
extern s32 g_LoopFlags;
extern PlayerEntry g_Players[];
extern PlayerView g_Viewports[];
extern u16 g_ObjListIds[];
extern PadState g_PadStates[];
extern u16 g_CtrlBindings[][18];
extern f32 g_CtrlHeldTime[][16];
extern PlayerCraftSlot g_PlayerCraftVars[];

extern void Craft_InitSpeed(void *);
extern s32 Ctrl_ButtonBitIndex(u16);
extern void Craft_Fly(CraftVars *, f32);
extern void Camera_UpdateCraft(s32, f32, f32, void *, f32, f32);
extern u8 craft_contrail_get_prev_trigger(s32);
extern f32 craft_contrail_get_timer(s32);
extern void craft_contrail_set_trigger(s32, s32, f32);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern u16 weapon_fire_projectile(s32, u16, void *, void *, s32, f32, f32);
extern s32 sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 Craft_SayOnce(s32, u16);
extern ModelNode *hob_inst_find_node_by_name(ModelInst *, char *, F5_PTR_CELL(NodeAnimInfo) *);
extern void hal_MtxIdentity(Mat3x4 *);
extern void hal_MtxMul(Mat3x4 *, Mat3x4 *, Mat3x4 *);
extern void hal_MtxTransformPoint(Mat3x4 *, Vec3f *, Vec3f *);
extern void hal_MtxInverse(Mat3x4 *, Mat3x4 *);
extern f32 math_acos_via_asin_complement(f32);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void matrix_scale_mul(Mat3x4 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat3x4 *, f32);
extern void rot_matrix_angle_neg_call(Mat3x4 *, f32);
extern void quat_to_matrix_convert_b(Mat3x4 *, f32 *);
extern f32 hal_VecNormalize(Vec3f *);
extern u16 weapon_find_autoaim_target(void *, Vec3f *, u16, f32, f32, f32, u8);
extern u8 hud_target_update(u8, f32, void *, void *, u8, void *, u16);
extern void hud_target_fire(u8, u16, void *, void *, s32, s32, u16);
extern void craft_contrail_update(u8, f32);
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
extern f64 fabs(f64);
void Falcon_FindNodes(CraftVars *cv, FalconVars *fv);

void Falcon_Init(FalconVars *vars, s32 player, s16 status_flags) {
    f32 health;
    CraftVars *cv;

    cv = &g_PlayerCraftVars[player].craft;
    cv->statusFlags = status_flags;
    vars->player = player;
    cv->craftType = 5;
    Craft_InitSpeed(cv);
    health = 400.0f;
    if (g_GameProgressFlags & 0x40) {
        health = 40.0f;
    }
    cv->health = health;
    cv->maxHealth = health;
    cv->speed = 3.0f;
    cv->targetSpeed = 3.0f;
    vars->speed_scale = 1.0f;
    cv->accelStep = 0.0625f;
    cv->decelStep = 0.03125f;
    cv->turnScale = 1.3f;
    cv->bankTurnGain = 2.0f;
    cv->altCeiling = 15.0f;
    cv->hoverHeight = 10.0f;
    cv->rollImpulse = 0.0f;
    cv->pitchImpulse = 0.0f;
    cv->rollGain = -30.0f;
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
    cv->refireDelay = 0.1f;
    cv->secRefireTimer = 0.0f;
    cv->secRefireDelay = 0.1f;
    cv->refireDelayMulti = 0.5f;
    g_CtrlHeldTime[vars->player][Ctrl_ButtonBitIndex(g_CtrlBindings[vars->player][12])] = 0.0f;
    Falcon_FindNodes(cv, vars);
}

void Falcon_Control(FalconVars *ctrl, f32 dt) {
    CraftVars *cv = &g_PlayerCraftVars[ctrl->player].craft;
    f32 cam_dist;
    f32 zoom;

    if ((*(&g_PlayerCraftVars[cv->player].craft.statusFlags) & 1) != 0) {
        f32 target = cv->targetSpeed;
        cam_dist = 0.65625f;

        if (((g_PadStates[ctrl->player].buttons & g_CtrlBindings[ctrl->player][9]) != 0) &&
            ((g_PadStates[ctrl->player].buttons & g_CtrlBindings[ctrl->player][12]) == 0)) {
            target -= 0.09375f;
            cam_dist -= 0.65625f;
        }
        if (target < 2.25f * ctrl->speed_scale) {
            target = 2.25f * ctrl->speed_scale;
        }
        target += g_CtrlHeldTime[ctrl->player][Ctrl_ButtonBitIndex(g_CtrlBindings[ctrl->player][12])] * 0.1875f;
        {
            f32 unused = g_CtrlHeldTime[ctrl->player][Ctrl_ButtonBitIndex(g_CtrlBindings[ctrl->player][12])];
            if (unused > 1.0f) {
                unused = 1.0f;
            }
        }
        if ((g_PadStates[ctrl->player].buttons & g_CtrlBindings[ctrl->player][12]) != 0) {
            if (craft_contrail_get_prev_trigger(0) == 0) {
                craft_contrail_set_trigger(0, 1, 0.0f);
            }
        } else if ((craft_contrail_get_prev_trigger(0) == 1) && (craft_contrail_get_timer(0) == 0.0f)) {
            craft_contrail_set_trigger(0, 1, 0.5f);
        }

        if (((g_PadStates[ctrl->player].buttons & g_CtrlBindings[ctrl->player][9]) == 0) &&
            ((g_PadStates[ctrl->player].buttons & g_CtrlBindings[ctrl->player][12]) == 0) &&
            (cv->speed < 3.0f)) {
            target += 0.09375f;
            if (target > 3.0f * ctrl->speed_scale) {
                target = 3.0f * ctrl->speed_scale;
            }
        }
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (cv->speed >= ctrl->speed_scale * 5.625f) {
            cam_dist = 0.0f;
        }
        if (target > ctrl->speed_scale * 5.625f) {
            target = ctrl->speed_scale * 5.625f;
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
        ctrl->speed_scale = 1.0f;
    }
    Craft_Fly(cv, dt);
    zoom = (cv->speed - 2.25f * ctrl->speed_scale) / (3.375f * ctrl->speed_scale) + 1.0f;
    cam_dist = 0.65625f;
    Camera_UpdateCraft(ctrl->player, cam_dist, cam_dist, g_PlayerCraftVars[ctrl->player].craft.orient, zoom, dt);
}

static const char s_ro_cd[] = "c_d";
static const char s_ro_ab[] = "a_b";

void Falcon_FireLasers(FalconVars *vars, u8 gun_idx) {
    u8 hp_mat[0x30];
    u8 hp_aux[0x30];
    CraftVars *craft = &g_PlayerCraftVars[vars->player].craft;
    hob_inst_get_hardpoint(F5_PTR_GET(craft->inst, void), F5_PTR_GET(g_falcon_gun_locator_names[gun_idx], char), 0, hp_mat, hp_aux, 0);
    weapon_fire_projectile(0, craft->objId, hp_mat, &g_falcon_laser_params, 1, 12.5f, craft->damageScale);
    hob_inst_get_hardpoint(F5_PTR_GET(craft->inst, void), F5_PTR_GET(g_falcon_gun_locator_names[gun_idx], char), 1, hp_mat, hp_aux, 1);
    weapon_fire_projectile(0, craft->objId, hp_mat, &g_falcon_laser_params, 1, 12.5f, craft->damageScale);
    sndAddEmitter(0, hp_mat, &craft->vel, 20.0f, 0.2f, 0, 0x2E, 0x6E, 0x3C);
    Craft_SayOnce((g_GameInfo.level != 0xF) ? 0x133 : 0x28C, 9);
}

static __inline__ void init_turret(Mat3x4 *out, ModelNode *node, ModelNode *root) {
    ModelNode *n;
    hal_MtxIdentity(out);
    for (n = F5_PTR_GET(node->parent, ModelNode); n != NULL && n != root; n = F5_PTR_GET(n->parent, ModelNode)) {
        Mat3x4 prev = *out;
        hal_MtxMul((Mat3x4 *)n->local, &prev, out);
    }
}

void Falcon_FindNodes(CraftVars *cv, FalconVars *fv) {
    F5_PTR_SET(fv->node[0], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, ModelInst), "top_trns", &fv->info[0]));
    F5_PTR_SET(fv->node[1], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, ModelInst), "rohr_t_1", &fv->info[1]));
    F5_PTR_SET(fv->node[2], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, ModelInst), "top_tr_2", &fv->info[2]));
    F5_PTR_SET(fv->node[3], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, ModelInst), "rohr_t_2", &fv->info[3]));

    init_turret(&fv->base_mtx[0], F5_PTR_GET(fv->node[0], ModelNode), (ModelNode *)&F5_PTR_GET(cv->inst, ModelInst)->drawNext);
    init_turret(&fv->base_mtx[1], F5_PTR_GET(fv->node[2], ModelNode), (ModelNode *)&F5_PTR_GET(cv->inst, ModelInst)->drawNext);

    if ((F5_PTR_GET(fv->info[0], NodeAnimInfo)->flags & 1) != 0) {
        fv->pivot[0] = F5_PTR_GET(fv->info[0], NodeAnimInfo)->pivot;
    } else {
        fv->pivot[0].x = fv->pivot[0].y = fv->pivot[0].z = 0.0f;
    }

    if ((F5_PTR_GET(fv->info[2], NodeAnimInfo)->flags & 1) != 0) {
        fv->pivot[1] = F5_PTR_GET(fv->info[2], NodeAnimInfo)->pivot;
    } else {
        fv->pivot[1].x = fv->pivot[1].y = fv->pivot[1].z = 0.0f;
    }

    fv->target[0] = fv->target[1] = 0xFFFF;
    fv->yaw_target[0] = fv->yaw_target[1] = fv->yaw[0] = fv->yaw[1] = 0.0f;
    fv->pitch_target[0] = fv->pitch_target[1] = fv->pitch[0] = fv->pitch[1] = 0.0f;
}

static __inline__ void apply_part_y(ModelNode *inst, NodeAnimInfo *pd, f32 ang) {
    Mat3x4 *pm = (Mat3x4 *)inst->local;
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
    rot_matrix_angle_neg_call(pm, ang);
    if ((pd->flags & 9) == 9) {
        vec3_add_inplace(pm, pd->trans.x + pd->pivot.x, pd->trans.y + pd->pivot.y, pd->trans.z + pd->pivot.z);
    } else if ((pd->flags & 9) == 8) {
        vec3_add_inplace(pm, pd->trans.x, pd->trans.y, pd->trans.z);
    } else if (pd->flags & 1) {
        vec3_add_inplace(pm, pd->pivot.x, pd->pivot.y, pd->pivot.z);
    }
}

static __inline__ void apply_part_x(ModelNode *inst, NodeAnimInfo *pd, f32 ang) {
    Mat3x4 *pm = (Mat3x4 *)inst->local;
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
    sincos_rotate_buffer_scaled(pm, ang);
    if ((pd->flags & 9) == 9) {
        vec3_add_inplace(pm, pd->trans.x + pd->pivot.x, pd->trans.y + pd->pivot.y, pd->trans.z + pd->pivot.z);
    } else if ((pd->flags & 9) == 8) {
        vec3_add_inplace(pm, pd->trans.x, pd->trans.y, pd->trans.z);
    } else if (pd->flags & 1) {
        vec3_add_inplace(pm, pd->pivot.x, pd->pivot.y, pd->pivot.z);
    }
}

static __inline__ f32 Falcon_TurretAngle(f32 cur, f32 target, f32 dt) {
    if (fabs((f64)(target - cur)) > (f64)0.35f) {
        f32 step;
        if (cur < target) {
            step = (target - cur > 180.0f) ? (-70.0f * dt) : (70.0f * dt);
        } else {
            step = (cur - target > 180.0f) ? (70.0f * dt) : (-70.0f * dt);
        }
        cur = cur + step;
        if (cur < 0.0f) {
            cur = cur + 360.0f;
        } else if (cur > 360.0f) {
            cur = cur - 360.0f;
        }
    } else {
        cur = target;
    }
    return cur;
}

void Falcon_AimTurrets(CraftVars *craft, FalconVars *vars, f32 dt) {
    Vec3f target_pos;
    Vec3f local_pos;
    Vec3f dir;
    Mat3x4 world_m;
    Mat3x4 inv_m;
    u32 i;

    for (i = 0; i < 2; i++) {
        u16 tid = weapon_find_autoaim_target(&craft->pos, &target_pos, vars->target[i], 18.0f, 0.89f, 12.5f, i + 1);
        if (tid != 0xFFFF) {
            f32 dy;
            f32 xz_len;
            f32 yaw;

            vars->target[i] = tid;
            hal_MtxMul((Mat3x4 *)F5_PTR_GET(craft->inst, ModelInst)->local, &vars->base_mtx[i], &world_m);
            hal_MtxInverse(&inv_m, &world_m);
            hal_MtxTransformPoint(&inv_m, &target_pos, &local_pos);
            dir.x = local_pos.x - vars->pivot[i].x;
            dir.y = local_pos.y - vars->pivot[i].y;
            dir.z = local_pos.z - vars->pivot[i].z;
            hal_VecNormalize(&dir);
            dy = dir.y;
            dir.y = 0.0f;
            xz_len = hal_VecNormalize(&dir);
            yaw = math_acos_via_asin_complement(dir.z) * 57.295776f;
            vars->yaw_target[i] = yaw;
            if (dir.x < 0.0f) {
                vars->yaw_target[i] = 360.0f - yaw;
            }
            if ((dy < 0.0f && i == 0) || (dy > 0.0f && i == 1)) {
                vars->pitch_target[i] = math_acos_via_asin_complement(xz_len) * 57.295776f;
            } else {
                vars->pitch_target[i] = 0.0f;
            }
        } else {
            vars->yaw_target[i] = 0.0f;
            vars->pitch_target[i] = 0.0f;
        }

        vars->yaw[i] = Falcon_TurretAngle(vars->yaw[i], vars->yaw_target[i], dt);
        vars->pitch[i] = Falcon_TurretAngle(vars->pitch[i], vars->pitch_target[i], dt);
    }

    apply_part_y(F5_PTR_GET(vars->node[0], ModelNode), F5_PTR_GET(vars->info[0], NodeAnimInfo), vars->yaw[0]);
    apply_part_x(F5_PTR_GET(vars->node[1], ModelNode), F5_PTR_GET(vars->info[1], NodeAnimInfo), vars->pitch[0]);
    apply_part_y(F5_PTR_GET(vars->node[2], ModelNode), F5_PTR_GET(vars->info[2], NodeAnimInfo), vars->yaw[1]);
    apply_part_x(F5_PTR_GET(vars->node[3], ModelNode), F5_PTR_GET(vars->info[3], NodeAnimInfo), -vars->pitch[1]);
}

void Falcon_Update(FalconVars *vars, f32 dt) {
    u16 target;
    f32 refire_timer;
    s32 player_sec;
    s32 player_mode;
    s32 player;
    CraftVars *cv;

    player = vars->player;
    cv = &g_PlayerCraftVars[player].craft;
    if (*(&g_PlayerCraftVars[cv->player].craft.statusFlags) & 1) {
        refire_timer = cv->refireTimer;
        if (refire_timer > 0.0f) {
            cv->refireTimer = refire_timer - dt;
        } else if (g_PadStates[player].buttons & g_CtrlBindings[player][13]) {
            cv->refireTimer = refire_timer + cv->refireDelay;
            Falcon_FireLasers(vars, (u8)cv->gunIndex);
            cv->gunIndex ^= 1;
        }
        player_sec = vars->player;
        if (hud_target_update(0, dt, &cv->pos, F5_PTR_GET(cv->inst, void), g_PadStates[player_sec].buttons & g_CtrlBindings[player_sec][14], &target, cv->objId) & 0xFF) {
            hud_target_fire(0, cv->objId, &cv->pos, F5_PTR_GET(cv->inst, void), cv->secondaryType, cv->gunIndex, target);
        }
        player_mode = vars->player;
        if (g_PadStates[player_mode].buttons & g_CtrlBindings[player_mode][15]) {
            cv->gunIndex = 0;
            cv->fireMode = (cv->fireMode + 1) & 3;
        }
    }
    Falcon_AimTurrets(cv, vars, dt);
    craft_contrail_update(0, dt);
}

s32 Falcon_Handler(GameObj *obj, u16 msg, void *msg_data) {
    FalconVars *vars = F5_PTR_GET(obj->data, FalconVars);
    CraftVars *cv;

    if (msg != 2 && (g_LoopFlags & 4) != 0) {
        return 1;
    }
    switch (msg) {
        case MSG_CREATE: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)msg_data;

            vars = (FalconVars *)heap_alloc(0xC4, 0);
            F5_PTR_SET(obj->data, FalconVars, vars);
            cv = &g_Players[(s32)params[0]].craft;
            F5_PTR_SET(cv->inst, void, hob_inst_create("falcon"));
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
            Falcon_Init(vars, (s32)params[0], status);
            cv->secondaryType = hud_target_craft_state(0);
            Trails_Create(cv, 0, &g_falcon_trail_params);
            actor_list_add(g_ObjListIds[1], obj);
            actor_list_add(g_ObjListIds[14], obj);
            F5_PTR_SET(cv->shadow, void, shadow_mesh_alloc(0.6125f, 0.6125f, 5));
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
            Falcon_Init(vars, cv->player, 0x40);
            hud_target_entry_reset();
            craft_contrail_reset(0);
            break;
        case MSG_DESTROY:
            cv = &g_Players[vars->player].craft;
            Craft_FreeAttached(cv);
            Craft_StopForceEffects(cv);
            heap_free(F5_PTR_GET(cv->shadow, void));
            hob_inst_destroy(F5_PTR_GET(cv->inst, void));
            hud_target_emitter_cleanup();
            craft_contrail_free(0);
            break;
        case MSG_UPDATE:
            Falcon_Control(vars, *(f32 *)msg_data);
            Falcon_Update(vars, *(f32 *)msg_data);
            break;
        case MSG_HIT: {
            HitMsg *hit = (HitMsg *)msg_data;
            Craft_OnHit(&g_Players[vars->player].craft, hit);
            if (hit->sourceId != 0xFFFF) {
                actor_destroy(hit->sourceId);
            }
            break;
        }
        case MSG_DRAW: {
            DrawMsgArgs *da = (DrawMsgArgs *)msg_data;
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
            }
            break;
        }
    }
    return 1;
}

f32 falcon_turret_angle_step(f32 cur, f32 target, f32 dt) {
    if (fabs(target - cur) > 0.35f) {
        if (cur < target) {
            if (target - cur > 180.0f) {
                cur += dt * -70.0f;
            } else {
                cur += dt * 70.0f;
            }
        } else {
            if (cur - target > 180.0f) {
                cur += dt * 70.0f;
            } else {
                cur += dt * -70.0f;
            }
        }
        if (cur < 0.0f) {
            cur += 360.0f;
        } else if (cur > 360.0f) {
            cur -= 360.0f;
        }
    } else {
        cur = target;
    }
    return cur;
}
