/* Merged Pure-C TU: ovl0/craft/vwing (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    F5_PTR_CELL(void) inst;
    Vec3f pos;
    u8 pad10[0x28 - 0x10];
    Vec3f vel;
    u8 pad34[0xB4 - 0x34];
    u16 craftType;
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
    f32 groundCraftFlag;
    f32 rollGain;
    f32 pitchGain;
    f32 yawGain;
    f32 yawImpulse;
    f32 bankLimit;
    f32 pitchLimit;
    f32 deadzoneX;
    f32 deadzoneY;
    f32 pitchRecoverRate;
    f32 levelRate;
    f32 hitRollKick;
    f32 rollImpulse;
    f32 rollImpulseDecay;
    f32 rollImpulseMax;
    f32 hitPitchKick;
    f32 pitchImpulse;
    f32 pitchImpulseDecay;
    f32 pitchImpulseMax;
    u16 gunIndex;
    u16 pad15A;
    s32 fireMode;
    f32 refireTimer;
    f32 refireDelay;
    f32 refireDelayMulti;
    f32 damageScale;
    f32 secondaryRefireTimer;
    f32 secondaryRefireDelay;
    s32 secondaryType;
    f32 secondaryParam;
    u16 statusFlags;
    u16 pad182;
    f32 invulnTimer;
    f32 damageTimer;
    f32 explodeTimer;
    f32 boostTimer;
    u8 pad194[0x250 - 0x194];
    f32 orient[12];
    u8 pad280[0x2A0 - 0x280];
} CraftVars;
typedef struct {
    F5_PTR_CELL(void) inst;
    Vec3f pos;
    u8 pad10[0x28 - 0x10];
    Vec3f vel;
    u8 pad34[0xB4 - 0x34];
    u16 craftType;
    u16 objId;
    s32 player;
    F5_PTR_CELL(void) shadow;
    u8 padC0[0x158 - 0xC0];
    u16 gunIndex;
    u16 pad15A;
    s32 fireMode;
    f32 refireTimer;
    f32 refireDelay;
    f32 refireDelayMulti;
    f32 damageScale;
    u8 pad170[8];
    s32 secondaryType;
    s32 pad17C;
    u16 statusFlags;
    u16 pad182;
    f32 invulnTimer;
    u8 pad188[0x29C - 0x188];
} PlayerCraftVars;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    PlayerCraftVars craft;
} PlayerEntry;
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
    F5_PTR_CELL(NodeAnimInfo) flap_info[2];
    F5_PTR_CELL(ModelNode) flap_node[2];
    f32 spin;
    f32 heat;
    u8 overheated;
    u8 wait_release;
    u8 shot_count;
    u8 pad1F;
    u16 aim_id;
    u16 pad22;
    Vec3f aim_pos;
} VwingVars;
typedef struct {
    u8 pad0[0xB8];
    s32 player;
    u8 padBC[0xE8 - 0xBC];
    f32 speed;
    f32 target_speed;
    f32 accel_step;
    f32 decel_step;
    u8 padF8[0x118 - 0xF8];
    f32 yaw_gain;
    u8 pad11C[0x180 - 0x11C];
    u16 status_flags;
    u8 pad182[0x190 - 0x182];
    f32 boost_timer;
    u8 pad194[0x250 - 0x194];
    f32 orient[12];
    u8 pad280[0x2A0 - 0x280];
} CraftSlot;
typedef struct {
    u16 buttons;
    u8 f2;
    u8 f3;
    u16 f4;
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
    u8 pad0[0x160];
    s32 fire_mode;
    u8 pad164[0x2A0 - 0x164];
} CraftSlotM4;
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
    F5_PTR_CELL(void) view;
    s32 pad4;
    F5_PTR_CELL(void) draw_list;
} DrawArgs;
typedef struct {
    u16 source_id;
} HitMsg;
extern s32 g_GameProgressFlags;
extern PadState g_PadStates[];
extern u16 g_CtrlBindings[][18];
extern f32 g_CtrlAxes[][2];
extern u8 g_GameInfo;
extern s32 g_vwing_laser_params;
extern Vec3f g_vwing_cockpit_gun_offsets[];
extern PlayerView g_Viewports[];
extern s32 g_vwing_trail_params;
extern s32 g_LoopFlags;
extern u16 g_ObjListIds[];
extern CraftVars g_PlayerCraftVars[];
extern PlayerEntry g_Players[];

extern void * hob_inst_find_node_by_name(void *, void *, void *);
extern void Craft_InitSpeed(void *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void hal_MtxTransformPoint(f32 *, Vec3f *, Vec3f *);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 Craft_SayOnce(s32, u16);
extern void craft_play_force_effect(CraftVars *, s32);
extern u8 craft_contrail_get_prev_trigger(s32);
extern f32 craft_contrail_get_timer(s32);
extern void craft_contrail_set_trigger(s32, s32, f32);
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
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern F5_RET_ABI(u16, s32) weapon_fire_projectile(s32, u16, Mat3x4 *, void *, u16, f32, f32);
extern void FF_PlayEffect(void *, void *, void *);
extern void Craft_SayWarning(s32, s32);
extern u16 Craft_FindAimTargetW(void *, Vec3f *, u16, f32, f32, f32);
extern u8 hud_target_update(s32, f32, void *, void *, u8, u16 *, u16);
extern void hud_target_fire(s32, u16, void *, void *, s32, u16, u16);
extern void craft_contrail_update(s32, f32);
extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern void hal_MtxMul(void *, Mat3x4Flat *, void *);
extern void hal_MtxSetScale(Mat3x4Flat *, f32, f32, f32);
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
extern void Craft_PlaceAtStart(PlayerCraftVars *, void *);
extern void Craft_OnHit(PlayerCraftVars *, void *);
extern void Craft_StopForceEffects(PlayerCraftVars *);
extern void Craft_FreeAttached(PlayerCraftVars *);
extern s32 EngineSound_Handler(void *, u16, void *);
extern void hud_target_reticle_update(s32, void *, void *);
extern void hud_target_emitter_cleanup(void);
extern u8 hud_target_craft_state(s32);
extern void hud_target_entry_reset(void);
extern void Trails_Create(PlayerCraftVars *, s32, void *);
extern void craft_contrail_free(s32);
extern void craft_contrail_reset(s32);

static const char s_ro_glwa[] = "glwa";
static const char s_ro_trl[] = "trl";

void Vwing_Init(void *arg0, s32 arg1, s16 arg2) {
    VwingVars *vv = (VwingVars *)arg0;
    CraftVars *cv = &g_PlayerCraftVars[arg1];
    f32 health;

    cv->statusFlags = arg2;
    vv->craft_idx = arg1;
    cv->craftType = 3;
    Craft_InitSpeed(cv);
    health = 150.0f;
    if (g_GameProgressFlags & 0x40) {
        health = 40.0f;
    }
    cv->health = health;
    cv->maxHealth = health;
    cv->rollImpulse = 0.0f;
    cv->pitchImpulse = 0.0f;
    cv->yawImpulse = 0.0f;
    cv->yawRate = 0.0f;
    cv->pitchRate = 0.0f;
    cv->rollRate = 0.0f;
    cv->accelStep = 0.14999999f;
    cv->speed = 3.0f;
    cv->targetSpeed = 3.0f;
    cv->decelStep = 0.33333334f;
    cv->turnScale = 1.6f;
    cv->bankTurnGain = 1.5f;
    cv->altCeiling = 15.0f;
    cv->hoverHeight = 20.0f;
    cv->rollGain = -40.0f;
    cv->pitchGain = -45.0f;
    cv->yawGain = 50.0f;
    cv->bankLimit = 45.0f;
    cv->pitchLimit = 75.0f;
    cv->hitRollKick = 20.0f;
    cv->rollImpulseDecay = 10.0f;
    cv->hitPitchKick = 10.0f;
    cv->pitchImpulseMax = 50.0f;
    cv->deadzoneX = 0.25f;
    cv->deadzoneY = 0.25f;
    cv->pitchRecoverRate = 0.75f;
    cv->levelRate = 1.75f;
    cv->rollImpulseMax = 60.0f;
    cv->pitchImpulseDecay = 5.0f;
    cv->gunIndex = 0;
    cv->refireTimer = 0.0f;
    cv->refireDelay = 0.2f;
    cv->refireDelayMulti = 0.05f;
    vv->heat = 0.0f;
    vv->overheated = 0;
    vv->wait_release = 0;
    cv->secondaryRefireTimer = 0.0f;
    cv->secondaryRefireDelay = 0.2f;
    cv->boostTimer = 0.0f;
    F5_PTR_SET(vv->flap_node[0], ModelNode, (ModelNode *)hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), "f_trns_l", &vv->flap_info[0]));
    F5_PTR_SET(vv->flap_node[1], ModelNode, (ModelNode *)hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), "f_trns_r", &vv->flap_info[1]));
    vv->aim_id = 0xFFFF;
}

static __inline__ void anim_flap_x(ModelNode *node, NodeAnimInfo *info, f32 pitch) {
    f32 *m = node->local;
    hal_MtxIdentity(m);
    if ((info->flags & 1) != 0) {
        vec3_add_inplace(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
    }
    if ((info->flags & 2) != 0) {
        matrix_scale_mul(m, info->scale.x, info->scale.y, info->scale.z);
    }
    if ((info->flags & 4) != 0) {
        quat_to_matrix_convert_b(m, info->rot);
    }
    sincos_rotate_buffer_scaled(m, pitch);
    if ((info->flags & 9) == 9) {
        vec3_add_inplace(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        vec3_add_inplace(m, info->trans.x, info->trans.y, info->trans.z);
    } else if ((info->flags & 1) != 0) {
        vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

void Vwing_Control(VwingVars *arg0, f32 arg1) {
    CraftVars *cv = &g_PlayerCraftVars[arg0->craft_idx]; f32 cam_dist = 0.375f;

    if ((*(u16 *)((u8 *)g_PlayerCraftVars + (u32)(cv->player * sizeof(CraftVars)) + 0x180) & 1) != 0) {
        Vec3f pos;
        Vec3f v;
        Vec3f side;
        Vec3f up;
        f32 target = cv->targetSpeed;

        f32 *ob = g_PlayerCraftVars[0].orient; side.x = ((f32 *)((u8 *)ob + cv->player * sizeof(CraftVars)))[0];
        side.y = ((f32 *)((u8 *)ob + cv->player * sizeof(CraftVars)))[3];
        side.z = ((f32 *)((u8 *)ob + cv->player * sizeof(CraftVars)))[6];
        up.x = 0.0f;
        up.y = -1.0f;
        up.z = 0.0f;
        three_component_dot_product(&side, &up);

        if (((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][9]) != 0) &&
            ((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][12]) == 0) &&
            (cv->boostTimer == 0.0f)) {
            target -= 1.0f;
            cv->yawGain = 90.0f;
        } else {
            cv->yawGain = 50.0f;
        }
        if (cv->boostTimer > 0.0f) {
            cv->yawGain = 30.0f;
        }
        if (target < 2.25f) {
            target = 2.25f;
        }
        if (((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][12]) != 0) &&
            ((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][9]) == 0) &&
            (cv->boostTimer == 0.0f)) {
            target += 0.45f;
        }
        if (((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][12]) != 0) &&
            (cv->boostTimer == 0.0f)) {
            if (craft_contrail_get_prev_trigger(0) == 0) {
                craft_contrail_set_trigger(0, 1, 0.0f);
            }
        } else if ((craft_contrail_get_prev_trigger(0) == 1) && (craft_contrail_get_timer(0) == 0.0f)) {
            craft_contrail_set_trigger(0, 1, 0.5f);
        }

        if (((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][9]) == 0) &&
            ((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][12]) == 0) &&
            (cv->speed < 3.0f) &&
            (cv->boostTimer == 0.0f)) {
            target += 1.0f;
            if (target > 3.0f) {
                target = 3.0f;
            }
        }
        if (target > 4.5f) {
            target = 4.5f;
        }

        if (cv->boostTimer > 0.0f) {
            if (cv->boostTimer > 6.0f) {
                target = 6.0f;
            } else if (target > 3.0f) {
                target = 3.0f;
            }
            cv->boostTimer -= arg1;
            if (cv->boostTimer < 0.0f) {
                cv->boostTimer = 0.0f;
            }
            if ((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][17]) != 0) {
                Craft_SayOnce(g_GameInfo != 0xF ? 0x130 : 0x214, 9);
            }
        } else if ((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][17]) != 0) {
            f32 *m;
            cv->boostTimer = 12.0f;

            m = g_PlayerCraftVars[arg0->craft_idx].orient;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -1.0f;
            hal_MtxTransformPoint(m, &v, &pos);
            v.x = m[2];
            v.y = m[5];
            v.z = m[8];
            sndAddEmitter(NULL, &pos, &v, 20.0f, 0.0f, 0, 0x24, 0x78, 0);

            m = g_PlayerCraftVars[arg0->craft_idx].orient;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -1.0f;
            hal_MtxTransformPoint(m, &v, &pos);
            v.x = m[2];
            v.y = m[5];
            v.z = m[8];
            sndAddEmitter(NULL, &pos, &v, 20.0f, 0.0f, 0, 0x24, 0x78, 0);

            Craft_SayOnce(g_GameInfo != 0xF ? 0x12B : 0x20F, 9);
            craft_play_force_effect(cv, 8);
            craft_contrail_set_trigger(0, 2, 10.799999f);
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
    Craft_Fly(cv, arg1);
    {
        f32 zoom = 1.0f;
        Camera_UpdateCraft(arg0->craft_idx, cam_dist, 0.375f, g_PlayerCraftVars[arg0->craft_idx].orient, zoom, arg1);
    }
    anim_flap_x(F5_PTR_GET(arg0->flap_node[0], ModelNode), F5_PTR_GET(arg0->flap_info[0], NodeAnimInfo), g_CtrlAxes[cv->player][0] * 45.0f);
    anim_flap_x(F5_PTR_GET(arg0->flap_node[1], ModelNode), F5_PTR_GET(arg0->flap_info[1], NodeAnimInfo), g_CtrlAxes[cv->player][0] * -45.0f);
}

void Vwing_FireLasers(VwingVars *arg0, u32 arg1, f32 arg2, u8 arg3, Vec3f *arg4) {
    Mat3x4 mat;
    Vec3f v;
    Quat rot;
    Vec3f dir;
    Vec3f axis;
    CraftVars *c = &g_PlayerCraftVars[arg0->craft_idx];

    hob_inst_get_hardpoint(F5_PTR_GET(c->inst, void), "a_b", arg1 & 1, &mat, 0, 0);
    if (F5_PTR_GET(g_Viewports[arg0->craft_idx].cam, CamMode)->mode == 3) {
        FF_PlayEffect(&mat, &g_vwing_cockpit_gun_offsets[arg1 & 1], c);
    }
    if (((CraftSlotM4 *)((u8 *)g_PlayerCraftVars - 4))[arg0->craft_idx].fire_mode == 1) {
        quat_from_unit_axis_angle(&rot, &mat.fwd, arg2);
        quat_rotate_vector(&rot, &mat.up, &v);
        mat.pos.x += v.x * 0.015f;
        mat.pos.y += v.y * 0.015f;
        mat.pos.z += v.z * 0.015f;
        if (F5_PTR_GET(g_Viewports[arg0->craft_idx].cam, CamMode)->mode != 3) {
            goto fire;
        }
    }
    if (arg0->aim_id != 0xFFFF) {
        f32 ang;
        dir.x = arg0->aim_pos.x - mat.pos.x;
        dir.y = arg0->aim_pos.y - mat.pos.y;
        dir.z = arg0->aim_pos.z - mat.pos.z;
        hal_VecNormalize(&dir);
        ang = math_acos_via_asin_complement(three_component_dot_product(&mat.fwd, &dir)) * 57.295776f;
        hal_VecCross(&axis, &mat.fwd, &dir);
        if (F5_PTR_GET(g_Viewports[arg0->craft_idx].cam, CamMode)->mode != 3) {
            ang *= 0.4f;
            drive_trig_pair_step(&rot, &axis, ang);
        } else if (((CraftSlotM4 *)((u8 *)g_PlayerCraftVars - 4))[arg0->craft_idx].fire_mode != 1) {
            ang *= 0.8f;
            drive_trig_pair_step(&rot, &axis, ang);
        } else {
            ang *= 0.6f;
            drive_trig_pair_step(&rot, &axis, ang);
        }
        dir = mat.fwd;
        quat_rotate_vector(&rot, &dir, &mat.fwd);
        dir = mat.up;
        quat_rotate_vector(&rot, &dir, &mat.up);
    }
fire:
    weapon_fire_projectile(0, c->objId, &mat, &g_vwing_laser_params, arg3, 12.5f, c->damageScale);
    *arg4 = mat.pos;
}

static __inline__ void vwing_cool(VwingVars *arg0, f32 dt) {
    if (arg0->heat > 0.0f) {
        arg0->heat -= dt * 20.0f;
        if (arg0->heat < 0.0f) {
            arg0->heat = 0.0f;
        }
    }
}

void Vwing_Update(VwingVars *arg0, f32 arg1) {
    Vec3f muzzle;
    u16 target;
    PlayerCraftVars *cv = &g_Players[arg0->craft_idx].craft;

    if ((g_Players[cv->player].craft.statusFlags & 1) != 0) {
        if (cv->refireTimer > 0.0f) {
            cv->refireTimer -= arg1;
            goto aim;
        }
        if ((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][13]) != 0) {
            if (g_Players[arg0->craft_idx].craft.fireMode == 1) {
                if (arg0->heat < 30.0f || arg0->overheated == 0) {
                    arg0->overheated = 0;
                    if (arg0->wait_release == 0) {
                        cv->refireTimer += cv->refireDelayMulti;
                        Vwing_FireLasers(arg0, 0, arg0->spin, (u8)(arg0->shot_count % 6) == 0, &muzzle);
                        arg0->shot_count++;
                        Vwing_FireLasers(arg0, 1, -arg0->spin, (u8)(arg0->shot_count % 6) == 0, &muzzle);
                        arg0->shot_count++;
                        arg0->spin += arg1 * 800.0f;
                        if (arg0->spin > 360.0f) {
                            arg0->spin -= 360.0f;
                        }
                        arg0->heat += arg1 * 100.0f;
                        if (arg0->heat > 100.0f) {
                            arg0->overheated = 1;
                            Craft_SayOnce(g_GameInfo != 0xF ? 0x12E : 0x212, 1);
                            Craft_SayOnce(g_GameInfo != 0xF ? 0x12F : 0x213, 1);
                        }
                        sndAddEmitter(NULL, &muzzle, &cv->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
                    }
                } else {
                    vwing_cool(arg0, arg1);
                    arg0->wait_release = 1;
                    Craft_SayOnce(g_GameInfo != 0xF ? 0x12D : 0x211, 1);
                }
            } else {
                if (arg0->heat < 30.0f || arg0->overheated == 0) {
                    arg0->overheated = 0;
                    if (arg0->wait_release == 0) {
                        cv->refireTimer += cv->refireDelay;
                        Vwing_FireLasers(arg0, cv->gunIndex, 0.0f, 1, &muzzle);
                        cv->gunIndex ^= 1;
                        sndAddEmitter(NULL, &muzzle, &cv->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
                    }
                } else {
                    vwing_cool(arg0, arg1);
                    arg0->wait_release = 1;
                }
            }
        } else {
            vwing_cool(arg0, arg1);
            arg0->wait_release = 0;
        }
        if (hud_target_update(0, arg1, &cv->pos, F5_PTR_GET(cv->inst, void), g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][14], &target, cv->objId) != 0) {
            hud_target_fire(0, cv->objId, &cv->pos, F5_PTR_GET(cv->inst, void), cv->secondaryType, cv->gunIndex, target);
        }
        if ((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][15]) != 0) {
            cv->fireMode ^= 1;
            cv->gunIndex = 0;
            arg0->spin = 0.0f;
            arg0->shot_count = 0;
            if (g_Players[arg0->craft_idx].craft.fireMode == 1) {
                Craft_SayWarning(g_GameInfo != 0xF ? 0x12C : 0x210, 9);
            }
        }
    }
aim:
    target = Craft_FindAimTargetW(&cv->pos, &arg0->aim_pos, arg0->aim_id, 10.0f, 0.987f, 12.5f);
    if (target != 0xFFFF) {
        arg0->aim_id = target;
    } else {
        arg0->aim_id = 0xFFFF;
    }
    craft_contrail_update(0, arg1);
}

s32 Vwing_Handler(GameObj *arg0, u16 arg1, void *arg2) {
    s32 *vars = F5_PTR_GET(arg0->vars, s32);
    PlayerCraftVars *cv;

    if (arg1 != 2 && (g_LoopFlags & 4) != 0) {
        return 1;
    }
    switch (arg1) {
        case MSG_CREATE: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)arg2;

            vars = (s32 *)heap_alloc(0x30, 0);
            F5_PTR_SET(arg0->vars, s32, vars);
            cv = &g_Players[(s32)params[0]].craft;
            F5_PTR_SET(cv->inst, void, hob_inst_create("vwing"));
            cv->objId = arg0->id;
            F5_PTR_SET(arg0->inst, void, F5_PTR_GET(cv->inst, void));
            F5_PTR_SET(arg0->frame, void, &cv->pos);
            if (params[0] >= 0.0f) {
                g_Players[(s32)params[0]].player_obj_id = arg0->id;
                cv->player = (s32)params[0];
                status = 1;
            } else {
                status = 0;
            }
            Craft_PlaceAtStart(cv, NULL);
            Vwing_Init(vars, (s32)params[0], status);
            cv->secondaryType = hud_target_craft_state(0);
            Trails_Create(cv, 0, &g_vwing_trail_params);
            actor_list_add(g_ObjListIds[1], arg0);
            actor_list_add(g_ObjListIds[14], arg0);
            F5_PTR_SET(cv->shadow, void, ((g_GameProgressFlags & 2) != 0) ? shadow_mesh_alloc(0.13f, 0.26f, 11) : shadow_mesh_alloc(0.2f, 0.15f, 1));
            sound_params[0] = arg0->id;
            sound_params[1] = cv->craftType;
            actor_create(EngineSound_Handler, sound_params, 1, 100);
            actor_create(Glow_Handler, &arg0->id, 1, 100);
            break;
        }
        case MSG_RESET:
            cv = &g_Players[*vars].craft;
            cv->invulnTimer = 2.0f;
            cv->statusFlags = (cv->statusFlags & ~0x20) | 0x40;
            Craft_PlaceAtStart(cv, &cv->pos);
            Vwing_Init(vars, cv->player, 0x40);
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
            break;
        case MSG_UPDATE:
            Vwing_Control(vars, *(f32 *)arg2);
            Vwing_Update(vars, *(f32 *)arg2);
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
            if ((cv->statusFlags & 0x100) == 0) {
                if (F5_PTR_GET(g_Viewports[cv->player].cam, CamMode)->mode != 3) {
                    if ((g_GameProgressFlags & 2) != 0 && (g_LoopFlags & 1) == 0) {
                        Mat3x4Flat mat;
                        hal_MtxSetScale(&mat, 1.4f, 1.4f, 1.4f);
                        hal_MtxMul((u8 *)F5_PTR_GET(cv->inst, void) + 0x28, &mat, (u8 *)F5_PTR_GET(cv->inst, void) + 0x28);
                    }
                    Model_Draw(F5_PTR_GET(da->view, void), F5_PTR_GET(cv->inst, void), &cv->pos, 1.0f);
                    if ((cv->statusFlags & 0x80) == 0) {
                        shadow_mesh_submit(F5_PTR_GET(da->draw_list, void), F5_PTR_GET(da->view, void), &cv->pos, F5_PTR_GET(cv->shadow, void));
                    }
                }
                hud_target_reticle_update(0, da, &cv->pos);
            }
            break;
        }
    }
    return 1;
}
