/* Merged Pure-C TU: ovl0/actors/actor_bdroid (10 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

enum ConvoyKind {
    CONVOY_REBEL_TRANSPORT = 0,
    CONVOY_CARGO           = 1,
    CONVOY_REBEL_COMBAT    = 2
};

enum ConvoyGunSlot {
    CONVOY_GUN_PRIMARY   = 0,
    CONVOY_GUN_SECONDARY = 1
};

enum ConvoyState {
    CONVOY_STATE_INIT  = 0,
    CONVOY_STATE_ALIVE = 1,
    CONVOY_STATE_DYING = 2
};

typedef struct {
    u8 pad0[0x6C];
    u8 healthBlock[0x24];
    f32 moveSpeed;
    u8 pad94[0xA8 - 0x94];
    s32 side;
    u8 padAC[0xB8 - 0xAC];
    f32 cone;
    f32 range;
    f32 turnRate;
    f32 playerCone;
    f32 playerRange;
    f32 gunPeriod;
    f32 gunPause;
    f32 gunShots;
    f32 gunVariance;
} Cfg;
typedef struct {
    u8 pad0[0x34];
    F5_PTR_CELL(Cfg) cfg;
    F5_PTR_CELL(void) ai;
    u8 pad3C[0x64 - 0x3C];
    s32 yawRaw[2];
    s32 pitchRaw[2];
    u8 pad74[0xCF - 0x74];
    u8 type;
    u8 padD0;
    u8 state;
    s16 resetFlags;
    f32 turnRate;
    f32 moveSpeed;
    f32 recoilTimer[2];
    f32 recoil[2];
} EnemyData;
typedef struct {
    u32 pad0;
    F5_PTR_CELL(EnemyData) data;
} GameObj;
typedef struct {
    u8 pad0[0xC];
    f32 range;
} TypeInfo;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    u8 pad0[0xC];
    f32 projSpeed;
} WepEntry;
typedef struct {
    u8 pad0[0xDC];
    f32 shotTurn[4];
} AiCfg;
typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    F5_PTR_CELL(void) model;
    F5_PTR_CELL(AiCfg) cfg;
    F5_PTR_CELL(void) ai;
    u8 pad3C[0xCF - 0x3C];
    u8 kind;
    u8 padD0[0xDC - 0xD0];
    f32 flash0;
} AiObj;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(AiObj) obj;
} AiWrap;
typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    F5_PTR_CELL(void) model;
    F5_PTR_CELL(void) cfg;
    F5_PTR_CELL(void) ai;
    u8 pad3C[0xE0 - 0x3C];
    f32 flash1;
} ConvoyDualGunVars;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(ConvoyDualGunVars) obj;
} ConvoyDualGunObj;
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
} ConvoyFrame;
typedef struct {
    ConvoyFrame frame;
    u8 pad30[8];
    F5_PTR_CELL(void) ai;
    u8 pad3C[0x64 - 0x3C];
    f32 yaw[2];
    f32 pitch[2];
} TurretObj;
typedef struct {
    f32 q[4];
} Quat;
typedef struct {
    u8 pad0[0x44];
    s16 snd_id;
    u8 snd_active;
} SndObj;
typedef struct {
    u8 pad0[0x1A8];
    F5_PTR_CELL(SndObj) snd;
} ConvoyMoveAi;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    u8 pad30[8];
    F5_PTR_CELL(ConvoyMoveAi) ai;
    u8 pad3C[0x24];
    f32 scale;
    f32 yaw[2];
    f32 pitch[2];
    u8 pad74[0xCF - 0x74];
    u8 kind;
    u8 padD0[4];
    f32 turn_rate;
} ConvoyMoveVars;
typedef struct {
    F5_PTR_CELL(void) swivel[2];
    F5_PTR_CELL(void) barrel[2];
    Vec3f off[2];
    f32 yaw_max[2];
    f32 yaw_min[2];
    f32 pitch_max[2];
    f32 pitch_min[2];
    f32 recoil_scale[2];
} TurretDef;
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
    u8 pad0[0x28];
    f32 root[12];
} ModelInst;
typedef struct {
    u8 pad0[0x30];
    F5_PTR_CELL(ModelInst) model;
    u8 pad34[0x3C - 0x34];
    F5_PTR_CELL(ModelNode) yaw_node[2];
    F5_PTR_CELL(ModelNode) pitch_node[2];
    F5_PTR_CELL(NodeAnimInfo) yaw_info[2];
    F5_PTR_CELL(NodeAnimInfo) pitch_info[2];
    u8 pad5C[4];
    f32 scale;
    f32 yaw[2];
    f32 pitch[2];
    u8 pad74[0xCF - 0x74];
    u8 type;
    u8 padD0[0xE4 - 0xD0];
    f32 recoil[2];
} ConvoyDrawVars;
typedef struct {
    u8 pad0[0x48];
    f32 recoil_scale[2];
} TypeRec;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    f32 m[12];
} Mat34;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
} ObjBody;
typedef struct {
    u8 pad0[0x34];
    f32 radius;
    u8 pad38[0xC];
    f32 sphereScale;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(void) lodDist;
    u8 pad8[0x20];
    Mat34 local;
} ConvoyModelInst;
typedef struct {
    u8 pad0[0x4];
    f32 offsFwd;
    u8 pad8[0x8];
    f32 heightShift;
    f32 fadeHeight;
    f32 maxAlpha;
} Shadow;
typedef struct {
    f32 fadeHeight;
    f32 heightShift;
    f32 halfLength;
    f32 halfWidth;
    f32 offsFwd;
    f32 maxAlpha;
    u16 pad18;
    u16 type;
} ConvoyShadowInfo;
typedef struct {
    F5_PTR_CELL(void) swivel[2];
    F5_PTR_CELL(void) barrel[2];
    u8 pad10[0x40];
} ConvoyNodeNames;
typedef struct {
    u8 turnSound[0x46];
    u8 turnSoundOn;
    u8 pad47;
    u8 glowsType;
    u8 glowsRest[0x37];
} ConvoyAi;
typedef struct {
    u8 pad0[0x1A8];
    F5_PTR_CELL(ConvoyAi) vars;
} AiRec;
typedef struct {
    u16 baseType;
    u8 pad2[0xE];
    Vec3 pos;
    Vec3 euler;
    Vec3 scale;
    u8 zones[0x3C];
    s32 ev70;
    s32 ev74;
    s32 ev78;
    s32 ev7C;
    s32 ev80;
    s32 ev84;
    s32 removeWhenFar;
    s32 pathNameOfs;
    u8 pad90[4];
    f32 liftDist;
    f32 liftRoll;
    f32 pathStart;
    f32 pathA0;
    f32 hoverHeight;
    s32 side;
    s32 inRadarList;
    s32 targetMode1;
    s32 targetMode2;
} CraftActor;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
    F5_PTR_CELL(ConvoyModelInst) inst;
    F5_PTR_CELL(CraftActor) actor;
    F5_PTR_CELL(AiRec) ai;
    F5_PTR_CELL(void) swivel[2];
    F5_PTR_CELL(void) barrel[2];
    F5_PTR_CELL(void) swivelInfo[2];
    F5_PTR_CELL(void) barrelInfo[2];
    f32 radius;
    f32 scale;
    u8 pad64[0x10];
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    F5_PTR_CELL(Shadow) shadow;
    f32 hoverPhase;
    f32 hoverRate;
    u8 engine[0x44];
    s16 enginePitch;
    u8 engineOn;
    u8 kind;
    s8 farTicks;
    u8 state;
    u8 padD2[6];
    f32 moveSpeed;
    f32 recoilTimer[2];
    f32 recoil[2];
} ConvoyVars;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(ConvoyVars) data;
    F5_PTR_CELL(ConvoyVars) frame;
    F5_PTR_CELL(ConvoyModelInst) inst;
    u8 pad10[6];
    u16 id;
} ConvoyGameObj;
typedef struct {
    F5_PTR_CELL(void) view;
    u8 pad4[4];
    F5_PTR_CELL(void) drawList;
} DrawMsgArgs;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    u8 pad4[2];
    u16 damage;
} HitMsg;
typedef struct {
    union {
        s32 side;
        f32 waitTime;
    } param;
    s32 waitCount;
    u8 waitCounter;
    u8 waitFlag;
    u8 waitFlagValue;
    u8 padB;
    u8 padC[0xC];
    u8 kind;
} NoteMsg;

extern s32 g_Difficulty;
extern f32 g_convoy_gun_c_range;
extern WepEntry g_convoy_gun_c_params;
extern Vec3f g_convoy_forward;
extern u8 g_InFrontend;
extern s32 g_CurrentLevelId;
extern f32 g_MissionTime;
extern u16 g_ObjListIds[];
extern s32 g_convoy_lod_dist;
extern ConvoyShadowInfo g_ConvoyShadow[];
extern f32 g_ConvoyComplainTime;
extern WepEntry g_ConvoyGuns[];
extern TurretDef g_ConvoyTurrets[];

extern s32 Ai_InitHealth(void *, void *, void *);
extern void ai_target_cone_init(void *, f32, f32, f32, f32);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern void ai_turn_toward_lead_target(void *, Mat3x4 *, f32, f32);
extern u8 ai_check_line_of_fire(void *, Mat3x4 *, void *, f32 *);
extern u16 ai_fire_projectile(void *, s32, Mat3x4 *, WepEntry *, s32, f32, f32);
extern u8 ai_is_target_in_alt_cone(void *);
extern void ai_update_weapon(void *, f32, f32, s32);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void hal_MtxInverse(Mat3x4 *, Mat3x4 *);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_fill_b(Mat3x4 *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 hal_VecNormalizeTo(void *, void *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern u8 ai_is_target_in_cone(ConvoyMoveAi *);
extern Vec3f *ai_get_target_pose(ConvoyMoveAi *, Mat3x4 *);
extern void hal_MtxIdentity(void *);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void quat_to_matrix_convert_b(void *, f32 *);
extern void heap_free(void *);
extern s32 Rand_Next(void);
extern void c_memcpy(void *, void *, s32);
extern void rot_matrix_angle_fill(Mat34 *, f32);
extern void hal_MtxSetScale(Mat34 *, f32, f32, f32);
extern f32 __sinf(f32);
extern u16 actor_list_add(u16, ConvoyGameObj *);
extern void actor_list_remove(u16, ConvoyGameObj *);
extern void actor_destroy(u16);
extern void *Actor_Find(u8 *);
extern s32 level_obj_in_despawn_range(ConvoyVars *);
extern ConvoyModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ConvoyModelInst *);
extern s32 Model_Draw(void *, ConvoyModelInst *, ConvoyVars *, f32);
extern void *hob_inst_find_node_by_name(ConvoyModelInst *, void *, F5_PTR_CELL(void) *);
extern void pose_set_euler(ConvoyVars *, f32, f32, f32);
extern void ion_spark_spawn(ConvoyVars *, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void Speech_Queue(s32, u8, f32, s16);
extern Shadow *shadow_mesh_alloc(f32, f32, u16);
extern void shadow_mesh_submit(void *, void *, ConvoyVars *, Shadow *);
extern void shadow_spawn_static_decal(ConvoyVars *, f32, f32, s32);
extern u16 Player_GetObjId(s32);
extern s32 Sfx_AttachCraftGlows(void *, void *);
extern void model_flares_submit(void *, ConvoyModelInst *, void *);
extern void random_cone_dir(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3 *, f32, f32);
extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);
extern void shockwave_spawn_raw(s32, void *, void *, f32, f32, f32);
extern void Sfx_FreeGlows(void *, ConvoyModelInst *);
extern void Sfx_AnimateGlows(void *, ConvoyModelInst *, f32);
extern u16 dust_cloud_emitter_spawn(void *, u16, f32, f32, f32, f32);
extern void weapon_hit_fx_spawn(void *);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern s32 L3d_CheckZone(void *, f32, void *);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(AiRec *);
extern void Speech_Stub(s32);
extern s32 Ai_ForwardHit(void *, void *);
extern s32 ai_acquire_target(AiRec *, s32, s32, f32);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern s32 ai_get_hp(AiRec *);
extern s32 ai_sub_hp(AiRec *, s32);
extern F5_RET_ABI(s16, s32) ai_get_faction(AiRec *);
extern void ai_clear_target(AiRec *);
extern void actor_entry_mark_dead(ConvoyGameObj *);
extern void Ai_CountMode1(ConvoyGameObj *);
extern s32 ai_path_attach_ex(AiRec *, void *, f32, f32, f32, f32, f32);
extern f32 ai_path_set_hover_height(AiRec *, f32);
extern void AiMove_Update(AiRec *, f32);
extern s32 ai_path_set_trail_params(void *, f32, u8, u8, u8, s32);
extern void ai_path_update_flags(AiRec *, s32, s32);
extern void Ai_SetMode(void *, s32);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern void sndAddEmitterEx(void *, void *, void *, f32, f32, s32, s32, s32, s32, s32);
extern s32 _sndRemoveEmitter(void *);
extern void hal_MtxTransformPoint(void *, void *, void *);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void sincos_rotate_buffer_apply(void *, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern u8 ai_has_valid_target(void *);
s32 Convoy_AimGun_A(AiWrap *wrap);
s32 Convoy_AimGun_B(AiWrap *wrap);
s32 Convoy_AimGun_C(ConvoyDualGunObj *wrap);
s32 Convoy_AimGun_D(AiWrap *wrap);

void Convoy_OnAiReset(GameObj *obj) {
    EnemyData *s = F5_PTR_GET(obj->data, EnemyData);
    Cfg *cfg = F5_PTR_GET(s->cfg, Cfg);
    Cfg *dcfg;
    s32 i;

    s->state = 0;
    for (i = 0; i < 2; i++) {
        s->yawRaw[i] = 0;
        s->pitchRaw[i] = 0;
        s->recoilTimer[i] = 1.0f;
        s->recoil[i] = 0.0f;
    }

    s->resetFlags = 0;
    s->moveSpeed = F5_PTR_GET(s->cfg, Cfg)->moveSpeed;
    Ai_InitHealth(F5_PTR_GET(s->ai, void), F5_PTR_GET(s->cfg, Cfg)->healthBlock, F5_PTR_GET(s->cfg, Cfg));
    Ai_SetMode(F5_PTR_GET(s->ai, void), F5_PTR_GET(s->cfg, Cfg)->side);

    s->turnRate = *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(s->cfg, Cfg)) + 0xC0);
    dcfg = F5_PTR(Cfg, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(s->cfg, Cfg)));
    ai_target_cone_init(F5_PTR_GET(s->ai, void), dcfg->cone, dcfg->range, dcfg->playerCone, dcfg->playerRange);

    switch (s->type) {
        case CONVOY_REBEL_TRANSPORT:
            ai_set_weapon_slot(F5_PTR_GET(s->ai, void), cfg->gunPeriod, cfg->gunPause, cfg->gunShots, cfg->gunVariance, Convoy_AimGun_A, 0, g_ConvoyGuns[s->type].projSpeed, 15.0f, 0.0f);
            break;
        case CONVOY_CARGO:
            ai_set_weapon_slot(F5_PTR_GET(s->ai, void), cfg->gunPeriod, cfg->gunPause, cfg->gunShots, cfg->gunVariance, Convoy_AimGun_B, 0, g_ConvoyGuns[s->type].projSpeed, 15.0f, 0.0f);
            break;
        case CONVOY_REBEL_COMBAT:
            ai_set_weapon_slot(F5_PTR_GET(s->ai, void), cfg->gunPeriod, cfg->gunPause, cfg->gunShots, cfg->gunVariance, Convoy_AimGun_D, 0, g_ConvoyGuns[s->type].projSpeed, 15.0f, 0.0f);
            ai_set_weapon_slot(F5_PTR_GET(s->ai, void), cfg->gunPeriod, cfg->gunPause, cfg->gunShots, cfg->gunVariance, Convoy_AimGun_C, 1, g_convoy_gun_c_range, 15.0f, 0.0f);
            break;
    }
}

s32 Convoy_AimGun_A(AiWrap *wrap) {
    Mat3x4 mat;
    f32 spd;
    AiObj *obj = F5_PTR_GET(wrap->obj, AiObj);
    f32 val;

    hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a", 0, &mat, 0, 0);
    val = *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(obj->cfg, AiCfg)) + 0xDC);
    if (val != 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(obj->ai, void), &mat, g_ConvoyGuns[obj->kind].projSpeed, val);
    }
    if (ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat, NULL, &spd) == 1) {
        obj->flash0 = 0.0f;
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 0, &mat, &g_ConvoyGuns[obj->kind], 1, g_ConvoyGuns[obj->kind].projSpeed, spd);
        sndAddEmitter(NULL, obj, obj->vel, 18.0f, 0.5f, 0, 0x47, 0x6E, 0x28);
    }
    return 0;
}

s32 Convoy_AimGun_B(AiWrap *wrap) {
    Mat3x4 mat;
    f32 spd;
    AiObj *obj = F5_PTR_GET(wrap->obj, AiObj);
    f32 val;

    hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a", 0, &mat, 0, 0);
    val = *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(obj->cfg, AiCfg)) + 0xDC);
    if (val != 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(obj->ai, void), &mat, g_ConvoyGuns[obj->kind].projSpeed, val);
    }
    if (ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat, NULL, &spd) == 1) {
        obj->flash0 = 0.0f;
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 2, &mat, &g_ConvoyGuns[obj->kind], 1, g_ConvoyGuns[obj->kind].projSpeed, spd);
        sndAddEmitter(NULL, obj, obj->vel, 18.0f, 0.4f, 0, 0x47, 0x6E, 0x28);
    }
    return 0;
}

s32 Convoy_AimGun_C(ConvoyDualGunObj *wrap) {
    Mat3x4 mat0;
    Mat3x4 mat1;
    Mat3x4 mat2;
    f32 spd;
    ConvoyDualGunVars *obj = F5_PTR_GET(wrap->obj, ConvoyDualGunVars);
    f32 val;

    hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a_b", 0, &mat0, &mat2, 0);
    hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a_b", 1, &mat1, &mat2, 1);
    val = *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(obj->cfg, void)) + 0xDC);
    if (val != 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(obj->ai, void), &mat0, g_convoy_gun_c_params.projSpeed, val);
        ai_turn_toward_lead_target(F5_PTR_GET(obj->ai, void), &mat1, g_convoy_gun_c_params.projSpeed, val);
    }
    if (ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat0, (void *)1, &spd) == 1) {
        obj->flash1 = 0.0f;
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 0, &mat0, &g_convoy_gun_c_params, 1, g_convoy_gun_c_params.projSpeed, spd);
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 0, &mat1, &g_convoy_gun_c_params, 0, g_convoy_gun_c_params.projSpeed, spd);
        sndAddEmitter(NULL, obj, obj->vel, 18.0f, 0.3f, 0, 0x1C, 0x78, 0x28);
    }
    return 0;
}

s32 Convoy_AimGun_D(AiWrap *wrap) {
    Mat3x4 mat;
    f32 spd;
    AiObj *obj = F5_PTR_GET(wrap->obj, AiObj);
    f32 val;

    hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a", 0, &mat, 0, 0);
    val = *F5_PTR(f32, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(obj->cfg, AiCfg)) + 0xDC);
    if (val != 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(obj->ai, void), &mat, g_ConvoyGuns[obj->kind].projSpeed, val);
    }
    if (ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat, NULL, &spd) == 1) {
        obj->flash0 = 0.0f;
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 0, &mat, &g_ConvoyGuns[obj->kind], 1, g_ConvoyGuns[obj->kind].projSpeed, spd);
        sndAddEmitter(NULL, obj, obj->vel, 19.0f, 0.5f, 0, 0x47, 0x78, 0x28);
    }
    return 0;
}

void Convoy_UpdateFollowLeader(TurretObj *turret, f32 dt) {
    ConvoyFrame saved;
    ConvoyFrame rot;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (ai_has_valid_target(F5_PTR_GET(turret->ai, void)) == 1) {
            saved = turret->frame;
            sincos_rotate_buffer_apply(&rot, turret->pitch[i]);
            rot_matrix_angle_neg_call(&rot, turret->yaw[i]);
            hal_MtxTransformPoint(&rot, &saved.fwd, &turret->frame.fwd);
            hal_MtxTransformPoint(&rot, &saved.up, &turret->frame.up);
            if (ai_is_target_in_alt_cone(F5_PTR_GET(turret->ai, void)) == 1) {
                switch (i) {
                    case CONVOY_GUN_PRIMARY:
                        ai_update_weapon(F5_PTR_GET(turret->ai, void), dt, 0.0f, 0);
                        break;
                    case CONVOY_GUN_SECONDARY:
                        ai_update_weapon(F5_PTR_GET(turret->ai, void), dt, 0.0f, 1);
                        break;
                }
            }
            turret->frame = saved;
        }
    }
}

static __inline__ f32 signed_angle(Vec3f *u, Vec3f *v) {
    f32 d = three_component_dot_product(u, v);
    f32 l1 = vec3_length(u);
    f32 l2 = vec3_length(v);
    f32 ang = math_acos_via_asin_complement(d / (l1 * l2)) * 57.29578f;
    Vec3f cross;
    Vec3f a;
    Vec3f b;
    a = *u;
    a.y = 0.0f;
    b = *v;
    b.y = 0.0f;
    hal_VecCross(&cross, &a, &b);
    if (!(cross.y >= 0.0f)) {
        ang = -ang;
    }
    return ang;
}

static __inline__ void start_turret_snd(ConvoyMoveVars *convoy) {
    SndObj *snd = F5_PTR_GET(F5_PTR_GET(convoy->ai, ConvoyMoveAi)->snd, SndObj);
    if (snd->snd_active == 0) {
        snd->snd_active = 1;
        snd->snd_id = 0x2000;
        switch (convoy->kind) {
        case CONVOY_REBEL_TRANSPORT:
            do { sndAddEmitterEx(snd, convoy, &convoy->vel, 8.0f, 0.1f, 7, 0x4A, 1, 0x7F, 0x28); } while (0);
            break;
        case CONVOY_CARGO:
            sndAddEmitterEx(snd, convoy, &convoy->vel, 8.0f, 0.1f, 7, 0x4A, 1, 0x7F, 0x28);
            break;
        case CONVOY_REBEL_COMBAT:
            sndAddEmitterEx(snd, convoy, &convoy->vel, 8.0f, 0.1f, 7, 0x4A, 1, 0x7F, 0x28);
            break;
        }
    }
}

void Convoy_UpdateMove(ConvoyMoveVars *convoy, f32 dt) {
    Mat3x4 mat;
    Mat3x4 inv;
    Vec3f dir;
    Vec3f cur;
    Mat3x4 dummy_m;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (ai_has_valid_target(F5_PTR_GET(convoy->ai, ConvoyMoveAi)) == 1 && ai_is_target_in_cone(F5_PTR_GET(convoy->ai, ConvoyMoveAi)) == 1) {
            Vec3f *target = ai_get_target_pose(F5_PTR_GET(convoy->ai, ConvoyMoveAi), &dummy_m);
            f32 ang;

            pose_to_mtx34_scaled(&mat, convoy, 1.0f);
            hal_MtxInverse(&inv, &mat);
            hal_MtxTransformPoint(&inv, target, &cur);
            cur.x += g_ConvoyTurrets[convoy->kind].off[i].x * convoy->scale;
            cur.y += g_ConvoyTurrets[convoy->kind].off[i].y * convoy->scale;
            cur.z += g_ConvoyTurrets[convoy->kind].off[i].z * convoy->scale;
            hal_VecNormalizeTo(&dir, &cur);
            sincos_rotate_buffer_apply(&mat, convoy->pitch[i]);
            rot_matrix_angle_neg_call(&mat, convoy->yaw[i]);
            hal_MtxTransformPoint(&mat, &g_convoy_forward, &cur);
            ang = math_acos_via_asin_complement(three_component_dot_product(&cur, &dir)) * 57.29578f;
            if (ang > 0.001f) {
                u8 play = 0;
                f32 max_ang;
                Vec3f axis;
                Quat q;
                f32 yaw;
                f32 pitch;

                if (ang > 10.0f) {
                    play = 1;
                }
                max_ang = convoy->turn_rate * (dt * 30.0f);
                if (ang > max_ang) {
                    ang = max_ang;
                }
                hal_VecCross(&axis, &cur, &dir);
                hal_VecNormalize(&axis);
                quat_from_unit_axis_angle(&q, &axis, ang);
                do {
                quat_rotate_vector(&q, &cur, &dir);
                axis.x = dir.x;
                axis.y = 0.0f;
                axis.z = dir.z;
                yaw = signed_angle(&g_convoy_forward, &axis);
                } while (0);
                rot_matrix_angle_fill_b(&mat, -yaw);
                hal_MtxTransformPoint(&mat, &dir, &axis);
                axis.x = 0.0f;
                convoy->yaw[i] = yaw;
                pitch = math_acos_via_asin_complement(three_component_dot_product(&g_convoy_forward, &axis) / (vec3_length(&g_convoy_forward) * vec3_length(&axis))) * 57.29578f;
                if (!(axis.y <= 0.0f)) {
                    pitch = -pitch;
                }
                convoy->pitch[i] = pitch;

                if (convoy->yaw[i] > g_ConvoyTurrets[convoy->kind].yaw_max[i]) {
                    convoy->yaw[i] = g_ConvoyTurrets[convoy->kind].yaw_max[i];
                    play = 0;
                } else if (convoy->yaw[i] < g_ConvoyTurrets[convoy->kind].yaw_min[i]) {
                    convoy->yaw[i] = g_ConvoyTurrets[convoy->kind].yaw_min[i];
                    play = 0;
                }
                if (convoy->pitch[i] > g_ConvoyTurrets[convoy->kind].pitch_max[i]) {
                    convoy->pitch[i] = g_ConvoyTurrets[convoy->kind].pitch_max[i];
                    play = 0;
                } else if (convoy->pitch[i] < g_ConvoyTurrets[convoy->kind].pitch_min[i]) {
                    convoy->pitch[i] = g_ConvoyTurrets[convoy->kind].pitch_min[i];
                    play = 0;
                }
                if (play) {
                    start_turret_snd(convoy);
                }
            } else {
                SndObj *snd = F5_PTR_GET(F5_PTR_GET(convoy->ai, ConvoyMoveAi)->snd, SndObj);
                if (snd->snd_active == 1) {
                    snd->snd_active = 0;
                    _sndRemoveEmitter(snd);
                }
            }
        } else {
            Mat3x4 mat2;
            Vec3f dir2;
            Vec3f cur2;
            f32 ang;

            sincos_rotate_buffer_apply(&mat2, convoy->pitch[i]);
            rot_matrix_angle_neg_call(&mat2, convoy->yaw[i]);
            hal_MtxTransformPoint(&mat2, &g_convoy_forward, &cur2);
            ang = math_acos_via_asin_complement(three_component_dot_product(&g_convoy_forward, &cur2)) * 57.29578f;
            if (ang > 0.001f) {
                f32 max_ang;
                Vec3f axis;
                Quat q;
                f32 yaw;
                f32 pitch;

                if (ang > 10.0f) {
                    start_turret_snd(convoy);
                }
                max_ang = convoy->turn_rate * (dt * 30.0f);
                if (ang > max_ang) {
                    ang = max_ang;
                }
                hal_VecCross(&axis, &cur2, &g_convoy_forward);
                hal_VecNormalize(&axis);
                quat_from_unit_axis_angle(&q, &axis, ang);
                do {
                quat_rotate_vector(&q, &cur2, &dir2);
                axis.x = dir2.x;
                axis.y = 0.0f;
                axis.z = dir2.z;
                yaw = signed_angle(&g_convoy_forward, &axis);
                } while (0);
                rot_matrix_angle_fill_b(&mat2, -yaw);
                hal_MtxTransformPoint(&mat2, &dir2, &axis);
                axis.x = 0.0f;
                convoy->yaw[i] = yaw;
                pitch = math_acos_via_asin_complement(three_component_dot_product(&g_convoy_forward, &axis) / (vec3_length(&g_convoy_forward) * vec3_length(&axis))) * 57.29578f;
                if (!(axis.y <= 0.0f)) {
                    pitch = -pitch;
                }
                convoy->pitch[i] = pitch;
            } else {
                SndObj *snd = F5_PTR_GET(F5_PTR_GET(convoy->ai, ConvoyMoveAi)->snd, SndObj);
                if (snd->snd_active == 1) {
                    snd->snd_active = 0;
                    _sndRemoveEmitter(snd);
                }
            }
        }
    }
}

void Convoy_UpdateDrawFrames(ConvoyDrawVars *convoy, f32 dt) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (F5_PTR_GET(convoy->yaw_node[i], ModelNode) != NULL) {
            f32 *m = F5_PTR_GET(convoy->yaw_node[i], ModelNode)->local;
            NodeAnimInfo *info = F5_PTR_GET(convoy->yaw_info[i], NodeAnimInfo);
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
            rot_matrix_angle_neg_call(m, convoy->yaw[i]);
            if ((info->flags & 9) == 9) {
                vec3_add_inplace(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
            } else if ((info->flags & 9) == 8) {
                vec3_add_inplace(m, info->trans.x, info->trans.y, info->trans.z);
            } else if ((info->flags & 1) != 0) {
                vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
            }
        }
        if (F5_PTR_GET(convoy->pitch_node[i], ModelNode) != NULL) {
            f32 *m = F5_PTR_GET(convoy->pitch_node[i], ModelNode)->local;
            NodeAnimInfo *info = F5_PTR_GET(convoy->pitch_info[i], NodeAnimInfo);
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
            vec3_add_inplace(m, 0.0f, 0.0f, -convoy->recoil[i] * g_ConvoyTurrets[convoy->type].recoil_scale[i]);
            sincos_rotate_buffer_scaled(m, convoy->pitch[i]);
            if ((info->flags & 9) == 9) {
                vec3_add_inplace(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
            } else if ((info->flags & 9) == 8) {
                vec3_add_inplace(m, info->trans.x, info->trans.y, info->trans.z);
            } else if ((info->flags & 1) != 0) {
                vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
            }
        }
    }
    pose_to_mtx34_scaled(F5_PTR_GET(convoy->model, ModelInst)->root, convoy, convoy->scale);
}

static inline void Convoy_UpdateSpin(ConvoyVars *convoy, f32 dt) {
    Mat34 m;
    Vec3 ofs;
    Vec3 out;

    convoy->hoverPhase += dt * convoy->hoverRate;
    if (convoy->hoverPhase > 1.0f) {
        convoy->hoverPhase -= 2.0f;
    }
    pose_to_mtx34_scaled(&m, convoy, 1.0f);
    m.m[11] = 0.0f;
    m.m[10] = 0.0f;
    m.m[9] = 0.0f;
    ofs.z = 0.0f;
    ofs.x = 0.0f;
    ofs.y = __sinf(convoy->hoverPhase * 3.1415927f) * F5_PTR_GET(convoy->actor, CraftActor)->hoverHeight * 0.25f;
    hal_MtxTransformPoint(&m, &ofs, &out);
    convoy->pos.x += out.x;
    convoy->pos.y += out.y;
    convoy->pos.z += out.z;
}

s32 Convoy_Handler(ConvoyGameObj *obj, u16 msg, void *data) {
    ConvoyVars *convoy = F5_PTR_GET(obj->data, ConvoyVars);

    switch (msg) {
        case MSG_CREATE: {
            CraftActor *a = (CraftActor *)data;
            const char *modelName = NULL;
            ConvoyAi *block;
            f32 inv;
            s32 i;
            u8 *pathName;
            ConvoyShadowInfo *si;

            F5_PTR_SET(convoy->actor, CraftActor, a);
            switch (a->baseType) {
                case ACTORTYPE_REBEL_TRANSPORT:
                    convoy->kind = 0;
                    modelName = "reb_transport";
                    break;
                case ACTORTYPE_CARGO:
                    convoy->kind = 1;
                    modelName = "cargo_v01";
                    break;
                case ACTORTYPE_REBEL_COMBAT:
                    convoy->kind = 2;
                    modelName = "r_combat";
                    break;
                default:
                    break;
            }
            F5_PTR_SET(convoy->inst, ConvoyModelInst, hob_inst_create(modelName));
            F5_PTR_SET(F5_PTR_GET(convoy->inst, ConvoyModelInst)->lodDist, void, &g_convoy_lod_dist);
            convoy->pos.x = a->pos.x;
            convoy->pos.y = a->pos.y;
            convoy->pos.z = a->pos.z;
            pose_set_euler(convoy, a->euler.x, a->euler.y, a->euler.z);
            convoy->vel.x = convoy->vel.y = convoy->vel.z = 0.0f;
            inv = 1.0f / F5_PTR_GET(F5_PTR_GET(convoy->inst, ConvoyModelInst)->def, ModelDef)->radius;
            convoy->scale = inv * a->scale.x;
            hal_MtxSetScale(&F5_PTR_GET(convoy->inst, ConvoyModelInst)->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
            sincos_rotate_buffer_scaled(&F5_PTR_GET(convoy->inst, ConvoyModelInst)->local, a->euler.x);
            rot_matrix_angle_neg_call(&F5_PTR_GET(convoy->inst, ConvoyModelInst)->local, a->euler.y);
            rot_matrix_angle_fill(&F5_PTR_GET(convoy->inst, ConvoyModelInst)->local, a->euler.z);
            vec3_add_inplace(&F5_PTR_GET(convoy->inst, ConvoyModelInst)->local, convoy->pos.x, convoy->pos.y, convoy->pos.z);
            convoy->radius = F5_PTR_GET(F5_PTR_GET(convoy->inst, ConvoyModelInst)->def, ModelDef)->sphereScale * convoy->scale;
            F5_PTR_SET(obj->frame, ConvoyVars, convoy);
            F5_PTR_SET(obj->inst, ConvoyModelInst, F5_PTR_GET(convoy->inst, ConvoyModelInst));
            convoy->objNode = actor_list_add(g_ObjListIds[0xE], obj);
            convoy->targetNode = actor_list_add(g_ObjListIds[a->side == 1 ? 0x17 : 0x16], obj);
            convoy->farTicks = 0;
            convoy->hoverPhase = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.064064f;
            convoy->hoverRate = 1.0f;
            for (i = 0; i < 2; i++) {
                if (F5_PTR_GET(g_ConvoyTurrets[convoy->kind].swivel[i], void) != NULL) {
                    F5_PTR_SET(convoy->swivel[i], void, hob_inst_find_node_by_name(F5_PTR_GET(convoy->inst, ConvoyModelInst), F5_PTR_GET(g_ConvoyTurrets[convoy->kind].swivel[i], void), &convoy->swivelInfo[i]));
                } else {
                    F5_PTR_SET(convoy->swivel[i], void, NULL);
                }
                if (F5_PTR_GET(g_ConvoyTurrets[convoy->kind].barrel[i], void) != NULL) {
                    F5_PTR_SET(convoy->barrel[i], void, hob_inst_find_node_by_name(F5_PTR_GET(convoy->inst, ConvoyModelInst), F5_PTR_GET(g_ConvoyTurrets[convoy->kind].barrel[i], void), &convoy->barrelInfo[i]));
                } else {
                    F5_PTR_SET(convoy->barrel[i], void, NULL);
                }
            }
            convoy->sideNode = actor_list_add(g_ObjListIds[a->side == 1 ? 7 : 9], obj);
            if (a->inRadarList != 0) {
                convoy->radarNode = actor_list_add(g_ObjListIds[a->side == 1 ? 0xD : 0xC], obj);
            } else {
                convoy->radarNode = 0xFFFF;
            }
            actor_ai_create(&convoy->ai, 0x80, obj, Convoy_OnAiReset, 0);
            block = F5_PTR_GET(F5_PTR_GET(convoy->ai, AiRec)->vars, ConvoyAi);
            block->turnSoundOn = 0;
            convoy->engineOn = 0;
            pathName = F5_PTR(u8, a->pathNameOfs + F5_PTR_ADDR(a));
            if (*pathName != '-') {
                ai_path_attach_ex(F5_PTR_GET(convoy->ai, AiRec), Actor_Find(pathName), convoy->moveSpeed, F5_PTR_GET(convoy->actor, CraftActor)->pathStart, F5_PTR_GET(convoy->actor, CraftActor)->liftDist, F5_PTR_GET(convoy->actor, CraftActor)->liftRoll, 0.0f);
                ai_path_set_hover_height(F5_PTR_GET(convoy->ai, AiRec), F5_PTR_GET(convoy->actor, CraftActor)->pathA0);
                ai_path_update_flags(F5_PTR_GET(convoy->ai, AiRec), 0x17, 0);
                convoy->engineOn = 1;
                convoy->enginePitch = 0x2000;
                switch (convoy->kind) {
                    case CONVOY_REBEL_TRANSPORT:
                        sndAddEmitterEx(convoy->engine, convoy, &convoy->vel, 5.0f, 0.4f, 0xF, 0x4B, 1, 0x50, 0);
                        break;
                    case CONVOY_CARGO:
                        sndAddEmitterEx(convoy->engine, convoy, &convoy->vel, 5.0f, 0.1f, 0xF, 0x4B, 1, 0x50, 0);
                        break;
                    case CONVOY_REBEL_COMBAT:
                        sndAddEmitterEx(convoy->engine, convoy, &convoy->vel, 8.0f, 0.6f, 0xF, 0x4B, 1, 0x78, 0);
                        break;
                    default:
                        break;
                }
            }
            si = g_ConvoyShadow;
            F5_PTR_SET(convoy->shadow, Shadow, shadow_mesh_alloc(si[convoy->kind].halfWidth * convoy->scale, si[convoy->kind].halfLength * convoy->scale, si[convoy->kind].type));
            F5_PTR_GET(convoy->shadow, Shadow)->fadeHeight = si[convoy->kind].fadeHeight;
            F5_PTR_GET(convoy->shadow, Shadow)->offsFwd = si[convoy->kind].offsFwd * convoy->scale;
            F5_PTR_GET(convoy->shadow, Shadow)->heightShift = si[convoy->kind].heightShift;
            F5_PTR_GET(convoy->shadow, Shadow)->maxAlpha = si[convoy->kind].maxAlpha;
            Sfx_AttachCraftGlows(&block->glowsType, F5_PTR_GET(convoy->inst, ConvoyModelInst));
            break;
        }
        case MSG_DESTROY: {
            ConvoyAi *block = F5_PTR_GET(F5_PTR_GET(convoy->ai, AiRec)->vars, ConvoyAi);
            if (block->turnSoundOn == 1) {
                block->turnSoundOn = 0;
                _sndRemoveEmitter(block->turnSound);
            }
            if (convoy->engineOn == 1) {
                convoy->engineOn = 0;
                _sndRemoveEmitter(convoy->engine);
            }
            Sfx_FreeGlows(&block->glowsType, F5_PTR_GET(convoy->inst, ConvoyModelInst));
            if (F5_PTR_GET(convoy->shadow, Shadow) != NULL) {
                heap_free(F5_PTR_GET(convoy->shadow, Shadow));
            }
            Ai_OnDestroyed(F5_PTR_GET(convoy->ai, AiRec), ai_get_hp(F5_PTR_GET(convoy->ai, AiRec)) <= 0, F5_PTR_GET(convoy->actor, CraftActor), 0, &F5_PTR_GET(convoy->actor, CraftActor)->ev70);
            actor_ai_destroy(&convoy->ai);
            hob_inst_destroy(F5_PTR_GET(convoy->inst, ConvoyModelInst));
            break;
        }
        case MSG_UPDATE: {
            f32 dt = *(f32 *)data;
            ConvoyAi *block = F5_PTR_GET(F5_PTR_GET(convoy->ai, AiRec)->vars, ConvoyAi);
            s32 i;
            f32 step;

            step = dt * 4.0f;
            for (i = 0; i < 2; i++) {
                if (convoy->recoilTimer[i] < 1.0f) {
                    convoy->recoilTimer[i] += step;
                    if (convoy->recoilTimer[i] > 1.0f) {
                        convoy->recoilTimer[i] = 1.0f;
                        convoy->recoil[i] = 0.0f;
                    } else if (convoy->recoilTimer[i] < 0.2f) {
                        convoy->recoil[i] = convoy->recoilTimer[i] * 5.0f;
                    } else {
                        convoy->recoil[i] = 1.0f - (convoy->recoilTimer[i] - 0.2f) * 1.25f;
                    }
                }
            }
            switch (convoy->state) {
                case CONVOY_STATE_INIT:
                    convoy->state = 1;
                case CONVOY_STATE_ALIVE:
                    L3d_CheckZone(convoy, dt, F5_PTR_GET(convoy->actor, CraftActor)->zones);
                    AiMove_Update(F5_PTR_GET(convoy->ai, AiRec), dt);
                    Convoy_UpdateSpin(convoy, dt);
                    Convoy_UpdateDrawFrames((ConvoyDrawVars *)convoy, dt);
                    ai_acquire_target(F5_PTR_GET(convoy->ai, AiRec), F5_PTR_GET(convoy->actor, CraftActor)->targetMode1, F5_PTR_GET(convoy->actor, CraftActor)->targetMode2, dt);
                    Convoy_UpdateMove((ConvoyMoveVars *)convoy, dt);
                    Convoy_UpdateFollowLeader((TurretObj *)convoy, dt);
                    break;
                case CONVOY_STATE_DYING: {
                    Vec3 pos;
                    Vec3 vel;
                    ObjBody sw;
                    s32 j;

                    Convoy_UpdateDrawFrames((ConvoyDrawVars *)convoy, dt);
                    switch (convoy->kind) {
                        case CONVOY_REBEL_TRANSPORT:
                        case CONVOY_CARGO: {
                            s32 pieces = (Rand_Next() & 1) + 2;

                            for (j = 0; j < pieces; j++) {
                                random_cone_dir(&pos, &vel, convoy->radius * 0.5f, 0x5A, 0, 0);
                                pos.x += convoy->pos.x + (convoy->fwd.x * convoy->radius) / 1.5f;
                                pos.y += convoy->pos.y + (convoy->fwd.y * convoy->radius) / 1.5f;
                                pos.z += convoy->pos.z + (convoy->fwd.z * convoy->radius) / 1.5f;
                                vec3_scale_random_range(&vel, 3.0f, 4.0f);
                                Sfx_SpawnDebris(&pos, &vel, 30.0f, 0.8f, 0.3f);
                                random_cone_dir(&pos, &vel, convoy->radius * 0.5f, 0x5A, 0, 0);
                                pos.x += convoy->pos.x - (convoy->fwd.x * convoy->radius) / 1.5f;
                                pos.y += convoy->pos.y - (convoy->fwd.y * convoy->radius) / 1.5f;
                                pos.z += convoy->pos.z - (convoy->fwd.z * convoy->radius) / 1.5f;
                                vec3_scale_random_range(&vel, 3.0f, 4.0f);
                                Sfx_SpawnDebris(&pos, &vel, 30.0f, 0.8f, 0.3f);
                            }
                            dust_cloud_emitter_spawn(convoy, 0xFFFF, 1.0f, 0.7f, 1.2f, 0.5f);
                            c_memcpy(&sw, convoy, 0x30);
                            sw.vel.x = convoy->radius * 0.4f;
                            sw.vel.y = convoy->radius * 0.4f;
                            sw.vel.z = convoy->radius * 0.9f;
                            shockwave_spawn_raw(2, &sw, 0, convoy->radius, convoy->radius * 1.5f, 0.35f);
                            shadow_spawn_static_decal(convoy, g_ConvoyShadow[convoy->kind].halfWidth * convoy->scale * 4.0f, g_ConvoyShadow[convoy->kind].halfLength * convoy->scale * 1.5f, 0xC);
                            break;
                        }
                        default: {
                            s16 r = Rand_Next();
                            s32 pieces = (s16)(r % 3) + 3;

                            for (j = 0; j < pieces; j++) {
                                random_cone_dir(&pos, &vel, convoy->radius * 0.5f, 0x5A, 0, 0);
                                pos.x += convoy->pos.x;
                                pos.y += convoy->pos.y;
                                pos.z += convoy->pos.z;
                                vec3_scale_random_range(&vel, 3.0f, 4.0f);
                                Sfx_SpawnDebris(&pos, &vel, 30.0f, 0.8f, 0.3f);
                            }
                            dust_cloud_emitter_spawn(convoy, 0xFFFF, 1.0f, 0.7f, 1.2f, 0.5f);
                            c_memcpy(&sw, convoy, 0x30);
                            sw.vel.x = convoy->radius * 0.8f;
                            sw.vel.y = convoy->radius * 0.4f;
                            sw.vel.z = convoy->radius * 0.8f;
                            shockwave_spawn_raw(2, &sw, 0, convoy->radius, convoy->radius * 1.5f, 0.35f);
                            shadow_spawn_static_decal(convoy, g_ConvoyShadow[convoy->kind].halfWidth * convoy->scale * 2.5f, g_ConvoyShadow[convoy->kind].halfLength * convoy->scale * 1.5f, 0xC);
                            break;
                        }
                    }
                    ion_spark_spawn(convoy, convoy->radius * 5.0f);
                    switch (convoy->kind) {
                        case CONVOY_REBEL_TRANSPORT:
                            sndAddEmitter(0, convoy, &convoy->vel, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
                            break;
                        case CONVOY_CARGO:
                            sndAddEmitter(0, convoy, &convoy->vel, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
                            break;
                        case CONVOY_REBEL_COMBAT:
                            sndAddEmitter(0, convoy, &convoy->vel, 24.0f, 0.5f, 0, 0x21, 0x7D, 0x50);
                            break;
                        default:
                            break;
                    }
                    actor_destroy(obj->id);
                    return 1;
                }
                default:
                    break;
            }
            if (level_obj_in_despawn_range(convoy) != 0 || F5_PTR_GET(convoy->actor, CraftActor)->removeWhenFar == 0) {
                convoy->farTicks = 0;
            } else {
                convoy->farTicks++;
                if (convoy->farTicks > 0x14) {
                    actor_destroy(obj->id);
                    return 1;
                }
            }
            actor_ai_despawn_if_flagged(F5_PTR_GET(convoy->ai, AiRec));
            if (block->glowsType != 0xFF) {
                Sfx_AnimateGlows(&block->glowsType, F5_PTR_GET(convoy->inst, ConvoyModelInst), *(f32 *)data);
            }
            break;
        }
        case MSG_DRAW: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            ConvoyAi *block = F5_PTR_GET(F5_PTR_GET(convoy->ai, AiRec)->vars, ConvoyAi);

            if (block->turnSoundOn != 0) {
                sndUpdateEmitter(block->turnSound, convoy, &convoy->vel, 0x7F);
            }
            if (convoy->engineOn != 0) {
                sndUpdateEmitter(convoy->engine, convoy, &convoy->vel, 0x7F);
            }
            if (Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(convoy->inst, ConvoyModelInst), convoy, convoy->radius) != 0 && block->glowsType != 0xFF) {
                model_flares_submit(&block->glowsType, F5_PTR_GET(convoy->inst, ConvoyModelInst), data);
            }
            if (F5_PTR_GET(convoy->shadow, Shadow) != NULL) {
                shadow_mesh_submit(F5_PTR_GET(args->drawList, void), F5_PTR_GET(args->view, void), convoy, F5_PTR_GET(convoy->shadow, Shadow));
            }
            break;
        }
        case MSG_HIT: {
            HitMsg *hit = (HitMsg *)data;
            if (ai_get_hp(F5_PTR_GET(convoy->ai, AiRec)) > 0) {
                weapon_hit_fx_spawn(data);
                switch (convoy->kind) {
                    case CONVOY_REBEL_TRANSPORT:
                        sndAddEmitter(0, convoy, &convoy->vel, 20.0f, 0.5f, 0, 0x29, 0x78, 0x50);
                        break;
                    case CONVOY_CARGO:
                        sndAddEmitter(0, convoy, &convoy->vel, 20.0f, 0.5f, 0, 0x29, 0x78, 0x50);
                        break;
                    case CONVOY_REBEL_COMBAT:
                        sndAddEmitter(0, convoy, &convoy->vel, 20.0f, 0.5f, 0, 0x29, 0x78, 0x50);
                        break;
                    default:
                        break;
                }
                if (ai_get_faction(F5_PTR_GET(convoy->ai, AiRec)) == 1 && g_InFrontend == 0) {
                    Speech_Stub(0x1F4);
                }
                if (ai_sub_hp(F5_PTR_GET(convoy->ai, AiRec), hit->damage) <= 0) {
                    ConvoyAi *block;
                    convoy->state = 2;
                    actor_list_remove(convoy->objNode, obj);
                    actor_list_remove(convoy->targetNode, obj);
                    actor_list_remove(convoy->sideNode, obj);
                    if (convoy->radarNode != 0xFFFF) {
                        actor_list_remove(convoy->radarNode, obj);
                    }
                    actor_list_add(g_ObjListIds[0xA], obj);
                    Actor_ApplyFlags(F5_PTR_GET(convoy->actor, CraftActor)->ev78, F5_PTR_GET(convoy->actor, CraftActor)->ev7C, F5_PTR_GET(convoy->actor, CraftActor)->ev70, F5_PTR_GET(convoy->actor, CraftActor)->ev74, F5_PTR_GET(convoy->actor, CraftActor)->ev80, F5_PTR_GET(convoy->actor, CraftActor)->ev84);
                    Ai_CountMode1(obj);
                    ai_clear_target(F5_PTR_GET(convoy->ai, AiRec));
                    actor_entry_mark_dead(obj);
                    block = F5_PTR_GET(F5_PTR_GET(convoy->ai, AiRec)->vars, ConvoyAi);
                    if (block->turnSoundOn == 1) {
                        block->turnSoundOn = 0;
                        _sndRemoveEmitter(block->turnSound);
                    }
                    if (convoy->engineOn == 1) {
                        convoy->engineOn = 0;
                        _sndRemoveEmitter(convoy->engine);
                    }
                } else if (g_CurrentLevelId != 0x14 && hit->shooterId != 0xFFFF && ai_get_faction(F5_PTR_GET(convoy->ai, AiRec)) == 0 && hit->shooterId == (Player_GetObjId(0) & 0xFFFF) && g_ConvoyComplainTime < g_MissionTime) {
                    g_ConvoyComplainTime = g_MissionTime + 20.0f;
                    Speech_Queue(0x217, 0x73, 0, 0.0f);
                }
            }
            if (hit->sourceId != 0xFFFF) {
                actor_destroy(hit->sourceId);
            }
            break;
        }
        case MSG_NOTE: {
            NoteMsg *note = (NoteMsg *)data;
            AiRec *ai = F5_PTR_GET(convoy->ai, AiRec);
            switch (note->kind) {
                case NOTE_PATH_WAIT:
                    ai_path_set_trail_params(F5_PTR_GET(convoy->ai, AiRec), note->param.waitTime, note->waitFlag, note->waitFlagValue, note->waitCounter, note->waitCount);
                    break;
                case NOTE_CLIP_SPEED:
                case NOTE_WALK:
                    break;
                case NOTE_SIDE:
                    if (ai_get_hp(ai) > 0) {
                        actor_list_remove(convoy->targetNode, obj);
                        convoy->targetNode = actor_list_add(g_ObjListIds[note->param.side == 1 ? 0x17 : 0x16], obj);
                        actor_list_remove(convoy->sideNode, obj);
                        convoy->sideNode = actor_list_add(g_ObjListIds[note->param.side == 1 ? 7 : 9], obj);
                        if (convoy->radarNode != 0xFFFF) {
                            actor_list_remove(convoy->radarNode, obj);
                            if (F5_PTR_GET(convoy->actor, CraftActor)->inRadarList != 0) {
                                convoy->radarNode = actor_list_add(g_ObjListIds[note->param.side == 1 ? 0xD : 0xC], obj);
                            }
                        }
                        Ai_SetMode(F5_PTR_GET(convoy->ai, AiRec), note->param.side);
                    }
                    break;
                default:
                    break;
            }
            break;
        }
        case MSG_FORWARD_HIT:
            Ai_ForwardHit(obj, data);
            break;
        default:
            break;
    }
    return 1;
}

void Convoy_ResetLevel(void) {
    g_ConvoyComplainTime = 0.0f;
}
