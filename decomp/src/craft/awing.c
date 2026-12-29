/* Merged Pure-C TU: ovl0/fx/weapons (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

enum AutoAimHemisphere {
    AUTOAIM_ALL     = 0,
    AUTOAIM_VENTRAL = 1,
    AUTOAIM_DORSAL  = 2
};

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
    f32 rollImpulseMax;
    f32 hitPitchKick;
    f32 pitchImpulse;
    f32 pitchImpulseDecay;
    f32 pitchImpulseMax;
    s16 gunIndex;
    u16 pad15A;
    s32 fireMode;
    f32 refireTimer;
    f32 refireDelay;
    f32 refireDelayMulti;
    f32 damageScale;
    f32 secRefireTimer;
    f32 secRefireDelay;
    u32 secondaryType;
    f32 secChargeTimer;
    u16 statusFlags;
    u16 pad182;
    f32 invulnTimer;
    f32 hitTimer;
    f32 explodeTimer;
    f32 boostTimer;
    u8 pad194[0x250 - 0x194];
    u8 orient[0x50];
} CraftInitVars;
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
    F5_PTR_CELL(NodeAnimInfo) flap_info[2];
    F5_PTR_CELL(ModelNode) flap_node[2];
    F5_PTR_CELL(NodeAnimInfo) eng_info[2];
    F5_PTR_CELL(ModelNode) eng_node[2];
} AwingVars;
typedef struct {
    u8 pad0[0xB8];
    s32 player;
    u8 padBC[0xE8 - 0xBC];
    f32 speed;
    f32 target_speed;
    f32 accel_step;
    f32 decel_step;
    u8 padF8[0x180 - 0xF8];
    u16 status_flags;
    u8 pad182[0x250 - 0x182];
    u8 orient[0x50];
} CraftSlot;
typedef struct {
    u16 buttons;
    u8 stickX;
    u8 stickY;
    u16 status;
} PadState;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
} ObjBody;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
} ObjVars;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(ObjVars) vars;
    F5_PTR_CELL(void) model;
    u8 pad10[4];
    u16 flags;
} GameObj;
typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 x, y, z, w; } Quat;
typedef struct { Vec3 p0; Vec3 p1; Vec3 p2; f32 pad[3]; } Mat30;
typedef struct { s32 player; u8 pad_0[0x3C]; f32 gunYawL; f32 gunYawR; } AwingLaserVars;
typedef struct { F5_PTR_CELL(void) model; u8 pad_0[0xB2]; u16 objId; u8 pad_1[0xB4]; f32 damageScale; } AwingCraftFireVars;
typedef struct { u8 pad_0[0x4]; F5_PTR_CELL(void) cam; u8 pad_end[0x13C]; } AwingViewport;
typedef struct {
    f32 m[12];
} Mat3x4;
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
    F5_PTR_CELL(void) inst;
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad34[0xB6 - 0x34];
    u16 objId;
    s32 ownerIdx;
    u8 padBC[0x158 - 0xBC];
    u16 gunIndex;
    u16 pad15A;
    s32 fireMode;
    f32 refireTimer;
    f32 refireDelay;
    f32 refireDelayMulti;
    u8 pad16C[0x178 - 0x16C];
    s32 secondaryType;
    u8 pad17C[4];
    u16 statusFlags;
    u8 pad182[0x29C - 0x182];
} CraftVars;
typedef struct {
    u8 pad0[4];
    CraftVars cv;
} AwingPlayerSlot;
typedef struct {
    s32 player;
    F5_PTR_CELL(void) flapInfo[2];
    F5_PTR_CELL(void) flapNode[2];
    F5_PTR_CELL(void) engInfo[2];
    F5_PTR_CELL(void) engNode[2];
    F5_PTR_CELL(PartDef) gunInfo[2];
    F5_PTR_CELL(PartInst) gunNode[2];
    u16 aimId;
    u16 pad36;
    f32 gunPitch;
    f32 gunPitchTarget;
    f32 gunYaw[2];
    u8 secGun;
} AwingFullVars;
typedef union {
    u16 keys[18];
    struct {
        u8 pad0[0x1A];
        u16 fireMask;
#ifdef PC_PORT
        /* On N64 BE, secMask at +0x1D is the low byte of u16 keys[14];
         * on little-endian PC hosts, the low byte of keys[14] sits at +0x1C. */
        u8 secMask;
        u8 pad1D;
#else
        u8 pad1C;
        u8 secMask;
#endif
        u16 modeMask;
        u8 pad20[4];
    } map;
} InputMap;
typedef struct {
    u8 pad0[4];
    u16 mode;
} CamObj;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(CamObj) cam;
    u8 pad8[0x144 - 8];
} Viewport;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(s32) vars;
    F5_PTR_CELL(void) frame;
    F5_PTR_CELL(void) inst;
    u8 pad10[6];
    u16 id;
} AwingActorObj;
typedef struct {
    F5_PTR_CELL(void) inst;
    union {
        u8 body[0xB0];
        struct {
            Vec3f pos;
            Vec3f fwd;
            Vec3f up;
            Vec3f vel;
        } p;
    } u;
    u16 craft_type;
    u16 obj_id;
    s32 player;
    F5_PTR_CELL(void) shadow;
    u8 padC0[0x158 - 0xC0];
    u16 gunIndex;
    u16 pad15A;
    s32 fireMode;
    f32 refireTimer;
    f32 refireDelay;
    f32 refireDelayMulti;
    u8 pad16C[0x178 - 0x16C];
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
    u8 pad0[4];
    u16 mode;
} CamMode;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(CamMode) cam;
    u8 pad8[0x13C];
} PlayerView;
typedef struct {
    F5_PTR_CELL(void) view;
    s32 pad4;
    F5_PTR_CELL(void) draw_list;
} DrawArgs;
typedef struct {
    u16 source_id;
} HitMsg;
extern s32 g_GameProgressFlags;
extern f32 g_CtrlAxes[][2];
extern u16 g_AimLists[];
extern u16 g_ObjListIds[];
extern s32 g_awing_laser_params;
extern Vec3 g_awing_cockpit_gun_offsets[];
extern f32 g_awing_cockpit_gun_offset_z;
extern Vec3f kAwingUp;
extern Vec3f kAwingRight;
extern s32 g_awing_trail_params;
extern s32 g_LoopFlags;

extern void * hob_inst_find_node_by_name(void *, void *, void *);
extern void Craft_InitSpeed(void *);
extern void Craft_Fly(CraftInitVars *, f32);
extern void Camera_UpdateCraft(s32, f32, f32, void *, f32, f32);
extern u8 craft_contrail_get_prev_trigger(s32);
extern f32 craft_contrail_get_timer(s32);
extern void craft_contrail_set_trigger(s32, s32, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern u16 List_Next(s32 *);
extern u16 actor_list_iter_begin(u16, s32 *);
extern GameObj *Obj_Get(u16);
extern void coll_model_world_center_get(void *, void *);
extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern F5_RET_ABI(u16, s32) weapon_fire_projectile(s32, u16, Mat30 *, void *, u16, f32, f32);
extern void FF_PlayEffect(void *, void *, void *);
extern void hal_MtxTransformPoint(Mat3x4 *, Vec3f *, Vec3f *);
extern f32 math_scalar_util(f32);
extern void hal_MtxInverse(Mat3x4 *, Mat3x4 *);
extern void sincos_rotate_buffer_scaled(Mat3x4 *, f32);
extern void pose_to_mtx34_scaled(Mat3x4 *, void *, f32);
extern void sndAddEmitter(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern u8 hud_target_update(s32, f32, void *, void *, u8, u16 *, u16);
extern void hud_target_fire(s32, u16, void *, void *, s32, u8, u16);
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
extern void hal_MtxIdentity(void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void quat_to_matrix_convert_b(void *, f32 *);

extern PadState g_PadStates[];
extern CraftInitVars g_PlayerCraftVars[];
extern InputMap g_CtrlBindings[];
extern Viewport g_Viewports[];
extern PlayerEntry g_Players[];

void Awing_Init(void *vars, s32 player, s16 status_flags) {
    AwingFullVars *av = (AwingFullVars *)vars;
    CraftInitVars *cv = &g_PlayerCraftVars[player];
    f32 health;

    cv->statusFlags = status_flags;
    av->player = player;
    cv->craftType = 2;
    Craft_InitSpeed(cv);
    health = 75.0f;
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
    cv->accelStep = 0.046875f;
    cv->speed = 3.0f;
    cv->targetSpeed = 3.0f;
    cv->decelStep = 0.03125f;
    cv->turnScale = 1.6f;
    cv->bankTurnGain = 1.8f;
    cv->altCeiling = 15.0f;
    cv->hoverHeight = 10.0f;
    cv->rollGain = -40.0f;
    cv->pitchGain = -38.23f;
    cv->yawGain = 40.0f;
    cv->bankLimit = 65.0f;
    cv->pitchLimit = 180.0f;
    cv->pitchRecoverRate = 0.75f;
    cv->levelRate = 2.0f;
    cv->deadzoneX = 0.1f;
    cv->deadzoneY = 0.1f;
    cv->hitRollKick = 20.0f;
    cv->rollImpulseDecay = 10.0f;
    cv->rollImpulseMax = 60.0f;
    cv->hitPitchKick = 10.0f;
    cv->pitchImpulseDecay = 5.0f;
    cv->pitchImpulseMax = 50.0f;
    cv->gunIndex = 0;
    av->secGun = 0;
    cv->refireTimer = 0.0f;
    cv->refireDelay = 0.1f;
    cv->refireDelayMulti = 0.4f;
    cv->secRefireTimer = 0.0f;
    cv->secRefireDelay = 0.1f;
    F5_PTR_SET(av->flapNode[0], void, (void *)hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), "f_trns_l", &av->flapInfo[0]));
    F5_PTR_SET(av->flapNode[1], void, (void *)hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), "f_trns_r", &av->flapInfo[1]));
    F5_PTR_SET(av->engNode[0], void, (void *)hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), "rot_b", &av->engInfo[0]));
    F5_PTR_SET(av->engNode[1], void, (void *)hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), "rot_a", &av->engInfo[1]));
    F5_PTR_SET(av->gunNode[0], PartInst, (PartInst *)hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), "l_gn_trn", &av->gunInfo[0]));
    F5_PTR_SET(av->gunNode[1], PartInst, (PartInst *)hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, void), "r_gn_trn", &av->gunInfo[1]));
    av->aimId = 0xFFFF;
    av->gunPitch = 0.0f;
    av->gunPitchTarget = 0.0f;
}

static __inline__ void anim_flap_y(ModelNode *node, NodeAnimInfo *info, f32 yaw) {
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
    rot_matrix_angle_neg_call(m, yaw);
    if ((info->flags & 9) == 9) {
        vec3_add_inplace(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        vec3_add_inplace(m, info->trans.x, info->trans.y, info->trans.z);
    } else if ((info->flags & 1) != 0) {
        vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

void Awing_Control(AwingVars *vars, f32 dt) {
    CraftInitVars *cv = &g_PlayerCraftVars[vars->craft_idx];
    f32 zoom;

    if ((*(&g_PlayerCraftVars[cv->player].statusFlags) & 1) != 0) {
        f32 target = cv->targetSpeed;

        if ((g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx].keys[9]) != 0) {
            target -= 0.09375f;
        }
        if (target < 2.25f) {
            target = 2.25f;
        }
        if ((g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx].keys[12]) != 0) {
            target += 0.09375f;
            if (craft_contrail_get_prev_trigger(0) == 0) {
                craft_contrail_set_trigger(0, 1, 0.0f);
            }
        } else if ((craft_contrail_get_prev_trigger(0) == 1) && (craft_contrail_get_timer(0) == 0.0f)) {
            craft_contrail_set_trigger(0, 1, 0.5f);
        }

        if (((g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx].keys[9]) == 0) &&
            ((g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx].keys[12]) == 0) &&
            (cv->speed < 3.0f)) {
            target += 0.09375f;
            if (target > 3.0f) {
                target = 3.0f;
            }
        }
        if (target > 5.625f) {
            target = 5.625f;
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
    zoom = (cv->speed - 2.25f) / 3.375f + 1.5f;
    Camera_UpdateCraft(vars->craft_idx, 0.28125f, 0.28125f, g_PlayerCraftVars[vars->craft_idx].orient, zoom, dt);
    if (((g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx].keys[3]) == 0) &&
        ((g_PadStates[vars->craft_idx].buttons & g_CtrlBindings[vars->craft_idx].keys[16]) == 0)) {
        anim_flap_y(F5_PTR_GET(vars->flap_node[0], ModelNode), F5_PTR_GET(vars->flap_info[0], NodeAnimInfo), (g_CtrlAxes[cv->player][0] * -20.25f) * 0.5f);
        anim_flap_y(F5_PTR_GET(vars->eng_node[0], ModelNode), F5_PTR_GET(vars->eng_info[0], NodeAnimInfo), (g_CtrlAxes[cv->player][0] * -31.5f) * 0.5f);
        anim_flap_y(F5_PTR_GET(vars->flap_node[1], ModelNode), F5_PTR_GET(vars->flap_info[1], NodeAnimInfo), (g_CtrlAxes[cv->player][0] * -20.25f) * 0.5f);
        anim_flap_y(F5_PTR_GET(vars->eng_node[1], ModelNode), F5_PTR_GET(vars->eng_info[1], NodeAnimInfo), (g_CtrlAxes[cv->player][0] * -31.5f) * 0.5f);
    }
}

u16 weapon_find_autoaim_target(ObjBody *origin_body, Vec3f *out_pos, u16 cur_target, f32 max_dist, f32 min_dot, f32 proj_speed, u8 hemisphere) {
    Vec3f dir;
    Vec3f lead_pos;
    Vec3f target_pos;
    Vec3f origin;
    s32 iter;
    f32 back;
    f32 best_score;
    u16 best_id;
    s32 i;

    back = max_dist * 0.1f;
    origin.x = origin_body->pos.x - origin_body->fwd.x * back;
    origin.y = origin_body->pos.y - origin_body->fwd.y * back;
    origin.z = origin_body->pos.z - origin_body->fwd.z * back;
    best_id = 0xFFFF;
    max_dist *= 1.1f;

    for (i = 0; g_AimLists[i] != 0xFFFF; i++) {
        u16 id;
        for (id = actor_list_iter_begin(g_ObjListIds[g_AimLists[i]], &iter); id != 0xFFFF; id = List_Next(&iter)) {
            GameObj *obj = Obj_Get(id);
            if (!(obj->flags & 0x100)) {
                f32 dist;
                if (F5_PTR_GET(obj->model, void) != NULL) {
                    coll_model_world_center_get(F5_PTR_GET(obj->model, void), &target_pos);
                } else {
                    target_pos = F5_PTR_GET(obj->vars, ObjVars)->pos;
                }
                dir.x = target_pos.x - origin.x;
                dir.y = target_pos.y - origin.y;
                dir.z = target_pos.z - origin.z;
                dist = vec3_length(&dir);
                if (dist < max_dist && dist > back) {
                    f32 dot;
                    dir.x /= dist;
                    dir.y /= dist;
                    dir.z /= dist;
                    if (proj_speed != 0.0f) {
                        f32 t = dist / proj_speed;
                        lead_pos.x = target_pos.x + F5_PTR_GET(obj->vars, ObjVars)->vel.x * t;
                        lead_pos.y = target_pos.y + F5_PTR_GET(obj->vars, ObjVars)->vel.y * t;
                        lead_pos.z = target_pos.z + F5_PTR_GET(obj->vars, ObjVars)->vel.z * t;
                        dir.x = lead_pos.x - origin.x;
                        dir.y = lead_pos.y - origin.y;
                        dir.z = lead_pos.z - origin.z;
                        hal_VecNormalize(&dir);
                    } else {
                        lead_pos = target_pos;
                    }
                    dot = three_component_dot_product(&dir, &origin_body->fwd);
                    if (dot > min_dot) {
                        switch (hemisphere) {
                        case AUTOAIM_VENTRAL:
                            if (three_component_dot_product(&origin_body->up, &dir) > 0.0f) {
                                continue;
                            }
                            break;
                        case AUTOAIM_DORSAL:
                            if (three_component_dot_product(&origin_body->up, &dir) < 0.0f) {
                                continue;
                            }
                            break;
                        }
                        if (id == cur_target) {
                            *out_pos = lead_pos;
                            return id;
                        }
                        dist *= ((1.0f - dot) * 180.0f + 1.0f);
                        if (best_id == 0xFFFF || !(best_score < dist)) {
                            best_id = id;
                            best_score = dist;
                            *out_pos = lead_pos;
                        }
                    }
                }
            }
        }
    }
    return best_id;
}

void Awing_FireLasers(AwingLaserVars *vars, s32 gun, Vec3 *out_pos) {
    Mat30 hp;
    Vec3 dir;
    Quat rot_q;
    f32 yaw;
    AwingCraftFireVars *cv;
    s32 side;

    cv = (AwingCraftFireVars *)&g_PlayerCraftVars[vars->player];
    if (gun & 1) {
        hob_inst_get_hardpoint(F5_PTR_GET(cv->model, void), "b", 0, &hp, 0, 0);
    } else {
        hob_inst_get_hardpoint(F5_PTR_GET(cv->model, void), "a", 0, &hp, 0, 0);
    }
    if (F5_PTR_GET(g_Viewports[vars->player].cam, CamObj)->mode == 3) {
        side = gun & 1;
        FF_PlayEffect(&hp, &g_awing_cockpit_gun_offsets[side], cv);
        if (side != 0) {
            yaw = vars->gunYawR;
            if (yaw > 0.0f && yaw < 18.0f) {
                quat_from_unit_axis_angle(&rot_q, &hp.p2, -yaw * 0.8f);
                dir = hp.p1;
                quat_rotate_vector(&rot_q, &dir, &hp.p1);
            }
        } else {
            yaw = vars->gunYawL;
            if (yaw < 0.0f && yaw > -18.0f) {
                quat_from_unit_axis_angle(&rot_q, &hp.p2, -yaw * 0.8f);
                dir = hp.p1;
                quat_rotate_vector(&rot_q, &dir, &hp.p1);
            }
        }
    }
    weapon_fire_projectile(0, cv->objId, &hp, &g_awing_laser_params, 1, 15.0f, cv->damageScale);
    *out_pos = hp.p0;
}

static __inline__ void apply_part_x(PartInst *inst, PartDef *pd, f32 ang) {
    Mat3x4 *pm = &inst->mat;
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

static __inline__ u16 find_aim_w(void *a, Vec3f *b, u16 c, f32 d, f32 e, f32 f) {
    return weapon_find_autoaim_target(a, b, c, d, e, f, 0);
}

void Awing_Update(AwingFullVars *vars, f32 dt) {
    Mat3x4 m;
    Mat3x4 inv;
    Vec3f local;
    Vec3f aimPos;
    Vec3f shot;
    Vec3f v1;
    Vec3f v0;
    u16 target;
    PlayerCraftSlot *cv = &g_Players[vars->player].craft;
    u16 aim;

    if (g_Players[cv->player].craft.status_flags & 1) {
        if (cv->refireTimer > 0.0f) {
            cv->refireTimer -= dt;
        } else if (g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player].map.fireMask) {
            if (g_Players[vars->player].craft.fireMode == 1) {
                cv->refireTimer += cv->refireDelayMulti;
                Awing_FireLasers(vars, cv->gunIndex, &shot);
                sndAddEmitter(NULL, &shot, &cv->u.p.vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
                Awing_FireLasers(vars, cv->gunIndex + 1, &shot);
                sndAddEmitter(NULL, &shot, &cv->u.p.vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
                cv->gunIndex ^= 2;
            } else {
                cv->refireTimer += cv->refireDelay;
                Awing_FireLasers(vars, cv->gunIndex, &shot);
                cv->gunIndex = (cv->gunIndex + 1) & 1;
                sndAddEmitter(NULL, &shot, &cv->u.p.vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
            }
        }
        if (hud_target_update(0, dt, &cv->u.p.pos, F5_PTR_GET(cv->inst, void),
                g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player].map.secMask,
                &target, cv->obj_id)) {
            hud_target_fire(0, cv->obj_id, &cv->u.p.pos, F5_PTR_GET(cv->inst, void), cv->secondary_type, vars->secGun, target);
            vars->secGun ^= 1;
        }
        if (g_PadStates[vars->player].buttons & g_CtrlBindings[vars->player].map.modeMask) {
            cv->fireMode ^= 1;
            cv->gunIndex = 0;
        }
    }

    aim = find_aim_w(&cv->u.p.pos, &aimPos, vars->aimId, 10.0f, 0.9659258f, 15.0f);
    target = aim;
    if (aim != 0xFFFF) {
        vars->aimId = aim;
        pose_to_mtx34_scaled(&m, &cv->u.p.pos, 1.0f);
        if (F5_PTR_GET(g_Viewports[vars->player].cam, CamObj)->mode == 3) {
            m.m[9] += cv->u.p.fwd.x * g_awing_cockpit_gun_offset_z;
            m.m[10] += cv->u.p.fwd.y * g_awing_cockpit_gun_offset_z;
            m.m[11] += cv->u.p.fwd.z * g_awing_cockpit_gun_offset_z;
        }
        hal_MtxInverse(&inv, &m);
        hal_MtxTransformPoint(&inv, &aimPos, &local);
        if (vec3_length(&local) <= 0.0f) {
            goto no_aim;
        }
        v0.x = local.x + -0.4f;
        v0.y = 0.0f;
        v0.z = local.z;
        hal_VecNormalize(&v0);
        vars->gunYaw[0] = math_scalar_util(three_component_dot_product(&v0, &kAwingRight)) * 57.295776f;
        v1.x = local.x + 0.4f;
        v1.y = 0.0f;
        v1.z = local.z;
        hal_VecNormalize(&v1);
        vars->gunYaw[1] = math_scalar_util(three_component_dot_product(&v1, &kAwingRight)) * 57.295776f;
        local.x = 0.0f;
        hal_VecNormalize(&local);
        vars->gunPitchTarget = math_scalar_util(three_component_dot_product(&local, &kAwingUp)) * 57.295776f;
    } else {
no_aim:
        vars->gunPitchTarget = vars->gunYaw[0] = vars->gunYaw[1] = 0.0f;
    }

    if (vars->gunPitch < vars->gunPitchTarget) {
        vars->gunPitch += dt * 21.0f;
        if (vars->gunPitch > vars->gunPitchTarget) {
            vars->gunPitch = vars->gunPitchTarget;
        }
    } else {
        vars->gunPitch -= dt * 21.0f;
        if (vars->gunPitch < vars->gunPitchTarget) {
            vars->gunPitch = vars->gunPitchTarget;
        }
    }

    apply_part_x(F5_PTR_GET(vars->gunNode[0], PartInst), F5_PTR_GET(vars->gunInfo[0], PartDef), vars->gunPitch);
    apply_part_x(F5_PTR_GET(vars->gunNode[1], PartInst), F5_PTR_GET(vars->gunInfo[1], PartDef), vars->gunPitch);
    craft_contrail_update(0, dt);
}

s32 Awing_Handler(AwingActorObj *obj, u16 msg, void *msg_data) {
    s32 *vars = F5_PTR_GET(obj->vars, s32);
    PlayerCraftSlot *cv;

    if (msg != 2 && (g_LoopFlags & 4) != 0) {
        return 1;
    }
    switch (msg) {
        case MSG_CREATE: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)msg_data;

            vars = (s32 *)heap_alloc(0x4C, 0);
            F5_PTR_SET(obj->vars, s32, vars);
            cv = &g_Players[(s32)params[0]].craft;
            F5_PTR_SET(cv->inst, void, hob_inst_create("awing"));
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
            Awing_Init(vars, (s32)params[0], status);
            cv->secondary_type = hud_target_craft_state(0);
            Trails_Create(cv, 0, &g_awing_trail_params);
            actor_list_add(g_ObjListIds[1], obj);
            actor_list_add(g_ObjListIds[14], obj);
            F5_PTR_SET(cv->shadow, void, shadow_mesh_alloc(0.125f, 0.125f, 0));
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
            Awing_Init(vars, cv->player, 0x40);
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
            Awing_Control(vars, *(f32 *)msg_data);
            Awing_Update(vars, *(f32 *)msg_data);
            break;
        case MSG_HIT: {
            HitMsg *hit = (HitMsg *)msg_data;
            Craft_OnHit(&g_Players[*vars].craft, hit);
            if (hit->source_id != 0xFFFF) {
                actor_destroy(hit->source_id);
            }
            break;
        }
        case MSG_DRAW: {
            DrawArgs *da = (DrawArgs *)msg_data;
            cv = &g_Players[*vars].craft;
            hob_inst_release_slot(F5_PTR_GET(cv->inst, void));
            if ((cv->status_flags & 0x100) == 0) {
                if (F5_PTR_GET(g_Viewports[cv->player].cam, CamObj)->mode != 3) {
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

u16 Craft_FindAimTargetW(void *origin_body, void *out_pos, u16 cur_target, f32 max_dist, f32 min_dot, f32 proj_speed) {
    return weapon_find_autoaim_target(origin_body, out_pos, cur_target, max_dist, min_dot, proj_speed, 0);
}
