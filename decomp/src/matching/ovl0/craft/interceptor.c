/* Merged Pure-C TU: ovl0/tu_800ad3d0 (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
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
    s32 pad4;
    u16 target_id;
    u16 padA;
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
} CraftSlot_u2;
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
    s32 craft_idx;
    s32 pad4;
    u16 aim_id;
    u16 padA;
    Vec3f aim_pos;
} CraftObjVars;
typedef struct {
    s32 model;
    u8 body[0xB2];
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
} CraftSlot_u3;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftSlot_u3 craft;
} PlayerEntry;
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

extern s32 g_GameProgressFlags;
extern PadState g_PadStates[];
extern s32 g_interceptor_laser_params;
extern Vec3f g_interceptor_cockpit_gun_offsets[];
extern PlayerView g_Viewports[];
extern s32 g_interceptor_trail_params;
extern s32 g_LoopFlags;
extern u16 g_ObjListIds[];

extern void Craft_InitSpeed(void *);
extern s32 Ctrl_ButtonBitIndex(u16);
extern void Craft_Fly(CraftSlot *, f32);
extern void Camera_UpdateCraft(s32, f32, f32, void *, f32, f32);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4 *, s32, s32);
extern s32 weapon_fire_projectile(s32, u16, Mat3x4 *, void *, u16, f32, f32);
extern u8 FF_PlayEffect(Mat3x4 *, Vec3f *, CraftSlot_u2 *);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern u16 Craft_FindAimTargetW(void *, Vec3f *, u16, f32, f32, f32);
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
extern void hud_target_reticle_update(s32, void *, void *);
extern void hud_target_emitter_cleanup(void);
extern u8 hud_target_craft_state(s32);
extern void hud_target_entry_reset(void);
extern void Trails_Create(CraftSlot_u4 *, s32, void *);
extern void craft_contrail_free(s32);
extern void craft_contrail_reset(s32);

void Interceptor_Init(void *arg0, s32 arg1, s16 arg2) {
    extern Bind24 g_CtrlBindings[];
    extern s32 g_CtrlHeldTime[][16];
    extern Craft2A0 g_PlayerCraftVars[];

    f32 var_f30;
    u8 *temp_s0;

    temp_s0 = (u8 *)&g_PlayerCraftVars[arg1];
    *(s16 *)(temp_s0 + 0x180) = arg2;
    *(s32 *)arg0 = arg1;
    *(s16 *)(temp_s0 + 0xB4) = 6;
    Craft_InitSpeed(temp_s0);
    var_f30 = 50.0f;
    if (g_GameProgressFlags & 0x40) {
        var_f30 = 40.0f;
    }
    *(f32 *)(temp_s0 + 0xC0) = var_f30;
    *(f32 *)(temp_s0 + 0xC4) = var_f30;
    *(f32 *)(temp_s0 + 0xE8) = 3.375f;
    *(f32 *)(temp_s0 + 0xEC) = 3.375f;
    *(f32 *)((s8 *)arg0 + 4) = 1.0f;
    *(f32 *)(temp_s0 + 0xF0) = 0.14999999f;
    *(f32 *)(temp_s0 + 0xF4) = 0.074999996f;
    *(f32 *)(temp_s0 + 0xF8) = 1.6f;
    *(f32 *)(temp_s0 + 0xFC) = 2.0f;
    *(f32 *)(temp_s0 + 0x104) = 15.0f;
    *(f32 *)(temp_s0 + 0x108) = 10.0f;
    *(s32 *)(temp_s0 + 0x13C) = 0;
    *(s32 *)(temp_s0 + 0x14C) = 0;
    *(f32 *)(temp_s0 + 0x110) = -35.0f;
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
    *(f32 *)(temp_s0 + 0x164) = 0.08f;
    *(f32 *)(temp_s0 + 0x168) = 0.32f;
    *(s32 *)(temp_s0 + 0x170) = 0;
    *(f32 *)(temp_s0 + 0x174) = 0.08f;
    g_CtrlHeldTime[*(s32 *)arg0][Ctrl_ButtonBitIndex(g_CtrlBindings[*(s32 *)arg0].f18)] = 0;
    *(u16 *)((s8 *)arg0 + 8) = 0xFFFF;
}

void Interceptor_Control(CtrlVars *arg0, f32 arg1) {
    extern CraftSlot g_PlayerCraftVars[];
    extern u16 g_CtrlBindings[][18];
    extern f32 g_CtrlHeldTime[][16];

    CraftSlot *cv = &g_PlayerCraftVars[arg0->craft_idx];
    f32 cam_dist;
    f32 zoom;

    if ((*(u16 *)((u8 *)g_PlayerCraftVars + (u32)(cv->player * sizeof(CraftSlot)) + 0x180) & 1) != 0) {
        f32 target = cv->target_speed;
        cam_dist = 0.375f;

        if (((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][9]) != 0) &&
            ((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][12]) == 0)) {
            target -= 0.225f;
            cam_dist -= 0.375f;
        }
        if (target < 2.25f * arg0->speed_scale) {
            target = 2.25f * arg0->speed_scale;
        }
        target += g_CtrlHeldTime[arg0->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[arg0->craft_idx][12])] * 0.45f;
        {
            f32 unused = g_CtrlHeldTime[arg0->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[arg0->craft_idx][12])];
            if (unused > 1.0f) {
                unused = 1.0f;
            }
        }

        if (((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][9]) == 0) &&
            ((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][12]) == 0) &&
            (cv->speed < 3.375f)) {
            target += 0.225f;
            if (target > 3.375f * arg0->speed_scale) {
                target = 3.375f * arg0->speed_scale;
            }
        }
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (cv->speed >= arg0->speed_scale * 4.5f) {
            cam_dist = 0.0f;
        }
        if (target > arg0->speed_scale * 4.5f) {
            target = arg0->speed_scale * 4.5f;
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
    zoom = (cv->speed - 2.25f * arg0->speed_scale) / (2.25f * arg0->speed_scale) + 1.0f;
    cam_dist = 0.375f;
    Camera_UpdateCraft(arg0->craft_idx, cam_dist, cam_dist, g_PlayerCraftVars[arg0->craft_idx].orient, zoom, arg1);
}

void Interceptor_FireLasers(LaserArg *arg0, s32 arg1) {
    extern CraftSlot_u2 g_PlayerCraftVars[];

    Mat3x4 mat;
    Vec3f dir;
    Vec3f axis;
    Quat rot;
    CraftSlot_u2 *c = &g_PlayerCraftVars[arg0->craft_idx];
    f32 ang;

    if ((arg1 & 2) != 0) {
        hob_inst_get_hardpoint(c->model, "c_d", arg1 & 1, &mat, 0, 0);
    } else {
        hob_inst_get_hardpoint(c->model, "a_b", arg1 & 1, &mat, 0, 0);
    }
    if (g_Viewports[arg0->craft_idx].cam->mode == 3) {
        FF_PlayEffect(&mat, &g_interceptor_cockpit_gun_offsets[arg1 & 3], c);
        if (arg0->target_id != 0xFFFF) {
            dir.x = arg0->target_pos.x - mat.pos.x;
            dir.y = arg0->target_pos.y - mat.pos.y;
            dir.z = arg0->target_pos.z - mat.pos.z;
            hal_VecNormalize(&dir);
            ang = math_acos_via_asin_complement(three_component_dot_product(&mat.fwd, &dir)) * 57.295776f;
            hal_VecCross(&axis, &mat.fwd, &dir);
            drive_trig_pair_step(&rot, &axis, ang * 0.8f);
            dir = mat.fwd;
            quat_rotate_vector(&rot, &dir, &mat.fwd);
            dir = mat.up;
            quat_rotate_vector(&rot, &dir, &mat.up);
        }
    }
    weapon_fire_projectile(2, c->obj_id, &mat, &g_interceptor_laser_params, 1, 12.5f, c->speed);
    sndAddEmitter(NULL, &mat, &c->vel, 15.0f, 0.2f, 0, 10, 110, 60);
}

void Interceptor_Update(CraftObjVars *arg0, f32 arg1) {
    extern u16 g_CtrlBindings[][18];
    extern PlayerEntry g_Players[];

    u16 target;
    CraftSlot_u3 *cv = &g_Players[arg0->craft_idx].craft;

    if ((g_Players[cv->player].craft.status_flags & 1) != 0) {
        if (cv->refire_timer > 0.0f) {
            cv->refire_timer -= arg1;
        } else if ((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][13]) != 0) {
            if (g_Players[arg0->craft_idx].craft.fire_mode == 1) {
                cv->refire_timer += cv->refire_delay_multi;
                Interceptor_FireLasers(arg0, cv->gun_idx);
                Interceptor_FireLasers(arg0, cv->gun_idx + 1);
                cv->gun_idx ^= 2;
            } else if (g_Players[arg0->craft_idx].craft.fire_mode == 2) {
                cv->refire_timer = (f32)(cv->refire_timer + cv->refire_delay_multi * 1.5);
                Interceptor_FireLasers(arg0, 0);
                Interceptor_FireLasers(arg0, 1);
                Interceptor_FireLasers(arg0, 2);
                Interceptor_FireLasers(arg0, 3);
            } else {
                cv->refire_timer += cv->refire_delay;
                Interceptor_FireLasers(arg0, cv->gun_idx);
                cv->gun_idx = (cv->gun_idx + 1) & 3;
            }
        }
        if (hud_target_update(0, arg1, cv->body, cv->model, g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][14], &target, cv->obj_id) != 0) {
            hud_target_fire(0, cv->obj_id, cv->body, cv->model, cv->secondary_type, cv->gun_idx, target);
        }
        if ((g_PadStates[arg0->craft_idx].buttons & g_CtrlBindings[arg0->craft_idx][15]) != 0) {
            cv->fire_mode++;
            if (cv->fire_mode >= 3) {
                cv->fire_mode = 0;
            }
            cv->gun_idx = 0;
        }
    }
    target = Craft_FindAimTargetW(cv->body, &arg0->aim_pos, arg0->aim_id, 8.0f, 0.992f, 12.5f);
    if (target != 0xFFFF) {
        arg0->aim_id = target;
    } else {
        arg0->aim_id = 0xFFFF;
    }
    craft_contrail_update(0, arg1);
}

s32 Interceptor_Handler(GameObj *arg0, u16 arg1, void *arg2) {
    extern PlayerEntry_u4 g_Players[];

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
            cv->inst = hob_inst_create("tie_inter");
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
            Interceptor_Init(vars, (s32)params[0], status);
            cv->secondary_type = hud_target_craft_state(0);
            Trails_Create(cv, 0, &g_interceptor_trail_params);
            actor_list_add(g_ObjListIds[1], arg0);
            actor_list_add(g_ObjListIds[14], arg0);
            cv->shadow = shadow_mesh_alloc(0.125f, 0.125f, 7);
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
            Interceptor_Init(vars, cv->player, 0x40);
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
            Interceptor_Control(vars, *(f32 *)arg2);
            Interceptor_Update(vars, *(f32 *)arg2);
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
