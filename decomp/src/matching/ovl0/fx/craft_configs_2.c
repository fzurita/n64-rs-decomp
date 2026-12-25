/* Merged Pure-C TU: ovl0/fx/craft_configs_2 (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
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
    f32 m[12];
} Mat3x4;
typedef struct {
    s16 f0;
    u8 pad2[0x16];
    f32 f18;
    u8 pad1C[0x04];
} Msg58;
typedef struct {
    s32 model;
    u8 body[0x24];
    f32 vel[3];
    u8 pad34[0xB6 - 0x34];
    u16 obj_id;
    s32 player;
    u8 padBC[0x158 - 0xBC];
    u16 gun_idx;
    u16 pad15A;
    s32 fire_mode;
    f32 refire_timer;
    f32 refire_delay;
    u8 pad168[4];
    f32 damage_scale;
    u8 pad170[8];
    s32 secondary_type;
    s32 pad17C;
    u16 status_flags;
    u8 pad182[0x29C - 0x182];
} CraftSlot_u2;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftSlot_u2 craft;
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
} CraftSlot_u3;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftSlot_u3 craft;
} PlayerEntry_u3;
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
typedef struct {
    s32 model;
    u8 pad4[0x24];
    f32 vel[3];
    u8 pad34[0xB6 - 0x34];
    u16 obj_id;
    u8 padB8[0x16C - 0xB8];
    f32 speed;
    u8 pad170[0x2A0 - 0x170];
} CraftSlot_u4;

extern s32 D_80121728;
extern PadState D_80121758[];
extern s32 ovl0_D_800fb638;
extern s32 ovl0_D_800fb630;
extern s32 ovl0_D_800fe60c;
extern PlayerView D_801298e8[];
extern u16 D_8012a130[];

extern void Craft_InitSpeed(void *);
extern s32 ovl0_func_800b099c(u16);
extern void ovl0_func_800a31e0(CraftSlot *, f32);
extern void func_80047084(s32, f32, f32, void *, f32, f32);
extern u8 ovl0_func_800f2c00(s32);
extern f32 ovl0_func_800f2c28(s32);
extern void ovl0_func_800f2bd8(s32, s32, f32);
extern void actor_send_msg(u16, s32, Msg58 *);
extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4 *, s32, s32);
extern u16 weapon_fire_projectile(s32, u16, Mat3x4 *, void *, u16, f32, f32);
extern u8 hud_target_update(s32, f32, void *, s32, u8, u16 *, u16);
extern void ovl0_func_800f00cc(s32, u16, void *, s32, s32, u16, u16);
extern void craft_contrail_update(s32, f32);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern void *func_800020c0(s32, s32);
extern void heap_free(void *);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern u16 actor_create(void *, void *, s32, s32);
extern s32 func_8004ba80(void);
extern void *hob_inst_create(void *);
extern void hob_inst_destroy(void *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void func_800511d4(void *);
extern void *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, void *, void *);
extern void Craft_PlaceAtStart(CraftSlot_u3 *, void *);
extern void ovl0_func_800a5098(CraftSlot_u3 *, void *);
extern void ovl0_func_800a5598(CraftSlot_u3 *);
extern void ovl0_func_800a57c0(CraftSlot_u3 *);
extern s32 ovl0_func_800b0b40(void);
extern void hud_target_reticle_update(s32, void *, void *);
extern void ovl0_func_800f0000(void);
extern u8 ovl0_func_800f0864(s32);
extern void ovl0_func_800f090c(void);
extern void Trails_Create(CraftSlot_u3 *, s32, void *);
extern void ovl0_func_800f2b00(s32);
extern void ovl0_func_800f2b68(s32);

static const char s_ro_glwa[] = "glwa";
static const char s_ro_trl[] = "trl";

void ovl0_func_800ae2e0(void *arg0, s32 arg1, s16 arg2) {
    extern Bind24 ovl0_D_800fda08[];
    extern s32 ovl0_D_800fda98[][16];
    extern Craft2A0 D_8012898c[];

    f32 var_f30;
    u8 *temp_s0;

    temp_s0 = (u8 *)&D_8012898c[arg1];
    *(s16 *)(temp_s0 + 0x180) = arg2;
    *(s32 *)arg0 = arg1;
    *(s16 *)(temp_s0 + 0xB4) = 7;
    Craft_InitSpeed(temp_s0);
    var_f30 = 80.0f;
    if (D_80121728 & 0x40) {
        var_f30 = 40.0f;
    }
    *(f32 *)(temp_s0 + 0xC0) = var_f30;
    *(f32 *)(temp_s0 + 0xC4) = var_f30;
    *(f32 *)(temp_s0 + 0xE8) = 3.0f;
    *(f32 *)(temp_s0 + 0xEC) = 3.0f;
    *(f32 *)((s8 *)arg0 + 4) = 1.0f;
    *(f32 *)(temp_s0 + 0xF0) = 0.2f;
    *(f32 *)(temp_s0 + 0xF4) = 0.1f;
    *(f32 *)(temp_s0 + 0xF8) = 1.8f;
    *(f32 *)(temp_s0 + 0xFC) = 2.0f;
    *(f32 *)(temp_s0 + 0x104) = 15.0f;
    *(f32 *)(temp_s0 + 0x108) = 10.0f;
    *(s32 *)(temp_s0 + 0x13C) = 0;
    *(s32 *)(temp_s0 + 0x14C) = 0;
    *(f32 *)(temp_s0 + 0x110) = -30.0f;
    *(f32 *)(temp_s0 + 0x114) = -35.0f;
    *(f32 *)(temp_s0 + 0x118) = 30.0f;
    *(f32 *)(temp_s0 + 0x120) = 60.0f;
    *(f32 *)(temp_s0 + 0x124) = 180.0f;
    *(f32 *)(temp_s0 + 0x130) = 0.75f;
    *(f32 *)(temp_s0 + 0x134) = 2.0f;
    *(f32 *)(temp_s0 + 0x138) = 20.0f;
    *(f32 *)(temp_s0 + 0x140) = 10.0f;
    *(f32 *)(temp_s0 + 0x144) = 60.0f;
    *(f32 *)(temp_s0 + 0x148) = 10.0f;
    *(f32 *)(temp_s0 + 0x150) = 5.0f;
    *(s32 *)(temp_s0 + 0x11C) = 0;
    *(f32 *)(temp_s0 + 0x128) = 0.1f;
    *(f32 *)(temp_s0 + 0x12C) = 0.1f;
    *(s32 *)(temp_s0 + 0xD8) = 0;
    *(s32 *)(temp_s0 + 0xDC) = 0;
    *(s32 *)(temp_s0 + 0xE0) = 0;
    *(s16 *)(temp_s0 + 0x158) = 0;
    *(f32 *)(temp_s0 + 0x154) = 40.0f;
    *(s32 *)(temp_s0 + 0x160) = 0;
    *(f32 *)(temp_s0 + 0x164) = 0.3f;
    *(f32 *)(temp_s0 + 0x168) = 0.5f;
    *(s32 *)(temp_s0 + 0x170) = 0;
    *(f32 *)(temp_s0 + 0x174) = 0.3f;
    ovl0_D_800fda98[*(s32 *)arg0][ovl0_func_800b099c(ovl0_D_800fda08[*(s32 *)arg0].f18)] = 0;
}

void ovl0_func_800ae514(CtrlVars *arg0, f32 arg1) {
    extern CraftSlot D_8012898c[];
    extern u16 ovl0_D_800fda08[][18];
    extern f32 ovl0_D_800fda98[][16];

    CraftSlot *cv = &D_8012898c[arg0->craft_idx];
    f32 cam_dist;
    f32 zoom;

    if ((*(u16 *)((u8 *)D_8012898c + (u32)(cv->player * sizeof(CraftSlot)) + 0x180) & 1) != 0) {
        f32 target = cv->target_speed;
        cam_dist = 0.375f;

        if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][9]) != 0) &&
            ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) == 0)) {
            target -= 0.3f;
            cam_dist -= 0.375f;
        }
        if (target < 1.875f * arg0->speed_scale) {
            target = 1.875f * arg0->speed_scale;
        }
        target += ovl0_D_800fda98[arg0->craft_idx][ovl0_func_800b099c(ovl0_D_800fda08[arg0->craft_idx][12])] * 0.6f;
        {
            f32 unused = ovl0_D_800fda98[arg0->craft_idx][ovl0_func_800b099c(ovl0_D_800fda08[arg0->craft_idx][12])];
            if (unused > 1.0f) {
                unused = 1.0f;
            }
        }
        if ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) != 0) {
            if (ovl0_func_800f2c00(0) == 0) {
                ovl0_func_800f2bd8(0, 1, 0.0f);
            }
        } else if ((ovl0_func_800f2c00(0) == 1) && (ovl0_func_800f2c28(0) == 0.0f)) {
            ovl0_func_800f2bd8(0, 1, 0.5f);
        }

        if (((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][9]) == 0) &&
            ((D_80121758[arg0->craft_idx].buttons & ovl0_D_800fda08[arg0->craft_idx][12]) == 0) &&
            (cv->speed < 3.0f)) {
            target += 0.3f;
            if (target > 3.0f * arg0->speed_scale) {
                target = 3.0f * arg0->speed_scale;
            }
        }
        if (cam_dist < 0.0f) {
            cam_dist = 0.0f;
        }
        if (cv->speed >= arg0->speed_scale * 6.0f) {
            cam_dist = 0.0f;
        }
        if (target > arg0->speed_scale * 6.0f) {
            target = arg0->speed_scale * 6.0f;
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
    ovl0_func_800a31e0(cv, arg1);
    zoom = (cv->speed - 1.875f * arg0->speed_scale) / (4.125f * arg0->speed_scale) + 1.0f;
    cam_dist = 0.375f;
    func_80047084(arg0->craft_idx, cam_dist, cam_dist, D_8012898c[arg0->craft_idx].orient, zoom, arg1);
}

static __inline__ void fire_gun(s32 *arg0, s32 gun) {
    extern PlayerEntry D_80128988[];

    Mat3x4 mat;
    Msg58 msg;
    CraftSlot_u2 *c = &D_80128988[*arg0].craft;
    u16 id;

    hob_inst_get_hardpoint(c->model, "a_b", gun & 1, &mat, 0, 0);
    id = weapon_fire_projectile(0, c->obj_id, &mat, &ovl0_D_800fb638, 1, 12.5f, c->damage_scale);
    msg.f0 = 1;
    msg.f18 = 0.7f;
    actor_send_msg(id, 10, &msg);
    sndAddEmitter(NULL, &mat, c->vel, 20.0f, 0.2f, 0, 0x30, 0x64, 0x32);
}

void ovl0_func_800ae8f4(s32 *arg0, f32 arg1) {
    extern u16 ovl0_D_800fda08[][18];
    extern PlayerEntry D_80128988[];

    u16 target;
    CraftSlot_u2 *cv = &D_80128988[*arg0].craft;

    if ((D_80128988[cv->player].craft.status_flags & 1) != 0) {
        if (cv->refire_timer > 0.0f) {
            cv->refire_timer -= arg1;
        } else if ((D_80121758[*arg0].buttons & ovl0_D_800fda08[*arg0][13]) != 0) {
            cv->refire_timer += cv->refire_delay;
            fire_gun(arg0, cv->gun_idx);
            cv->gun_idx ^= 1;
        }
        if (hud_target_update(0, arg1, cv->body, cv->model, D_80121758[*arg0].buttons & ovl0_D_800fda08[*arg0][14], &target, cv->obj_id) != 0) {
            ovl0_func_800f00cc(0, cv->obj_id, cv->body, cv->model, cv->secondary_type, cv->gun_idx, target);
        }
        if ((D_80121758[*arg0].buttons & ovl0_D_800fda08[*arg0][15]) != 0) {
            cv->gun_idx = 0;
            cv->fire_mode = (cv->fire_mode + 1) & 3;
        }
    }
    craft_contrail_update(0, arg1);
}

s32 ovl0_func_800aebd0(GameObj *arg0, u16 arg1, void *arg2) {
    extern PlayerEntry_u3 D_80128988[];

    s32 *vars = arg0->vars;
    CraftSlot_u3 *cv;

    if (arg1 != 2 && (ovl0_D_800fe60c & 4) != 0) {
        return 1;
    }
    switch (arg1) {
        case 1: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)arg2;

            vars = (s32 *)func_800020c0(8, 0);
            arg0->vars = vars;
            cv = &D_80128988[(s32)params[0]].craft;
            cv->inst = hob_inst_create("t16");
            cv->obj_id = arg0->id;
            arg0->inst = cv->inst;
            arg0->frame = cv->body;
            if (params[0] >= 0.0f) {
                D_80128988[(s32)params[0]].player_obj_id = arg0->id;
                cv->player = (s32)params[0];
                status = 1;
            } else {
                status = 0;
            }
            Craft_PlaceAtStart(cv, NULL);
            ovl0_func_800ae2e0(vars, (s32)params[0], status);
            cv->secondary_type = ovl0_func_800f0864(0);
            Trails_Create(cv, 0, &ovl0_D_800fb630);
            func_80035a54(D_8012a130[1], arg0);
            func_80035a54(D_8012a130[14], arg0);
            cv->shadow = shadow_mesh_alloc(0.25f, 0.25f, 6);
            sound_params[0] = arg0->id;
            sound_params[1] = cv->craft_type;
            actor_create(ovl0_func_800b0b40, sound_params, 1, 100);
            actor_create(func_8004ba80, &arg0->id, 1, 100);
            break;
        }
        case 12:
            cv = &D_80128988[*vars].craft;
            cv->invuln_timer = 2.0f;
            cv->status_flags = (cv->status_flags & ~0x20) | 0x40;
            Craft_PlaceAtStart(cv, cv->body);
            ovl0_func_800ae2e0(vars, cv->player, 0x40);
            ovl0_func_800f090c();
            ovl0_func_800f2b68(0);
            break;
        case 2:
            cv = &D_80128988[*vars].craft;
            ovl0_func_800a5598(cv);
            ovl0_func_800a57c0(cv);
            heap_free(cv->shadow);
            hob_inst_destroy(cv->inst);
            ovl0_func_800f0000();
            ovl0_func_800f2b00(0);
            break;
        case 3:
            ovl0_func_800ae514(vars, *(f32 *)arg2);
            ovl0_func_800ae8f4(vars, *(f32 *)arg2);
            break;
        case 5: {
            HitMsg *hit = (HitMsg *)arg2;
            ovl0_func_800a5098(&D_80128988[*vars].craft, hit);
            if (hit->source_id != 0xFFFF) {
                func_80036144(hit->source_id);
            }
            break;
        }
        case 4: {
            DrawArgs *da = (DrawArgs *)arg2;
            cv = &D_80128988[*vars].craft;
            func_800511d4(cv->inst);
            if ((cv->status_flags & 0x100) == 0) {
                if (D_801298e8[cv->player].cam->mode != 3) {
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

void ovl0_func_800aeff8(s32 *arg0, s32 arg1) {
    extern CraftSlot_u4 D_8012898c[];

    Mat3x4 mat;
    Msg58 msg;
    CraftSlot_u4 *c = &D_8012898c[*arg0];
    u16 id;

    hob_inst_get_hardpoint(c->model, "a_b", arg1 & 1, &mat, 0, 0);
    id = weapon_fire_projectile(0, c->obj_id, &mat, &ovl0_D_800fb638, 1, 12.5f, c->speed);
    msg.f0 = 1;
    msg.f18 = 0.7f;
    actor_send_msg(id, 10, &msg);
    sndAddEmitter(NULL, &mat, c->vel, 20.0f, 0.2f, 0, 0x30, 0x64, 0x32);
}
