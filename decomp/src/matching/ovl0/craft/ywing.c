/* Merged Pure-C TU: ovl0/craft/ywing (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    void *inst;
    u8 body[0xB0];
    s16 craftType;
    u16 objId;
    s32 player;
    void *shadow;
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
    f32 unk104;
    f32 hoverHeight;
    f32 unk10C;
    f32 rollGain;
    f32 pitchGain;
    f32 yawGain;
    f32 unk11C;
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
    u16 unk15A;
    s32 fireMode;
    f32 refireTimer;
    f32 refireDelay;
    f32 refireDelayMulti;
    f32 damageScale;
    f32 unk170;
    f32 unk174;
    s32 secondaryType;
    f32 unk17C;
    u16 statusFlags;
    u16 unk182;
    u8 pad184[0x2A0 - 0x184];
} CraftVars;
typedef struct { u8 pad[0x2A0]; } Craft2A0;
typedef struct { u16 f0; u16 f2; u16 f4; } Pad6;
typedef struct { u8 pad0[0x12]; u16 f12; u8 pad14[4]; u16 f18; u8 pad1A[0xA]; } Bind24;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 rot[4];
    Vec3f trans;
} NodeAnimInfo;
typedef struct {
    u8 pad0[0x1C];
    Mat3x4 mat;
} AnimNode;
typedef struct {
    s32 player;
    u16 target_id;
    u16 pad6;
    f32 target_yaw;
    f32 cur_yaw;
    NodeAnimInfo *node_info;
    AnimNode *node;
} TurretVars;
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
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
} Mat3x4_u3;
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
    u8 pad182[0x28E - 0x182];
    u16 cockpit_id;
    u8 pad290[0x29C - 0x290];
} CraftSlot;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftSlot craft;
} PlayerEntry;
typedef struct {
    u8 pad0[0x14];
    f32 unk14;
} CockpitVars;
typedef struct {
    u8 pad0[4];
    CockpitVars *vars;
} CockpitObj;
typedef struct {
    u16 buttons;
    u8 f2;
    u8 f3;
    u16 f4;
} PadState;
typedef struct {
    u32 pad0;
    u16 mode;
} CamMode_u3;
typedef struct {
    u32 pad0;
    CamMode_u3 *cam;
    u8 pad8[0x144 - 8];
} PlayerView_u3;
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
} CraftSlot_u4;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftSlot_u4 craft;
} PlayerEntry_u4;
typedef struct {
    void *view;
    s32 pad4;
    void *draw_list;
} DrawArgs;
typedef struct {
    u16 source_id;
} HitMsg;
typedef struct { s32 f_0x0; s32 f_0x4; s32 f_0x8; } Vec3;
typedef struct { s32 f_0x0; u8 pad_0[0xB2]; u16 f_0xB6; u8 pad_1[0xB4]; f32 f_0x16C; } S1_A9;
typedef struct { u8 pad_0[0x4]; void *f_0x4; u8 pad_end[0x13C]; } ElemA9;
extern s32 g_GameProgressFlags;
extern Craft2A0 g_PlayerOrientMtx[];
extern Vec3f kYwingRight;
extern s32 kYwingTurretCockpit;
extern s32 g_ywing_laser_params;
extern s32 g_ywing_trail_params;
extern s32 g_LoopFlags;
extern u16 g_ObjListIds[];

extern s32 hob_inst_find_node_by_name(void *, const char *, void *);
extern void Craft_InitSpeed(void *);
extern s32 Camera_UpdateCraft(s32, f32, f32, void *, f32, f32);
extern s32 Craft_Fly(void *, f32);
extern void craft_contrail_set_trigger(s32, s8, f32);
extern u8 craft_contrail_get_prev_trigger(s32);
extern f32 craft_contrail_get_timer(s32);
extern void hal_MtxTransformPoint(Mat3x4 *, Vec3f *, Vec3f *);
extern f32 math_scalar_util(f32);
extern void hal_MtxInverse(Mat3x4 *, Mat3x4 *);
extern f32 math_acos_via_asin_complement(f32);
extern void hal_MtxIdentity(Mat3x4 *);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void matrix_scale_mul(Mat3x4 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat3x4 *, f32);
extern void rot_matrix_angle_neg_call(Mat3x4 *, f32);
extern void quat_to_matrix_convert_b(Mat3x4 *, f32 *);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void pose_to_mtx34_scaled(Mat3x4 *, void *, f32);
extern u16 Craft_FindAimTargetW(void *, Vec3f *, u16, f32, f32, f32);
extern CockpitObj *Obj_Get(u16);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern u8 hud_target_update(s32, f32, void *, s32, u8, u16 *, u16);
extern void hud_target_fire(s32, u16, void *, s32, s32, u16, u16);
extern void craft_contrail_update(s32, f32);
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
extern void Craft_PlaceAtStart(CraftSlot_u4 *, void *);
extern void Craft_OnHit(CraftSlot_u4 *, void *);
extern void Craft_StopForceEffects(CraftSlot_u4 *);
extern void Craft_FreeAttached(CraftSlot_u4 *);
extern s32 EngineSound_Handler(void);
extern u8 hud_target_entry_init(s32, s32, s32, s32);
extern void hud_target_reticle_update(s32, void *, void *);
extern void hud_target_emitter_cleanup(void);
extern u8 hud_target_craft_state(s32);
extern void hud_target_entry_reset(void);
extern void Trails_Create(CraftSlot_u4 *, s32, void *);
extern void craft_contrail_free(s32);
extern void craft_contrail_reset(s32);

void Ywing_Init(TurretVars *arg0, s32 arg1, s16 arg2) {
    extern CraftVars g_PlayerCraftVars[];

    f32 health;
    CraftVars *cv;

    cv = &g_PlayerCraftVars[arg1];
    cv->statusFlags = arg2;
    arg0->player = arg1;
    cv->craftType = 1;
    Craft_InitSpeed(cv);
    health = 350.0f;
    if (g_GameProgressFlags & 0x40) {
        health = 40.0f;
    }
    cv->health = health;
    cv->maxHealth = health;
    cv->rollImpulse = 0.0f;
    cv->pitchImpulse = 0.0f;
    cv->unk11C = 0.0f;
    cv->yawRate = 0.0f;
    cv->pitchRate = 0.0f;
    cv->rollRate = 0.0f;
    cv->accelStep = 0.025f;
    cv->speed = 2.25f;
    cv->targetSpeed = 2.25f;
    cv->decelStep = 0.112500004f;
    cv->turnScale = 1.3f;
    cv->bankTurnGain = 2.0f;
    cv->unk104 = 15.0f;
    cv->hoverHeight = 10.0f;
    cv->rollGain = -40.0f;
    cv->pitchGain = -35.0f;
    cv->yawGain = 60.0f;
    cv->bankLimit = 60.0f;
    cv->pitchLimit = 180.0f;
    cv->pitchRecoverRate = 0.75f;
    cv->levelRate = 2.0f;
    cv->hitRollKick = 10.0f;
    cv->rollImpulseDecay = 5.0f;
    cv->rollImpulseLimit = 40.0f;
    cv->hitPitchKick = 5.0f;
    cv->pitchImpulseDecay = 5.0f;
    cv->pitchImpulseLimit = 40.0f;
    cv->deadzoneX = 0.1f;
    cv->deadzoneY = 0.15f;
    cv->gunIndex = 0;
    cv->refireTimer = 0.0f;
    cv->refireDelay = 0.25f;
    cv->refireDelayMulti = 0.5f;
    cv->unk170 = 0.0f;
    cv->unk174 = 0.25f;
    arg0->target_id = 0xFFFF;
    arg0->target_yaw = 0.0f;
    arg0->cur_yaw = 0.0f;
    arg0->node = (AnimNode *)hob_inst_find_node_by_name(cv->inst, "tpgn_trn", &arg0->node_info);
}

void Ywing_Control(s32 *arg0, f32 arg1) {
    extern Bind24 g_CtrlBindings[];
    extern Pad6 g_PadStates[];
    extern CraftVars g_PlayerCraftVars[];

    f32 accelStep;
    f32 speed;
    f32 decelStep;
    f32 speed2;
    f32 targetSpeed;
    s32 player;
    u16 buttons;
    CraftVars *cv;

    player = *arg0;
    cv = &g_PlayerCraftVars[player];
    if (*(&g_PlayerCraftVars[cv->player].statusFlags) & 1) {
        buttons = g_PadStates[player].f0;
        targetSpeed = cv->targetSpeed;
        if ((buttons & g_CtrlBindings[player].f12) && !(buttons & g_CtrlBindings[player].f18)) {
            targetSpeed -= 0.112500004f;
        }
        if (targetSpeed < 1.6875f) {
            targetSpeed = 1.6875f;
        }
        if (g_PadStates[*arg0].f0 & g_CtrlBindings[*arg0].f18) {
            targetSpeed += 0.075f;
            if (!craft_contrail_get_prev_trigger(0)) {
                craft_contrail_set_trigger(0, 1, 0.0f);
            }
        } else if (craft_contrail_get_prev_trigger(0) == 1 && craft_contrail_get_timer(0) == 0.0f) {
            craft_contrail_set_trigger(0, 1, 0.5f);
        }
        if (targetSpeed > 3.375f) {
            targetSpeed = 3.375f;
        }
        speed = cv->speed;
        accelStep = cv->accelStep;
        cv->targetSpeed = targetSpeed;
        if ((targetSpeed - speed) > accelStep) {
            cv->speed = speed + accelStep;
        } else {
            cv->speed = targetSpeed;
        }
        speed2 = cv->speed;
        decelStep = cv->decelStep;
        if ((targetSpeed - speed2) < -decelStep) {
            cv->speed = speed2 - decelStep;
        } else {
            cv->speed = targetSpeed;
        }
    }
    Craft_Fly(cv, arg1);
    {
        f32 one = 1.0f;
        Camera_UpdateCraft(*arg0, 0.28125f, 0.28125f, &g_PlayerOrientMtx[*arg0], one, arg1);
    }
}

static const char s_ro_a[] = "a";

void Ywing_AimTurret(s32 *arg0, TurretVars *arg1, f32 arg2) {
    extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4 *, s32, s32);
    extern u8 FF_PlayEffect(Mat3x4 *, void *, void *);
    extern PlayerView g_Viewports[];

    Mat3x4 m1;
    Mat3x4 inv;
    Vec3f dir;
    Vec3f aim_pos;
    Vec3f gun_pos;
    Mat3x4 gun_mat;
    u16 tid;
    f32 pitch;
    NodeAnimInfo *info;
    Mat3x4 *nm;

    tid = Craft_FindAimTargetW(arg0 + 1, &aim_pos, arg1->target_id, 11.0f, 0.965f, 10.0f);
    if (tid != 0xFFFF) {
        f32 y;
        f32 len;
        arg1->target_id = tid;
        pose_to_mtx34_scaled(&m1, arg0 + 1, 1.0f);
        hal_MtxInverse(&inv, &m1);
        hob_inst_get_hardpoint(*arg0, "scnd", 0, &gun_mat, 0, 0);
        if (g_Viewports[arg1->player].cam->mode == 3) {
            FF_PlayEffect(&gun_mat, &kYwingTurretCockpit, arg0);
        }
        hal_MtxTransformPoint(&inv, &aim_pos, &dir);
        hal_MtxTransformPoint(&inv, (Vec3f *)&gun_mat, &gun_pos);
        dir.x -= gun_pos.x;
        dir.y -= gun_pos.y;
        dir.z -= gun_pos.z;
        hal_VecNormalize(&dir);
        y = dir.y;
        dir.y = 0.0f;
        len = hal_VecNormalize(&dir);
        arg1->target_yaw = math_scalar_util(three_component_dot_product(&dir, &kYwingRight)) * 57.295776f;
        if (y < 0.0f) {
            pitch = math_acos_via_asin_complement(len) * 57.295776f;
            if (pitch > 22.5f) {
                pitch = 22.5f;
            }
        } else {
            pitch = 0.0f;
        }
    } else {
        arg1->target_yaw = 0.0f;
        pitch = 0.0f;
    }

    if (arg1->cur_yaw < arg1->target_yaw) {
        arg1->cur_yaw += arg2 * 15.0f;
        if (arg1->cur_yaw > arg1->target_yaw) {
            arg1->cur_yaw = arg1->target_yaw;
        }
    } else {
        arg1->cur_yaw -= arg2 * 15.0f;
        if (arg1->cur_yaw < arg1->target_yaw) {
            arg1->cur_yaw = arg1->target_yaw;
        }
    }

    info = arg1->node_info;
    nm = &arg1->node->mat;
    {
        f32 yaw = arg1->cur_yaw;
        hal_MtxIdentity(nm);
        if (info->flags & 1) {
            vec3_add_inplace(nm, -info->pivot.x, -info->pivot.y, -info->pivot.z);
        }
        if (info->flags & 2) {
            matrix_scale_mul(nm, info->scale.x, info->scale.y, info->scale.z);
        }
        if (info->flags & 4) {
            quat_to_matrix_convert_b(nm, info->rot);
        }
        sincos_rotate_buffer_scaled(nm, pitch);
        rot_matrix_angle_neg_call(nm, yaw);
        if ((info->flags & 9) == 9) {
            vec3_add_inplace(nm, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
        } else if ((info->flags & 9) == 8) {
            vec3_add_inplace(nm, info->trans.x, info->trans.y, info->trans.z);
        } else if (info->flags & 1) {
            vec3_add_inplace(nm, info->pivot.x, info->pivot.y, info->pivot.z);
        }
    }
}

static __inline__ void ywing_fire_laser(s32 *arg0, s32 gun, Vec3f *out_pos) {
    extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4_u3 *, s32, s32);
    extern s32 weapon_fire_projectile(s32, u16, Mat3x4_u3 *, void *, u16, f32, f32);
    extern u8 FF_PlayEffect(Mat3x4_u3 *, Vec3f *, CraftSlot *);
extern Vec3f g_ywing_cockpit_gun_offsets[];
    extern PlayerEntry g_Players[];
    extern PlayerView_u3 g_Viewports[];

    Mat3x4_u3 mat;
    CraftSlot *c = &g_Players[*arg0].craft;

    hob_inst_get_hardpoint(c->model, s_ro_a, gun & 1, &mat, 0, 0);
    if (g_Viewports[*arg0].cam->mode == 3) {
        FF_PlayEffect(&mat, &g_ywing_cockpit_gun_offsets[gun & 1], c);
    }
    weapon_fire_projectile(0, c->obj_id, &mat, &g_ywing_laser_params, 1, 12.5f, c->damage_scale);
    *out_pos = mat.pos;
}

void Ywing_Update(s32 *arg0, f32 arg1) {
    extern u16 g_CtrlBindings[][18];
    extern PadState g_PadStates[];
    extern PlayerEntry g_Players[];
    extern PlayerView_u3 g_Viewports[];

    Vec3f muzzle;
    u16 target;
    CraftSlot *cv = &g_Players[*arg0].craft;
    CockpitVars *cockpit = Obj_Get(g_Players[cv->player].craft.cockpit_id)->vars;

    if ((g_Players[cv->player].craft.status_flags & 1) != 0) {
        if (cv->refire_timer > 0.0f) {
            cv->refire_timer -= arg1;
        } else if ((g_PadStates[*arg0].buttons & g_CtrlBindings[*arg0][13]) != 0) {
            if (g_Players[*arg0].craft.fire_mode == 1) {
                cv->refire_timer += cv->refire_delay_multi;
                ywing_fire_laser(arg0, cv->gun_idx, &muzzle);
                ywing_fire_laser(arg0, cv->gun_idx + 1, &muzzle);
                cv->gun_idx ^= 2;
            } else {
                cv->refire_timer += cv->refire_delay;
                ywing_fire_laser(arg0, cv->gun_idx, &muzzle);
                cv->gun_idx = (cv->gun_idx + 1) & 1;
            }
            sndAddEmitter(NULL, &muzzle, &cv->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
        }
        if (hud_target_update(0, arg1, &cv->pos, cv->model, g_PadStates[*arg0].buttons & g_CtrlBindings[*arg0][14], &target, cv->obj_id) != 0) {
            hud_target_fire(0, cv->obj_id, &cv->pos, cv->model, cv->secondary_type, cv->gun_idx, target);
            if (g_Viewports[cv->player].cam->mode == 3) {
                cockpit->unk14 = 2.0f;
            }
        }
        if (hud_target_update(1, arg1, &cv->pos, cv->model, g_PadStates[*arg0].buttons & g_CtrlBindings[*arg0][17], &target, cv->obj_id) != 0) {
            hud_target_fire(1, cv->obj_id, &cv->pos, cv->model, 1, cv->gun_idx, target);
        }
        if ((g_PadStates[*arg0].buttons & g_CtrlBindings[*arg0][15]) != 0) {
            cv->gun_idx = 0;
            cv->fire_mode ^= 1;
        }
    }
    Ywing_AimTurret(cv, arg0, arg1);
    craft_contrail_update(0, arg1);
}

s32 Ywing_Handler(GameObj *arg0, u16 arg1, void *arg2) {
    extern PlayerEntry_u4 g_Players[];
    extern PlayerView g_Viewports[];

    s32 *vars = arg0->vars;
    CraftSlot_u4 *cv;

    if (arg1 != 2 && (g_LoopFlags & 4) != 0) {
        return 1;
    }
    switch (arg1) {
        case 1: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)arg2;

            vars = (s32 *)heap_alloc(0x18, 0);
            arg0->vars = vars;
            cv = &g_Players[(s32)params[0]].craft;
            cv->inst = hob_inst_create("ywing");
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
            Ywing_Init(vars, (s32)params[0], status);
            hud_target_entry_init(1, 1, 0xFF, 0);
            cv->secondary_type = hud_target_craft_state(0);
            Trails_Create(cv, 0, &g_ywing_trail_params);
            actor_list_add(g_ObjListIds[1], arg0);
            actor_list_add(g_ObjListIds[14], arg0);
            cv->shadow = shadow_mesh_alloc(0.15f, 0.3f, 3);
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
            Ywing_Init(vars, cv->player, 0x40);
            hud_target_entry_reset();
            craft_contrail_reset(0);
            break;
        case 2:
            cv = &g_Players[*vars].craft;
            Craft_StopForceEffects(cv);
            Craft_FreeAttached(cv);
            heap_free(cv->shadow);
            hob_inst_destroy(cv->inst);
            hud_target_emitter_cleanup();
            craft_contrail_free(0);
            break;
        case 3:
            Ywing_Control(vars, *(f32 *)arg2);
            Ywing_Update(vars, *(f32 *)arg2);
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

void Ywing_FireLasers(s32 *arg0, s32 arg1, Vec3 *arg2) {
    extern s32 hob_inst_get_hardpoint(void *, const char *, s32, Vec3 *, s32, s32);
    extern s32 weapon_fire_projectile(s32, u16, void *, void *, u16, f32, f32);
    extern u8 FF_PlayEffect();
extern Vec3 g_ywing_cockpit_gun_offsets[];
    extern CraftVars g_PlayerCraftVars[];
    extern PlayerView g_Viewports[];

    Vec3 sp20;
    f32 unused[8];
    CraftVars *cv;
    cv = &g_PlayerCraftVars[*arg0];
    hob_inst_get_hardpoint(cv->inst, s_ro_a, arg1 & 1, &sp20, 0, 0);
    if (g_Viewports[*arg0].cam->mode == 3) {
        FF_PlayEffect(&sp20, &g_ywing_cockpit_gun_offsets[arg1 & 1], cv);
    }
    weapon_fire_projectile(0, cv->objId, &sp20, &g_ywing_laser_params, 1, 12.5f, cv->damageScale);
    *arg2 = sp20;
}
