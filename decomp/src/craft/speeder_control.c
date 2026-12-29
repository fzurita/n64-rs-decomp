/* Merged Pure-C TU: ovl0/fx/craft_configs (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"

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
} PartDef;
typedef struct {
    s32 player;
    f32 brakeT[2];
    F5_PTR_CELL(ModelNode) partNode[4];
    F5_PTR_CELL(PartDef) partInfo[4];
    u8 towing;
    u8 slow;
    u8 wrapSaid;
    u8 cablesLeft;
    ObjFrame anchor[4];
    u16 legId;
    u32 legCorner;
    f32 wrapTime;
    Vec3f attachPos;
    u8 cableState[2];
    u8 laps;
    u16 aimId;
    Vec3f aimPos;
    u8 secondaryLatch;
} SpeederVars;

extern const char k_speeder_node_botrns_l[];
extern const char k_speeder_node_botrns_r[];
extern const char k_speeder_node_uptrns_l[];
extern const char k_speeder_node_uptrns_r[];
extern u8 g_CameraTracking;
extern GameInfo g_GameInfo;
extern PadState g_PadStates[];
extern u16 g_CtrlBindings[][18];
extern f32 g_CtrlAxes[][2];
extern PlayerCraftSlot g_PlayerCraftVars[];

extern ModelNode *hob_inst_find_node_by_name(void *, const char *, void *);
extern void TowCable_Reset(void);
extern void Craft_InitSpeed(void *);
extern void hal_MtxIdentity(Mat3x4 *);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void matrix_scale_mul(Mat3x4 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat3x4 *, f32);
extern void quat_to_matrix_convert_b(Mat3x4 *, f32 *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern f32 __cosf(f32);
extern void Camera_UpdateCraft(s32, f32, f32, void *, f32, f32);
extern void Craft_Fly(CraftVars *, f32);

void craft_cfg_init_gian(SpeederVars *sv, s32 player, s16 status) {
    f32 health;
    CraftVars *cv;

    cv = &g_PlayerCraftVars[player].craft;
    cv->statusFlags = status;
    sv->player = player;
    cv->craftType = 4;
    Craft_InitSpeed(cv);
    health = 150.0f;
    if (g_GameInfo.progressFlags[0] & 0x40) {
        health = 40.0f;
    }
    cv->health = health;
    cv->maxHealth = health;
    cv->speed = (sv->slow == 0) ? 2.625f : 1.3125f;
    cv->targetSpeed = (sv->slow == 0) ? 2.625f : 1.3125f;
    cv->accelStep = (sv->slow == 0) ? 0.11875f : 0.059375f;
    cv->decelStep = (sv->slow == 0) ? 0.11875f : 0.059375f;
    cv->rollImpulse = 0.0f;
    cv->pitchImpulse = 0.0f;
    cv->yawImpulse = 0.0f;
    cv->yawRate = 0.0f;
    cv->pitchRate = 0.0f;
    cv->rollRate = 0.0f;
    cv->turnScale = 1.4f;
    cv->bankTurnGain = 1.8f;
    cv->altCeiling = 15.0f;
    cv->hoverHeight = 10.0f;
    cv->hoverSlope = 1.0f;
    cv->rollGain = -40.0f;
    cv->pitchGain = -40.0f;
    cv->yawGain = 35.0f;
    cv->bankLimit = 35.0f;
    cv->pitchLimit = 35.0f;
    cv->pitchRecoverRate = 0.75f;
    cv->levelRate = 3.0f;
    cv->hitRollKick = 20.0f;
    cv->rollImpulseDecay = 10.0f;
    cv->rollImpulseLimit = 60.0f;
    cv->hitPitchKick = 10.0f;
    cv->pitchImpulseDecay = 5.0f;
    cv->pitchImpulseLimit = 40.0f;
    cv->deadzoneX = 0.2f;
    cv->deadzoneY = 0.15f;
    cv->gunIndex = 0;
    cv->refireTimer = 0.0f;
    cv->secRefireTimer = 0.0f;
    cv->refireDelay = 0.137f;
    cv->refireDelayMulti = 0.0f;
    cv->secRefireDelay = 0.0f;
    ((GameInfo *)((u8 *)&g_GameInfo + player * 4))->cheatFlags &= ~0x01000000;
    sv->brakeT[0] = 0.0f;
    sv->brakeT[1] = 0.0f;
    F5_PTR_SET(sv->partNode[0], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), k_speeder_node_botrns_l, &sv->partInfo[0]));
    F5_PTR_SET(sv->partNode[1], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), k_speeder_node_botrns_r, &sv->partInfo[1]));
    F5_PTR_SET(sv->partNode[2], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), k_speeder_node_uptrns_l, &sv->partInfo[2]));
    F5_PTR_SET(sv->partNode[3], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), k_speeder_node_uptrns_r, &sv->partInfo[3]));
    cv->groundType = 4;
    TowCable_Reset();
    sv->cablesLeft = 0xFF;
    sv->towing = 0;
    sv->slow = 0;
    sv->secondaryLatch = 0;
    g_CameraTracking = 0;
    sv->aimId = 0xFFFF;
}

static __inline__ void Speeder_Flap(ModelNode *inst, PartDef *pd, f32 ang) {
    Mat3x4 *pm = (Mat3x4 *)inst->local;
    hal_MtxIdentity(pm);
    if (pd->flags & 1) {
        vec3_add_inplace(pm, -pd->pivot.x, -pd->pivot.y, -pd->pivot.z);
    }
    if (pd->flags & 2) {
        matrix_scale_mul(pm, pd->scale.x, pd->scale.y, pd->scale.z);
    }
    sincos_rotate_buffer_scaled(pm, ang);
    if (pd->flags & 4) {
        quat_to_matrix_convert_b(pm, pd->rot);
    }
    if ((pd->flags & 9) == 9) {
        vec3_add_inplace(pm, pd->trans.x + pd->pivot.x, pd->trans.y + pd->pivot.y, pd->trans.z + pd->pivot.z);
    } else if ((pd->flags & 9) == 8) {
        vec3_add_inplace(pm, pd->trans.x, pd->trans.y, pd->trans.z);
    } else if (pd->flags & 1) {
        vec3_add_inplace(pm, pd->pivot.x, pd->pivot.y, pd->pivot.z);
    }
}

static __inline__ void stub_engine(f32 max_s, f32 min_s, f32 cur_s) {
    (void)max_s;
    (void)min_s;
    (void)cur_s;
}

static __inline__ void speeder_update_camera(SpeederVars *v, f32 d, f32 dt, f32 max_s, f32 min_s, f32 cur_s) {
    s32 p = v->slow;
    f32 s = p ? 0.75f : 1.0f;
    if (s != max_s && max_s != min_s && cur_s != s && cur_s != max_s) {}
    Camera_UpdateCraft(v->player, d, d, g_PlayerCraftVars[p = v->player].craft.orient, s, dt);
}

#define MIN_SPD ((vars->slow == 0) ? 1.875f : 0.9375f)
#define CRU_SPD ((vars->slow == 0) ? 2.625f : 1.3125f)
#define MAX_SPD ((vars->slow == 0) ? 3.5625f : 1.78125f)
void Speeder_Control(SpeederVars *vars, f32 dt) {
    CraftVars *cv = &g_PlayerCraftVars[vars->player].craft;
    u8 rightWingUp = 0;

    if (*(&g_PlayerCraftVars[cv->player].craft.statusFlags) & 1) {
        Vec3f right;
        Vec3f up;
        f32 target = cv->targetSpeed;
        f32 *orientTable = g_PlayerCraftVars[0].craft.orient;

        right.x = ((f32 *)((u8 *)orientTable + cv->player * sizeof(PlayerCraftSlot)))[0];
        right.y = ((f32 *)((u8 *)orientTable + cv->player * sizeof(PlayerCraftSlot)))[3];
        right.z = ((f32 *)((u8 *)orientTable + cv->player * sizeof(PlayerCraftSlot)))[6];
        up.x = 0.0f;
        up.y = -1.0f;
        up.z = 0.0f;
        if (three_component_dot_product(&right, &up) > 0.0f) {
            rightWingUp = 1;
        }
        cv->yawGain = 35.0f;

        if (g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player][10]) {
            target = MIN_SPD + (CRU_SPD - MIN_SPD) / 3.0f;
            vars->brakeT[0] += dt;
            if (vars->brakeT[0] > 0.5f) {
                vars->brakeT[0] = 0.5f;
            }
            if (rightWingUp && !(g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player][11])) {
                cv->yawGain = 60.0f;
            }
        } else {
            vars->brakeT[0] -= dt;
            if (vars->brakeT[0] < 0.0f) {
                vars->brakeT[0] = 0.0f;
            }
            cv->yawGain = 35.0f;
        }

        if (g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player][11]) {
            target = MIN_SPD + (CRU_SPD - MIN_SPD) / 3.0f;
            vars->brakeT[1] += dt;
            if (vars->brakeT[1] > 0.5f) {
                vars->brakeT[1] = 0.5f;
            }
            if (!rightWingUp && !(g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player][10])) {
                cv->yawGain = 60.0f;
            }
        } else {
            vars->brakeT[1] -= dt;
            if (vars->brakeT[1] < 0.0f) {
                vars->brakeT[1] = 0.0f;
            }
        }

        if ((g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player][10]) &&
            (g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player][11])) {
            target = MIN_SPD;
        }

        Speeder_Flap(F5_PTR_GET(vars->partNode[0], ModelNode), F5_PTR_GET(vars->partInfo[0], PartDef), (vars->brakeT[0] / 0.5f) * -90.0f);
        Speeder_Flap(F5_PTR_GET(vars->partNode[1], ModelNode), F5_PTR_GET(vars->partInfo[1], PartDef), (vars->brakeT[1] / 0.5f) * -90.0f);

        if (!(g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player][3])) {
            f32 turn = g_CtrlAxes[vars->player][0];
            if (turn < 0.0f) {
                turn = (1.0f - __cosf(-turn * 1.5707964f));
                Speeder_Flap(F5_PTR_GET(vars->partNode[2], ModelNode), F5_PTR_GET(vars->partInfo[2], PartDef), turn * 45.0f);
                Speeder_Flap(F5_PTR_GET(vars->partNode[3], ModelNode), F5_PTR_GET(vars->partInfo[3], PartDef), 0.0f);
            } else {
                turn = 1.0f - __cosf(turn * 1.5707964f);
                Speeder_Flap(F5_PTR_GET(vars->partNode[2], ModelNode), F5_PTR_GET(vars->partInfo[2], PartDef), 0.0f);
                Speeder_Flap(F5_PTR_GET(vars->partNode[3], ModelNode), F5_PTR_GET(vars->partInfo[3], PartDef), turn * 45.0f);
            }
        } else {
            Speeder_Flap(F5_PTR_GET(vars->partNode[2], ModelNode), F5_PTR_GET(vars->partInfo[2], PartDef), 0.0f);
            Speeder_Flap(F5_PTR_GET(vars->partNode[3], ModelNode), F5_PTR_GET(vars->partInfo[3], PartDef), 0.0f);
        }

        if (g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player][12]) {
            target = MAX_SPD;
        }
        if (!(g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player][11]) &&
            !(g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player][10]) &&
            !(g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player][12])) {
            if (cv->speed < CRU_SPD) {
                target = CRU_SPD;
            }
        }
        if (target < MIN_SPD) {
            target = MIN_SPD;
        }
        if (target > MAX_SPD) {
            target = MAX_SPD;
        }
        cv->targetSpeed = target;
        if (target - cv->speed > cv->accelStep) {
            cv->speed += cv->accelStep;
        } else {
            cv->speed = target;
        }
        if (target - cv->speed < -cv->decelStep) {
            cv->speed -= cv->decelStep;
        } else {
            cv->speed = target;
        }
    } else {
        Speeder_Flap(F5_PTR_GET(vars->partNode[0], ModelNode), F5_PTR_GET(vars->partInfo[0], PartDef), 0.0f);
        Speeder_Flap(F5_PTR_GET(vars->partNode[1], ModelNode), F5_PTR_GET(vars->partInfo[1], PartDef), 0.0f);
        Speeder_Flap(F5_PTR_GET(vars->partNode[2], ModelNode), F5_PTR_GET(vars->partInfo[2], PartDef), 0.0f);
        Speeder_Flap(F5_PTR_GET(vars->partNode[3], ModelNode), F5_PTR_GET(vars->partInfo[3], PartDef), 0.0f);
    }

    {
        f32 max_s;
        f32 min_s;
        f32 cur_s;
        Craft_Fly(cv, dt);
        max_s = MAX_SPD;
        min_s = MIN_SPD;
        cur_s = cv->speed;
        if (((u32)vars << 1) & 1U) {
            vars->slow = 0;
        }
        speeder_update_camera(vars, 0.046875f, dt, max_s, min_s, cur_s);
    }
}
