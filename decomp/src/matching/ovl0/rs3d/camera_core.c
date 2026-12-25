/* Merged Pure-C TU: ovl0/rs3d/camera_core (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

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
    u8 pad0[0x10C];
    u16 aim_id;
    u16 pad10E;
    Vec3f aim_pos;
} SpeederVars;
typedef struct {
    s32 model;
    Vec3f pos;
    u8 pad10[0x28 - 0x10];
    Vec3f vel;
    u8 pad34[0xB6 - 0x34];
    u16 obj_id;
    s32 player;
    u8 padBC[0x16C - 0xBC];
    f32 damage_scale;
} CraftSlot;
typedef struct {
    u32 pad0;
    u16 mode;
} CamMode;
typedef struct {
    u32 pad0;
    CamMode *cam;
    u8 pad8[0x144 - 8];
} PlayerView;
typedef struct {
    u16 obj_id;
    u16 pad2;
    s32 serial;
    u8 pad8[0x10];
    u8 kind;
    u8 pad19[3];
} TowMsg;
typedef struct {
    s32 player;
    u8 pad4[0x28];
    u8 towing;
    u8 slow;
    u8 wrap_said;
    u8 cables_left;
    Vec3f anchor;
    u8 pad3C[0x18];
    Vec3f anchor_vel;
    u8 pad60[0xF0 - 0x60];
    u16 leg_id;
    u16 padF2;
    u32 leg_corner;
    f32 wrap_time;
    Vec3f attach_pos;
    u8 cable_flags;
    u8 pad109;
    u8 laps;
    u8 pad10B;
    u16 aim_id;
    u16 pad10E;
    Vec3f aim_pos;
    u8 secondary_latch;
} SpeederVars_u1;
typedef struct {
    s32 model;
    Vec3f pos;
    u8 pad10[0x28 - 0x10];
    Vec3f vel;
    u8 pad34[0xB6 - 0x34];
    u16 obj_id;
    s32 player;
    u8 padBC[0x160 - 0xBC];
    f32 refire_timer;
    f32 refire_delay;
    u8 pad168[0x180 - 0x168];
    u16 status_flags;
    u8 pad182[0x1C8 - 0x182];
    s32 camera_mode;
    u8 pad1CC[0x2A0 - 0x1CC];
} CraftSlot_u1;
typedef struct {
    u16 buttons;
    u8 pad2[4];
} PadState;
typedef struct {
    f32 m[12];
} Mat3x4_u2;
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
} CraftSlot_u2;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftSlot_u2 craft;
} PlayerEntry;
typedef struct {
    u8 pad0[4];
    u16 mode;
} CamMode_u2;
typedef struct {
    s32 pad0;
    CamMode_u2 *cam;
    u8 pad8[0x13C];
} PlayerView_u2;
typedef struct {
    void *view;
    s32 pad4;
    void *draw_list;
} DrawArgs;
typedef struct {
    u16 source_id;
} HitMsg;
typedef struct {
    s32 pad0;
    s32 f4;
    u8 pad8[0x10];
    u8 f18;
} Msg9;
typedef struct { u8 pad[0x18]; s8 f18; u8 pad2[7]; } Msg20;
extern s32 ovl0_D_800fb230;
extern Vec3f ovl0_D_800fb244[];
extern f32 ovl0_D_800fb2a0;
extern u16 ovl0_D_800fda08[][18];
extern s32 ovl0_D_800fe60c;
extern u8 D_80121710;
extern PadState D_80121758[];
extern CraftSlot_u1 D_8012898c[];
extern u8 D_80092c8c;
extern s32 ovl0_D_800fb23c;
extern PlayerEntry D_80128988[];
extern u16 D_8012a130[];

extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern s32 weapon_fire_projectile(s32, u16, Mat3x4 *, void *, u16, f32, f32);
extern void sndAddEmitter(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern u8 FF_PlayEffect(Mat3x4 *, Vec3f *, CraftSlot *);
extern f64 fabs(f64);
extern s32 func_80003b60(void);
extern void func_80046230(s32, s32, u8);
extern void func_80049590(s32, f32);
extern void func_8004975c(s32, u16);
extern void func_8004aa7c(s32);
extern void func_8008db88(s32, s32, s32);
extern u8 ovl0_func_8009f20c(Vec3f *, u8 *, Vec3f *, f32, u8 *);
extern s32 ovl0_func_8009f560(void);
extern void ovl0_func_8009f570(Mat3x4 *, void *, u8 *);
extern void ovl0_func_8009f600(void);
extern void ovl0_func_8009f638(void);
extern u8 ovl0_func_8009f69c(void);
extern void ovl0_func_800a54d8(CraftSlot_u1 *, s32);
extern void ovl0_func_800a55dc(s32, u16);
extern void ovl0_func_800a5640(s32, u16);
extern void ovl0_func_800a572c(s32);
extern u16 Craft_FindAimTargetW(Vec3f *, Vec3f *, u16, f32, f32, f32);
extern u16 ovl0_func_800bd6c0(f32, f32 *, Vec3f *, u32 *);
extern u8 hud_target_update(s32, f32, Vec3f *, s32, s32, u16 *, u16);
extern void craft_contrail_update(s32, f32);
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
extern void craft_cfg_init_gian(s32 *, s32, u16);
extern void ovl0_func_8009c0b4(s32 *, f32);
extern void ovl0_func_8009f03c(void *);
extern void TowCable_Create(void);
extern void ovl0_func_8009f4f8(void);
extern void ovl0_func_8009f670(s32);
extern void Craft_PlaceAtStart(CraftSlot_u2 *, void *);
extern void ovl0_func_800a5098(CraftSlot_u2 *, void *);
extern void ovl0_func_800a5598(CraftSlot_u2 *);
extern void ovl0_func_800a57c0(CraftSlot_u2 *);
extern s32 ovl0_func_800b0b40(void);
extern void hud_target_reticle_update(s32, void *, void *);
extern void ovl0_func_800f0000(void);
extern u8 ovl0_func_800f0864(s32);
extern void ovl0_func_800f090c(void);
extern void Trails_Create(CraftSlot_u2 *, s32, void *);
extern void ovl0_func_800f2b00(s32);
extern void ovl0_func_800f2b68(s32);
extern s32 func_80061370(s32);

static __inline__ void speeder_aim_dir(SpeederVars *vars, Mat3x4 *shot) {
    if (vars->aim_id != 0xFFFF) {
        Vec3f dir;
        Vec3f axis;
        Quat rot;
        f32 ang;
        dir.x = vars->aim_pos.x - shot->pos.x;
        dir.y = vars->aim_pos.y - shot->pos.y;
        dir.z = vars->aim_pos.z - shot->pos.z;
        hal_VecNormalize(&dir);
        ang = math_acos_via_asin_complement(three_component_dot_product(&shot->fwd, &dir)) * 57.295776f;
        func_80013f98(&axis, &shot->fwd, &dir);
        drive_trig_pair_step(&rot, &axis, ang * 0.6f);
        dir = shot->fwd;
        func_8001721c(&rot, &dir, &shot->fwd);
        dir = shot->up;
        func_8001721c(&rot, &dir, &shot->up);
    }
}

void camera_slerp_look_at_leveled(SpeederVars *arg0, CraftSlot *arg1, f32 arg2) {
    extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4 *, Mat3x4 *, s32);
    extern PlayerView D_801298e8[];

    Mat3x4 shot;
    Mat3x4 mtx;
    Vec3f mid;

    if (D_801298e8[arg1->player].cam->mode == 3) {
        hob_inst_get_hardpoint(arg1->model, "ab", 0, &shot, &mtx, 0);
        FF_PlayEffect(&shot, &ovl0_D_800fb244[0], arg1);
        speeder_aim_dir(arg0, &shot);
        weapon_fire_projectile(0, arg1->obj_id, &shot, &ovl0_D_800fb230, 1, 12.5f, arg1->damage_scale);
        mid = shot.pos;
        hob_inst_get_hardpoint(arg1->model, "ab", 1, &shot, &mtx, 1);
        FF_PlayEffect(&shot, &ovl0_D_800fb244[1], arg1);
        speeder_aim_dir(arg0, &shot);
        weapon_fire_projectile(0, arg1->obj_id, &shot, &ovl0_D_800fb230, 1, 12.5f, arg1->damage_scale);
    } else {
        hob_inst_get_hardpoint(arg1->model, "ab", 0, &shot, &mtx, 0);
        weapon_fire_projectile(0, arg1->obj_id, &shot, &ovl0_D_800fb230, 1, 12.5f, arg1->damage_scale);
        mid = shot.pos;
        hob_inst_get_hardpoint(arg1->model, "ab", 1, &shot, &mtx, 1);
        weapon_fire_projectile(0, arg1->obj_id, &shot, &ovl0_D_800fb230, 1, 12.5f, arg1->damage_scale);
    }
    mid.x = (shot.pos.x + mid.x) * 0.5f;
    mid.y = (shot.pos.y + mid.y) * 0.5f;
    mid.z = (shot.pos.z + mid.z) * 0.5f;
    sndAddEmitter(NULL, &mid, &arg1->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
}

void ovl0_func_8009da94(SpeederVars_u1 *arg0, f32 arg1) {
    extern void actor_send_msg(u16, s32, TowMsg *);
    extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4 *, s32, s32);
    extern void ovl0_func_8009e6f8(Mat3x4 *, Vec3f *, f32);

    Mat3x4 hook;
    TowMsg msg;
    f32 dist;
    u16 target;
    CraftSlot_u1 *cv = &D_8012898c[arg0->player];

    if ((*(u16 *)((u32)D_8012898c + (u32)(cv->player * 0x2A0) + 0x180) & 1) != 0) {
        if (cv->refire_timer > 0.0f) {
            cv->refire_timer -= arg1;
        } else if ((D_80121758[arg0->player].buttons & ovl0_D_800fda08[arg0->player][13]) != 0) {
            cv->refire_timer += cv->refire_delay;
            camera_slerp_look_at_leveled(arg0, cv, cv->refire_delay);
        }
        hob_inst_get_hardpoint(cv->model, "scnd", 0, &hook, 0, 0);
        if (arg0->towing == 0 && ovl0_D_800fb2a0 <= 0.0f) {
            arg0->leg_id = ovl0_func_800bd6c0(2.5f, &dist, &arg0->anchor, &arg0->leg_corner);
            if (arg0->leg_id != 0xFFFF) {
                ovl0_func_800a5640(D_80121710 != 0xF ? 0x125 : 0x209, 9);
            } else {
                ovl0_func_800a572c(D_80121710 != 0xF ? 0x125 : 0x209);
            }
        }

        if ((D_80121758[arg0->player].buttons & ovl0_D_800fda08[arg0->player][14]) != 0) {
            if (arg0->secondary_latch == 0) {
                arg0->secondary_latch = 1;
                if (arg0->towing == 0 && ovl0_func_8009f69c() != 0) {
                    if (arg0->cables_left != 0) {
                        arg0->leg_id = ovl0_func_800bd6c0(2.5f, &dist, &arg0->anchor, &arg0->leg_corner);
                        if (arg0->leg_id != 0xFFFF && fabs((f64)(arg0->anchor.y - cv->pos.y)) <= 1.5) {
                            ovl0_func_8009f570(&hook, NULL, &arg0->cable_flags);
                            arg0->towing = 1;
                            arg0->slow = 1;
                            arg0->wrap_said = 0;
                            arg0->wrap_time = 0.0f;
                            arg0->laps = 0;
                            arg0->attach_pos = cv->pos;
                            sndAddEmitter(NULL, &arg0->anchor, &arg0->anchor_vel, 20.0f, 0.2f, 0, 0x69, 0x78, 0x3C);
                            ovl0_func_800a54d8(cv, 9);
                            func_8004975c(cv->player, arg0->leg_id);
                            msg.kind = 0xC;
                            actor_send_msg(arg0->leg_id, 9, &msg);
                            if (arg0->cables_left != 0xFF) {
                                arg0->cables_left--;
                            }
                        } else {
                            arg0->slow = 0;
                        }
                    }
                    func_8008db88(0x66, 0x5A, 0xFF);
                } else if (arg0->towing != 0) {
                    goto release;
                }
            }
        } else {
            arg0->secondary_latch = 0;
        }

        if (0) {
        release:
            if (arg0->slow != 0) {
                msg.kind = 0xD;
                actor_send_msg(arg0->leg_id, 9, &msg);
                ovl0_func_800a54d8(cv, 0xA);
            }
            ovl0_func_8009f600();
            arg0->towing = 0;
            arg0->slow = 0;
            func_80046230(cv->player, cv->camera_mode, 1);
            ovl0_D_800fe60c &= ~0x100;
        }
        if (arg0->towing != 0) {
            func_80049590(cv->player, arg1);
        }
        ovl0_func_8009e6f8(&hook, &arg0->anchor, arg1);
        if (arg0->slow != 0) {
            if (ovl0_func_8009f20c(&cv->pos, &arg0->cable_flags, &arg0->anchor, 3.2f, &arg0->laps) == 0 ||
                fabs((f64)(arg0->attach_pos.y - cv->pos.y)) > (f64)2.6f) {
                goto release;
            }
            if (arg0->laps >= 3) {
                arg0->wrap_time += arg1;
            }
            if (arg0->laps == 2 && arg0->wrap_said == 0) {
                arg0->wrap_said = 1;
                ovl0_func_800a55dc(D_80121710 != 0xF ? 0x12A : 0x20E, 9);
            }
            if (arg0->wrap_time > 0.5f) {
                msg.kind = 0xE;
                msg.obj_id = cv->obj_id;
                msg.serial = ovl0_func_8009f560();
                actor_send_msg(arg0->leg_id, 9, &msg);
                ovl0_func_8009f638();
                arg0->towing = 0;
                arg0->slow = 0;
                if ((func_80003b60() & 7) == 0) {
                    ovl0_func_800a55dc(D_80121710 != 0xF ? 0x128 : 0x20C, 9);
                } else {
                    ovl0_func_800a55dc(D_80121710 != 0xF ? 0x128 : 0x20C, 9);
                }
                ovl0_func_800a54d8(cv, 0xA);
                func_8004aa7c(cv->player);
                ovl0_D_800fe60c &= ~0x100;
            }
        }
    }
    hud_target_update(0, arg1, &cv->pos, cv->model, 0, &target, cv->obj_id);
    target = Craft_FindAimTargetW(&cv->pos, &arg0->aim_pos, arg0->aim_id, 10.0f, 0.987f, 12.5f);
    if (target != 0xFFFF) {
        arg0->aim_id = target;
    } else {
        arg0->aim_id = 0xFFFF;
    }
    craft_contrail_update(0, arg1);
}

s32 Speeder_Handler(GameObj *arg0, u16 arg1, void *arg2) {
    extern void hob_inst_get_hardpoint(void *, void *, s32, Mat3x4_u2 *, s32, s32);
    extern void ovl0_func_8009e6f8(Mat3x4_u2 *, s32 *, f32);
    extern s32 *ovl0_D_800fd2c0;
    extern PlayerView_u2 D_801298e8[];

    s32 *vars = arg0->vars;
    CraftSlot_u2 *cv;

    if (D_80092c8c != 0) {
        switch (arg1) {
            case 2:
                cv = &D_80128988[*vars].craft;
                ovl0_func_800a57c0(cv);
                heap_free(cv->shadow);
                hob_inst_destroy(cv->inst);
                ovl0_func_800f0000();
                ovl0_func_800f2b00(0);
                ovl0_func_8009f4f8();
                break;
            case 3: {
                Mat3x4_u2 mat;
                cv = &D_80128988[*vars].craft;
                hob_inst_get_hardpoint(cv->inst, "scnd", 0, &mat, 0, 0);
                ovl0_func_8009e6f8(&mat, vars + 0xC, *(f32 *)arg2);
                craft_contrail_update(0, *(f32 *)arg2);
                break;
            }
            case 4:
                cv = &D_80128988[*vars].craft;
                func_800511d4(cv->inst);
                ovl0_func_8009f03c(arg2);
                break;
            case 9:
                if (((Msg9 *)arg2)->f18 == 14) {
                    ovl0_func_8009f670(((Msg9 *)arg2)->f4);
                }
                break;
        }
    } else {
        if (arg1 != 2 && (ovl0_D_800fe60c & 4) != 0) {
            return 1;
        }
    switch (arg1) {
        case 1: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)arg2;

            vars = (s32 *)func_800020c0(0x120, 0);
            arg0->vars = vars;
            cv = &D_80128988[(s32)params[0]].craft;
            ovl0_D_800fd2c0 = vars;
            cv->inst = hob_inst_create("snowspeeder");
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
            craft_cfg_init_gian(vars, (s32)params[0], status);
            cv->secondary_type = ovl0_func_800f0864(0);
            TowCable_Create();
            Trails_Create(cv, 0, &ovl0_D_800fb23c);
            func_80035a54(D_8012a130[1], arg0);
            func_80035a54(D_8012a130[14], arg0);
            cv->shadow = shadow_mesh_alloc(0.125f, 0.125f, 4);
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
            craft_cfg_init_gian(vars, cv->player, 0x40);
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
            ovl0_func_8009f4f8();
            break;
        case 3:
            ovl0_func_8009c0b4(vars, *(f32 *)arg2);
            ovl0_func_8009da94(vars, *(f32 *)arg2);
            break;
        case 9:
            if (((Msg9 *)arg2)->f18 == 14) {
                ovl0_func_8009f670(((Msg9 *)arg2)->f4);
            }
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
                ovl0_func_8009f03c(da);
            }
            break;
        }
    }
    }
    return 1;
}

void ovl0_func_8009e608(void) {
    extern s32 actor_send_msg(u16, s32, Msg20 *);
    extern u8 *ovl0_D_800fd2c0;

    Msg20 sp10;

    if (func_80061370(0) == 4 && ovl0_D_800fd2c0[0x2C] != 0 && ovl0_D_800fd2c0[0x2D] != 0) {
        sp10.f18 = 0xD;
        actor_send_msg(*(u16 *)(ovl0_D_800fd2c0 + 0xF0), 9, &sp10);
    }
}
