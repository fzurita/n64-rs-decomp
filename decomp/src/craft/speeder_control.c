/* Merged Pure-C TU: ovl0/fx/craft_configs (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    F5_PTR_CELL(void) inst;
    u8 pad04[0xB0];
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
    f32 baseAltitude;
    f32 hoverHeight;
    f32 hoverGain;
    f32 rollGain;
    f32 pitchGain;
    f32 yawGain;
    f32 turnBias;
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
    u16 pad15a;
    s32 fireMode;
    f32 refireTimer;
    f32 refireDelay;
    f32 refireDelayMulti;
    f32 damageScale;
    f32 secondaryTimer;
    f32 secondaryRefireDelay;
    u32 secondaryType;
    f32 secondaryCharge;
    u16 statusFlags;
    u8 pad182[0x12];
    s32 groundPreset;
    u8 pad198[0x250 - 0x198];
    Mat3x4 orient;
    u8 pad280[0x2A0 - 0x280];
} CraftInitVars;
typedef struct { u8 pad[0xC]; s32 cheatFlags[3]; s32 flags; } GameInfo;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    u16 statusFlags;
    u8 pad[0x2A0 - 2];
} CraftStatusSlot;
typedef struct {
    f32 m[12];
    u8 pad[0x2A0 - 0x30];
} CraftOrient;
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
    u8 pad0[0xB8];
    s32 ownerIdx;
    u8 padBC[0xE8 - 0xBC];
    f32 speed;
    f32 targetSpeed;
    f32 accel;
    f32 decel;
    u8 padF8[0x118 - 0xF8];
    f32 yawGain;
    u8 pad11C[0x180 - 0x11C];
    u16 statusFlags;
    u8 pad182[0x250 - 0x182];
    Mat3x4 orient;
    u8 pad280[0x2A0 - 0x280];
} CraftVars;
typedef struct {
    s32 player;
    f32 brakeT[2];
    F5_PTR_CELL(PartInst) partNode[4];
    F5_PTR_CELL(PartDef) partInfo[4];
    u8 towing;
    u8 slow;
    u8 wrapSaid;
    u8 cablesLeft;
    u8 pad30[0x10C - 0x30];
    u16 aimId;
    u16 pad10E;
    Vec3f aimPos;
    u8 secondaryLatch;
    u8 pad11D[3];
} SpeederVars;
typedef struct {
    u16 cur;
    u8 pad2[4];
} PadState;
typedef struct {
    u8 pad0[6];
    u16 lookMask;
    u8 pad8[0xC];
    u16 brakeLMask;
    u16 brakeRMask;
    u16 boostMask;
    u8 pad1A[0xA];
} InputMap;
typedef struct {
    f32 turn;
    f32 pitch;
} CtrlAxes;

extern const char k_speeder_node_botrns_l[];
extern const char k_speeder_node_botrns_r[];
extern const char k_speeder_node_uptrns_l[];
extern const char k_speeder_node_uptrns_r[];
extern u8 g_CameraTracking;
extern GameInfo g_GameInfo;
extern PadState g_PadStates[];
extern InputMap g_CtrlBindings[];
extern CtrlAxes g_CtrlAxes[];
extern CraftVars g_PlayerCraftVars[];

extern PartInst *hob_inst_find_node_by_name(void *, const char *, void *);
extern void TowCable_Reset(void);
extern void Craft_InitSpeed(void *);
extern void hal_MtxIdentity(Mat3x4 *);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void matrix_scale_mul(Mat3x4 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat3x4 *, f32);
extern void quat_to_matrix_convert_b(Mat3x4 *, f32 *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern f32 __cosf(f32);
extern void Camera_UpdateCraft(s32, f32, f32, CraftOrient *, f32, f32);
extern void Craft_Fly(CraftVars *, f32);

void craft_cfg_init_gian(SpeederVars *sv, s32 player, s16 status) {
    f32 health;
    CraftInitVars *cv;

    cv = (CraftInitVars *)&g_PlayerCraftVars[player];
    cv->statusFlags = status;
    sv->player = player;
    cv->craftType = 4;
    Craft_InitSpeed(cv);
    health = 150.0f;
    if (g_GameInfo.flags & 0x40) {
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
    cv->turnBias = 0.0f;
    cv->yawRate = 0.0f;
    cv->pitchRate = 0.0f;
    cv->rollRate = 0.0f;
    cv->turnScale = 1.4f;
    cv->bankTurnGain = 1.8f;
    cv->baseAltitude = 15.0f;
    cv->hoverHeight = 10.0f;
    cv->hoverGain = 1.0f;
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
    cv->secondaryTimer = 0.0f;
    cv->refireDelay = 0.137f;
    cv->refireDelayMulti = 0.0f;
    cv->secondaryRefireDelay = 0.0f;
    g_GameInfo.cheatFlags[player] &= ~0x01000000;
    sv->brakeT[0] = 0.0f;
    sv->brakeT[1] = 0.0f;
    F5_PTR_SET(sv->partNode[0], PartInst, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), k_speeder_node_botrns_l, &sv->partInfo[0]));
    F5_PTR_SET(sv->partNode[1], PartInst, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), k_speeder_node_botrns_r, &sv->partInfo[1]));
    F5_PTR_SET(sv->partNode[2], PartInst, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), k_speeder_node_uptrns_l, &sv->partInfo[2]));
    F5_PTR_SET(sv->partNode[3], PartInst, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), k_speeder_node_uptrns_r, &sv->partInfo[3]));
    cv->groundPreset = 4;
    TowCable_Reset();
    sv->cablesLeft = 0xFF;
    sv->towing = 0;
    sv->slow = 0;
    sv->secondaryLatch = 0;
    g_CameraTracking = 0;
    sv->aimId = 0xFFFF;
}

static __inline__ void Speeder_Flap(PartInst *inst, PartDef *pd, f32 ang) {
    Mat3x4 *pm = &inst->mat;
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
    Camera_UpdateCraft(v->player, d, d, &((CraftOrient *)&g_PlayerCraftVars[0].orient)[p = v->player], s, dt);
}

#define MIN_SPD ((vars->slow == 0) ? 1.875f : 0.9375f)
#define CRU_SPD ((vars->slow == 0) ? 2.625f : 1.3125f)
#define MAX_SPD ((vars->slow == 0) ? 3.5625f : 1.78125f)
void Speeder_Control(SpeederVars *vars, f32 dt) {
    CraftVars *cv = &g_PlayerCraftVars[vars->player];
    u8 rightWingUp = 0;

    if (((CraftStatusSlot *)&g_PlayerCraftVars[0].statusFlags)[cv->ownerIdx].statusFlags & 1) {
        CraftOrient *orients = (CraftOrient *)&g_PlayerCraftVars[0].orient;
        Vec3f right;
        Vec3f up;
        f32 target = cv->targetSpeed;

        right.x = orients[cv->ownerIdx].m[0];
        right.y = orients[cv->ownerIdx].m[3];
        right.z = orients[cv->ownerIdx].m[6];
        up.x = 0.0f;
        up.y = -1.0f;
        up.z = 0.0f;
        if (three_component_dot_product(&right, &up) > 0.0f) {
            rightWingUp = 1;
        }
        cv->yawGain = 35.0f;

        if (g_PadStates[vars->player].cur & g_CtrlBindings[vars->player].brakeLMask) {
            target = MIN_SPD + (CRU_SPD - MIN_SPD) / 3.0f;
            vars->brakeT[0] += dt;
            if (vars->brakeT[0] > 0.5f) {
                vars->brakeT[0] = 0.5f;
            }
            if (rightWingUp && !(g_PadStates[vars->player].cur & g_CtrlBindings[vars->player].brakeRMask)) {
                cv->yawGain = 60.0f;
            }
        } else {
            vars->brakeT[0] -= dt;
            if (vars->brakeT[0] < 0.0f) {
                vars->brakeT[0] = 0.0f;
            }
            cv->yawGain = 35.0f;
        }

        if (g_PadStates[vars->player].cur & g_CtrlBindings[vars->player].brakeRMask) {
            target = MIN_SPD + (CRU_SPD - MIN_SPD) / 3.0f;
            vars->brakeT[1] += dt;
            if (vars->brakeT[1] > 0.5f) {
                vars->brakeT[1] = 0.5f;
            }
            if (!rightWingUp && !(g_PadStates[vars->player].cur & g_CtrlBindings[vars->player].brakeLMask)) {
                cv->yawGain = 60.0f;
            }
        } else {
            vars->brakeT[1] -= dt;
            if (vars->brakeT[1] < 0.0f) {
                vars->brakeT[1] = 0.0f;
            }
        }

        if ((g_PadStates[vars->player].cur & g_CtrlBindings[vars->player].brakeLMask) &&
            (g_PadStates[vars->player].cur & g_CtrlBindings[vars->player].brakeRMask)) {
            target = MIN_SPD;
        }

        Speeder_Flap(F5_PTR_GET(vars->partNode[0], PartInst), F5_PTR_GET(vars->partInfo[0], PartDef), (vars->brakeT[0] / 0.5f) * -90.0f);
        Speeder_Flap(F5_PTR_GET(vars->partNode[1], PartInst), F5_PTR_GET(vars->partInfo[1], PartDef), (vars->brakeT[1] / 0.5f) * -90.0f);

        if (!(g_PadStates[vars->player].cur & g_CtrlBindings[vars->player].lookMask)) {
            f32 turn = g_CtrlAxes[vars->player].turn;
            if (turn < 0.0f) {
                turn = (1.0f - __cosf(-turn * 1.5707964f));
                Speeder_Flap(F5_PTR_GET(vars->partNode[2], PartInst), F5_PTR_GET(vars->partInfo[2], PartDef), turn * 45.0f);
                Speeder_Flap(F5_PTR_GET(vars->partNode[3], PartInst), F5_PTR_GET(vars->partInfo[3], PartDef), 0.0f);
            } else {
                turn = 1.0f - __cosf(turn * 1.5707964f);
                Speeder_Flap(F5_PTR_GET(vars->partNode[2], PartInst), F5_PTR_GET(vars->partInfo[2], PartDef), 0.0f);
                Speeder_Flap(F5_PTR_GET(vars->partNode[3], PartInst), F5_PTR_GET(vars->partInfo[3], PartDef), turn * 45.0f);
            }
        } else {
            Speeder_Flap(F5_PTR_GET(vars->partNode[2], PartInst), F5_PTR_GET(vars->partInfo[2], PartDef), 0.0f);
            Speeder_Flap(F5_PTR_GET(vars->partNode[3], PartInst), F5_PTR_GET(vars->partInfo[3], PartDef), 0.0f);
        }

        if (g_PadStates[vars->player].cur & g_CtrlBindings[vars->player].boostMask) {
            target = MAX_SPD;
        }
        if (!(g_PadStates[vars->player].cur & g_CtrlBindings[vars->player].brakeRMask) &&
            !(g_PadStates[vars->player].cur & g_CtrlBindings[vars->player].brakeLMask) &&
            !(g_PadStates[vars->player].cur & g_CtrlBindings[vars->player].boostMask)) {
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
        if (target - cv->speed > cv->accel) {
            cv->speed += cv->accel;
        } else {
            cv->speed = target;
        }
        if (target - cv->speed < -cv->decel) {
            cv->speed -= cv->decel;
        } else {
            cv->speed = target;
        }
    } else {
        Speeder_Flap(F5_PTR_GET(vars->partNode[0], PartInst), F5_PTR_GET(vars->partInfo[0], PartDef), 0.0f);
        Speeder_Flap(F5_PTR_GET(vars->partNode[1], PartInst), F5_PTR_GET(vars->partInfo[1], PartDef), 0.0f);
        Speeder_Flap(F5_PTR_GET(vars->partNode[2], PartInst), F5_PTR_GET(vars->partInfo[2], PartDef), 0.0f);
        Speeder_Flap(F5_PTR_GET(vars->partNode[3], PartInst), F5_PTR_GET(vars->partInfo[3], PartDef), 0.0f);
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
