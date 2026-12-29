/* Merged Pure-C TU: ovl0/objects/wingmen (16 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum WingmanKind {
    WINGMAN_X       = 0,
    WINGMAN_Y       = 1,
    WINGMAN_A       = 2,
    WINGMAN_V       = 3,
    WINGMAN_SPEEDER = 4,
    WINGMAN_FALCON  = 5,
    WINGMAN_TIE     = 6,
    WINGMAN_T16     = 7
} WingmanKind;

typedef enum WingmanState {
    WINGMAN_NEW     = 0,
    WINGMAN_FLYING  = 1,
    WINGMAN_FALLING = 2,
    WINGMAN_SLIDING = 3,
    WINGMAN_DOWN    = 4
} WingmanState;

typedef enum WingmanWeapon {
    WINGWPN_LASER          = 0,
    WINGWPN_ION            = 1,
    WINGWPN_MISSILE        = 2,
    WINGWPN_HOMING_MISSILE = 3,
    WINGWPN_BOMB           = 4,
    WINGWPN_TORPEDO        = 5
} WingmanWeapon;

typedef enum WingmanSpeechLine {
    WINGSAY_CHATTER    = 0,
    WINGSAY_OPENING    = 2,
    WINGSAY_SHOT_DOWN  = 3,
    WINGSAY_CRASHED    = 4,
    WINGSAY_PLAYER_HIT = 5
} WingmanSpeechLine;

typedef enum WingmanPilotVoice {
    WINGPILOT_VOICE_0 = 0,
    WINGPILOT_VOICE_1 = 1,
    WINGPILOT_VOICE_2 = 2,
    WINGPILOT_VOICE_3 = 3,
    WINGPILOT_VOICE_4 = 4,
    WINGPILOT_VOICE_5 = 5,
    WINGPILOT_VOICE_6 = 6
} WingmanPilotVoice;

typedef enum WingmanBarrel {
    WINGBARREL_A0 = 0,
    WINGBARREL_A1 = 1,
    WINGBARREL_B0 = 2,
    WINGBARREL_B1 = 3
} WingmanBarrel;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    u8 pad0[0xE0];
    f32 aimTurn;
} Cfg;
typedef struct {
    Vec3f pos;
    u8 padC[0x24 - 0xC];
    Vec3f vel;
    u8 pad30[0x34 - 0x30];
    F5_PTR_CELL(Cfg) cfg;
    F5_PTR_CELL(void) ai;
    u8 pad3C[0x5D - 0x3C];
    u8 kind;
} ObjData;
typedef struct {
    s16 kind;
    s16 targetId;
    s32 steerInterval;
    f32 maxActiveTime;
    f32 maxSpeed;
    f32 turnRate;
    u8 mode;
    u8 pad15[0x20 - 0x15];
} Msg28;
typedef struct {
    f32 m[3];
} Vec3Item;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    s32 model;
    u8 pad34[0x53 - 0x34];
    u8 weapon;
    u8 pad54[0x5E - 0x54];
    u8 barrel;
} AiObj;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(AiObj) obj;
} AiWrap;
typedef struct {
    f32 m[9];
    f32 vx;
    f32 vy;
    f32 vz;
} Mat3x4Pos;
typedef struct {
    u8 pad0[0x24];
    f32 vx;
    f32 vy;
    f32 vz;
    s32 model;
    s32 pad34;
    F5_PTR_CELL(void) ai;
    u8 pad3C[0x53 - 0x3C];
    u8 weapon;
    u8 pad54[0x5E - 0x54];
    u8 barrel;
} WingmanAimObj;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(WingmanAimObj) obj;
} WingmanAimWrap;
typedef struct {
    u8 pad0[0x90];
    u32 type;
} SpeechCfg;
typedef struct {
    f32 t0;
    f32 t1;
    u8 pad8[4];
    u8 flag0;
    u8 padD[3];
    f32 t2;
    u8 flag1;
    u8 pad15[3];
    f32 t3;
    u8 flag2;
} SpeechState;
typedef struct {
    u8 pad0[0x34];
    F5_PTR_CELL(SpeechCfg) cfg;
    F5_PTR_CELL(void) ai;
    u8 pad3C[0x68 - 0x3C];
    SpeechState sp;
} PilotObj;
typedef struct {
    u8 pad0[0x10];
    Vec3f vel;
    u8 pad1C[0x38 - 0x1C];
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    u8 pad44[8];
    f32 life;
    u8 pad50[4];
    f32 drag;
    f32 alphaScale;
    u8 pad5C[8];
    s32 frames;
    s32 colors;
    s8 numFrames;
    s8 numColors;
    u8 pad6E[2];
    s16 sizeStart;
    s16 sizeEnd;
    s16 maxParticles;
    u8 pad76[2];
    u32 meshFlags;
    u16 flags;
    u8 pad7E[2];
} ParticleCfg;
typedef struct {
    u8 pad0[0x198];
    u16 id;
} WingmanAiRec;
typedef struct {
    u8 pad0[0x38];
    F5_PTR_CELL(WingmanAiRec) ai;
} WingmanObj;
typedef struct {
    f32 q[4];
} Quat;
typedef struct {
    Vec3f pos;
    Vec3f normal;
    u8 pad18[0x28 - 0x18];
} GroundInfo;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    s32 model;
    F5_PTR_CELL(void) actor;
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(void) shadow;
    s32 radius;
    f32 scale;
    u8 pad48[8];
    u16 engine_obj;
    u16 pad52;
    f32 timer;
    f32 height_off;
    u8 state;
    u8 pad5D[3];
    f32 snd_timer;
    f32 ground_y;
} CrashObj;
typedef struct {
    u8 pad0[0x34];
    f32 radius_inv_base;
    u8 pad38[0xC];
    f32 bound_radius;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    u8 pad4[0x24];
    Mat3x4 mat;
} ModelInst;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    u8 zones[0x2C];
    s32 reqFlag;
    s32 reqCounter;
    s32 reqCounterMin;
    s32 health;
    s32 destroyedCounter;
    s32 destroyedCounterDelta;
    s32 destroyedFlag;
    s32 destroyedFlagState;
    s32 destroyedExtra0;
    s32 destroyedExtra1;
    s32 removeWhenFar;
    u32 model_type;
    s32 pilot;
    s32 path_off;
    f32 splineSpeed;
    f32 turbulence;
    f32 liftDist;
    f32 liftRoll;
    f32 pathStart;
    s32 team;
    s32 inRadar;
    s32 wingsOpen;
    s32 targetMode;
    s32 targetMode2;
    f32 cone;
    f32 range;
    f32 playerCone;
    f32 playerRange;
    f32 gunPeriod;
    f32 gunPause;
    f32 gunShots;
    f32 gunVariance;
    f32 aimTurn;
} WingmanCfg;
typedef struct {
    u16 obj_id;
    u16 src_id;
    u16 pad4;
    u16 dmg;
} HitArg;
typedef struct {
    union {
        s32 i;
        f32 f;
        u8 b[4];
    } u;
    f32 param1;
    u8 waitCounter;
    u8 waitFlag;
    u8 waitFlagValue;
    u8 padB[0x18 - 0xB];
    u8 kind;
} CmdArg;
typedef struct {
    F5_PTR_CELL(void) view;
    s32 flags;
    F5_PTR_CELL(void) drawList;
} DrawArg;
typedef struct {
    u16 id;
    s16 kind;
} IconInit;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    F5_PTR_CELL(ModelInst) model;
    F5_PTR_CELL(WingmanCfg) cfg;
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(void) shadow;
    f32 bound_r;
    f32 scale;
    u16 g0;
    u16 g1;
    u16 g2;
    u16 g3;
    u16 icon_id;
    u8 timer;
    u8 weapon;
    u8 pad54[4];
    f32 heightOff;
    u8 state;
    u8 kind;
    u8 barrel;
    u8 gun_flags;
    f32 crashTimer;
    f32 groundY;
    u8 speech[0x1C];
    u8 introSaid;
    u8 pad85[0x13];
    F5_PTR_CELL(u8) wing1;
    F5_PTR_CELL(u8) wing2;
    s32 snd_handle;
    u8 padA4[0x40];
    f32 wingAngle;
    f32 wingPhase;
    f32 sfoil_dir;
    u8 snd_active;
    u8 snd_volume;
    u16 padF2;
    u8 hit_flag;
} WingmanData;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(WingmanData) data;
    F5_PTR_CELL(WingmanData) pos_ptr;
    F5_PTR_CELL(ModelInst) model_ptr;
    u8 pad10[6];
    u16 id;
} ObjHandle;
extern s32 g_Difficulty;
extern f32 k_wingGunRanges[];
extern Vec3Item kWingSpread[];
extern s32 g_LoopMode;
extern f32 g_MissionTime;
extern s32 particle_colors;
extern s32 g_ParticleSprites;
extern s32 g_HeightCache;
extern s32 g_GameCounters[];
extern u8 g_ScriptFlags[];
extern u16 g_ObjListIds[];
extern u16 g_ObjListMisc;
extern u16 g_ObjListRadarWingmen;
extern void mem_fill_byte_fast(void *, s32, s32);
extern void * hob_inst_find_node_by_name(void *, void *, void *);
extern s32 Ai_InitHealth(void *, void *, void *);
extern void ai_target_cone_init(void *, f32, f32, f32, f32);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern void ai_turn_toward_lead_target(void *, void *, f32, f32);
extern u8 ai_check_line_of_fire(void *, void *, void *, f32 *);
extern u16 ai_fire_projectile(void *, s32, void *, void *, u8, f32, f32);
extern s16 ai_get_target_id(void *);
extern s32 actor_send_msg(u16, u32, void *);
extern void ai_set_weapon_sub_delay(void *, f32, s32);
extern f64 fabs(f64);
extern s32 Rand_Next(void);
extern void Speech_Queue(s32, s32, f32, s32);
extern f32 ai_get_hp_percent(void *);
extern void particle_emitter_cfg_init(ParticleCfg *, WingmanObj *, s32);
extern u16 particle_emitter_create(ParticleCfg *);
extern void Particle_AttachEmitter(u16, u16, Vec3f *, f32);
extern void heap_free(void *);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void quat_from_cardinal_axis_angle(Quat *, u8, f32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern void hal_QuatMul(Quat *, Quat *, Quat *);
extern f32 vec3_length(Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void actor_destroy(u16);
extern void basis_orthonormalize(CrashObj *);
extern f32 World_GetHeight(f32, f32, s32 *, GroundInfo *);
extern void Ai_SaveState(void *, void *);
extern u8 Ai_FindTargetNear(void *, f32, s32);
extern void hal_MtxSetRotZ(void *, f32);
extern f32 __cosf(f32);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat3x4 *, f32);
extern void rot_matrix_angle_neg_call(Mat3x4 *, f32);
extern void rot_matrix_angle_fill(Mat3x4 *, f32);
extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);
extern u16 actor_list_add(u16, ObjHandle *);
extern void actor_list_remove(u16, ObjHandle *);
extern s16 actor_create(void *, void *, s32, s32);
extern Vec3f *Obj_GetFrame(u16);
extern void *Actor_Find(u8 *);
extern s32 level_obj_in_despawn_range(WingmanData *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void pose_set_euler(WingmanData *, f32, f32, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void * shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, void *, void *);
extern u16 Player_GetObjId(s32);
extern void weapon_hit_fx_spawn(void *);
extern s32 _sndRemoveEmitter(void *);
extern s32 L3d_CheckZone(void *, f32, void *);
extern s32 EngineSound_Handler(void *, u16, void *);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(void *);
extern s32 Ai_ForwardHit(void *, void *);
extern s32 ai_acquire_target(void *, s32, s32, f32);
extern u8 ai_is_target_in_alt_cone(void *);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern s32 ai_get_hp(void *);
extern s32 ai_sub_hp(void *, s32);
extern void actor_entry_mark_dead(ObjHandle *);
extern void ai_update_weapon(void *, f32, f32, s32);
extern void Ai_CountMode1(ObjHandle *);
extern s32 ai_path_attach_ex(void *, void *, f32, f32, f32, f32, f32);
extern s32 ai_path_set_turbulence(void *, f32, f32, f32);
extern void AiMove_Update(void *, f32);
extern s32 ai_path_set_trail_params(void *, f32, u8, u8, u8, s32);
extern void ai_path_apply_impulse(void *, void *);
extern void Ai_SetMode(void *, s32);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern u8 sndCheckEmitter(s32 *);
s32 Wingman_GunCallback_A(AiWrap *wrap);
s32 Wingman_AimGun(WingmanAimWrap *wrap, s32 subShot);
s32 Wingman_GunCallback_B(AiWrap *wrap);
s32 Wingman_GunCallback_C(AiWrap *wrap);
s32 Wingman_GunCallback_D(AiWrap *wrap);
s32 Wingman_GunCallback_E(AiWrap *wrap);
s32 Wingman_ReturnTrue(void);
s32 Wingman_GunCallback_F(AiWrap *wrap);

void Wingman_OnAiReset(ObjHandle *obj) {
    WingmanData *data;
    WingmanCfg *cfg;
    WingmanCfg *diffCfg;

    data = F5_PTR_GET(obj->data, WingmanData);
    cfg = F5_PTR_GET(data->cfg, WingmanCfg);
    mem_fill_byte_fast(data->speech, 0, 0x30);
    if (Ai_InitHealth(F5_PTR_GET(data->ai, void), &cfg->health, cfg) > 0) {
        diffCfg = F5_PTR(WingmanCfg, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(cfg));
        ai_target_cone_init(F5_PTR_GET(data->ai, void), diffCfg->cone, diffCfg->range, diffCfg->playerCone, diffCfg->playerRange);
        Ai_SetMode(F5_PTR_GET(data->ai, void), cfg->team);
        data->state = 0;
    } else {
        data->state = 4;
        data->introSaid = 1;
    }
    data->weapon = 0;
    data->hit_flag = 0;
    if (cfg->model_type == 0) {
        if (cfg->wingsOpen == 0) {
            data->wingAngle = 0.0f;
            data->wingPhase = 0.0f;
        } else {
            data->wingAngle = 10.0f;
            data->wingPhase = 1.0f;
        }
        data->sfoil_dir = 0.0f;
        F5_PTR_SET(data->wing1, u8, hob_inst_find_node_by_name(F5_PTR_GET(data->model, ModelInst), "wngrot_a", 0));
        F5_PTR_SET(data->wing2, u8, hob_inst_find_node_by_name(F5_PTR_GET(data->model, ModelInst), "wngrot_b", 0));
        data->snd_active = 0;
    }
}

void Wingman_SetupGun(WingmanData *data) {
    void *fn;
    WingmanCfg *cfg;

    cfg = F5_PTR_GET(data->cfg, WingmanCfg);
    data->barrel = 0;
    data->gun_flags = 0;
    switch (data->kind) {
    case WINGMAN_X: fn = &Wingman_GunCallback_A; break;
    case WINGMAN_Y: fn = &Wingman_AimGun; break;
    case WINGMAN_A: fn = &Wingman_GunCallback_B; break;
    case WINGMAN_V: fn = &Wingman_GunCallback_C; break;
    case WINGMAN_SPEEDER: fn = &Wingman_GunCallback_D; break;
    case WINGMAN_FALCON: fn = &Wingman_GunCallback_E; break;
    case WINGMAN_TIE: fn = &Wingman_ReturnTrue; break;
    case WINGMAN_T16: fn = &Wingman_GunCallback_F; break;
    default: return;
    }
    ai_set_weapon_slot(F5_PTR_GET(data->ai, void), cfg->gunPeriod, cfg->gunPause, cfg->gunShots, cfg->gunVariance, fn, 0, k_wingGunRanges[data->kind], 15.0f, 0.0f);
}

u8 Wingman_PlaySfx_46_47(ObjData *data, void *muzzleMtx, f32 unused, u32 weaponType) {
    Msg28 msg;
    f32 fireDist;
    s32 ret = 0;
    f32 aimTurn = *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(data->cfg, Cfg)) + 0xE0);

    if (aimTurn != 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(data->ai, void), muzzleMtx, k_wingGunRanges[data->kind], aimTurn);
    }
    if (ai_check_line_of_fire(F5_PTR_GET(data->ai, void), muzzleMtx, NULL, &fireDist) == 1) {
        ret = 1;
        switch (weaponType) {
            case WINGWPN_LASER:
            case WINGWPN_ION:
            default:
                ai_fire_projectile(F5_PTR_GET(data->ai, void), weaponType == 1 ? 0xC : 0, muzzleMtx, &kWingSpread[data->kind], 1, k_wingGunRanges[data->kind], fireDist);
                break;
            case WINGWPN_MISSILE:
                ai_fire_projectile(F5_PTR_GET(data->ai, void), 0xA, muzzleMtx, NULL, 0, 6.0f, fireDist);
                sndAddEmitter(NULL, &data->pos, &data->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
                break;
            case WINGWPN_HOMING_MISSILE:
                {
                    u16 id;
                    msg.kind = 0;
                    msg.targetId = ai_get_target_id(F5_PTR_GET(data->ai, void));
                    msg.steerInterval = 0;
                    msg.maxActiveTime = 10.0f;
                    msg.maxSpeed = 6.0f;
                    msg.turnRate = -1.0f;
                    msg.mode = 0;
                    id = ai_fire_projectile(F5_PTR_GET(data->ai, void), 0xA, muzzleMtx, NULL, 1, 6.0f, 0.0f);
                    if (id != 0xFFFF) {
                        actor_send_msg(id, 0xA, &msg);
                    }
                    sndAddEmitter(NULL, &data->pos, &data->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
                }
                break;
            case WINGWPN_BOMB:
                ai_fire_projectile(F5_PTR_GET(data->ai, void), 8, muzzleMtx, NULL, 0, 0.0f, 0.0f);
                sndAddEmitter(NULL, &data->pos, &data->vel, 18.0f, 0.2f, 0, 0x46, 0x78, 0);
                break;
            case WINGWPN_TORPEDO:
                ai_fire_projectile(F5_PTR_GET(data->ai, void), 0xD, muzzleMtx, NULL, 1, 6.0f, fireDist);
                sndAddEmitter(NULL, &data->pos, &data->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
                break;
        }
    }
    return ret;
}

s32 Wingman_GunCallback_A(AiWrap *wrap) {
    Mat3x4 mat;
    AiObj *obj = F5_PTR_GET(wrap->obj, AiObj);
    const char *node = NULL;
    s32 idx = 0;

    {
        s32 t = obj->weapon;
        if (t < 4) {
            if (t >= 2) goto fire_secondary;
        } else if (t == 5) {
            goto fire_secondary;
        }
    }
    switch (obj->barrel) {
        case WINGBARREL_A0:
            node = "a";
            idx = 0;
            break;
        case WINGBARREL_A1:
            node = "a";
            idx = 1;
            break;
        case WINGBARREL_B0:
            node = "b";
            idx = 0;
            break;
        case WINGBARREL_B1:
            node = "b";
            idx = 1;
            break;
    }
    obj->barrel = (obj->barrel + 1) & 3;
    hob_inst_get_hardpoint(F5_PTR(void, obj->model), node, idx, &mat, 0, 0);
    if (Wingman_PlaySfx_46_47(obj, &mat, 0.0f, obj->weapon) == 1) {
        if (obj->weapon == 1) {
            sndAddEmitter(NULL, obj, obj->vel, 20.0f, 0.2f, 0, 0x33, 0x78, 0x3C);
        } else {
            sndAddEmitter(NULL, obj, obj->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
        }
    }
    goto gun_done;
fire_secondary:
    obj->barrel = (obj->barrel & 1) ^ 1;
    hob_inst_get_hardpoint(F5_PTR(void, obj->model), "scnd", obj->barrel, &mat, 0, 0);
    Wingman_PlaySfx_46_47(obj, &mat, 0.0f, obj->weapon);
gun_done:
    return 0;
}

s32 Wingman_AimGun(WingmanAimWrap *wrap, s32 subShot) {
    Mat3x4Pos mat;
    u8 type;
    WingmanAimObj *obj;
    const char *node = NULL;
    s32 idx = 0;

    obj = F5_PTR_GET(wrap->obj, WingmanAimObj);
    type = obj->weapon;
    switch (type) {
        case WINGWPN_LASER:
        default:
            switch (obj->barrel) {
                case WINGBARREL_A0:
                    node = "a";
                    break;
                case WINGBARREL_A1:
                    node = "a";
                    idx = 1;
                    break;
            }
            obj->barrel ^= 1;
            hob_inst_get_hardpoint(F5_PTR(void, obj->model), node, idx, &mat, 0, 0);
            do { type = Wingman_PlaySfx_46_47(obj, &mat, 0.0f, obj->weapon); } while (0);
            if (subShot == 0) {
                ai_set_weapon_sub_delay(F5_PTR_GET(obj->ai, void), 1.0f / 30.0f, 0);
            }
            if (type == 1) {
                sndAddEmitter(NULL, obj, &obj->vx, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
            }
            break;
        case WINGWPN_ION:
            if (obj->barrel == 0) {
                node = "scnd";
            }
            hob_inst_get_hardpoint(F5_PTR(void, obj->model), node, 0, &mat, 0, 0);
            if (Wingman_PlaySfx_46_47(obj, &mat, 0.0f, obj->weapon) == type) {
                sndAddEmitter(NULL, obj, &obj->vx, 20.0f, 0.2f, 0, 0x33, 0x78, 0x3C);
            }
            break;
        case WINGWPN_BOMB:
            hob_inst_get_hardpoint(F5_PTR(void, obj->model), "zb", 0, &mat, 0, 0);
            mat.vx = obj->vx;
            mat.vy = obj->vy + 4.0f;
            mat.vz = obj->vz;
            Wingman_PlaySfx_46_47(obj, &mat, 0.0f, obj->weapon);
            break;
    }
    return 0;
}

static const char s_ro_a_b[] = "a_b";
static const char s_ro_ab[] = "ab";
static const char s_ro_c_d[] = "c_d";

void Wingman_PlaySpeech(PilotObj *pilot, f32 dt, s32 lineType) {
    SpeechState *sp;
    s32 snd1;
    s32 snd2;
    f32 delay;

    if (g_LoopMode != 0) {
        return;
    }
    snd1 = -1;
    if (F5_PTR_GET(pilot->cfg, SpeechCfg)->type == 7) {
        return;
    }
    delay = 0.0f;
    sp = &pilot->sp;
    switch (lineType) {
    case WINGSAY_CHATTER:
        snd2 = -1;
        switch (F5_PTR_GET(pilot->cfg, SpeechCfg)->type) {
        case WINGPILOT_VOICE_0:
            if (sp->t0 == 0.0f) {
                snd1 = 0x1E4;
                sp->t0 = g_MissionTime;
                sp->t1 = 30.0f;
            } else if (g_MissionTime - sp->t0 >= sp->t1) {
                snd1 = 0x221;
                sp->t0 = g_MissionTime;
                sp->t1 = 1000000.0f;
            }
            if (sp->flag0 == 0 && ai_get_hp_percent(F5_PTR_GET(pilot->ai, void)) <= 50.0f) {
                sp->flag0 = 1;
                snd2 = 0x1EE;
            }
            break;
        case WINGPILOT_VOICE_1:
            if (sp->t0 == 0.0f) {
                snd1 = 0x26;
                sp->t0 = g_MissionTime;
                sp->t1 = 30.0f;
            } else if (g_MissionTime - sp->t0 >= sp->t1) {
                snd1 = 0x23;
                sp->t0 = g_MissionTime;
                sp->t1 = 1000000.0f;
            }
            if (sp->flag0 == 0 && ai_get_hp_percent(F5_PTR_GET(pilot->ai, void)) <= 50.0f) {
                sp->flag0 = 1;
                snd2 = 0x29;
            }
            break;
        case WINGPILOT_VOICE_2:
            if (sp->t0 == 0.0f) {
                snd1 = 0x257;
                sp->t0 = g_MissionTime;
                sp->t1 = 30.0f;
            } else if (g_MissionTime - sp->t0 >= sp->t1) {
                snd1 = 0x254;
                sp->t0 = g_MissionTime;
                sp->t1 = 1000000.0f;
            }
            if (sp->flag0 == 0 && ai_get_hp_percent(F5_PTR_GET(pilot->ai, void)) <= 50.0f) {
                sp->flag0 = 1;
                snd2 = 0x25A;
            }
            break;
        case WINGPILOT_VOICE_3:
            if (sp->t0 == 0.0f) {
                snd1 = 0x96;
                sp->t0 = g_MissionTime;
                sp->t1 = 30.0f;
            } else if (g_MissionTime - sp->t0 >= sp->t1) {
                snd1 = 0x93;
                sp->t0 = g_MissionTime;
                sp->t1 = 1000000.0f;
            }
            if (sp->flag0 == 0 && ai_get_hp_percent(F5_PTR_GET(pilot->ai, void)) <= 50.0f) {
                sp->flag0 = 1;
                snd2 = 0x99;
            }
            break;
        case WINGPILOT_VOICE_4:
            if (sp->t0 == 0.0f) {
                snd1 = 0xBC;
                sp->t0 = g_MissionTime;
                sp->t1 = 30.0f;
            } else if (g_MissionTime - sp->t0 >= sp->t1) {
                snd1 = 0xB5;
                sp->t0 = g_MissionTime;
                sp->t1 = 1000000.0f;
            }
            if (sp->flag0 == 0 && ai_get_hp_percent(F5_PTR_GET(pilot->ai, void)) <= 50.0f) {
                sp->flag0 = 1;
                snd2 = 0xCB;
            }
            break;
        case WINGPILOT_VOICE_6:
            if (sp->t0 == 0.0f) {
                snd1 = 0x3B;
                sp->t0 = g_MissionTime;
                sp->t1 = 30.0f;
            } else if (g_MissionTime - sp->t0 >= sp->t1) {
                snd1 = 0x3E;
                sp->t0 = g_MissionTime;
                sp->t1 = 1000000.0f;
            }
            if (sp->flag0 == 0 && ai_get_hp_percent(F5_PTR_GET(pilot->ai, void)) <= 50.0f) {
                sp->flag0 = 1;
                snd2 = 0x41;
            }
            break;
        case WINGPILOT_VOICE_5:
            if (sp->t0 == 0.0f) {
                snd1 = 0x1AF;
                sp->t0 = g_MissionTime;
                sp->t1 = 30.0f;
            } else if (g_MissionTime - sp->t0 >= sp->t1) {
                snd1 = 0x1AC;
                sp->t0 = g_MissionTime;
                sp->t1 = 1000000.0f;
            }
            if (sp->flag0 == 0 && ai_get_hp_percent(F5_PTR_GET(pilot->ai, void)) <= 50.0f) {
                sp->flag0 = 1;
                snd2 = 0x1B2;
            }
            break;
        }
        if (snd1 != -1) {
            Speech_Queue(snd1, 0x73, delay, 0);
        }
        if (snd2 != -1) {
            Speech_Queue(snd2, 0x73, delay, 0);
        }
        break;
    case WINGSAY_OPENING:
        if (sp->flag1 == 0) {
            if (sp->t2 == 0.0f) {
                sp->t2 = g_MissionTime + 5.0f + (f32)((s16)Rand_Next() % 8) * 3.5f;
            }
            if (g_MissionTime >= sp->t2) {
                sp->flag1 = 1;
                switch (F5_PTR_GET(pilot->cfg, SpeechCfg)->type) {
                case WINGPILOT_VOICE_0:
                    snd1 = 0x1EA;
                    break;
                case WINGPILOT_VOICE_4:
                    snd1 = 0xCC;
                    break;
                }
                if (snd1 != -1) {
                    Speech_Queue(snd1, 0x73, delay, 9);
                }
            }
        }
        break;
    case WINGSAY_SHOT_DOWN:
        switch (F5_PTR_GET(pilot->cfg, SpeechCfg)->type) {
        case WINGPILOT_VOICE_0:
            snd1 = (s16)Rand_Next() % 6 + 0x1FD;
            break;
        case WINGPILOT_VOICE_1:
            snd1 = (s16)Rand_Next() % 5 + 0x1E;
            break;
        case WINGPILOT_VOICE_2:
            snd1 = (s16)Rand_Next() % 3 + 0x260;
            break;
        case WINGPILOT_VOICE_3:
            snd1 = 0x9F;
            break;
        case WINGPILOT_VOICE_4:
            snd1 = (s16)Rand_Next() % 4 + 0xD1;
            break;
        case WINGPILOT_VOICE_6:
            snd1 = 0x47;
            break;
        case WINGPILOT_VOICE_5:
            snd1 = (s16)Rand_Next() % 6 + 0x1B8;
            break;
        }
        if (snd1 != -1) {
            Speech_Queue(snd1, 0x73, delay, 1);
        }
        break;
    case WINGSAY_CRASHED:
        if (sp->flag2 == 0) {
            if (sp->t3 == 0.0f) {
                sp->t3 = (f32)((f64)g_MissionTime + fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.03125f)) + 3.0);
            }
            if (g_MissionTime >= sp->t3) {
                sp->flag2 = 1;
                switch (F5_PTR_GET(pilot->cfg, SpeechCfg)->type) {
                case WINGPILOT_VOICE_0:
                    snd1 = 0x1E7;
                    break;
                case WINGPILOT_VOICE_1:
                    snd1 = 0x24;
                    break;
                case WINGPILOT_VOICE_2:
                    snd1 = 0x255;
                    break;
                case WINGPILOT_VOICE_3:
                    snd1 = 0x94;
                    break;
                case WINGPILOT_VOICE_4:
                    snd1 = 0xBB;
                    break;
                case WINGPILOT_VOICE_6:
                    snd1 = 0x3C;
                    break;
                case WINGPILOT_VOICE_5:
                    snd1 = 0x1AD;
                    break;
                }
                if (snd1 != -1) {
                    Speech_Queue(snd1, 0x73, delay, 1);
                }
            }
        }
        break;
    }
}

void Wingman_SpawnEffects(WingmanObj *wingman) {
    ParticleCfg cfg;
    Vec3f off;
    u16 id;

    particle_emitter_cfg_init(&cfg, wingman, 0);
    cfg.frames = g_ParticleSprites + 0x18;
    cfg.numFrames = 2;
    cfg.numColors = 0x10;
    cfg.sizeStart = 0x55;
    cfg.sizeEnd = 0x100;
    cfg.alphaScale = 1.0f;
    cfg.spreadDir = 5;
    cfg.spreadSide = 5;
    cfg.maxParticles = 0x50;
    cfg.colors = particle_colors;
    cfg.flags |= 2;
    cfg.vel.z = -1.0f;
    cfg.vel.x = -1.0f;
    cfg.vel.y = -0.4f;
    cfg.drag = 0.8f;
    cfg.meshFlags |= 0x09000000;
    cfg.rate = 20.0f;
    cfg.life = 1.2f;
    cfg.spawnRadius = 0.1f;
    id = particle_emitter_create(&cfg);
    off.x = 0.0f;
    off.z = -0.2f;
    off.y = 0.05f;
    Particle_AttachEmitter(id, F5_PTR_GET(wingman->ai, WingmanAiRec)->id, &off, 0.0f);

    particle_emitter_cfg_init(&cfg, wingman, 0);
    cfg.numFrames = 6;
    cfg.numColors = 0x10;
    cfg.sizeStart = 4;
    cfg.sizeEnd = 4;
    cfg.vel.z = -1.0f;
    cfg.vel.x = -1.0f;
    cfg.vel.y = -0.4f;
    cfg.spreadDir = 5;
    cfg.spreadSide = 5;
    cfg.drag = 0.8f;
    cfg.rate = 20.0f;
    cfg.life = 1.2f;
    cfg.maxParticles = 0x50;
    cfg.alphaScale = 1.0f;
    cfg.frames = g_ParticleSprites + 0xC;
    cfg.colors = particle_colors;
    cfg.flags = (cfg.flags | 2) & ~1;
    cfg.spawnRadius = 0.1f;
    id = particle_emitter_create(&cfg);
    off.x = 0.0f;
    off.z = -0.2f;
    off.y = 0.05f;
    Particle_AttachEmitter(id, F5_PTR_GET(wingman->ai, WingmanAiRec)->id, &off, 0.0f);

    particle_emitter_cfg_init(&cfg, wingman, 0);
    cfg.numFrames = 6;
    cfg.numColors = 0x10;
    cfg.sizeStart = 8;
    cfg.sizeEnd = 0x15;
    cfg.vel.z = 0.0f;
    cfg.vel.x = 0.0f;
    cfg.spreadDir = 5;
    cfg.spreadSide = 5;
    cfg.drag = 0.0f;
    cfg.rate = 20.0f;
    cfg.alphaScale = 1.0f;
    cfg.maxParticles = 0x14;
    cfg.frames = g_ParticleSprites;
    cfg.colors = particle_colors;
    cfg.flags = (cfg.flags | 2) & ~1;
    cfg.vel.y = 0.5f;
    cfg.life = 0.5f;
    cfg.spawnRadius = 0.1f;
    id = particle_emitter_create(&cfg);
    off.x = 0.0f;
    off.z = -0.2f;
    off.y = 0.05f;
    Particle_AttachEmitter(id, F5_PTR_GET(wingman->ai, WingmanAiRec)->id, &off, 0.0f);
}

s32 Wingman_UpdateMove(CrashObj *crashObj, f32 dt) {
    Vec3f down = { 0.0f, 1.0f, 0.0f };
    GroundInfo ground;
    Quat q0;
    Vec3f axis;
    Quat q1;
    Quat q2;

    CrashObj *p = crashObj;
    if (crashObj->state == 2) {
        f32 ang;
        crashObj->vel.y += dt * 1.2f;
        ang = math_acos_via_asin_complement(three_component_dot_product(&down, &crashObj->fwd)) * 57.29578f;
        if (ang > 67.5f) {
            hal_VecCross(&axis, &crashObj->fwd, &down);
            if (vec3_length(&axis) > 0.0001f) {
                quat_from_cardinal_axis_angle(&q1, 2, 2.0f);
                drive_trig_pair_step(&q2, &axis, (ang > 0.6f) ? 0.6f : ang);
                hal_QuatMul(&q2, &q1, &q0);
                quat_rotate_vector(&q0, &crashObj->fwd, &crashObj->fwd);
                quat_rotate_vector(&q0, &crashObj->up, &crashObj->up);
            }
        }
        p->pos.x += p->vel.x * dt;
        p->pos.y += p->vel.y * dt;
        p->pos.z += p->vel.z * dt;
        Ai_FindTargetNear(F5_PTR_GET(crashObj->ai, void), dt, 10);
        basis_orthonormalize(crashObj);
        ang = World_GetHeight(p->pos.x, p->pos.z, &g_HeightCache, &ground);
        if (ang <= p->pos.y - crashObj->height_off) {
            crashObj->ground_y = ang;
            p->pos.y = ang - crashObj->height_off;
            crashObj->state = 3;
            crashObj->timer = 0.0f;
            sndAddEmitter(NULL, crashObj, &crashObj->vel, 14.0f, 0.2f, 0, 0xB, 0x73, 0x28);
            crashObj->snd_timer = 0.5f;
            if (crashObj->engine_obj != 0xFFFF) {
                actor_destroy(crashObj->engine_obj);
                crashObj->engine_obj = 0xFFFF;
            }
            if (F5_PTR_GET(crashObj->shadow, void) != NULL) {
                heap_free(F5_PTR_GET(crashObj->shadow, void));
                F5_PTR_SET(crashObj->shadow, void, NULL);
            }
        }
    } else {
        crashObj->timer += dt;
        if (crashObj->timer < 3.0f) {
            f32 ang;
            crashObj->pos.x += crashObj->vel.x * dt;
            crashObj->pos.z += crashObj->vel.z * dt;
            crashObj->pos.y = World_GetHeight(crashObj->pos.x, crashObj->pos.z, &g_HeightCache, &ground) - crashObj->height_off;
            if (crashObj->pos.y < crashObj->ground_y) {
                if (crashObj->timer < 2.0f) {
                    quat_from_unit_axis_angle(&q0, &crashObj->up, 2.0f);
                    quat_rotate_vector(&q0, &crashObj->fwd, &crashObj->fwd);
                    quat_rotate_vector(&q0, &crashObj->up, &crashObj->up);
                    basis_orthonormalize(crashObj);
                }
                crashObj->ground_y = crashObj->pos.y;
                crashObj->vel.x *= 0.9f;
                crashObj->vel.z *= 0.9f;
            } else {
                crashObj->vel.x *= 0.96f;
                crashObj->vel.z *= 0.96f;
            }
            ang = math_acos_via_asin_complement(three_component_dot_product(&ground.normal, &crashObj->up)) * 57.29578f;
            if (ang > 2.0f) {
                hal_VecCross((Vec3f *)&q1, &crashObj->up, &ground.normal);
                if (vec3_length((Vec3f *)&q1) > 0.0001f) {
                    drive_trig_pair_step(&q0, (Vec3f *)&q1, (ang > 5.0f) ? 5.0f : ang);
                    quat_rotate_vector(&q0, &crashObj->fwd, &crashObj->fwd);
                    quat_rotate_vector(&q0, &crashObj->up, &crashObj->up);
                    basis_orthonormalize(crashObj);
                }
            }
            crashObj->snd_timer -= dt;
            if (crashObj->snd_timer <= 0.0f) {
                crashObj->snd_timer = 0.5f;
                sndAddEmitter(NULL, crashObj, &crashObj->vel, 14.0f, 0.2f, 0, 0xB, 0x73, 0x28);
            }
            if (Ai_FindTargetNear(F5_PTR_GET(crashObj->ai, void), dt, 10) == 1) {
                crashObj->timer = 0.0f;
            }
        } else {
            Ai_SaveState(F5_PTR_GET(crashObj->ai, void), F5_PTR_GET(crashObj->actor, void));
            crashObj->state = 4;
            sndAddEmitter(NULL, crashObj, &crashObj->vel, 24.0f, 0.5f, 0, 0x21, 0x7E, 0x32);
        }
    }
    pose_to_mtx34_scaled(F5_PTR(void, crashObj->model + 0x28), crashObj, crashObj->scale);
    return 0;
}

void Wingman_UpdateBank(WingmanData *data, f32 dt) {
    f32 phaseUp;
    f32 phaseDown;
    f32 dir;
    u8 active;

    dir = data->sfoil_dir;
    if (dir > 0.0f) {
        phaseUp = data->wingPhase + (dir * dt);
        data->wingPhase = phaseUp;
        if (phaseUp > 1.0f) {
            data->wingPhase = 1.0f;
            data->sfoil_dir = 0.0f;
        }
        data->wingAngle = (f32) ((1.0f - ((__cosf(data->wingPhase * 3.1415927f) + 1.0f) * 0.5f)) * 10.0f);
    } else if (dir < 0.0f) {
        phaseDown = data->wingPhase + (dir * dt);
        data->wingPhase = phaseDown;
        if (phaseDown < 0.0f) {
            data->wingPhase = 0.0f;
            data->sfoil_dir = 0.0f;
        }
        data->wingAngle = (f32) ((1.0f - ((__cosf(data->wingPhase * 3.1415927f) + 1.0f) * 0.5f)) * 10.0f);
    }
    hal_MtxSetRotZ(F5_PTR_GET(data->wing1, u8) + 0x1C, data->wingAngle);
    hal_MtxSetRotZ(F5_PTR_GET(data->wing2, u8) + 0x1C, -data->wingAngle);
    if (data->snd_active != 0) {
        active = sndCheckEmitter(&data->snd_handle);
        data->snd_active = active;
        if (active) {
            sndUpdateEmitter(&data->snd_handle, data, &data->vel, data->snd_volume);
        }
    }
}

s32 Wingman_Handler(ObjHandle *obj, u16 msg, void *param) {
    WingmanData *data = F5_PTR_GET(obj->data, WingmanData);
    IconInit icon;
    Vec3f diff;
    Mat3x4 pt;

    switch (msg) {
    case MSG_CREATE: {
        void *p = param;
        const char *mname;
        f32 inv_r;
        switch (((WingmanCfg *)param)->model_type) {
        case WINGMAN_X:
        default:
            mname = "wmxwng";
            break;
        case WINGMAN_Y:
            mname = "wmywng";
            break;
        case WINGMAN_A:
            mname = "wmawng";
            break;
        case WINGMAN_V:
            mname = "wmvwng";
            break;
        case WINGMAN_SPEEDER:
            mname = "wmspdr";
            break;
        case WINGMAN_FALCON:
            mname = "wmfalc";
            break;
        case WINGMAN_TIE:
            mname = "tie";
            break;
        case WINGMAN_T16:
            mname = "t16";
            break;
        }
        F5_PTR_SET(data->model, ModelInst, hob_inst_create(mname));
        F5_PTR_SET(data->cfg, WingmanCfg, (WingmanCfg *)param);
        data->pos.x = ((WingmanCfg *)param)->pos.x;
        data->pos.y = ((WingmanCfg *)param)->pos.y;
        data->pos.z = ((WingmanCfg *)param)->pos.z;
        pose_set_euler(data, ((WingmanCfg *)param)->rot.x, ((WingmanCfg *)param)->rot.y, ((WingmanCfg *)param)->rot.z);
        data->vel.x = data->vel.y = data->vel.z = 0.0f;
        inv_r = 1.0f / F5_PTR_GET(F5_PTR_GET(data->model, ModelInst)->def, ModelDef)->radius_inv_base;
        data->scale = inv_r * ((WingmanCfg *)param)->scale.x;
        hal_MtxSetScale(&F5_PTR_GET(data->model, ModelInst)->mat, inv_r * ((WingmanCfg *)param)->scale.x, inv_r * ((WingmanCfg *)param)->scale.y, inv_r * ((WingmanCfg *)param)->scale.z);
        sincos_rotate_buffer_scaled(&F5_PTR_GET(data->model, ModelInst)->mat, ((WingmanCfg *)param)->rot.x);
        rot_matrix_angle_neg_call(&F5_PTR_GET(data->model, ModelInst)->mat, ((WingmanCfg *)param)->rot.y);
        rot_matrix_angle_fill(&F5_PTR_GET(data->model, ModelInst)->mat, ((WingmanCfg *)param)->rot.z);
        vec3_add_inplace(&F5_PTR_GET(data->model, ModelInst)->mat, data->pos.x, data->pos.y, data->pos.z);
        F5_PTR_SET(obj->pos_ptr, WingmanData, data);
        F5_PTR_SET(obj->model_ptr, ModelInst, F5_PTR_GET(data->model, ModelInst));
        data->bound_r = F5_PTR_GET(F5_PTR_GET(data->model, ModelInst)->def, ModelDef)->bound_radius * F5_PTR_GET(data->cfg, WingmanCfg)->scale.x;
        actor_ai_create(&data->ai, 0, obj, Wingman_OnAiReset, (msg == 1) ? NULL : p);
        data->kind = ((WingmanCfg *)param)->model_type;
        Wingman_SetupGun(data);
        if (data->state != 4) {
            u8 *pstr = F5_PTR(u8, ((WingmanCfg *)param)->path_off + F5_PTR_ADDR(param));
            if (*pstr != '-') {
                ai_path_attach_ex(F5_PTR_GET(data->ai, void), Actor_Find(pstr), F5_PTR_GET(data->cfg, WingmanCfg)->splineSpeed, F5_PTR_GET(data->cfg, WingmanCfg)->pathStart, F5_PTR_GET(data->cfg, WingmanCfg)->liftDist, F5_PTR_GET(data->cfg, WingmanCfg)->liftRoll, 1.5f);
                ai_path_set_turbulence(F5_PTR_GET(data->ai, void), F5_PTR_GET(data->cfg, WingmanCfg)->turbulence, 2.0f, 10.0f);
                data->state = 1;
            }
            data->g0 = actor_list_add(g_ObjListIds[0x1C / 2], obj);
            data->g1 = actor_list_add(g_ObjListIds[0x24 / 2], obj);
            data->g2 = actor_list_add(g_ObjListIds[(((WingmanCfg *)param)->team == 1) ? (0xA / 2) : 0], obj);
            actor_list_add(g_ObjListIds[0x1E / 2], obj);
            if (((WingmanCfg *)param)->inRadar != 0) {
                data->g3 = actor_list_add(g_ObjListIds[(((WingmanCfg *)param)->team == 1) ? (0x1A / 2) : (0x18 / 2)], obj);
            } else {
                data->g3 = 0xFFFF;
            }
            icon.id = obj->id;
            icon.kind = data->kind + 9;
            data->icon_id = actor_create(EngineSound_Handler, &icon, 1, 0x64);
        } else {
            actor_list_add(g_ObjListRadarWingmen, obj);
            data->icon_id = 0xFFFF;
        }
        switch (data->kind) {
        case WINGMAN_X:
            F5_PTR_SET(data->shadow, void, shadow_mesh_alloc(0.25f, 0.25f, 2));
            break;
        case WINGMAN_Y:
            F5_PTR_SET(data->shadow, void, shadow_mesh_alloc(0.15f, 0.3f, 3));
            break;
        case WINGMAN_A:
            F5_PTR_SET(data->shadow, void, shadow_mesh_alloc(0.125f, 0.125f, 0));
            break;
        case WINGMAN_V:
            F5_PTR_SET(data->shadow, void, shadow_mesh_alloc(0.2f, 0.15f, 1));
            break;
        case WINGMAN_SPEEDER:
            F5_PTR_SET(data->shadow, void, shadow_mesh_alloc(0.125f, 0.125f, 4));
            break;
        case WINGMAN_FALCON:
        case WINGMAN_TIE:
            F5_PTR_SET(data->shadow, void, NULL);
            break;
        case WINGMAN_T16:
            F5_PTR_SET(data->shadow, void, shadow_mesh_alloc(0.25f, 0.25f, 6));
            break;
        }
        data->timer = 0;
        return 1;
    }
    case MSG_DESTROY:
        if (data->kind == 0) {
            if (data->snd_active != 0 && sndCheckEmitter(&data->snd_handle)) {
                data->snd_active = 0;
                _sndRemoveEmitter(&data->snd_handle);
            }
        }
        if (F5_PTR_GET(data->shadow, void) != NULL) {
            heap_free(F5_PTR_GET(data->shadow, void));
        }
        Ai_OnDestroyed(F5_PTR_GET(data->ai, void), 0, F5_PTR_GET(data->cfg, WingmanCfg), 0, &F5_PTR_GET(data->cfg, WingmanCfg)->destroyedCounter);
        actor_ai_destroy(&data->ai);
        hob_inst_destroy(F5_PTR_GET(data->model, ModelInst));
        return 1;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)param;
        if ((F5_PTR_GET(data->cfg, WingmanCfg)->reqFlag != 0 && g_ScriptFlags[F5_PTR_GET(data->cfg, WingmanCfg)->reqFlag - 1] == 0) ||
            (F5_PTR_GET(data->cfg, WingmanCfg)->reqCounter != 0 && g_GameCounters[F5_PTR_GET(data->cfg, WingmanCfg)->reqCounter - 1] < F5_PTR_GET(data->cfg, WingmanCfg)->reqCounterMin)) {
            actor_destroy(obj->id);
            return 1;
        }
        L3d_CheckZone(data, dt, F5_PTR_GET(data->cfg, WingmanCfg)->zones);
        switch (data->state) {
        case WINGMAN_NEW:
            break;
        case WINGMAN_FLYING:
            AiMove_Update(F5_PTR_GET(data->ai, void), dt);
            if (data->kind == 0) {
                Wingman_UpdateBank(data, dt);
            }
            pose_to_mtx34_scaled(&F5_PTR_GET(data->model, ModelInst)->mat, data, data->scale);
            ai_acquire_target(F5_PTR_GET(data->ai, void), F5_PTR_GET(data->cfg, WingmanCfg)->targetMode, F5_PTR_GET(data->cfg, WingmanCfg)->targetMode2, dt);
            if (ai_is_target_in_alt_cone(F5_PTR_GET(data->ai, void)) == 1) {
                ai_update_weapon(F5_PTR_GET(data->ai, void), dt, 0, 0.0f);
            }
            Wingman_PlaySpeech(data, dt, 2);
            break;
        case WINGMAN_FALLING:
        case WINGMAN_SLIDING:
            Wingman_UpdateMove(data, dt);
            break;
        case WINGMAN_DOWN:
            Wingman_PlaySpeech(data, dt, 4);
            break;
        }
        if (F5_PTR_GET(data->cfg, WingmanCfg)->removeWhenFar != 0) {
            if (data->state == 1 || data->state == 4) {
                if (level_obj_in_despawn_range(data) != 0) {
                    data->timer = 0;
                } else {
                    data->timer++;
                    if ((s8)data->timer >= 0x15) {
                        actor_destroy(obj->id);
                        return 1;
                    }
                }
                actor_ai_despawn_if_flagged(F5_PTR_GET(data->ai, void));
            }
            return 1;
        }
        data->timer = 0;
        actor_ai_despawn_if_flagged(F5_PTR_GET(data->ai, void));
        return 1;
    }
    case MSG_DRAW: {
        DrawArg *da = (DrawArg *)param;
        Model_Draw(F5_PTR_GET(da->view, void), F5_PTR_GET(data->model, ModelInst), data, data->bound_r);
        if (F5_PTR_GET(data->shadow, void) != NULL) {
            shadow_mesh_submit(F5_PTR_GET(da->drawList, void), F5_PTR_GET(da->view, void), data, F5_PTR_GET(data->shadow, void));
        }
        return 1;
    }
    case MSG_CONTACT: {
        HitArg *hit = (HitArg *)param;
        if (hit->obj_id != 0xFFFF) {
            Vec3f *other = Obj_GetFrame(hit->obj_id);
            f32 len;
            diff.x = data->pos.x - other->x;
            diff.y = data->pos.y - other->y;
            diff.z = data->pos.z - other->z;
            len = vec3_length(&diff);
            if (len > 0.0f) {
                diff.x = (diff.x / len) * 0.5f;
                diff.y = (diff.y / len) * 0.5f;
                diff.z = (diff.z / len) * 0.5f;
                ai_path_apply_impulse(F5_PTR_GET(data->ai, void), &diff);
            }
        }
        data->hit_flag = 1;
        sndAddEmitter(0, &data->pos, &data->vel, 14.0f, 0.4f, 0, 0x3D, 0x7E, 0x5A);
        return 1;
    }
    case MSG_HIT: {
        HitArg *hit = (HitArg *)param;
        if (ai_get_hp(F5_PTR_GET(data->ai, void)) > 0) {
            weapon_hit_fx_spawn(param);
            if (data->hit_flag == 0) {
                sndAddEmitter(0, &data->pos, &data->vel, 14.0f, 0.4f, 0, 0x1A, 0x7E, 0x5A);
            }
            data->hit_flag = 0;
            if (hit->obj_id != 0xFFFF && hit->src_id != Player_GetObjId(0)) {
                Wingman_PlaySpeech(data, 0.0f, 0);
            }
            if (ai_sub_hp(F5_PTR_GET(data->ai, void), hit->dmg) <= 0) {
                hob_inst_get_hardpoint(F5_PTR_GET(data->model, ModelInst), "zb", 0, &pt, 0, 0);
                data->heightOff = pt.m[1] - data->pos.y;
                data->state = 2;
                Wingman_PlaySpeech(data, 0.0f, 3);
                Wingman_SpawnEffects(data);
                actor_list_remove(data->g0, obj);
                actor_list_remove(data->g1, obj);
                actor_list_remove(data->g2, obj);
                if (data->g3 != 0xFFFF) {
                    actor_list_remove(data->g3, obj);
                }
                actor_list_add(g_ObjListMisc, obj);
                Actor_ApplyFlags(F5_PTR_GET(data->cfg, WingmanCfg)->destroyedFlag, F5_PTR_GET(data->cfg, WingmanCfg)->destroyedFlagState, F5_PTR_GET(data->cfg, WingmanCfg)->destroyedCounter, F5_PTR_GET(data->cfg, WingmanCfg)->destroyedCounterDelta, F5_PTR_GET(data->cfg, WingmanCfg)->destroyedExtra0, F5_PTR_GET(data->cfg, WingmanCfg)->destroyedExtra1);
                Ai_CountMode1(obj);
                actor_entry_mark_dead(obj);
            }
        }
        if (hit->obj_id != 0xFFFF) {
            actor_destroy(hit->obj_id);
        }
        return 1;
    }
    case MSG_NOTE:
        switch (((CmdArg *)param)->kind) {
        case NOTE_PLAYER_HIT:
            Wingman_PlaySpeech(data, 0.0f, 5);
            return 1;
        case NOTE_PATH_WAIT:
            ai_path_set_trail_params(F5_PTR_GET(data->ai, void), ((CmdArg *)param)->u.f, ((CmdArg *)param)->waitFlag, ((CmdArg *)param)->waitFlagValue, ((CmdArg *)param)->waitCounter, *(s32 *)&((CmdArg *)param)->param1);
            return 1;
        case NOTE_WEAPON:
            data->weapon = F5_U32_B3(&((CmdArg *)param)->u.i);
            break;
        case NOTE_USER:
            if (((CmdArg *)param)->u.i == 2 && data->kind == 0) {
                if ((s32)((CmdArg *)param)->param1 == 0) {
                    data->sfoil_dir = -1.0f;
                    sndAddEmitter(0, &data->pos, &data->vel, 20.0f, 0.0f, 0, 0x1F, 0x5A, 0);
                } else {
                    data->sfoil_dir = 1.0f;
                    sndAddEmitter(0, &data->pos, &data->vel, 20.0f, 0.0f, 0, 0x1E, 0x5A, 0);
                }
            }
            return 1;
        case NOTE_SIDE:
            if (ai_get_hp(F5_PTR_GET(data->ai, void)) > 0) {
                actor_list_remove(data->g1, obj);
                data->g1 = actor_list_add(g_ObjListIds[(((CmdArg *)param)->u.i == 1) ? (0x2E / 2) : (0x2C / 2)], obj);
                actor_list_remove(data->g2, obj);
                data->g2 = actor_list_add(g_ObjListIds[(((CmdArg *)param)->u.i == 1) ? (0xE / 2) : (0x12 / 2)], obj);
                if (data->g3 != 0xFFFF) {
                    actor_list_remove(data->g3, obj);
                    if (F5_PTR_GET(data->cfg, WingmanCfg)->inRadar != 0) {
                        data->g3 = actor_list_add(g_ObjListIds[(((CmdArg *)param)->u.i == 1) ? (0x1A / 2) : (0x18 / 2)], obj);
                    }
                }
                Ai_SetMode(F5_PTR_GET(data->ai, void), ((CmdArg *)param)->u.i);
            }
            return 1;
        }
        break;
    case MSG_FORWARD_HIT:
        Ai_ForwardHit(obj, param);
        return 1;
    case MSG_QUERY:
        ((u16 *)param)[1] = 0x27;
        break;
    }
    return 1;
}

s32 Wingman_GunCallback_B(AiWrap *wrap) {
    Mat3x4 mat;
    AiObj *obj = F5_PTR_GET(wrap->obj, AiObj);
    const char *node = NULL;

    switch (obj->barrel) {
        case WINGBARREL_A0:
            node = "a";
            break;
        case WINGBARREL_A1:
            node = "b";
            break;
    }
    obj->barrel ^= 1;
    hob_inst_get_hardpoint(F5_PTR(void, obj->model), node, 0, &mat, 0, 0);
    if (Wingman_PlaySfx_46_47(obj, &mat, 0.0f, obj->weapon) == 1) {
        sndAddEmitter(NULL, obj, obj->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
    }
    return 0;
}

s32 Wingman_GunCallback_C(AiWrap *wrap) {
    Mat3x4 mat;
    AiObj *obj = F5_PTR_GET(wrap->obj, AiObj);
    const char *node = NULL;
    s32 idx = 0;

    switch (obj->barrel) {
        case WINGBARREL_A0:
            node = s_ro_a_b;
            break;
        case WINGBARREL_A1:
            node = s_ro_a_b;
            idx = 1;
            break;
    }
    obj->barrel ^= 1;
    hob_inst_get_hardpoint(F5_PTR(void, obj->model), node, idx, &mat, 0, 0);
    if (Wingman_PlaySfx_46_47(obj, &mat, 0.0f, obj->weapon) == 1) {
        sndAddEmitter(NULL, obj, obj->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
    }
    return 0;
}

s32 Wingman_GunCallback_D(AiWrap *wrap) {
    Mat3x4 mat;
    AiObj *obj = F5_PTR_GET(wrap->obj, AiObj);
    u8 fired;

    hob_inst_get_hardpoint(F5_PTR(void, obj->model), s_ro_ab, 0, &mat, 0, 0);
    fired = Wingman_PlaySfx_46_47(obj, &mat, 0.0f, obj->weapon);
    hob_inst_get_hardpoint(F5_PTR(void, obj->model), s_ro_ab, 1, &mat, 0, 0);
    fired |= Wingman_PlaySfx_46_47(obj, &mat, 0.0f, obj->weapon);
    if (fired == 1) {
        sndAddEmitter(NULL, obj, obj->vel, 20.0f, 0.2f, 0, 1, 0x5A, 0x28);
    }
    return 0;
}

s32 Wingman_GunCallback_E(AiWrap *wrap) {
    Mat3x4 mat;
    AiObj *obj = F5_PTR_GET(wrap->obj, AiObj);
    const char *node = NULL;
    u8 fired;

    switch (obj->barrel) {
        case WINGBARREL_A0:
            node = s_ro_a_b;
            break;
        case WINGBARREL_A1:
            node = s_ro_c_d;
            break;
    }
    obj->barrel ^= 1;
    hob_inst_get_hardpoint(F5_PTR(void, obj->model), node, 0, &mat, 0, 0);
    fired = Wingman_PlaySfx_46_47(obj, &mat, 0.0f, obj->weapon);
    hob_inst_get_hardpoint(F5_PTR(void, obj->model), node, 1, &mat, 0, 0);
    fired |= Wingman_PlaySfx_46_47(obj, &mat, 0.0f, obj->weapon);
    if (fired == 1) {
        sndAddEmitter(NULL, obj, obj->vel, 20.0f, 0.2f, 0, 0x2E, 0x6E, 0x3C);
    }
    return 0;
}

s32 Wingman_ReturnTrue(void) {
    return 1;
}

s32 Wingman_GunCallback_F(AiWrap *wrap) {
    Mat3x4 mat;
    AiObj *obj = F5_PTR_GET(wrap->obj, AiObj);
    const char *node = NULL;
    s32 idx = 0;

    switch (obj->barrel) {
        case WINGBARREL_A0:
            node = s_ro_a_b;
            break;
        case WINGBARREL_A1:
            node = s_ro_a_b;
            idx = 1;
            break;
    }
    obj->barrel ^= 1;
    hob_inst_get_hardpoint(F5_PTR(void, obj->model), node, idx, &mat, 0, 0);
    if (Wingman_PlaySfx_46_47(obj, &mat, 0.0f, obj->weapon) == 1) {
        sndAddEmitter(NULL, obj, obj->vel, 20.0f, 0.2f, 0, 0x30, 0x64, 0x32);
    }
    return 0;
}
