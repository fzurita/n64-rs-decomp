/* Merged Pure-C TU: ovl0/craft/falcon (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct { u8 pad[0x2A0]; } Craft2A0;
typedef struct { u8 pad[0x18]; u16 f18; u8 pad2[0xA]; } Bind24;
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
    u8 f2;
    u8 f3;
    u16 f4;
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
    struct ModelNode *parent;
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
    ModelInst *inst;
} CraftVars;
typedef struct {
    s32 player;
    f32 speed_scale;
    NodeAnimInfo *info[4];
    ModelNode *node[4];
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
} ModelInst_u4;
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
    ModelInst_u4 *model;
    u8 phys[0x30];
} CraftObj;
typedef struct {
    u8 pad0[8];
    PartDef *pdef[4];
    PartInst *pinst[4];
    u16 target_id[2];
    Mat3x4 turret_mat[2];
    Vec3f turret_off[2];
    f32 aim_yaw[2];
    f32 cur_yaw[2];
    f32 aim_pitch[2];
    f32 cur_pitch[2];
} FalconData;
typedef struct { u16 f0; u16 f2; u16 f4; } Pad6;
typedef struct { u8 pad0[0x1A]; u16 f1A; u8 f1C; u8 f1D; u16 f1E; u8 pad20[4]; } Bind24_u5;
typedef struct {
    s32 pad0;
    s32 *vars;
    void *frame;
    void *inst;
    u8 pad10[6];
    u16 id;
} GameObj;
typedef struct {
    void *inst;
    u8 body[0xB0];
    u16 craft_type;
    u16 obj_id;
    s32 player;
    void *shadow;
    u8 padC0[0x178 - 0xC0];
    s32 secondary_type;
    s32 pad17C;
    u16 status_flags;
    u16 pad182;
    f32 invuln_timer;
    u8 pad188[0x29C - 0x188];
} CraftSlot_u6;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftSlot_u6 craft;
} PlayerEntry;
typedef struct {
    u8 pad0[4];
    u16 mode;
} CamMode;
typedef struct {
    s32 pad0;
    CamMode *cam;
    u8 pad8[0x13C];
} PlayerView;
typedef struct {
    void *view;
    s32 pad4;
    void *draw_list;
} DrawArgs;
typedef struct {
    u16 source_id;
} HitMsg;

extern s32 g_GameProgressFlags;
extern s32 g_falcon_gun_locator_names[];
extern s32 g_falcon_laser_params;
extern u8 g_GameInfo;
extern s32 g_falcon_trail_params;
extern s32 g_LoopFlags;
extern PlayerEntry g_Players[];
extern PlayerView g_Viewports[];
extern u16 g_ObjListIds[];

extern void Craft_InitSpeed(void *);
extern s32 Ctrl_ButtonBitIndex(u16);
extern void Craft_Fly(CraftSlot *, f32);
extern void Camera_UpdateCraft(s32, f32, f32, void *, f32, f32);
extern u8 craft_contrail_get_prev_trigger(s32);
extern f32 craft_contrail_get_timer(s32);
extern void craft_contrail_set_trigger(s32, s32, f32);
extern void hob_inst_get_hardpoint(s32, s32, s32, void *, void *, s32);
extern void weapon_fire_projectile(s32, u16, void *, void *, u8, f32, f32);
extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern void Craft_SayOnce(s32, u16);
extern ModelNode *hob_inst_find_node_by_name(ModelInst *, char *, NodeAnimInfo **);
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
extern s32 hud_target_update(s32, f32, void *, s32, s32, u16 *, s32);
extern void hud_target_fire(s32, u16, void *, s32, s32, s32, s32);
extern s32 craft_contrail_update(s32, f32);
extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern void actor_list_add(u16, GameObj *);
extern void actor_destroy(u16);
extern u16 actor_create(void *, void *, s32, s32);
extern s32 Glow_Handler(void);
extern void *hob_inst_create(void *);
extern void hob_inst_destroy(void *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void hob_inst_release_slot(void *);
extern void *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, void *, void *);
extern void Craft_PlaceAtStart(CraftSlot_u6 *, void *);
extern void Craft_OnHit(CraftSlot_u6 *, void *);
extern void Craft_StopForceEffects(CraftSlot_u6 *);
extern void Craft_FreeAttached(CraftSlot_u6 *);
extern s32 EngineSound_Handler(void);
extern void hud_target_reticle_update(s32, void *, void *);
extern void hud_target_emitter_cleanup(void);
extern u8 hud_target_craft_state(s32);
extern void hud_target_entry_reset(void);
extern void Trails_Create(CraftSlot_u6 *, s32, void *);
extern void craft_contrail_free(s32);
extern void craft_contrail_reset(s32);
void Falcon_FindNodes(CraftVars *cv, FalconVars *fv);

void Falcon_Init(void *arg0, s32 arg1, s16 arg2) {
    extern Bind24 g_CtrlBindings[];
    extern s32 g_CtrlHeldTime[][16];
    extern Craft2A0 g_PlayerCraftVars[];

    f32 var_f30;
    u8 *temp_s0;

    temp_s0 = (u8 *)&g_PlayerCraftVars[arg1];
    *(s16 *)(temp_s0 + 0x180) = arg2;
    *(s32 *)arg0 = arg1;
    *(s16 *)(temp_s0 + 0xB4) = 5;
    Craft_InitSpeed(temp_s0);
    var_f30 = 400.0f;
    if (g_GameProgressFlags & 0x40) {
        var_f30 = 40.0f;
    }
    *(f32 *)(temp_s0 + 0xC0) = var_f30;
    *(f32 *)(temp_s0 + 0xC4) = var_f30;
    *(f32 *)(temp_s0 + 0xE8) = 3.0f;
    *(f32 *)(temp_s0 + 0xEC) = 3.0f;
    *(f32 *)((s8 *)arg0 + 4) = 1.0f;
    *(f32 *)(temp_s0 + 0xF0) = 0.0625f;
    *(f32 *)(temp_s0 + 0xF4) = 0.03125f;
    *(f32 *)(temp_s0 + 0xF8) = 1.3f;
    *(f32 *)(temp_s0 + 0xFC) = 2.0f;
    *(f32 *)(temp_s0 + 0x104) = 15.0f;
    *(f32 *)(temp_s0 + 0x108) = 10.0f;
    *(s32 *)(temp_s0 + 0x13C) = 0;
    *(s32 *)(temp_s0 + 0x14C) = 0;
    *(f32 *)(temp_s0 + 0x110) = -30.0f;
    *(f32 *)(temp_s0 + 0x114) = -45.0f;
    *(f32 *)(temp_s0 + 0x118) = 40.0f;
    *(f32 *)(temp_s0 + 0x120) = 60.0f;
    *(f32 *)(temp_s0 + 0x124) = 180.0f;
    *(f32 *)(temp_s0 + 0x130) = 0.75f;
    *(f32 *)(temp_s0 + 0x134) = 2.0f;
    *(f32 *)(temp_s0 + 0x138) = 20.0f;
    *(f32 *)(temp_s0 + 0x140) = 10.0f;
    *(f32 *)(temp_s0 + 0x144) = 60.0f;
    *(f32 *)(temp_s0 + 0x148) = 10.0f;
    *(f32 *)(temp_s0 + 0x154) = 40.0f;
    *(s32 *)(temp_s0 + 0x11C) = 0;
    *(f32 *)(temp_s0 + 0x128) = 0.1f;
    *(f32 *)(temp_s0 + 0x12C) = 0.1f;
    *(s32 *)(temp_s0 + 0xD8) = 0;
    *(s32 *)(temp_s0 + 0xDC) = 0;
    *(s32 *)(temp_s0 + 0xE0) = 0;
    *(s16 *)(temp_s0 + 0x158) = 0;
    *(f32 *)(temp_s0 + 0x150) = 5.0f;
    *(s32 *)(temp_s0 + 0x160) = 0;
    *(f32 *)(temp_s0 + 0x164) = 0.1f;
    *(s32 *)(temp_s0 + 0x170) = 0;
    *(f32 *)(temp_s0 + 0x174) = 0.1f;
    *(f32 *)(temp_s0 + 0x168) = 0.5f;
    g_CtrlHeldTime[*(s32 *)arg0][Ctrl_ButtonBitIndex(g_CtrlBindings[*(s32 *)arg0].f18)] = 0;
    Falcon_FindNodes(temp_s0, arg0);
}

void Falcon_Control(CtrlVars *arg0, f32 arg1) {
    extern CraftSlot g_PlayerCraftVars[];
    extern PadState g_PadStates[];
    extern u16 g_CtrlBindings[][18];
    extern f32 g_CtrlHeldTime[][16];

    CraftSlot *cv = &g_PlayerCraftVars[arg0->craft_idx];
    f32 cam_dist;
    f32 zoom;

    if ((*(u16 *)((u8 *)g_PlayerCraftVars + (u32)(cv->player * sizeof(CraftSlot)) + 0x180) & 1) != 0) {
        f32 target = cv->target_speed;
        cam_dist = 0.65625f;

        if (((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][9]) != 0) &&
            ((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][12]) == 0)) {
            target -= 0.09375f;
            cam_dist -= 0.65625f;
        }
        if (target < 2.25f * arg0->speed_scale) {
            target = 2.25f * arg0->speed_scale;
        }
        target += g_CtrlHeldTime[arg0->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[arg0->craft_idx][12])] * 0.1875f;
        {
            f32 unused = g_CtrlHeldTime[arg0->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[arg0->craft_idx][12])];
            if (unused > 1.0f) {
                unused = 1.0f;
            }
        }
        if ((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][12]) != 0) {
            if (craft_contrail_get_prev_trigger(0) == 0) {
                craft_contrail_set_trigger(0, 1, 0.0f);
            }
        } else if ((craft_contrail_get_prev_trigger(0) == 1) && (craft_contrail_get_timer(0) == 0.0f)) {
            craft_contrail_set_trigger(0, 1, 0.5f);
        }

        if (((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][9]) == 0) &&
            ((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][12]) == 0) &&
            (cv->speed < 3.0f)) {
            target += 0.09375f;
            if (target > 3.0f * arg0->speed_scale) {
                target = 3.0f * arg0->speed_scale;
            }
        }
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (cv->speed >= arg0->speed_scale * 5.625f) {
            cam_dist = 0.0f;
        }
        if (target > arg0->speed_scale * 5.625f) {
            target = arg0->speed_scale * 5.625f;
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
        arg0->speed_scale = 1.0f;
    }
    Craft_Fly(cv, arg1);
    zoom = (cv->speed - 2.25f * arg0->speed_scale) / (3.375f * arg0->speed_scale) + 1.0f;
    cam_dist = 0.65625f;
    Camera_UpdateCraft(arg0->craft_idx, cam_dist, cam_dist, g_PlayerCraftVars[arg0->craft_idx].orient, zoom, arg1);
}

static const char s_ro_cd[] = "c_d";
static const char s_ro_ab[] = "a_b";

void Falcon_FireLasers(s32 *arg0, u8 arg1) {
    extern Craft2A0 g_PlayerCraftVars[];

    u8 sp28[0x30];
    u8 sp58[0x30];
    u8 *craft = (u8 *)&g_PlayerCraftVars[*arg0];
    hob_inst_get_hardpoint(*(s32 *)craft, g_falcon_gun_locator_names[arg1], 0, sp28, sp58, 0);
    weapon_fire_projectile(0, *(u16 *)(craft + 0xB6), sp28, &g_falcon_laser_params, 1, 12.5f, *(f32 *)(craft + 0x16C));
    hob_inst_get_hardpoint(*(s32 *)craft, g_falcon_gun_locator_names[arg1], 1, sp28, sp58, 1);
    weapon_fire_projectile(0, *(u16 *)(craft + 0xB6), sp28, &g_falcon_laser_params, 1, 12.5f, *(f32 *)(craft + 0x16C));
    sndAddEmitter(0, sp28, craft + 0x28, 20.0f, 0.2f, 0, 0x2E, 0x6E, 0x3C);
    Craft_SayOnce((g_GameInfo != 0xF) ? 0x133 : 0x28C, 9);
}

static __inline__ void init_turret(Mat3x4 *out, ModelNode *node, ModelNode *root) {
    ModelNode *n;
    hal_MtxIdentity(out);
    for (n = node->parent; n != NULL && n != root; n = n->parent) {
        Mat3x4 prev = *out;
        hal_MtxMul(&n->local, &prev, out);
    }
}

void Falcon_FindNodes(CraftVars *cv, FalconVars *fv) {
    fv->node[0] = hob_inst_find_node_by_name(cv->inst, "top_trns", &fv->info[0]);
    fv->node[1] = hob_inst_find_node_by_name(cv->inst, "rohr_t_1", &fv->info[1]);
    fv->node[2] = hob_inst_find_node_by_name(cv->inst, "top_tr_2", &fv->info[2]);
    fv->node[3] = hob_inst_find_node_by_name(cv->inst, "rohr_t_2", &fv->info[3]);

    init_turret(&fv->base_mtx[0], fv->node[0], &cv->inst->nodes[0]);
    init_turret(&fv->base_mtx[1], fv->node[2], &cv->inst->nodes[0]);

    if ((fv->info[0]->flags & 1) != 0) {
        fv->pivot[0] = fv->info[0]->pivot;
    } else {
        fv->pivot[0].x = fv->pivot[0].y = fv->pivot[0].z = 0.0f;
    }

    if ((fv->info[2]->flags & 1) != 0) {
        fv->pivot[1] = fv->info[2]->pivot;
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
    extern f64 fabs(f64);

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

void Falcon_AimTurrets(CraftObj *arg0, FalconData *arg1, f32 arg2) {
    Vec3f target_pos;
    Vec3f local_pos;
    Vec3f dir;
    Mat3x4 world_m;
    Mat3x4 inv_m;
    u32 i;

    for (i = 0; i < 2; i++) {
        u16 tid = weapon_find_autoaim_target(&arg0->phys, &target_pos, arg1->target_id[i], 18.0f, 0.89f, 12.5f, i + 1);
        if (tid != 0xFFFF) {
            f32 dy;
            f32 xz_len;
            f32 yaw;

            arg1->target_id[i] = tid;
            hal_MtxMul(&arg0->model->mat, &arg1->turret_mat[i], &world_m);
            hal_MtxInverse(&inv_m, &world_m);
            hal_MtxTransformPoint(&inv_m, &target_pos, &local_pos);
            dir.x = local_pos.x - arg1->turret_off[i].x;
            dir.y = local_pos.y - arg1->turret_off[i].y;
            dir.z = local_pos.z - arg1->turret_off[i].z;
            hal_VecNormalize(&dir);
            dy = dir.y;
            dir.y = 0.0f;
            xz_len = hal_VecNormalize(&dir);
            yaw = math_acos_via_asin_complement(dir.z) * 57.295776f;
            arg1->aim_yaw[i] = yaw;
            if (dir.x < 0.0f) {
                arg1->aim_yaw[i] = 360.0f - yaw;
            }
            if ((dy < 0.0f && i == 0) || (dy > 0.0f && i == 1)) {
                arg1->aim_pitch[i] = math_acos_via_asin_complement(xz_len) * 57.295776f;
            } else {
                arg1->aim_pitch[i] = 0.0f;
            }
        } else {
            arg1->aim_yaw[i] = 0.0f;
            arg1->aim_pitch[i] = 0.0f;
        }

        arg1->cur_yaw[i] = Falcon_TurretAngle(arg1->cur_yaw[i], arg1->aim_yaw[i], arg2);
        arg1->cur_pitch[i] = Falcon_TurretAngle(arg1->cur_pitch[i], arg1->aim_pitch[i], arg2);
    }

    apply_part_y(arg1->pinst[0], arg1->pdef[0], arg1->cur_yaw[0]);
    apply_part_x(arg1->pinst[1], arg1->pdef[1], arg1->cur_pitch[0]);
    apply_part_y(arg1->pinst[2], arg1->pdef[2], arg1->cur_yaw[1]);
    apply_part_x(arg1->pinst[3], arg1->pdef[3], -arg1->cur_pitch[1]);
}

void Falcon_Update(s32 *arg0, f32 arg1) {
    extern Bind24_u5 g_CtrlBindings[];
    extern Pad6 g_PadStates[];
    extern Craft2A0 g_PlayerCraftVars[];

    u16 sp20;
    f32 temp_f2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    u8 *temp_s0;
    u8 *temp_s1;

    temp_a1 = *arg0;
    temp_s0 = (u8 *)&g_PlayerCraftVars[temp_a1];
    if ((*(u16 *)((u8 *)&g_PlayerCraftVars[*(s32 *)(temp_s0 + 0xB8)] + 0x180)) & 1) {
        temp_f2 = *(f32 *)(temp_s0 + 0x160);
        if (temp_f2 > 0.0f) {
            *(f32 *)(temp_s0 + 0x160) = temp_f2 - arg1;
        } else if (g_PadStates[temp_a1].f0 & g_CtrlBindings[temp_a1].f1A) {
            *(f32 *)(temp_s0 + 0x160) = temp_f2 + *(f32 *)(temp_s0 + 0x164);
            Falcon_FireLasers(arg0, *(u8 *)(temp_s0 + 0x159));
            *(u16 *)(temp_s0 + 0x158) ^= 1;
        }
        temp_s1 = temp_s0 + 4;
        temp_a0 = *arg0;
        if (hud_target_update(0, arg1, temp_s1, *(s32 *)temp_s0, ((u8)g_PadStates[temp_a0].f0) & g_CtrlBindings[temp_a0].f1D, &sp20, *(u16 *)(temp_s0 + 0xB6)) & 0xFF) {
            hud_target_fire(0, *(u16 *)(temp_s0 + 0xB6), temp_s1, *(s32 *)temp_s0, *(s32 *)(temp_s0 + 0x178), *(u16 *)(temp_s0 + 0x158), sp20);
        }
        temp_a0_2 = *arg0;
        if (g_PadStates[temp_a0_2].f0 & g_CtrlBindings[temp_a0_2].f1E) {
            *(u16 *)(temp_s0 + 0x158) = 0;
            *(s32 *)(temp_s0 + 0x15C) = (*(s32 *)(temp_s0 + 0x15C) + 1) & 3;
        }
    }
    Falcon_AimTurrets(temp_s0, arg0, arg1);
    craft_contrail_update(0, arg1);
}

s32 Falcon_Handler(GameObj *arg0, u16 arg1, void *arg2) {
    s32 *vars = arg0->vars;
    CraftSlot_u6 *cv;

    if (arg1 != 2 && (g_LoopFlags & 4) != 0) {
        return 1;
    }
    switch (arg1) {
        case 1: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)arg2;

            vars = (s32 *)heap_alloc(0xC4, 0);
            arg0->vars = vars;
            cv = &g_Players[(s32)params[0]].craft;
            cv->inst = hob_inst_create("falcon");
            cv->obj_id = arg0->id;
            arg0->inst = cv->inst;
            arg0->frame = cv->body;
            if (params[0] >= 0.0f) {
                g_Players[(s32)params[0]].player_obj_id = arg0->id;
                cv->player = (s32)params[0];
                status = 1;
            } else {
                status = 0;
            }
            Craft_PlaceAtStart(cv, NULL);
            Falcon_Init(vars, (s32)params[0], status);
            cv->secondary_type = hud_target_craft_state(0);
            Trails_Create(cv, 0, &g_falcon_trail_params);
            actor_list_add(g_ObjListIds[1], arg0);
            actor_list_add(g_ObjListIds[14], arg0);
            cv->shadow = shadow_mesh_alloc(0.6125f, 0.6125f, 5);
            sound_params[0] = arg0->id;
            sound_params[1] = cv->craft_type;
            actor_create(EngineSound_Handler, sound_params, 1, 100);
            actor_create(Glow_Handler, &arg0->id, 1, 100);
            break;
        }
        case 12:
            cv = &g_Players[*vars].craft;
            cv->invuln_timer = 2.0f;
            cv->status_flags = (cv->status_flags & ~0x20) | 0x40;
            Craft_PlaceAtStart(cv, cv->body);
            Falcon_Init(vars, cv->player, 0x40);
            hud_target_entry_reset();
            craft_contrail_reset(0);
            break;
        case 2:
            cv = &g_Players[*vars].craft;
            Craft_FreeAttached(cv);
            Craft_StopForceEffects(cv);
            heap_free(cv->shadow);
            hob_inst_destroy(cv->inst);
            hud_target_emitter_cleanup();
            craft_contrail_free(0);
            break;
        case 3:
            Falcon_Control(vars, *(f32 *)arg2);
            Falcon_Update(vars, *(f32 *)arg2);
            break;
        case 5: {
            HitMsg *hit = (HitMsg *)arg2;
            Craft_OnHit(&g_Players[*vars].craft, hit);
            if (hit->source_id != 0xFFFF) {
                actor_destroy(hit->source_id);
            }
            break;
        }
        case 4: {
            DrawArgs *da = (DrawArgs *)arg2;
            cv = &g_Players[*vars].craft;
            hob_inst_release_slot(cv->inst);
            if ((cv->status_flags & 0x100) == 0) {
                if (g_Viewports[cv->player].cam->mode != 3) {
                    Model_Draw(da->view, cv->inst, cv->body, 1.0f);
                    if ((cv->status_flags & 0x80) == 0) {
                        shadow_mesh_submit(da->draw_list, da->view, cv->body, cv->shadow);
                    }
                }
                hud_target_reticle_update(0, da, cv->body);
            }
            break;
        }
    }
    return 1;
}

f32 falcon_turret_angle_step(f32 arg0, f32 arg1, f32 arg2) {
    extern double fabs(double);

    if (fabs(arg1 - arg0) > 0.35f) {
        if (arg0 < arg1) {
            if (arg1 - arg0 > 180.0f) {
                arg0 += arg2 * -70.0f;
            } else {
                arg0 += arg2 * 70.0f;
            }
        } else {
            if (arg0 - arg1 > 180.0f) {
                arg0 += arg2 * 70.0f;
            } else {
                arg0 += arg2 * -70.0f;
            }
        }
        if (arg0 < 0.0f) {
            arg0 += 360.0f;
        } else if (arg0 > 360.0f) {
            arg0 -= 360.0f;
        }
    } else {
        arg0 = arg1;
    }
    return arg0;
}
