/* Merged Pure-C TU: ovl0/craft/falcon (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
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
    u16 gunIndex;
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
    u8 pad0[0x12];
    u16 brakeBtn;
    u8 pad14[4];
    u16 boostBtn;
    u16 fireBtn;
#ifdef PC_PORT
    /* On N64 BE, secondaryBtn at +0x1D is the low byte of u16 keys[14];
     * on little-endian PC hosts, the low byte of keys[14] sits at +0x1C. */
    u8 secondaryBtn;
    u8 secondaryBtnHi;
#else
    u8 secondaryBtnHi;
    u8 secondaryBtn;
#endif
    u16 fireModeBtn;
    u8 pad20[4];
} CtrlBinding;
typedef struct {
    s32 craft_idx;
    f32 speed_scale;
} CtrlVars;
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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct ModelNode {
    u8 pad0[8];
    F5_PTR_CELL(struct ModelNode) parent;
    u8 padC[0x1C - 0xC];
    Mat3x4 local;
} ModelNode;
typedef struct {
    u8 pad0[0xC];
    ModelNode nodes[1];
} ModelInst;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
} NodeAnimInfo;
typedef struct {
    F5_PTR_CELL(ModelInst) inst;
} CraftVars;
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
typedef struct {
    u8 pad0[0x28];
    Mat3x4 mat;
} TurretModelInst;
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
    F5_PTR_CELL(TurretModelInst) model;
    u8 phys[0x30];
} CraftObj;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(PartDef) pdef[4];
    F5_PTR_CELL(PartInst) pinst[4];
    u16 target_id[2];
    Mat3x4 turret_mat[2];
    Vec3f turret_off[2];
    f32 aim_yaw[2];
    f32 cur_yaw[2];
    f32 aim_pitch[2];
    f32 cur_pitch[2];
} FalconData;
typedef struct { u8 pad0[0x1A]; u16 fireBtn; u8 secondaryBtnHi; u8 secondaryBtnLo; u16 fireModeBtn; u8 pad20[4]; } CtrlFireBind;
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
    u8 body[0xB0];
    u16 craft_type;
    u16 obj_id;
    s32 player;
    F5_PTR_CELL(void) shadow;
    u8 padC0[0x178 - 0xC0];
    s32 secondary_type;
    s32 pad17C;
    u16 status_flags;
    u16 pad182;
    f32 invuln_timer;
    u8 pad188[0x29C - 0x188];
} CraftHandlerSlot;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftHandlerSlot craft;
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
extern F5_PTR_CELL(char) g_falcon_gun_locator_names[];
extern s32 g_falcon_laser_params;
extern u8 g_GameInfo;
extern s32 g_falcon_trail_params;
extern s32 g_LoopFlags;
extern PlayerEntry g_Players[];
extern PlayerView g_Viewports[];
extern u16 g_ObjListIds[];
extern PadState g_PadStates[];
extern CtrlBinding g_CtrlBindings[];
extern f32 g_CtrlHeldTime[][16];
extern CraftInitVars g_PlayerCraftVars[];

extern void Craft_InitSpeed(void *);
extern s32 Ctrl_ButtonBitIndex(u16);
extern void Craft_Fly(CraftSlot *, f32);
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
extern void Craft_PlaceAtStart(CraftHandlerSlot *, void *);
extern void Craft_OnHit(CraftHandlerSlot *, void *);
extern void Craft_StopForceEffects(CraftHandlerSlot *);
extern void Craft_FreeAttached(CraftHandlerSlot *);
extern s32 EngineSound_Handler(void *, u16, void *);
extern void hud_target_reticle_update(s32, void *, void *);
extern void hud_target_emitter_cleanup(void);
extern u8 hud_target_craft_state(s32);
extern void hud_target_entry_reset(void);
extern void Trails_Create(CraftHandlerSlot *, s32, void *);
extern void craft_contrail_free(s32);
extern void craft_contrail_reset(s32);
extern f64 fabs(f64);
void Falcon_FindNodes(CraftVars *cv, FalconVars *fv);

void Falcon_Init(FalconVars *vars, s32 player, s16 status_flags) {
    f32 health;
    CraftInitVars *cv;

    cv = &g_PlayerCraftVars[player];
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
    cv->ceilingHeight = 15.0f;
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
    cv->turnDamping = 0.0f;
    cv->deadzoneX = 0.1f;
    cv->deadzoneY = 0.1f;
    cv->yawRate = 0.0f;
    cv->pitchRate = 0.0f;
    cv->rollRate = 0.0f;
    cv->gunIndex = 0;
    cv->pitchImpulseDecay = 5.0f;
    cv->refireTimer = 0.0f;
    cv->refireDelay = 0.1f;
    cv->secondaryTimer = 0.0f;
    cv->secondaryRefireDelay = 0.1f;
    cv->refireDelayMulti = 0.5f;
    g_CtrlHeldTime[vars->player][Ctrl_ButtonBitIndex(g_CtrlBindings[vars->player].boostBtn)] = 0.0f;
    Falcon_FindNodes((CraftVars *)cv, vars);
}

void Falcon_Control(CtrlVars *ctrl, f32 dt) {
    CraftSlot *cv = (CraftSlot *)&g_PlayerCraftVars[ctrl->craft_idx];
    f32 cam_dist;
    f32 zoom;

    if ((*(&g_PlayerCraftVars[cv->player].statusFlags) & 1) != 0) {
        f32 target = cv->target_speed;
        cam_dist = 0.65625f;

        if (((g_PadStates[ctrl->craft_idx].buttons & g_CtrlBindings[ctrl->craft_idx].brakeBtn) != 0) &&
            ((g_PadStates[ctrl->craft_idx].buttons & g_CtrlBindings[ctrl->craft_idx].boostBtn) == 0)) {
            target -= 0.09375f;
            cam_dist -= 0.65625f;
        }
        if (target < 2.25f * ctrl->speed_scale) {
            target = 2.25f * ctrl->speed_scale;
        }
        target += g_CtrlHeldTime[ctrl->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[ctrl->craft_idx].boostBtn)] * 0.1875f;
        {
            f32 unused = g_CtrlHeldTime[ctrl->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[ctrl->craft_idx].boostBtn)];
            if (unused > 1.0f) {
                unused = 1.0f;
            }
        }
        if ((g_PadStates[ctrl->craft_idx].buttons & g_CtrlBindings[ctrl->craft_idx].boostBtn) != 0) {
            if (craft_contrail_get_prev_trigger(0) == 0) {
                craft_contrail_set_trigger(0, 1, 0.0f);
            }
        } else if ((craft_contrail_get_prev_trigger(0) == 1) && (craft_contrail_get_timer(0) == 0.0f)) {
            craft_contrail_set_trigger(0, 1, 0.5f);
        }

        if (((g_PadStates[ctrl->craft_idx].buttons & g_CtrlBindings[ctrl->craft_idx].brakeBtn) == 0) &&
            ((g_PadStates[ctrl->craft_idx].buttons & g_CtrlBindings[ctrl->craft_idx].boostBtn) == 0) &&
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
        cv->target_speed = target;
        if (target - cv->speed > cv->accel_step) {
            cv->speed = cv->speed + cv->accel_step;
        } else {
            cv->speed = target;
        }
        if (-cv->decel_step > target - cv->speed) {
            cv->speed = cv->speed - cv->decel_step;
        } else {
            cv->speed = target;
        }
        ctrl->speed_scale = 1.0f;
    }
    Craft_Fly(cv, dt);
    zoom = (cv->speed - 2.25f * ctrl->speed_scale) / (3.375f * ctrl->speed_scale) + 1.0f;
    cam_dist = 0.65625f;
    Camera_UpdateCraft(ctrl->craft_idx, cam_dist, cam_dist, g_PlayerCraftVars[ctrl->craft_idx].orient, zoom, dt);
}

static const char s_ro_cd[] = "c_d";
static const char s_ro_ab[] = "a_b";

void Falcon_FireLasers(FalconVars *vars, u8 gun_idx) {
    u8 hp_mat[0x30];
    u8 hp_aux[0x30];
    CraftInitVars *craft = &g_PlayerCraftVars[vars->player];
    hob_inst_get_hardpoint(F5_PTR_GET(craft->inst, void), F5_PTR_GET(g_falcon_gun_locator_names[gun_idx], char), 0, hp_mat, hp_aux, 0);
    weapon_fire_projectile(0, craft->objId, hp_mat, &g_falcon_laser_params, 1, 12.5f, craft->damageScale);
    hob_inst_get_hardpoint(F5_PTR_GET(craft->inst, void), F5_PTR_GET(g_falcon_gun_locator_names[gun_idx], char), 1, hp_mat, hp_aux, 1);
    weapon_fire_projectile(0, craft->objId, hp_mat, &g_falcon_laser_params, 1, 12.5f, craft->damageScale);
    sndAddEmitter(0, hp_mat, craft->vel, 20.0f, 0.2f, 0, 0x2E, 0x6E, 0x3C);
    Craft_SayOnce((g_GameInfo != 0xF) ? 0x133 : 0x28C, 9);
}

static __inline__ void init_turret(Mat3x4 *out, ModelNode *node, ModelNode *root) {
    ModelNode *n;
    hal_MtxIdentity(out);
    for (n = F5_PTR_GET(node->parent, ModelNode); n != NULL && n != root; n = F5_PTR_GET(n->parent, ModelNode)) {
        Mat3x4 prev = *out;
        hal_MtxMul(&n->local, &prev, out);
    }
}

void Falcon_FindNodes(CraftVars *cv, FalconVars *fv) {
    F5_PTR_SET(fv->node[0], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, ModelInst), "top_trns", &fv->info[0]));
    F5_PTR_SET(fv->node[1], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, ModelInst), "rohr_t_1", &fv->info[1]));
    F5_PTR_SET(fv->node[2], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, ModelInst), "top_tr_2", &fv->info[2]));
    F5_PTR_SET(fv->node[3], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(cv->inst, ModelInst), "rohr_t_2", &fv->info[3]));

    init_turret(&fv->base_mtx[0], F5_PTR_GET(fv->node[0], ModelNode), &F5_PTR_GET(cv->inst, ModelInst)->nodes[0]);
    init_turret(&fv->base_mtx[1], F5_PTR_GET(fv->node[2], ModelNode), &F5_PTR_GET(cv->inst, ModelInst)->nodes[0]);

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

static __inline__ void apply_part_y(PartInst *inst, PartDef *pd, f32 ang) {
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
    rot_matrix_angle_neg_call(pm, ang);
    if ((pd->flags & 9) == 9) {
        vec3_add_inplace(pm, pd->trans.x + pd->pivot.x, pd->trans.y + pd->pivot.y, pd->trans.z + pd->pivot.z);
    } else if ((pd->flags & 9) == 8) {
        vec3_add_inplace(pm, pd->trans.x, pd->trans.y, pd->trans.z);
    } else if (pd->flags & 1) {
        vec3_add_inplace(pm, pd->pivot.x, pd->pivot.y, pd->pivot.z);
    }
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

void Falcon_AimTurrets(CraftObj *craft, FalconData *vars, f32 dt) {
    Vec3f target_pos;
    Vec3f local_pos;
    Vec3f dir;
    Mat3x4 world_m;
    Mat3x4 inv_m;
    u32 i;

    for (i = 0; i < 2; i++) {
        u16 tid = weapon_find_autoaim_target(&craft->phys, &target_pos, vars->target_id[i], 18.0f, 0.89f, 12.5f, i + 1);
        if (tid != 0xFFFF) {
            f32 dy;
            f32 xz_len;
            f32 yaw;

            vars->target_id[i] = tid;
            hal_MtxMul(&F5_PTR_GET(craft->model, TurretModelInst)->mat, &vars->turret_mat[i], &world_m);
            hal_MtxInverse(&inv_m, &world_m);
            hal_MtxTransformPoint(&inv_m, &target_pos, &local_pos);
            dir.x = local_pos.x - vars->turret_off[i].x;
            dir.y = local_pos.y - vars->turret_off[i].y;
            dir.z = local_pos.z - vars->turret_off[i].z;
            hal_VecNormalize(&dir);
            dy = dir.y;
            dir.y = 0.0f;
            xz_len = hal_VecNormalize(&dir);
            yaw = math_acos_via_asin_complement(dir.z) * 57.295776f;
            vars->aim_yaw[i] = yaw;
            if (dir.x < 0.0f) {
                vars->aim_yaw[i] = 360.0f - yaw;
            }
            if ((dy < 0.0f && i == 0) || (dy > 0.0f && i == 1)) {
                vars->aim_pitch[i] = math_acos_via_asin_complement(xz_len) * 57.295776f;
            } else {
                vars->aim_pitch[i] = 0.0f;
            }
        } else {
            vars->aim_yaw[i] = 0.0f;
            vars->aim_pitch[i] = 0.0f;
        }

        vars->cur_yaw[i] = Falcon_TurretAngle(vars->cur_yaw[i], vars->aim_yaw[i], dt);
        vars->cur_pitch[i] = Falcon_TurretAngle(vars->cur_pitch[i], vars->aim_pitch[i], dt);
    }

    apply_part_y(F5_PTR_GET(vars->pinst[0], PartInst), F5_PTR_GET(vars->pdef[0], PartDef), vars->cur_yaw[0]);
    apply_part_x(F5_PTR_GET(vars->pinst[1], PartInst), F5_PTR_GET(vars->pdef[1], PartDef), vars->cur_pitch[0]);
    apply_part_y(F5_PTR_GET(vars->pinst[2], PartInst), F5_PTR_GET(vars->pdef[2], PartDef), vars->cur_yaw[1]);
    apply_part_x(F5_PTR_GET(vars->pinst[3], PartInst), F5_PTR_GET(vars->pdef[3], PartDef), -vars->cur_pitch[1]);
}

void Falcon_Update(FalconVars *vars, f32 dt) {
    u16 target;
    f32 refire_timer;
    s32 player_sec;
    s32 player_mode;
    s32 player;
    CraftInitVars *cv;

    player = vars->player;
    cv = &g_PlayerCraftVars[player];
    if (*(&g_PlayerCraftVars[cv->player].statusFlags) & 1) {
        refire_timer = cv->refireTimer;
        if (refire_timer > 0.0f) {
            cv->refireTimer = refire_timer - dt;
        } else if (g_PadStates[player].buttons & g_CtrlBindings[player].fireBtn) {
            cv->refireTimer = refire_timer + cv->refireDelay;
            Falcon_FireLasers(vars, (u8)cv->gunIndex);
            cv->gunIndex ^= 1;
        }
        player_sec = vars->player;
        if (hud_target_update(0, dt, cv->body, F5_PTR_GET(cv->inst, void), ((u8)g_PadStates[player_sec].buttons) & g_CtrlBindings[player_sec].secondaryBtn, &target, cv->objId) & 0xFF) {
            hud_target_fire(0, cv->objId, cv->body, F5_PTR_GET(cv->inst, void), cv->secondaryType, cv->gunIndex, target);
        }
        player_mode = vars->player;
        if (g_PadStates[player_mode].buttons & g_CtrlBindings[player_mode].fireModeBtn) {
            cv->gunIndex = 0;
            cv->fireMode = (cv->fireMode + 1) & 3;
        }
    }
    Falcon_AimTurrets((CraftObj *)cv, (FalconData *)vars, dt);
    craft_contrail_update(0, dt);
}

s32 Falcon_Handler(GameObj *obj, u16 msg, void *msg_data) {
    s32 *vars = F5_PTR_GET(obj->vars, s32);
    CraftHandlerSlot *cv;

    if (msg != 2 && (g_LoopFlags & 4) != 0) {
        return 1;
    }
    switch (msg) {
        case MSG_CREATE: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)msg_data;

            vars = (s32 *)heap_alloc(0xC4, 0);
            F5_PTR_SET(obj->vars, s32, vars);
            cv = &g_Players[(s32)params[0]].craft;
            F5_PTR_SET(cv->inst, void, hob_inst_create("falcon"));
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
            Falcon_Init((FalconVars *)vars, (s32)params[0], status);
            cv->secondary_type = hud_target_craft_state(0);
            Trails_Create(cv, 0, &g_falcon_trail_params);
            actor_list_add(g_ObjListIds[1], obj);
            actor_list_add(g_ObjListIds[14], obj);
            F5_PTR_SET(cv->shadow, void, shadow_mesh_alloc(0.6125f, 0.6125f, 5));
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
            Falcon_Init((FalconVars *)vars, cv->player, 0x40);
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
            Falcon_Control((CtrlVars *)vars, *(f32 *)msg_data);
            Falcon_Update((FalconVars *)vars, *(f32 *)msg_data);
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
