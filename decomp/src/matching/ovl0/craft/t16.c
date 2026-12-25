/* Merged Pure-C TU: ovl0/fx/craft_configs_2 (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef struct {
    u8 pad00[0xB4];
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
    s16 gunIndex;
    u16 pad15A;
    s32 fireMode;
    f32 refireTimer;
    f32 refireDelay;
    f32 refireDelayMulti;
    f32 damageScale;
    f32 secondaryTimer;
    f32 secondaryDelay;
    s32 secondaryType;
    f32 secondaryCharge;
    s16 statusFlags;
    u16 pad182;
    u8 pad184[0x2A0 - 0x184];
} CraftVarsInit;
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
} CraftWeaponSlot;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftWeaponSlot craft;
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
} CraftHandlerSlot;
typedef struct {
    u16 pad0;
    u16 player_obj_id;
    CraftHandlerSlot craft;
} PlayerHandlerEntry;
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
} CraftLaserSlot;

extern s32 g_GameProgressFlags;
extern PadState g_PadStates[];
extern s32 g_t16_laser_params;
extern s32 g_t16_trail_params;
extern s32 g_LoopFlags;
extern PlayerView g_Viewports[];
extern u16 g_ObjListIds[];

extern void Craft_InitSpeed(void *);
extern s32 Ctrl_ButtonBitIndex(u16);
extern void Craft_Fly(CraftSlot *, f32);
extern void Camera_UpdateCraft(s32, f32, f32, void *, f32, f32);
extern u8 craft_contrail_get_prev_trigger(s32);
extern f32 craft_contrail_get_timer(s32);
extern void craft_contrail_set_trigger(s32, s32, f32);
extern void actor_send_msg(u16, s32, Msg58 *);
extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4 *, s32, s32);
extern u16 weapon_fire_projectile(s32, u16, Mat3x4 *, void *, u16, f32, f32);
extern u8 hud_target_update(s32, f32, void *, s32, u8, u16 *, u16);
extern void hud_target_fire(s32, u16, void *, s32, s32, u16, u16);
extern void craft_contrail_update(s32, f32);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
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
extern void Craft_PlaceAtStart(CraftHandlerSlot *, void *);
extern void Craft_OnHit(CraftHandlerSlot *, void *);
extern void Craft_StopForceEffects(CraftHandlerSlot *);
extern void Craft_FreeAttached(CraftHandlerSlot *);
extern s32 EngineSound_Handler(void);
extern void hud_target_reticle_update(s32, void *, void *);
extern void hud_target_emitter_cleanup(void);
extern u8 hud_target_craft_state(s32);
extern void hud_target_entry_reset(void);
extern void Trails_Create(CraftHandlerSlot *, s32, void *);
extern void craft_contrail_free(s32);
extern void craft_contrail_reset(s32);

static const char s_ro_glwa[] = "glwa";
static const char s_ro_trl[] = "trl";

void T16_Init(CtrlVars *arg0, s32 arg1, s16 arg2) {
    extern Bind24 g_CtrlBindings[];
    extern s32 g_CtrlHeldTime[][16];
    extern CraftVarsInit g_PlayerCraftVars[];

    f32 health;
    CraftVarsInit *cv;

    cv = &g_PlayerCraftVars[arg1];
    cv->statusFlags = arg2;
    arg0->craft_idx = arg1;
    cv->craftType = 7;
    Craft_InitSpeed(cv);
    health = 80.0f;
    if (g_GameProgressFlags & 0x40) {
        health = 40.0f;
    }
    cv->health = health;
    cv->maxHealth = health;
    cv->speed = 3.0f;
    cv->targetSpeed = 3.0f;
    arg0->speed_scale = 1.0f;
    cv->accelStep = 0.2f;
    cv->decelStep = 0.1f;
    cv->turnScale = 1.8f;
    cv->bankTurnGain = 2.0f;
    cv->ceilingHeight = 15.0f;
    cv->hoverHeight = 10.0f;
    cv->rollImpulse = 0.0f;
    cv->pitchImpulse = 0.0f;
    cv->rollGain = -30.0f;
    cv->pitchGain = -35.0f;
    cv->yawGain = 30.0f;
    cv->bankLimit = 60.0f;
    cv->pitchLimit = 180.0f;
    cv->pitchRecoverRate = 0.75f;
    cv->levelRate = 2.0f;
    cv->hitRollKick = 20.0f;
    cv->rollImpulseDecay = 10.0f;
    cv->rollImpulseLimit = 60.0f;
    cv->hitPitchKick = 10.0f;
    cv->pitchImpulseDecay = 5.0f;
    cv->turnDamping = 0.0f;
    cv->deadzoneX = 0.1f;
    cv->deadzoneY = 0.1f;
    cv->yawRate = 0.0f;
    cv->pitchRate = 0.0f;
    cv->rollRate = 0.0f;
    cv->gunIndex = 0;
    cv->pitchImpulseLimit = 40.0f;
    cv->refireTimer = 0.0f;
    cv->refireDelay = 0.3f;
    cv->refireDelayMulti = 0.5f;
    cv->secondaryTimer = 0.0f;
    cv->secondaryDelay = 0.3f;
    g_CtrlHeldTime[arg0->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[arg0->craft_idx].f18)] = 0;
}

void T16_Control(CtrlVars *arg0, f32 arg1) {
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
            target -= 0.3f;
            cam_dist -= 0.375f;
        }
        if (target < 1.875f * arg0->speed_scale) {
            target = 1.875f * arg0->speed_scale;
        }
        target += g_CtrlHeldTime[arg0->craft_idx][Ctrl_ButtonBitIndex(g_CtrlBindings[arg0->craft_idx][12])] * 0.6f;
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
    Craft_Fly(cv, arg1);
    zoom = (cv->speed - 1.875f * arg0->speed_scale) / (4.125f * arg0->speed_scale) + 1.0f;
    cam_dist = 0.375f;
    Camera_UpdateCraft(arg0->craft_idx, cam_dist, cam_dist, g_PlayerCraftVars[arg0->craft_idx].orient, zoom, arg1);
}

static __inline__ void fire_gun(s32 *arg0, s32 gun) {
    extern PlayerEntry g_Players[];

    Mat3x4 mat;
    Msg58 msg;
    CraftWeaponSlot *c = &g_Players[*arg0].craft;
    u16 id;

    hob_inst_get_hardpoint(c->model, "a_b", gun & 1, &mat, 0, 0);
    id = weapon_fire_projectile(0, c->obj_id, &mat, &g_t16_laser_params, 1, 12.5f, c->damage_scale);
    msg.f0 = 1;
    msg.f18 = 0.7f;
    actor_send_msg(id, 10, &msg);
    sndAddEmitter(NULL, &mat, c->vel, 20.0f, 0.2f, 0, 0x30, 0x64, 0x32);
}

void T16_Update(s32 *arg0, f32 arg1) {
    extern u16 g_CtrlBindings[][18];
    extern PlayerEntry g_Players[];

    u16 target;
    CraftWeaponSlot *cv = &g_Players[*arg0].craft;

    if ((g_Players[cv->player].craft.status_flags & 1) != 0) {
        if (cv->refire_timer > 0.0f) {
            cv->refire_timer -= arg1;
        } else if ((g_PadStates[*arg0].buttons & g_CtrlBindings[*arg0][13]) != 0) {
            cv->refire_timer += cv->refire_delay;
            fire_gun(arg0, cv->gun_idx);
            cv->gun_idx ^= 1;
        }
        if (hud_target_update(0, arg1, cv->body, cv->model, g_PadStates[*arg0].buttons & g_CtrlBindings[*arg0][14], &target, cv->obj_id) != 0) {
            hud_target_fire(0, cv->obj_id, cv->body, cv->model, cv->secondary_type, cv->gun_idx, target);
        }
        if ((g_PadStates[*arg0].buttons & g_CtrlBindings[*arg0][15]) != 0) {
            cv->gun_idx = 0;
            cv->fire_mode = (cv->fire_mode + 1) & 3;
        }
    }
    craft_contrail_update(0, arg1);
}

s32 T16_Handler(GameObj *arg0, u16 arg1, void *arg2) {
    extern PlayerHandlerEntry g_Players[];

    s32 *vars = arg0->vars;
    CraftHandlerSlot *cv;

    if (arg1 != 2 && (g_LoopFlags & 4) != 0) {
        return 1;
    }
    switch (arg1) {
        case MSG_CREATE: {
            u16 sound_params[2];
            u16 status;
            f32 *params = (f32 *)arg2;

            vars = (s32 *)heap_alloc(8, 0);
            arg0->vars = vars;
            cv = &g_Players[(s32)params[0]].craft;
            cv->inst = hob_inst_create("t16");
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
            T16_Init(vars, (s32)params[0], status);
            cv->secondary_type = hud_target_craft_state(0);
            Trails_Create(cv, 0, &g_t16_trail_params);
            actor_list_add(g_ObjListIds[1], arg0);
            actor_list_add(g_ObjListIds[14], arg0);
            cv->shadow = shadow_mesh_alloc(0.25f, 0.25f, 6);
            sound_params[0] = arg0->id;
            sound_params[1] = cv->craft_type;
            actor_create(EngineSound_Handler, sound_params, 1, 100);
            actor_create(Glow_Handler, &arg0->id, 1, 100);
            break;
        }
        case MSG_RESET:
            cv = &g_Players[*vars].craft;
            cv->invuln_timer = 2.0f;
            cv->status_flags = (cv->status_flags & ~0x20) | 0x40;
            Craft_PlaceAtStart(cv, cv->body);
            T16_Init(vars, cv->player, 0x40);
            hud_target_entry_reset();
            craft_contrail_reset(0);
            break;
        case MSG_DESTROY:
            cv = &g_Players[*vars].craft;
            Craft_StopForceEffects(cv);
            Craft_FreeAttached(cv);
            heap_free(cv->shadow);
            hob_inst_destroy(cv->inst);
            hud_target_emitter_cleanup();
            craft_contrail_free(0);
            break;
        case MSG_UPDATE:
            T16_Control(vars, *(f32 *)arg2);
            T16_Update(vars, *(f32 *)arg2);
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

void T16_FireLasers(s32 *arg0, s32 arg1) {
    extern CraftLaserSlot g_PlayerCraftVars[];

    Mat3x4 mat;
    Msg58 msg;
    CraftLaserSlot *c = &g_PlayerCraftVars[*arg0];
    u16 id;

    hob_inst_get_hardpoint(c->model, "a_b", arg1 & 1, &mat, 0, 0);
    id = weapon_fire_projectile(0, c->obj_id, &mat, &g_t16_laser_params, 1, 12.5f, c->speed);
    msg.f0 = 1;
    msg.f18 = 0.7f;
    actor_send_msg(id, 10, &msg);
    sndAddEmitter(NULL, &mat, c->vel, 20.0f, 0.2f, 0, 0x30, 0x64, 0x32);
}
