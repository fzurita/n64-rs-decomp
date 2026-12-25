/* Merged Pure-C TU: ovl0/fx/craft_configs (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { u8 pad[0x2A0]; } Craft2A0;
typedef struct { u8 pad[0xC]; s32 fC[3]; s32 f18; } S_121710;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 m[12];
} Mat3x4;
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
    PartInst *partNode[4];
    PartDef *partInfo[4];
    u8 pad2C;
    u8 slow;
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
extern S_121710 g_GameInfo;
extern PadState g_PadStates[];
extern InputMap g_CtrlBindings[];
extern CtrlAxes g_CtrlAxes[];

extern s32 hob_inst_find_node_by_name(void *, const char *, void *);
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
extern f32 Craft_Fly(CraftVars *, f32);

void craft_cfg_init_gian(void *arg0, s32 arg1, s16 arg2) {
    extern Craft2A0 g_PlayerCraftVars[];

    f32 var_f0;
    u8 *temp_s0;

    temp_s0 = (u8 *)&g_PlayerCraftVars[arg1];
    *(s16 *)(temp_s0 + 0x180) = arg2;
    *(s32 *)arg0 = arg1;
    *(s16 *)(temp_s0 + 0xB4) = 4;
    Craft_InitSpeed(temp_s0);
    var_f0 = 150.0f;
    if (g_GameInfo.f18 & 0x40) {
        var_f0 = 40.0f;
    }
    *(f32 *)(temp_s0 + 0xC0) = var_f0;
    *(f32 *)(temp_s0 + 0xC4) = var_f0;
    *(f32 *)(temp_s0 + 0xE8) = (*(u8 *)((s8 *)arg0 + 0x2D) == 0) ? 2.625f : 1.3125f;
    *(f32 *)(temp_s0 + 0xEC) = (*(u8 *)((s8 *)arg0 + 0x2D) == 0) ? 2.625f : 1.3125f;
    *(f32 *)(temp_s0 + 0xF0) = (*(u8 *)((s8 *)arg0 + 0x2D) == 0) ? 0.11875f : 0.059375f;
    *(f32 *)(temp_s0 + 0xF4) = (*(u8 *)((s8 *)arg0 + 0x2D) == 0) ? 0.11875f : 0.059375f;
    *(s32 *)(temp_s0 + 0x13C) = 0;
    *(s32 *)(temp_s0 + 0x14C) = 0;
    *(s32 *)(temp_s0 + 0x11C) = 0;
    *(s32 *)(temp_s0 + 0xD8) = 0;
    *(s32 *)(temp_s0 + 0xDC) = 0;
    *(s32 *)(temp_s0 + 0xE0) = 0;
    *(f32 *)(temp_s0 + 0xF8) = 1.4f;
    *(f32 *)(temp_s0 + 0xFC) = 1.8f;
    *(f32 *)(temp_s0 + 0x104) = 15.0f;
    *(f32 *)(temp_s0 + 0x108) = 10.0f;
    *(f32 *)(temp_s0 + 0x10C) = 1.0f;
    *(f32 *)(temp_s0 + 0x110) = -40.0f;
    *(f32 *)(temp_s0 + 0x114) = -40.0f;
    *(f32 *)(temp_s0 + 0x118) = 35.0f;
    *(f32 *)(temp_s0 + 0x120) = 35.0f;
    *(f32 *)(temp_s0 + 0x124) = 35.0f;
    *(f32 *)(temp_s0 + 0x130) = 0.75f;
    *(f32 *)(temp_s0 + 0x134) = 3.0f;
    *(f32 *)(temp_s0 + 0x138) = 20.0f;
    *(f32 *)(temp_s0 + 0x140) = 10.0f;
    *(f32 *)(temp_s0 + 0x144) = 60.0f;
    *(f32 *)(temp_s0 + 0x148) = 10.0f;
    *(f32 *)(temp_s0 + 0x150) = 5.0f;
    *(f32 *)(temp_s0 + 0x154) = 40.0f;
    *(f32 *)(temp_s0 + 0x128) = 0.2f;
    *(f32 *)(temp_s0 + 0x12C) = 0.15f;
    *(s16 *)(temp_s0 + 0x158) = 0;
    *(s32 *)(temp_s0 + 0x160) = 0;
    *(s32 *)(temp_s0 + 0x170) = 0;
    *(f32 *)(temp_s0 + 0x164) = 0.137f;
    *(s32 *)(temp_s0 + 0x168) = 0;
    *(s32 *)(temp_s0 + 0x174) = 0;
    g_GameInfo.fC[arg1] &= ~0x01000000;
    *(s32 *)((s8 *)arg0 + 4) = 0;
    *(s32 *)((s8 *)arg0 + 8) = 0;
    *(s32 *)((s8 *)arg0 + 0xC) = hob_inst_find_node_by_name(*(void **)temp_s0, k_speeder_node_botrns_l, (u8 *)arg0 + 0x1C);
    *(s32 *)((s8 *)arg0 + 0x10) = hob_inst_find_node_by_name(*(void **)temp_s0, k_speeder_node_botrns_r, (u8 *)arg0 + 0x20);
    *(s32 *)((s8 *)arg0 + 0x14) = hob_inst_find_node_by_name(*(void **)temp_s0, k_speeder_node_uptrns_l, (u8 *)arg0 + 0x24);
    *(s32 *)((s8 *)arg0 + 0x18) = hob_inst_find_node_by_name(*(void **)temp_s0, k_speeder_node_uptrns_r, (u8 *)arg0 + 0x28);
    *(s32 *)(temp_s0 + 0x194) = 4;
    TowCable_Reset();
    *(u8 *)((s8 *)arg0 + 0x2F) = 0xFF;
    *(s8 *)((s8 *)arg0 + 0x2C) = 0;
    *(u8 *)((s8 *)arg0 + 0x2D) = 0;
    *(s8 *)((s8 *)arg0 + 0x11C) = 0;
    g_CameraTracking = 0;
    *(u16 *)((s8 *)arg0 + 0x10C) = 0xFFFF;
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

static __inline__ void call_47084(SpeederVars *v, f32 d, f32 dt) {
    extern CraftVars g_PlayerCraftVars[];

    s32 p = v->slow;
    f32 s = p ? 0.75f : 1.0f;
    Camera_UpdateCraft(v->player, d, d, &((CraftOrient *)((u8 *)g_PlayerCraftVars + 0x250))[p = v->player], s, dt);
}

#define MIN_SPD ((vars->slow == 0) ? 1.875f : 0.9375f)
#define CRU_SPD ((vars->slow == 0) ? 2.625f : 1.3125f)
#define MAX_SPD ((vars->slow == 0) ? 3.5625f : 1.78125f)
void Speeder_Control(SpeederVars *vars, f32 dt) {
    extern CraftVars g_PlayerCraftVars[];

    CraftVars *cv = &g_PlayerCraftVars[vars->player];
    u8 rightWingUp = 0;

    if (*(u16 *)(((u8 *)g_PlayerCraftVars + 0x180) + cv->ownerIdx * (s32)sizeof(CraftVars)) & 1) {
        Vec3f right;
        Vec3f up;
        f32 target = cv->targetSpeed;

        right.x = ((CraftOrient *)((u8 *)g_PlayerCraftVars + 0x250))[cv->ownerIdx].m[0];
        right.y = ((CraftOrient *)((u8 *)g_PlayerCraftVars + 0x250))[cv->ownerIdx].m[3];
        right.z = ((CraftOrient *)((u8 *)g_PlayerCraftVars + 0x250))[cv->ownerIdx].m[6];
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

        Speeder_Flap(vars->partNode[0], vars->partInfo[0], (vars->brakeT[0] / 0.5f) * -90.0f);
        Speeder_Flap(vars->partNode[1], vars->partInfo[1], (vars->brakeT[1] / 0.5f) * -90.0f);

        if (!(g_PadStates[vars->player].cur & g_CtrlBindings[vars->player].lookMask)) {
            f32 turn = g_CtrlAxes[vars->player].turn;
            if (turn < 0.0f) {
                turn = (1.0f - __cosf(-turn * 1.5707964f));
                Speeder_Flap(vars->partNode[2], vars->partInfo[2], turn * 45.0f);
                Speeder_Flap(vars->partNode[3], vars->partInfo[3], 0.0f);
            } else {
                turn = 1.0f - __cosf(turn * 1.5707964f);
                Speeder_Flap(vars->partNode[2], vars->partInfo[2], 0.0f);
                Speeder_Flap(vars->partNode[3], vars->partInfo[3], turn * 45.0f);
            }
        } else {
            Speeder_Flap(vars->partNode[2], vars->partInfo[2], 0.0f);
            Speeder_Flap(vars->partNode[3], vars->partInfo[3], 0.0f);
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
        Speeder_Flap(vars->partNode[0], vars->partInfo[0], 0.0f);
        Speeder_Flap(vars->partNode[1], vars->partInfo[1], 0.0f);
        Speeder_Flap(vars->partNode[2], vars->partInfo[2], 0.0f);
        Speeder_Flap(vars->partNode[3], vars->partInfo[3], 0.0f);
    }

    {
        f32 r = Craft_Fly(cv, dt);
        f32 max_s = MAX_SPD;
        f32 min_s = MIN_SPD;
        f32 cur_s = cv->speed;
        if (r != max_s && max_s != min_s && cur_s != r && cur_s != max_s) {}
        call_47084(vars, 0.046875f, dt);
    }
}
