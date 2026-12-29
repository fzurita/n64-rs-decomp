/* Merged Pure-C TU: ovl0/fx/craft_collision (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

enum AttackCraftKind {
    ATTACKCRAFT_ASSAULT_BOAT = 0,
    ATTACKCRAFT_WAVESKIMMER  = 1
};

enum AttackCraftTurretSlot {
    ATTACKCRAFT_TURRET_FRONT = 0,
    ATTACKCRAFT_TURRET_REAR  = 1
};

enum AttackCraftState {
    ATTACKCRAFT_STATE_INIT  = 0,
    ATTACKCRAFT_STATE_ALIVE = 1,
    ATTACKCRAFT_STATE_DYING = 2
};

typedef struct {
    u8 pad0[0x6C];
    u8 health[0x24];
    f32 splineSpeed;
    u8 pad94[0x14];
    s32 side;
    u8 padAC[0xC];
    f32 cone;
    f32 range;
    f32 trackSpeed;
    f32 playerCone;
    f32 playerRange;
    f32 gunPeriod;
    f32 gunPause;
    f32 gunShots;
    f32 gunVariance;
} AttackCraftResetActor;
typedef struct {
    u8 pad0[0x34];
    F5_PTR_CELL(AttackCraftResetActor) actor;
    F5_PTR_CELL(void) ai;
    u8 pad3C[0x38];
    s32 yaw[2];
    s32 pitch[2];
    u8 pad84[0x15];
    u8 kind;
    s8 state;
    s8 flags9B;
    f32 trackingSpeed;
    f32 moveSpeed;
    f32 flash[2];
    s32 recoil[2];
} AttackCraftResetVars;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(AttackCraftResetVars) data;
} AttackCraftResetObj;
typedef struct {
    u8 data[0x30];
} GunFrameBuf;
typedef struct {
    u8 pad0[0xDC];
    f32 aimTurn;
} AttackCraftAimActor;
typedef struct {
    u8 pad0[0x24];
    u8 vel[0xC];
    F5_PTR_CELL(void) inst;
    F5_PTR_CELL(AttackCraftAimActor) actor;
    F5_PTR_CELL(void) ai;
    u8 pad3C[0x5D];
    u8 kind;
    u8 pad9A[0xA];
    f32 flash0;
    f32 flash1;
} AttackCraftGunVars;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(AttackCraftGunVars) data;
} AttackCraftGunObj;
typedef struct {
    u8 spreadA[0xC];
    u8 spreadB[0xC];
    union {
        struct {
            f32 speedA;
            f32 speedB;
        } f;
        f32 leadSpeed[2];
    } speed;
} AttackCraftGunCfg;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
typedef struct {
    f32 m[12];
} Mat34;
typedef struct {
    Vec3 pos;
    Vec3 dir;
    Vec3 up;
    Vec3 right;
} AttackCraftBody;
typedef struct {
    AttackCraftBody tf;
    u8 pad30[8];
    F5_PTR_CELL(void) ai;
    u8 pad3C[0x38];
    f32 yaw[2];
    f32 pitch[2];
    u8 pad84[0x15];
    u8 kind;
} AttackCraftFollowVars;
typedef struct {
    u8 pad0[0xC];
    Vec3 fwd;
    u8 pad18[0x20];
    F5_PTR_CELL(void) ai;
    u8 pad3C[0x34];
    f32 scale;
    f32 yaw[2];
    f32 pitch[2];
    u8 pad84[0x15];
    u8 kind;
    u8 pad9A[2];
    f32 trackingSpeed;
} Obj;
typedef struct {
    F5_PTR_CELL(void) swivel[2];
    F5_PTR_CELL(void) barrel[2];
    F5_PTR_CELL(void) slide[2];
    Vec3 aimOfs[2];
    f32 baseAngle[2];
    f32 yawMax[2];
    f32 yawMin[2];
    f32 pitchMax[2];
    f32 pitchMin[2];
    f32 recoilScale[2];
} AttackCraftAimCfg;
typedef struct {
    u8 pad0[0x1C];
    f32 mat[12];
} ModelNodeMtx;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3 pivot;
    Vec3 scale;
    f32 rot[4];
    Vec3 trans;
} ModelNodeRest;
typedef struct {
    u8 pad0[0x30];
    F5_PTR_CELL(u8) model;
    u8 pad34[4];
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(ModelNodeMtx) partA[2];
    F5_PTR_CELL(ModelNodeMtx) partB[2];
    F5_PTR_CELL(ModelNodeMtx) partC[2];
    F5_PTR_CELL(ModelNodeRest) animA[2];
    F5_PTR_CELL(ModelNodeRest) animB[2];
    F5_PTR_CELL(ModelNodeRest) animC[2];
    u8 pad6C[4];
    f32 scale;
    f32 yaw[2];
    f32 pitch[2];
    u8 pad84[0x15];
    u8 kind;
    u8 pad9A[0x12];
    f32 recoil[2];
} AttackCraftDrawVars;
typedef struct {
    Vec3 pos;
    Vec3 dir;
    Vec3 up;
    Vec3 vel;
    F5_PTR_CELL(void) inst;
    u8 pad34[0x38];
    f32 radius;
    f32 scale;
    u8 pad74[0x25];
    u8 kind;
} AttackCraftFxVars;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
} ObjBody;
typedef struct {
    u8 pad0[0x20];
    F5_PTR_CELL(void) lod2;
    u8 pad24[0x10];
    f32 radius;
    u8 pad38[0xC];
    f32 sphereScale;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(void) lodDist;
    u8 pad8[0x20];
    Mat34 local;
} ModelInst;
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
} AttackCraftShadowInfo;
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
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(CraftActor) actor;
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(void) swivel[2];
    F5_PTR_CELL(void) barrel[2];
    F5_PTR_CELL(void) slide[2];
    F5_PTR_CELL(void) swivelInfo[2];
    F5_PTR_CELL(void) barrelInfo[2];
    F5_PTR_CELL(void) slideInfo[2];
    f32 radius;
    f32 scale;
    u8 pad74[0x10];
    f32 hoverPhase;
    f32 hoverRate;
    F5_PTR_CELL(Shadow) shadow;
    u16 objNode;
    u16 targetNode;
    u16 sideNode;
    u16 radarNode;
    s8 farTicks;
    u8 kind;
    u8 state;
    u8 pad9B[5];
    f32 moveSpeed;
    f32 recoilTimer[2];
    f32 recoil[2];
    u8 engine[0x44];
    u8 engineOn;
    u8 engineVolume;
    u8 padFA[2];
    f32 wakeTimer;
    u8 glowsType;
    u8 glowsRest[0x37];
} AttackCraftVars;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(AttackCraftVars) data;
    F5_PTR_CELL(AttackCraftVars) frame;
    F5_PTR_CELL(ModelInst) inst;
    u8 pad10[6];
    u16 id;
} GameObj;
typedef struct {
    F5_PTR_CELL(void) view;
    u8 pad4[4];
    F5_PTR_CELL(void) drawList;
} DrawMsgArgs;
typedef struct {
    u16 sourceId;
    u8 pad2[4];
    u16 damage;
} HitMsg;
typedef struct {
    union {
        s32 i;
        f32 f;
    } a0;
    union {
        s32 i;
        f32 f;
    } a1;
    union {
        f32 f;
        struct {
            u8 b8;
            u8 b9;
            u8 bA;
            u8 padB;
        } b;
    } a2;
    f32 a3;
    u8 b10;
    u8 pad11[7];
    u8 kind;
} NoteMsg;

extern s32 g_Difficulty;
extern Vec3 g_attackcraft_forward;
extern u8 g_InFrontend;
extern u8 g_ExpansionPakPresent;
extern s32 g_CurrentLevelId;
extern u16 g_ObjListIds[];
extern s32 g_attackcraft_lod_dist_1;
extern s32 g_attackcraft_lod_dist_2;
extern AttackCraftShadowInfo g_AttackCraftShadow[];
extern AttackCraftGunCfg g_AttackCraftGuns[];
extern AttackCraftAimCfg g_AttackCraftAim[];

extern u8 ai_check_line_of_fire(void *, void *, void *, f32 *);
extern u16 ai_fire_projectile(void *, s32, void *, void *, u8, f32, f32);
extern void ai_turn_toward_lead_target(void *, void *, f32, f32);
extern void hal_MtxTransformPoint(void *, void *, void *);
extern s32 hob_inst_get_hardpoint(void *, const char *, s32, void *, void *, s32);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void sincos_rotate_buffer_apply(void *, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern s32 sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern void vec3_add_inplace(void *, f32, f32, f32);

extern s32 Ai_InitHealth(void *, void *, void *);
extern void Ai_SetMode(void *, s32);
extern void ai_target_cone_init(void *, f32, f32, f32, f32);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern u8 ai_has_valid_target(void *);
extern s32 ai_is_target_in_alt_cone(void *);
extern void ai_update_weapon(void *, f32, f32, s32);
extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
extern void hal_MtxInverse(Mat34 *, Mat34 *);
extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_fill_b(Mat34 *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
extern f32 vec3_length(Vec3 *);
extern f32 hal_VecNormalize(void *);
extern f32 hal_VecNormalizeTo(Vec3 *, Vec3 *);
extern f32 three_component_dot_product(Vec3 *, Vec3 *);
extern u8 ai_is_target_in_cone(void *);
extern void * ai_get_target_pose(void *, void *);
extern void ai_predict_target_pos(Obj *, Vec3 *, f32, Vec3 *);
extern void hal_MtxIdentity(f32 *);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void quat_to_matrix_convert_b(void *, void *);
extern s32 ai_get_hp(void *);
extern double fabs(double);
extern s32 Rand_Next(void);
extern void Shockwave_Spawn(void *);
extern void ion_spark_spawn(void *, f32);
extern void coll_model_world_center_get(void *, void *);
extern void random_cone_dir(void *, void *, f32, s32, s32, s32);
extern void vec3_scale_random_range(void *, f32, f32);
extern void Sfx_SpawnDebris(void *, void *, f32, f32, f32);
extern void shockwave_spawn(s32, void *, void *, void *, f32, f32, f32, f32);
extern void water_splash_spawn(void *, f32, f32, f32, f32, f32);
extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern void rot_matrix_angle_fill(Mat34 *, f32);
extern void hal_MtxSetScale(Mat34 *, f32, f32, f32);
extern f32 __sinf(f32);
extern u16 actor_list_add(u16, GameObj *);
extern void actor_list_remove(u16, GameObj *);
extern void actor_destroy(u16);
extern void *Actor_Find(u8 *);
extern s32 level_obj_in_despawn_range(AttackCraftVars *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, ModelInst *, AttackCraftVars *, f32);
extern void *hob_inst_find_node_by_name(ModelInst *, void *, void *);
extern void pose_set_euler(AttackCraftVars *, f32, f32, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern Shadow *shadow_mesh_alloc(f32, f32, u16);
extern void shadow_mesh_submit(void *, void *, AttackCraftVars *, Shadow *);
extern s32 Sfx_AttachCraftGlows(void *, void *);
extern void model_flares_submit(void *, ModelInst *, void *);
extern void Sfx_FreeGlows(void *, ModelInst *);
extern void Sfx_AnimateGlows(void *, ModelInst *, f32);
extern void weapon_hit_fx_spawn(void *);
extern void craft_wake_spawn(u16, void *, f32, f32, f32, f32, f32, Vec3 *, f32);
extern void sndAddEmitterEx(void *, AttackCraftVars *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
extern s32 _sndRemoveEmitter(void *);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern s32 L3d_CheckZone(void *, f32, void *);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(void *);
extern void Speech_Stub(s32);
extern s32 Ai_ForwardHit(void *, void *);
extern s32 ai_acquire_target(void *, s32, s32, f32);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern s32 ai_sub_hp(void *, s32);
extern F5_RET_ABI(s16, s32) ai_get_faction(void *);
extern void ai_clear_target(void *);
extern void actor_entry_mark_dead(GameObj *);
extern void Ai_CountMode1(GameObj *);
extern s32 ai_path_attach_ex(void *, void *, f32, f32, f32, f32, f32);
extern f32 ai_path_set_hover_height(void *, f32);
extern void AiMove_Update(void *, f32);
extern s32 ai_path_set_trail_params(void *, f32, u8, u8, u8, s32);
extern void ai_path_update_flags(void *, s32, s32);
extern void ai_path_set_speed(void *, f32, f32, f32, u8);
s32 AttackCraft_AimGun_A(AttackCraftGunObj *obj);
s32 AttackCraft_AimGun_B(AttackCraftGunObj *obj);
s32 AttackCraft_AimGun_C(AttackCraftGunObj *obj);

void AttackCraft_OnAiReset(AttackCraftResetObj *obj) {
    AttackCraftResetVars *s1 = F5_PTR_GET(obj->data, AttackCraftResetVars);
    AttackCraftResetActor *s2 = F5_PTR_GET(s1->actor, AttackCraftResetActor);
    s32 i;
    s32 off;
    AttackCraftResetActor *p;

    s1->state = 0;
    for (i = 0; i < 2; i++) {
        s1->yaw[i] = 0;
        s1->pitch[i] = 0;
        s1->flash[i] = 1.0f;
        s1->recoil[i] = 0;
    }
    s1->flags9B = 0;
    s1->moveSpeed = F5_PTR_GET(s1->actor, AttackCraftResetActor)->splineSpeed;
    Ai_InitHealth(F5_PTR_GET(s1->ai, void), F5_PTR_GET(s1->actor, AttackCraftResetActor)->health, F5_PTR_GET(s1->actor, AttackCraftResetActor));
    Ai_SetMode(F5_PTR_GET(s1->ai, void), F5_PTR_GET(s1->actor, AttackCraftResetActor)->side);
    off = g_Difficulty * 4;
    s1->trackingSpeed = F5_PTR(AttackCraftResetActor, (u32)off + F5_PTR_ADDR(F5_PTR_GET(s1->actor, AttackCraftResetActor)))->trackSpeed;
    p = F5_PTR(AttackCraftResetActor, (u32)off + F5_PTR_ADDR(F5_PTR_GET(s1->actor, AttackCraftResetActor)));
    ai_target_cone_init(F5_PTR_GET(s1->ai, void), p->cone, p->range, p->playerCone, p->playerRange);
    switch (s1->kind) {
    case ATTACKCRAFT_ASSAULT_BOAT:
        ai_set_weapon_slot(F5_PTR_GET(s1->ai, void), s2->gunPeriod, s2->gunPause, s2->gunShots, s2->gunVariance, (void *)&AttackCraft_AimGun_A, 0, g_AttackCraftGuns[s1->kind].speed.f.speedA, 15.0f, 0.0f);
        ai_set_weapon_slot(F5_PTR_GET(s1->ai, void), s2->gunPeriod, s2->gunPause, s2->gunShots, s2->gunVariance, (void *)&AttackCraft_AimGun_B, 1, g_AttackCraftGuns[s1->kind].speed.f.speedB, 15.0f, 0.0f);
        break;
    case ATTACKCRAFT_WAVESKIMMER:
        ai_set_weapon_slot(F5_PTR_GET(s1->ai, void), s2->gunPeriod, s2->gunPause, s2->gunShots, s2->gunVariance, (void *)&AttackCraft_AimGun_C, 0, g_AttackCraftGuns[s1->kind].speed.f.speedA, 15.0f, 0.0f);
        break;
    }
}

s32 AttackCraft_AimGun_A(AttackCraftGunObj *obj) {
    GunFrameBuf frame0;
    GunFrameBuf frame1;
    GunFrameBuf baseFrame;
    f32 dist0;
    f32 dist1;
    f32 aim;
    AttackCraftGunVars *s2 = F5_PTR_GET(obj->data, AttackCraftGunVars);
    hob_inst_get_hardpoint(F5_PTR_GET(s2->inst, void), "b_c", 0, &frame0, &baseFrame, 0);
    hob_inst_get_hardpoint(F5_PTR_GET(s2->inst, void), "b_c", 1, &frame1, &baseFrame, 1);
    aim = F5_PTR(AttackCraftAimActor, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(s2->actor, AttackCraftAimActor)))->aimTurn;
    if (aim != 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(s2->ai, void), &frame0, g_AttackCraftGuns[s2->kind].speed.f.speedA, aim);
        ai_turn_toward_lead_target(F5_PTR_GET(s2->ai, void), &frame1, g_AttackCraftGuns[s2->kind].speed.f.speedA, aim);
    }
    if (ai_check_line_of_fire(F5_PTR_GET(s2->ai, void), &frame0, NULL, &dist0) == 1 &&
        ai_check_line_of_fire(F5_PTR_GET(s2->ai, void), &frame1, NULL, &dist1) == 1) {
        s2->flash0 = 0.0f;
        ai_fire_projectile(F5_PTR_GET(s2->ai, void), 2, &frame0, &g_AttackCraftGuns[s2->kind], 1, g_AttackCraftGuns[s2->kind].speed.f.speedA, dist0);
        ai_fire_projectile(F5_PTR_GET(s2->ai, void), 2, &frame1, &g_AttackCraftGuns[s2->kind], 0, g_AttackCraftGuns[s2->kind].speed.f.speedA, dist1);
        sndAddEmitter(0, s2, s2->vel, 14.0f, 0.1f, 0, 0x1C, 0x78, 0x28);
    }
    return 0;
}

s32 AttackCraft_AimGun_B(AttackCraftGunObj *obj) {
    AttackCraftGunVars *s0 = F5_PTR_GET(obj->data, AttackCraftGunVars);
    GunFrameBuf frame;
    f32 dist;
    f32 f;
    u8 res;

    hob_inst_get_hardpoint(F5_PTR_GET(s0->inst, void), "a", 0, &frame, 0, 0);
    f = F5_PTR(AttackCraftAimActor, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(s0->actor, AttackCraftAimActor)))->aimTurn;
    if (f != 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(s0->ai, void), &frame, g_AttackCraftGuns[s0->kind].speed.f.speedB, f);
    }
    res = ai_check_line_of_fire(F5_PTR_GET(s0->ai, void), &frame, (void *)1, &dist);
    if (res == 1) {
        s0->flash1 = 0.0f;
        ai_fire_projectile(F5_PTR_GET(s0->ai, void), 2, &frame, g_AttackCraftGuns[s0->kind].spreadB, res, g_AttackCraftGuns[s0->kind].speed.f.speedB, dist);
        sndAddEmitter(0, s0, s0->vel, 14.0f, 0.1f, 0, 0x1C, 0x78, 0x28);
    }
    return 0;
}

s32 AttackCraft_AimGun_C(AttackCraftGunObj *obj) {
    AttackCraftGunVars *s1 = F5_PTR_GET(obj->data, AttackCraftGunVars);
    GunFrameBuf frame0;
    GunFrameBuf frame1;
    f32 dist0;
    f32 dist1;
    f32 f;
    s32 res1;
    s32 res2;

    hob_inst_get_hardpoint(F5_PTR_GET(s1->inst, void), "a", 0, &frame0, 0, 0);
    hob_inst_get_hardpoint(F5_PTR_GET(s1->inst, void), "b", 0, &frame1, 0, 0);
    f = F5_PTR(AttackCraftAimActor, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(F5_PTR_GET(s1->actor, AttackCraftAimActor)))->aimTurn;
    if (f != 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(s1->ai, void), &frame0, g_AttackCraftGuns[s1->kind].speed.f.speedA, f);
        ai_turn_toward_lead_target(F5_PTR_GET(s1->ai, void), &frame1, g_AttackCraftGuns[s1->kind].speed.f.speedB, f);
    }
    res1 = ai_check_line_of_fire(F5_PTR_GET(s1->ai, void), &frame0, NULL, &dist0);
    if (res1 == 1) {
        res2 = ai_check_line_of_fire(F5_PTR_GET(s1->ai, void), &frame1, NULL, &dist1);
        if (res2 == 1) {
            s1->flash0 = 0.0f;
            s1->flash1 = 0.0f;
            ai_fire_projectile(F5_PTR_GET(s1->ai, void), 2, &frame0, g_AttackCraftGuns[s1->kind].spreadA, res2, g_AttackCraftGuns[s1->kind].speed.f.speedA, dist0);
            ai_fire_projectile(F5_PTR_GET(s1->ai, void), 2, &frame1, g_AttackCraftGuns[s1->kind].spreadB, 0, g_AttackCraftGuns[s1->kind].speed.f.speedB, dist1);
            sndAddEmitter(0, s1, s1->vel, 14.0f, 0.1f, 0, 0x1C, 110, 40);
        }
    }
    return 0;
}

void AttackCraft_UpdateFollowLeader(AttackCraftFollowVars *acraft, f32 dt) {
    AttackCraftBody saved;
    Mat34 mat;
    s32 i;
    u8 res;

    for (i = 0; i < 2; i++) {
        if (ai_has_valid_target(F5_PTR_GET(acraft->ai, void)) == 1) {
            saved = acraft->tf;
            sincos_rotate_buffer_apply(&mat, acraft->pitch[i] + g_AttackCraftAim[acraft->kind].baseAngle[i]);
            rot_matrix_angle_neg_call(&mat, acraft->yaw[i]);
            hal_MtxTransformPoint(&mat, &saved.dir, &acraft->tf.dir);
            hal_MtxTransformPoint(&mat, &saved.up, &acraft->tf.up);
            switch (acraft->kind) {
            case ATTACKCRAFT_ASSAULT_BOAT:
            case ATTACKCRAFT_WAVESKIMMER:
                res = ai_is_target_in_alt_cone(F5_PTR_GET(acraft->ai, void));
                break;
            default:
                acraft->tf = saved;
                continue;
            }
            if (res == 1) {
                switch (i) {
                case ATTACKCRAFT_TURRET_FRONT:
                    ai_update_weapon(F5_PTR_GET(acraft->ai, void), dt, 0.0f, 0);
                    break;
                case ATTACKCRAFT_TURRET_REAR:
                    ai_update_weapon(F5_PTR_GET(acraft->ai, void), dt, 0.0f, 1);
                    break;
                }
            }
            acraft->tf = saved;
        }
    }
}

static inline f32 SignedAngleXZ(Vec3 *v1, Vec3 *v2) {
    f32 angle;
    Vec3 cross;
    Vec3 a;
    Vec3 b;

    angle = math_acos_via_asin_complement(three_component_dot_product(v1, v2) / (vec3_length(v1) * vec3_length(v2))) * 57.29578f;
    a = *v1;
    a.y = 0.0f;
    b = *v2;
    b.y = 0.0f;
    hal_VecCross(&cross, &a, &b);
    if (!(cross.y >= 0.0f)) {
        angle = -angle;
    }
    return angle;
}

static inline f32 SignedAnglePitch(Vec3 *v1, Vec3 *v2) {
    f32 angle;

    angle = math_acos_via_asin_complement(three_component_dot_product(v1, v2) / (vec3_length(v1) * vec3_length(v2))) * 57.29578f;
    if (!(v2->y <= 0.0f)) {
        angle = -angle;
    }
    return angle;
}

void AttackCraft_UpdateMove(Obj *acraft, f32 dt) {
    s32 i;
    Mat34 m0;
    Mat34 m1;
    Vec3 dir;
    Vec3 cur;
    Vec3 leadPos;
    Mat34 tgtFrame;

    for (i = 0; i < 2; i++) {
        u8 hasTarget;

        pose_to_mtx34_scaled(&m0, acraft, 1.0f);
        hal_MtxInverse(&m1, &m0);
        if (acraft->kind != 0) {
            hasTarget = 0;
            if (ai_has_valid_target(F5_PTR_GET(acraft->ai, void)) == 1) {
                hasTarget = (ai_is_target_in_cone(F5_PTR_GET(acraft->ai, void)) == 1);
            }
        } else {
            switch (i) {
                case ATTACKCRAFT_TURRET_FRONT:
                    hasTarget = 0;
                    if (ai_has_valid_target(F5_PTR_GET(acraft->ai, void)) == 1) {
                        hasTarget = (ai_is_target_in_cone(F5_PTR_GET(acraft->ai, void)) == 1);
                    }
                    break;
                case ATTACKCRAFT_TURRET_REAR:
                    hasTarget = 0;
                    dir = acraft->fwd;
                    acraft->fwd.x = -acraft->fwd.x;
                    acraft->fwd.y = -acraft->fwd.y;
                    acraft->fwd.z = -acraft->fwd.z;
                    if (ai_has_valid_target(F5_PTR_GET(acraft->ai, void)) == 1) {
                        hasTarget = (ai_is_target_in_cone(F5_PTR_GET(acraft->ai, void)) == 1);
                    }
                    acraft->fwd = dir;
                    break;
                default:
                    continue;
            }
        }
        if (hasTarget == 1) {
            f32 angle;

            ai_predict_target_pos(acraft, ai_get_target_pose(F5_PTR_GET(acraft->ai, void), &tgtFrame), g_AttackCraftGuns[acraft->kind].speed.leadSpeed[i], &leadPos);
            hal_MtxTransformPoint(&m1, &leadPos, &cur);
            cur.x += g_AttackCraftAim[acraft->kind].aimOfs[i].x * acraft->scale;
            cur.y += g_AttackCraftAim[acraft->kind].aimOfs[i].y * acraft->scale;
            cur.z += g_AttackCraftAim[acraft->kind].aimOfs[i].z * acraft->scale;
            hal_VecNormalizeTo(&dir, &cur);
            sincos_rotate_buffer_apply(&m0, acraft->pitch[i] + g_AttackCraftAim[acraft->kind].baseAngle[i]);
            rot_matrix_angle_neg_call(&m0, acraft->yaw[i]);
            hal_MtxTransformPoint(&m0, &g_attackcraft_forward, &cur);
            angle = math_acos_via_asin_complement(three_component_dot_product(&cur, &dir)) * 57.29578f;
            if (angle > 0.001f) {
                f32 maxTurn;
                union {
                    Vec3 v;
                    struct {
                        s32 ix;
                        f32 y;
                        f32 z;
                    } raw;
                } axis;
                Quat q;
                f32 yaw;
                f32 pitch;

                maxTurn = acraft->trackingSpeed * (dt * 30.0f);
                if (maxTurn < angle) {
                    angle = maxTurn;
                }
                hal_VecCross(&axis.v, &cur, &dir);
                hal_VecNormalize(&axis.v);
                quat_from_unit_axis_angle(&q, &axis.v, angle);
                quat_rotate_vector(&q, &cur, &dir);
                axis.v.y = 0.0f;
                axis.v.x = dir.x;
                axis.v.z = dir.z;
                yaw = SignedAngleXZ(&g_attackcraft_forward, &axis.v);
                rot_matrix_angle_fill_b(&m0, -yaw + g_AttackCraftAim[acraft->kind].baseAngle[i]);
                hal_MtxTransformPoint(&m0, &dir, &axis.v);
                axis.raw.ix = 0;
                acraft->yaw[i] = yaw + g_AttackCraftAim[acraft->kind].baseAngle[i];
                pitch = SignedAnglePitch(&g_attackcraft_forward, &axis.v);
                acraft->pitch[i] = pitch + g_AttackCraftAim[acraft->kind].baseAngle[i];
                if (g_AttackCraftAim[acraft->kind].baseAngle[i] == 0.0f) {
                    if (acraft->yaw[i] > g_AttackCraftAim[acraft->kind].yawMax[i]) {
                        acraft->yaw[i] = g_AttackCraftAim[acraft->kind].yawMax[i];
                    } else if (acraft->yaw[i] < g_AttackCraftAim[acraft->kind].yawMin[i]) {
                        acraft->yaw[i] = g_AttackCraftAim[acraft->kind].yawMin[i];
                    }
                    if (acraft->pitch[i] > g_AttackCraftAim[acraft->kind].pitchMax[i]) {
                        acraft->pitch[i] = g_AttackCraftAim[acraft->kind].pitchMax[i];
                    } else if (acraft->pitch[i] < g_AttackCraftAim[acraft->kind].pitchMin[i]) {
                        acraft->pitch[i] = g_AttackCraftAim[acraft->kind].pitchMin[i];
                    }
                } else {
                    if (acraft->yaw[i] > 180.0f) {
                        if (360.0f - acraft->yaw[i] > g_AttackCraftAim[acraft->kind].yawMax[i]) {
                            acraft->yaw[i] = 360.0f - g_AttackCraftAim[acraft->kind].yawMax[i];
                        }
                    } else {
                        if (acraft->yaw[i] > g_AttackCraftAim[acraft->kind].yawMax[i]) {
                            acraft->yaw[i] = g_AttackCraftAim[acraft->kind].yawMax[i];
                        }
                    }
                    if (acraft->pitch[i] > 180.0f) {
                        if (360.0f - acraft->pitch[i] > g_AttackCraftAim[acraft->kind].pitchMax[i]) {
                            acraft->pitch[i] = 360.0f - g_AttackCraftAim[acraft->kind].pitchMax[i];
                        }
                    } else {
                        if (-acraft->pitch[i] < g_AttackCraftAim[acraft->kind].pitchMin[i]) {
                            acraft->pitch[i] = -g_AttackCraftAim[acraft->kind].pitchMin[i];
                        }
                    }
                }
            }
        } else {
            Mat34 m2;
            Vec3 dir2;
            Vec3 cur2;
            f32 angle;

            sincos_rotate_buffer_apply(&m2, acraft->pitch[i]);
            rot_matrix_angle_neg_call(&m2, acraft->yaw[i]);
            hal_MtxTransformPoint(&m2, &g_attackcraft_forward, &cur2);
            angle = math_acos_via_asin_complement(three_component_dot_product(&g_attackcraft_forward, &cur2)) * 57.29578f;
            if (angle > 0.001f) {
                f32 maxTurn;
                union {
                    Vec3 v;
                    struct {
                        s32 ix;
                        f32 y;
                        f32 z;
                    } raw;
                } axis;
                Quat q;
                f32 yaw;

                maxTurn = acraft->trackingSpeed * (dt * 30.0f);
                if (maxTurn < angle) {
                    angle = maxTurn;
                }
                hal_VecCross(&axis.v, &cur2, &g_attackcraft_forward);
                hal_VecNormalize(&axis.v);
                quat_from_unit_axis_angle(&q, &axis.v, angle);
                do {
                quat_rotate_vector(&q, &cur2, &dir2);
                axis.v.y = 0.0f;
                axis.v.x = dir2.x;
                axis.v.z = dir2.z;
                yaw = SignedAngleXZ(&g_attackcraft_forward, &axis.v);
                } while (0);
                rot_matrix_angle_fill_b(&m2, -yaw);
                hal_MtxTransformPoint(&m2, &dir2, &axis.v);
                axis.raw.ix = 0;
                acraft->yaw[i] = yaw;
                acraft->pitch[i] = SignedAnglePitch(&g_attackcraft_forward, &axis.v);
            }
        }
    }
}

static inline void model_node_pre_xform(f32 *m, ModelNodeRest *a) {
    hal_MtxIdentity(m);
    if ((a->flags & 1) != 0) {
        vec3_add_inplace(m, -a->pivot.x, -a->pivot.y, -a->pivot.z);
    }
    if ((a->flags & 2) != 0) {
        matrix_scale_mul(m, a->scale.x, a->scale.y, a->scale.z);
    }
    if ((a->flags & 4) != 0) {
        quat_to_matrix_convert_b(m, a->rot);
    }
}

static inline void model_node_post_xform(f32 *m, ModelNodeRest *a) {
    if ((a->flags & 9) == 9) {
        vec3_add_inplace(m, a->trans.x + a->pivot.x, a->trans.y + a->pivot.y, a->trans.z + a->pivot.z);
    } else if ((a->flags & 9) == 8) {
        vec3_add_inplace(m, a->trans.x, a->trans.y, a->trans.z);
    } else if ((a->flags & 1) != 0) {
        vec3_add_inplace(m, a->pivot.x, a->pivot.y, a->pivot.z);
    }
}

void AttackCraft_UpdateDrawFrames(AttackCraftDrawVars *acraft, f32 dt) {
    s32 i;

    pose_to_mtx34_scaled(F5_PTR_GET(acraft->model, u8) + 0x28, acraft, acraft->scale);
    if (ai_get_hp(F5_PTR_GET(acraft->ai, void)) > 0) {
        for (i = 0; i < 2; i++) {
            if (F5_PTR_GET(acraft->partA[i], ModelNodeMtx) != NULL) {
                f32 *m = F5_PTR_GET(acraft->partA[i], ModelNodeMtx)->mat;
                ModelNodeRest *a = F5_PTR_GET(acraft->animA[i], ModelNodeRest);
                model_node_pre_xform(m, a);
                rot_matrix_angle_neg_call(m, acraft->yaw[i]);
                model_node_post_xform(m, a);
            }
            if (F5_PTR_GET(acraft->partB[i], ModelNodeMtx) != NULL) {
                f32 *m = F5_PTR_GET(acraft->partB[i], ModelNodeMtx)->mat;
                ModelNodeRest *a = F5_PTR_GET(acraft->animB[i], ModelNodeRest);
                model_node_pre_xform(m, a);
                if (F5_PTR_GET(acraft->partC[i], ModelNodeMtx) == NULL) {
                    vec3_add_inplace(m, 0.0f, 0.0f, -acraft->recoil[i] * g_AttackCraftAim[acraft->kind].recoilScale[i]);
                }
                sincos_rotate_buffer_scaled(m, acraft->pitch[i]);
                model_node_post_xform(m, a);
            }
            if (F5_PTR_GET(acraft->partC[i], ModelNodeMtx) != NULL) {
                f32 *m = F5_PTR_GET(acraft->partC[i], ModelNodeMtx)->mat;
                ModelNodeRest *a = F5_PTR_GET(acraft->animC[i], ModelNodeRest);
                model_node_pre_xform(m, a);
                vec3_add_inplace(m, 0.0f, 0.0f, -acraft->recoil[i] * g_AttackCraftAim[acraft->kind].recoilScale[i]);
                model_node_post_xform(m, a);
            }
        }
    }
}

void AttackCraft_SpawnEffects(AttackCraftFxVars *acraft) {
    Vec3 p;
    Vec3 v;
    Vec3 center;
    u8 color[4] = { 206, 254, 251, 255 };
    s32 i;
    s32 count;
    f32 s;

    switch (acraft->kind) {
    case ATTACKCRAFT_ASSAULT_BOAT:
        coll_model_world_center_get(F5_PTR_GET(acraft->inst, void), &center);
        s = acraft->scale * 13.333f;
        ion_spark_spawn(&center, acraft->radius * 2.5f);
        Shockwave_Spawn(acraft);
        switch (acraft->kind) {
        case ATTACKCRAFT_ASSAULT_BOAT:
            sndAddEmitter(0, acraft, &acraft->vel, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
            break;
        case ATTACKCRAFT_WAVESKIMMER:
            sndAddEmitter(0, acraft, &acraft->vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
            break;
        }
        count = ((s16)Rand_Next()) % 3 + 4;
        for (i = 0; i < count; i++) {
            f32 a;
            f32 c;
            f32 d;
            random_cone_dir(&p, &v, acraft->radius * 0.5f, 60, 0, 0);
            p.x += center.x;
            p.y += center.y;
            p.z += center.z;
            vec3_scale_random_range(&v, 2.0f, 3.0f);
            a = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f) + 12.0;
            c = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f) + 1.0;
            d = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f) + 0.20000000298023224;
            Sfx_SpawnDebris(&p, &v, a, c, d);
        }
        water_splash_spawn(acraft, s * 1.5f, s * 2.5f, s * 3.0f, s * 6.0f, 1.0f);
        break;
    case ATTACKCRAFT_WAVESKIMMER:
        coll_model_world_center_get(F5_PTR_GET(acraft->inst, void), &center);
        s = acraft->scale * 40.0f;
        ion_spark_spawn(&center, acraft->radius * 2.5f);
        Shockwave_Spawn(acraft);
        switch (acraft->kind) {
        case ATTACKCRAFT_ASSAULT_BOAT:
            sndAddEmitter(0, acraft, &acraft->vel, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
            break;
        case ATTACKCRAFT_WAVESKIMMER:
            sndAddEmitter(0, acraft, &acraft->vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
            break;
        }
        shockwave_spawn(0x8002, &center, 0, NULL, s * 0.75f, s * 1.2f, 1.0f, 0.6f);
        shockwave_spawn(0x8001, &center, 0, &color, s * 0.5f, s * 0.7f, 1.0f, 0.4f);
        count = ((s16)Rand_Next()) % 5 + 10;
        for (i = 0; i < count; i++) {
            f32 a;
            f32 c;
            f32 d;
            random_cone_dir(&p, &v, acraft->radius * 0.5f, 60, 0, 0);
            p.x += center.x;
            p.y += center.y;
            p.z += center.z;
            vec3_scale_random_range(&v, 2.0f, 3.0f);
            a = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f) + 12.0;
            c = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.03125f) + 2.5;
            d = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f) + 0.20000000298023224;
            Sfx_SpawnDebris(&p, &v, a, c, d);
        }
        water_splash_spawn(acraft, s * 4.0f, s * 6.0f, s * 5.0f, s * 10.0f, 2.0f);
        break;
    }
}

static inline void AttackCraft_UpdateSpin(AttackCraftVars *acraft, f32 dt) {
    Mat34 m;
    Vec3 ofs;
    Vec3 out;

    acraft->hoverPhase += dt * acraft->hoverRate;
    if (acraft->hoverPhase > 1.0f) {
        acraft->hoverPhase -= 2.0f;
    }
    pose_to_mtx34_scaled(&m, acraft, 1.0f);
    m.m[11] = 0.0f;
    m.m[10] = 0.0f;
    m.m[9] = 0.0f;
    ofs.z = 0.0f;
    ofs.x = 0.0f;
    ofs.y = __sinf(acraft->hoverPhase * 3.1415927f) * F5_PTR_GET(acraft->actor, CraftActor)->hoverHeight * 0.25f;
    hal_MtxTransformPoint(&m, &ofs, &out);
    acraft->pos.x += out.x;
    acraft->pos.y += out.y;
    acraft->pos.z += out.z;
}

s32 AttackCraft_Handler(GameObj *obj, u16 msg, void *data) {
    AttackCraftVars *acraft = F5_PTR_GET(obj->data, AttackCraftVars);

    switch (msg) {
        case MSG_CREATE: {
            CraftActor *a = (CraftActor *)data;
            const char *modelName = NULL;
            f32 inv;
            s32 i;
            u8 *pathName;
            AttackCraftShadowInfo *si;

            acraft = (AttackCraftVars *)heap_alloc(0x138, 0);
            F5_PTR_SET(obj->data, AttackCraftVars, acraft);
            F5_PTR_SET(acraft->actor, CraftActor, a);
            switch (a->baseType) {
                case ACTORTYPE_ASSAULT_BOAT:
                    acraft->kind = 0;
                    modelName = "assault_boat";
                    break;
                case ACTORTYPE_SKIMMER:
                    acraft->kind = 1;
                    modelName = "waveskimmer";
                    break;
                default:
                    break;
            }
            F5_PTR_SET(acraft->inst, ModelInst, hob_inst_create(modelName));
            F5_PTR_SET(F5_PTR_GET(acraft->inst, ModelInst)->lodDist, void, F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(acraft->inst, ModelInst)->def, ModelDef)->lod2, void) == NULL ? &g_attackcraft_lod_dist_1 : &g_attackcraft_lod_dist_2);
            acraft->pos.x = a->pos.x;
            acraft->pos.y = a->pos.y;
            acraft->pos.z = a->pos.z;
            pose_set_euler(acraft, a->euler.x, a->euler.y, a->euler.z);
            acraft->vel.x = acraft->vel.y = acraft->vel.z = 0.0f;
            inv = 1.0f / F5_PTR_GET(F5_PTR_GET(acraft->inst, ModelInst)->def, ModelDef)->radius;
            acraft->scale = inv * a->scale.x;
            hal_MtxSetScale(&F5_PTR_GET(acraft->inst, ModelInst)->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
            sincos_rotate_buffer_scaled(&F5_PTR_GET(acraft->inst, ModelInst)->local, a->euler.x);
            rot_matrix_angle_neg_call(&F5_PTR_GET(acraft->inst, ModelInst)->local, a->euler.y);
            rot_matrix_angle_fill(&F5_PTR_GET(acraft->inst, ModelInst)->local, a->euler.z);
            vec3_add_inplace(&F5_PTR_GET(acraft->inst, ModelInst)->local, acraft->pos.x, acraft->pos.y, acraft->pos.z);
            acraft->radius = F5_PTR_GET(F5_PTR_GET(acraft->inst, ModelInst)->def, ModelDef)->sphereScale * acraft->scale;
            F5_PTR_SET(obj->frame, AttackCraftVars, acraft);
            F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(acraft->inst, ModelInst));
            acraft->farTicks = 0;
            acraft->hoverPhase = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.064064f;
            acraft->hoverRate = 1.0f;
            acraft->wakeTimer = 0.0f;
            for (i = 0; i < 2; i++) {
                if (F5_PTR_GET(g_AttackCraftAim[acraft->kind].swivel[i], void) != NULL) {
                    F5_PTR_SET(acraft->swivel[i], void, hob_inst_find_node_by_name(F5_PTR_GET(acraft->inst, ModelInst), F5_PTR_GET(g_AttackCraftAim[acraft->kind].swivel[i], void), &acraft->swivelInfo[i]));
                } else {
                    F5_PTR_SET(acraft->swivel[i], void, NULL);
                }
                if (F5_PTR_GET(g_AttackCraftAim[acraft->kind].barrel[i], void) != NULL) {
                    F5_PTR_SET(acraft->barrel[i], void, hob_inst_find_node_by_name(F5_PTR_GET(acraft->inst, ModelInst), F5_PTR_GET(g_AttackCraftAim[acraft->kind].barrel[i], void), &acraft->barrelInfo[i]));
                } else {
                    F5_PTR_SET(acraft->barrel[i], void, NULL);
                }
                if (F5_PTR_GET(g_AttackCraftAim[acraft->kind].slide[i], void) != NULL) {
                    F5_PTR_SET(acraft->slide[i], void, hob_inst_find_node_by_name(F5_PTR_GET(acraft->inst, ModelInst), F5_PTR_GET(g_AttackCraftAim[acraft->kind].slide[i], void), &acraft->slideInfo[i]));
                } else {
                    F5_PTR_SET(acraft->slide[i], void, NULL);
                }
            }
            acraft->objNode = actor_list_add(g_ObjListIds[0xE], obj);
            acraft->targetNode = actor_list_add(g_ObjListIds[a->side == 1 ? 0x17 : 0x16], obj);
            acraft->sideNode = actor_list_add(g_ObjListIds[a->side == 1 ? 7 : 9], obj);
            if (a->inRadarList != 0) {
                acraft->radarNode = actor_list_add(g_ObjListIds[a->side == 1 ? 0xD : 0xC], obj);
            } else {
                acraft->radarNode = 0xFFFF;
            }
            actor_ai_create(&acraft->ai, 0, obj, AttackCraft_OnAiReset, 0);
            acraft->engineOn = 0;
            pathName = F5_PTR(u8, a->pathNameOfs + F5_PTR_ADDR(a));
            if (*pathName != '-') {
                ai_path_attach_ex(F5_PTR_GET(acraft->ai, void), Actor_Find(pathName), acraft->moveSpeed, F5_PTR_GET(acraft->actor, CraftActor)->pathStart, F5_PTR_GET(acraft->actor, CraftActor)->liftDist, F5_PTR_GET(acraft->actor, CraftActor)->liftRoll, 0.0f);
                ai_path_update_flags(F5_PTR_GET(acraft->ai, void), 0x14, 0);
                ai_path_set_hover_height(F5_PTR_GET(acraft->ai, void), F5_PTR_GET(acraft->actor, CraftActor)->pathA0);
                switch (acraft->kind) {
                    case ATTACKCRAFT_ASSAULT_BOAT:
                        acraft->engineOn = 1;
                        acraft->engineVolume = 0x78;
                        sndAddEmitterEx(acraft->engine, acraft, &acraft->vel, 8.0f, 0.6f, 0xF, 0x4B, 1, 0x78, 0);
                        break;
                    case ATTACKCRAFT_WAVESKIMMER:
                        acraft->engineOn = 1;
                        acraft->engineVolume = 0x78;
                        sndAddEmitterEx(acraft->engine, acraft, &acraft->vel, 8.0f, 0.6f, 0xF, 0x4B, 1, 0x78, 0);
                        break;
                    default:
                        break;
                }
            }
            si = g_AttackCraftShadow;
            if (si[acraft->kind].fadeHeight != 0.0f) {
                F5_PTR_SET(acraft->shadow, Shadow, shadow_mesh_alloc(si[acraft->kind].halfWidth * acraft->scale, si[acraft->kind].halfLength * acraft->scale, si[acraft->kind].type));
                F5_PTR_GET(acraft->shadow, Shadow)->fadeHeight = si[acraft->kind].fadeHeight;
                F5_PTR_GET(acraft->shadow, Shadow)->offsFwd = si[acraft->kind].offsFwd * acraft->scale;
                F5_PTR_GET(acraft->shadow, Shadow)->heightShift = si[acraft->kind].heightShift;
                F5_PTR_GET(acraft->shadow, Shadow)->maxAlpha = si[acraft->kind].maxAlpha;
            } else {
                F5_PTR_SET(acraft->shadow, Shadow, NULL);
            }
            Sfx_AttachCraftGlows(&acraft->glowsType, F5_PTR_GET(acraft->inst, ModelInst));
            break;
        }
        case MSG_DESTROY: {
            if (acraft->engineOn == 1) {
                acraft->engineOn = 0;
                _sndRemoveEmitter(acraft->engine);
            }
            if (F5_PTR_GET(acraft->shadow, Shadow) != NULL) {
                heap_free(F5_PTR_GET(acraft->shadow, Shadow));
            }
            Ai_OnDestroyed(F5_PTR_GET(acraft->ai, void), ai_get_hp(F5_PTR_GET(acraft->ai, void)) <= 0, F5_PTR_GET(acraft->actor, CraftActor), 0, &F5_PTR_GET(acraft->actor, CraftActor)->ev70);
            actor_ai_destroy(&acraft->ai);
            Sfx_FreeGlows(&acraft->glowsType, F5_PTR_GET(acraft->inst, ModelInst));
            hob_inst_destroy(F5_PTR_GET(acraft->inst, ModelInst));
            break;
        }
        case MSG_UPDATE: {
            f32 dt = *(f32 *)data;
            s32 i;
            f32 step;

            step = dt * 4.0f;
            for (i = 0; i < 2; i++) {
                if (acraft->recoilTimer[i] < 1.0f) {
                    acraft->recoilTimer[i] += step;
                    if (acraft->recoilTimer[i] > 1.0f) {
                        acraft->recoilTimer[i] = 1.0f;
                        acraft->recoil[i] = 0.0f;
                    } else if (acraft->recoilTimer[i] < 0.2f) {
                        acraft->recoil[i] = acraft->recoilTimer[i] * 5.0f;
                    } else {
                        acraft->recoil[i] = 1.0f - (acraft->recoilTimer[i] - 0.2f) * 1.25f;
                    }
                }
            }
            switch (acraft->state) {
                case ATTACKCRAFT_STATE_INIT:
                    acraft->state = 1;
                case ATTACKCRAFT_STATE_ALIVE: {
                    Vec3 vel;

                    L3d_CheckZone(acraft, dt, F5_PTR_GET(acraft->actor, CraftActor)->zones);
                    AiMove_Update(F5_PTR_GET(acraft->ai, void), dt);
                    AttackCraft_UpdateSpin(acraft, dt);
                    AttackCraft_UpdateDrawFrames(acraft, dt);
                    switch (acraft->kind) {
                        case ATTACKCRAFT_ASSAULT_BOAT:
                            ai_acquire_target(F5_PTR_GET(acraft->ai, void), F5_PTR_GET(acraft->actor, CraftActor)->targetMode1, F5_PTR_GET(acraft->actor, CraftActor)->targetMode2, dt);
                            AttackCraft_UpdateMove(acraft, dt);
                            AttackCraft_UpdateFollowLeader(acraft, dt);
                            acraft->wakeTimer -= dt;
                            if (acraft->wakeTimer <= 0.0f) {
                                if (g_CurrentLevelId == 3 && g_ExpansionPakPresent == 0) {
                                    acraft->wakeTimer = 0.2f;
                                } else {
                                    acraft->wakeTimer = 0.1f;
                                }
                                vel.x = 0.0f;
                                vel.y = 0.0f;
                                vel.z = (acraft->scale / 0.05f) * -0.7f;
                                craft_wake_spawn(obj->id, acraft, (acraft->scale / 0.05f) * 0.5f, 8.0f, 50.0f, 1.0f, 0.6f, &vel, (acraft->scale / 0.05f) * 0.8f);
                            }
                            break;
                        case ATTACKCRAFT_WAVESKIMMER: {
                            ai_acquire_target(F5_PTR_GET(acraft->ai, void), F5_PTR_GET(acraft->actor, CraftActor)->targetMode1, F5_PTR_GET(acraft->actor, CraftActor)->targetMode2, dt);
                            AttackCraft_UpdateMove(acraft, dt);
                            AttackCraft_UpdateFollowLeader(acraft, dt);
                            acraft->wakeTimer -= dt;
                            if (acraft->wakeTimer <= 0.0f) {
                                ObjBody leftWake;
                                ObjBody rightWake;
                                Mat34 m;

                                acraft->wakeTimer = 0.1f;
                                hob_inst_get_hardpoint(F5_PTR_GET(acraft->inst, ModelInst), "wk1", 0, &leftWake, &m, 0);
                                hob_inst_get_hardpoint(F5_PTR_GET(acraft->inst, ModelInst), "wk1", 1, &rightWake, &m, 1);
                                leftWake.vel = acraft->vel;
                                rightWake.vel = acraft->vel;
                                leftWake.pos.y -= 0.1f;
                                rightWake.pos.y -= 0.1f;
                                vel.x = (acraft->scale / 0.0375f) * -1.52f;
                                vel.y = -0.1f;
                                vel.z = (acraft->scale / 0.0375f) * -0.8f;
                                craft_wake_spawn(obj->id, &leftWake, (acraft->scale / 0.0375f) * 0.35f, 12.0f, 50.0f, 1.0f, 0.6f, &vel, (acraft->scale / 0.0375f) * 0.8f);
                                vel.x = (acraft->scale / 0.0375f) * 1.52f;
                                vel.y = -0.1f;
                                vel.z = (acraft->scale / 0.0375f) * -0.8f;
                                craft_wake_spawn(obj->id, &rightWake, (acraft->scale / 0.0375f) * 0.35f, 12.0f, 50.0f, 1.0f, 0.6f, &vel, (acraft->scale / 0.0375f) * 0.8f);
                            }
                            break;
                        }
                        default:
                            break;
                    }
                    break;
                }
                case ATTACKCRAFT_STATE_DYING:
                    AttackCraft_SpawnEffects(acraft);
                    actor_destroy(obj->id);
                    return 1;
                default:
                    break;
            }
            if (F5_PTR_GET(acraft->actor, CraftActor)->removeWhenFar == 0 || level_obj_in_despawn_range(acraft) != 0) {
                acraft->farTicks = 0;
            } else {
                acraft->farTicks++;
                if (acraft->farTicks > 0x14) {
                    actor_destroy(obj->id);
                    return 1;
                }
            }
            actor_ai_despawn_if_flagged(F5_PTR_GET(acraft->ai, void));
            if (acraft->glowsType != 0xFF) {
                Sfx_AnimateGlows(&acraft->glowsType, F5_PTR_GET(acraft->inst, ModelInst), *(f32 *)data);
            }
            break;
        }
        case MSG_DRAW: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            if (acraft->engineOn != 0) {
                sndUpdateEmitter(acraft->engine, acraft, &acraft->vel, acraft->engineVolume);
            }
            if (Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(acraft->inst, ModelInst), acraft, acraft->radius) != 0 && acraft->glowsType != 0xFF) {
                model_flares_submit(&acraft->glowsType, F5_PTR_GET(acraft->inst, ModelInst), data);
            }
            if (F5_PTR_GET(acraft->shadow, Shadow) != NULL) {
                shadow_mesh_submit(F5_PTR_GET(args->drawList, void), F5_PTR_GET(args->view, void), acraft, F5_PTR_GET(acraft->shadow, Shadow));
            }
            break;
        }
        case MSG_HIT: {
            HitMsg *hit = (HitMsg *)data;
            if (ai_get_hp(F5_PTR_GET(acraft->ai, void)) > 0) {
                weapon_hit_fx_spawn(data);
                switch (acraft->kind) {
                    case ATTACKCRAFT_ASSAULT_BOAT:
                        sndAddEmitter(0, acraft, &acraft->vel, 20.0f, 0.5f, 0, 0x29, 0x7D, 0x50);
                        break;
                    case ATTACKCRAFT_WAVESKIMMER:
                        sndAddEmitter(0, acraft, &acraft->vel, 24.0f, 0.4f, 0, 0x29, 0x7D, 0x50);
                        break;
                    default:
                        break;
                }
                if (ai_get_faction(F5_PTR_GET(acraft->ai, void)) == 1 && g_InFrontend == 0) {
                    Speech_Stub(0x1F4);
                }
                if (ai_sub_hp(F5_PTR_GET(acraft->ai, void), hit->damage) <= 0) {
                    acraft->state = 2;
                    actor_list_remove(acraft->objNode, obj);
                    if (acraft->radarNode != 0xFFFF) {
                        actor_list_remove(acraft->radarNode, obj);
                    }
                    Actor_ApplyFlags(F5_PTR_GET(acraft->actor, CraftActor)->ev78, F5_PTR_GET(acraft->actor, CraftActor)->ev7C, F5_PTR_GET(acraft->actor, CraftActor)->ev70, F5_PTR_GET(acraft->actor, CraftActor)->ev74, F5_PTR_GET(acraft->actor, CraftActor)->ev80, F5_PTR_GET(acraft->actor, CraftActor)->ev84);
                    Ai_CountMode1(obj);
                    ai_clear_target(F5_PTR_GET(acraft->ai, void));
                    actor_entry_mark_dead(obj);
                    if (acraft->engineOn == 1) {
                        acraft->engineOn = 0;
                        _sndRemoveEmitter(acraft->engine);
                    }
                }
            }
            if (hit->sourceId != 0xFFFF) {
                actor_destroy(hit->sourceId);
            }
            break;
        }
        case MSG_NOTE: {
            NoteMsg *note = (NoteMsg *)data;
            switch (note->kind) {
                case NOTE_PATH_WAIT:
                    ai_path_set_trail_params(F5_PTR_GET(acraft->ai, void), note->a0.f, note->a2.b.b9, note->a2.b.bA, note->a2.b.b8, note->a1.i);
                    break;
                case NOTE_CLIP_SPEED:
                case NOTE_WALK:
                case NOTE_WEAPON:
                case NOTE_RELAY_HIT:
                case NOTE_FOLLOW:
                    break;
                case NOTE_SPEED:
                    ai_path_set_speed(F5_PTR_GET(acraft->ai, void), note->a1.f, note->a2.f, note->a3, note->b10);
                    break;
                case NOTE_SIDE:
                    if (ai_get_hp(F5_PTR_GET(acraft->ai, void)) > 0) {
                        actor_list_remove(acraft->targetNode, obj);
                        acraft->targetNode = actor_list_add(g_ObjListIds[note->a0.i == 1 ? 0x17 : 0x16], obj);
                        actor_list_remove(acraft->sideNode, obj);
                        acraft->sideNode = actor_list_add(g_ObjListIds[note->a0.i == 1 ? 7 : 9], obj);
                        if (acraft->radarNode != 0xFFFF) {
                            actor_list_remove(acraft->radarNode, obj);
                            if (F5_PTR_GET(acraft->actor, CraftActor)->inRadarList != 0) {
                                acraft->radarNode = actor_list_add(g_ObjListIds[note->a0.i == 1 ? 0xD : 0xC], obj);
                            }
                        }
                        Ai_SetMode(F5_PTR_GET(acraft->ai, void), note->a0.i);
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
