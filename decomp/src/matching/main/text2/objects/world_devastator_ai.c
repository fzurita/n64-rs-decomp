/* @rodata_base_mod8 4 */
/* Merged Pure-C TU: main/engine/game/water_spray_fx_2 (16 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

enum DevTurretKind {
    DEVTURRET_TPT = 0,
    DEVTURRET_BTG = 1,
    DEVTURRET_SDH = 2,
    DEVTURRET_SPT = 3,
    DEVTURRET_BTM = 4
};

enum DevGunBarrel {
    DEVGUN_BARREL_A = 0,
    DEVGUN_BARREL_B = 1
};

enum DevSectionsLost {
    DEV_SECTIONS_LOST_0 = 0,
    DEV_SECTIONS_LOST_1 = 1,
    DEV_SECTIONS_LOST_2 = 2,
    DEV_SECTIONS_LOST_3 = 3,
    DEV_SECTIONS_LOST_4 = 4
};

enum DevSectionMask {
    DEV_SEC_MASK_01 = 3,
    DEV_SEC_MASK_02 = 5,
    DEV_SEC_MASK_12 = 6,
    DEV_SEC_MASK_03 = 9,
    DEV_SEC_MASK_13 = 10,
    DEV_SEC_MASK_23 = 12
};

typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct {
    f32 x, y, z, w;
} Quat;
typedef struct {
    f32 m[4][3];
} Mat43;
typedef struct {
    f32 m[3][4];
} Mat34;
typedef struct {
    f32 m[3][3];
    Vec3 t;
} Mtx;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
} ObjBody;
typedef struct {
    u8 pad_0x00[0x198];
    u16 actorId;
    u8 pad_0x19a[0x0d];
    u8 healthIsValue;
} AiState;
typedef struct {
    u8 pad_0x00[0x60];
    u8 healthData[0x24];
    f32 cone[1];
    f32 trackSpeed[1];
    f32 range[1];
    f32 playerCone[1];
    f32 playerRange[1];
    f32 gunPeriod;
    f32 gunPause;
    f32 gunShots;
    f32 gunVariance;
    s32 shots[1];
    s32 homing;
    s32 shellLife[1];
    f32 maxHeight;
    f32 homeDelay;
    s32 fireFlag;
    s32 fireCounter;
    s32 fireCount;
} DevTurretActor;
typedef struct {
    ObjBody body;
    F5_PTR_CELL(void) model;
    F5_PTR_CELL(DevTurretActor) vars;
    F5_PTR_CELL(AiState) ai;
    u8 pad_0x3c[0x48];
    f32 scale;
    f32 radius;
    f32 yaw;
    f32 pitch;
    f32 trackingSpeed;
    f32 flash;
    s32 recoil;
    s32 shotsLeft;
    s16 weaponType;
    u8 pad_0xa6[6];
    s16 dying;
    s16 barrel;
} DevTurretObj;
typedef struct {
    u8 pad_0[0x24];
    u8 vel[0xc];
    F5_PTR_CELL(void) model;
    u8 pad_34[4];
    F5_PTR_CELL(void) ai;
    u8 pad_3c[0x5c];
    s32 flashZero;
    u8 pad_9c[8];
    s16 weaponType;
} DevTurretFireObj;
typedef struct {
    u32 pad_0x00;
    F5_PTR_CELL(DevTurretObj) obj;
} DevTurretArg;
typedef struct {
    u8 pad_0[4];
    F5_PTR_CELL(DevTurretFireObj) obj;
} DevTurretFireArg;
typedef struct {
    u8 pad_0x00[0x0c];
    Vec3 offset;
    u8 pad_0x18[0x0c];
    f32 shotSpeed;
    f32 minYaw;
    f32 maxYaw;
    f32 minPitch;
    f32 maxPitch;
    u8 pad_0x38[4];
} DevKindInfo;
typedef struct {
    u8 pad_0x00[0x0c];
    Vec3 offset;
    u8 pad_0x18[0x0c];
    f32 speed;
    f32 minYaw;
    f32 maxYaw;
    f32 minPitch;
    f32 maxPitch;
    u8 pad_0x38[4];
} DevTurretSpec;
typedef struct {
    u8 pad_0[0xc];
    f32 shotSpeed;
    u8 pad_10[0x2c];
} DevKindProjSlice;
typedef struct {
    u8 pad_0[0x18];
    DevKindProjSlice items[16];
} DevKindProjTable;
typedef struct {
    s16 type;
    s16 id;
    f32 life;
    f32 param08;
    f32 param0c;
    f32 homingLimit;
    u8 mode;
    u8 pad_0x15[3];
    f32 homeDelay;
    f32 pad_0x1c;
} DevShellModMsg;
typedef struct {
    u8 pad_0x00[0x28];
    Vec3 scale;
    u8 pad_0x34[0x88];
    u8 shieldCfg[0x10];
    u8 pad_0xcc[0x18];
    s32 hpOff[5];
} DevActor;
typedef struct {
    Vec3 pos;
    Vec3 accel;
    f32 radiusSq;
    f32 strength;
    u8 isPoint;
    u8 pad[3];
} ParticleForce;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
    F5_PTR_CELL(void) model;
    F5_PTR_CELL(DevActor) vars;
    F5_PTR_CELL(AiState) ai;
    f32 radius;
    f32 scale;
    f32 scaleY;
    f32 restScaleY;
    u8 pad_0x4c[0x10];
    f32 tilt;
    f32 tiltPhase;
    f32 tiltRate;
    f32 tiltAngle;
    f32 tiltBlend;
    Quat tiltFrom;
    Quat tiltTo;
    Vec3 tiltAxis;
    u8 pad_0x9c[0x0c];
    Vec3 corners[4];
    u8 firstGone;
    u8 breaksUp;
    u8 pad_0xda[0x1f];
    u8 sectionsGone;
    s16 numGone;
    u16 vortexIds[4];
    u16 oldVortexIds[4];
    u16 shieldGlowIds[4];
    u16 sectionIds[4];
    u16 pieceIds[4];
    u8 pad_0x124[0x8e];
    s16 state;
    s16 numHardpoints;
    u16 hardpoints[0x20];
    u16 shieldId;
    u8 flown[0x30];
    ParticleForce smokeForce[4];
    f32 smokeTimer;
} DevVars;
typedef struct {
    F5_PTR_CELL(void) hpData;
    Mat43 mtx;
    f32 scale;
    u16 parentId;
    s16 type;
} HardpointArg;
typedef struct {
    Mat43 mtx;
    f32 scale;
    u8 cfg[0x10];
    u16 parentId;
    u16 pad_0x46;
} ShieldArg;
typedef struct {
    u8 pad_0x00[0x19];
    u8 prio;
} ActorInfo;
typedef struct {
    Mat43 mtx;
    Vec3 scale;
    u16 parentId;
    s16 idx;
    F5_PTR_CELL(void) model;
} EngArg;
typedef struct {
    Mat43 mtx;
    Vec3 scale;
    u16 parentId;
    u16 pad_0x3e;
    F5_PTR_CELL(char) name;
    u32 pad_0x44;
} ShldArg;
typedef struct {
    f32 radius;
    Vec3 pos;
    Vec3 vel;
    f32 speedVar;
    Vec3 dir;
    Vec3 side;
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    s32 rateVarBits;
    s32 rateDecayBits;
    f32 life;
    s32 lifeVarBits;
    f32 drag;
    f32 alphaScale;
    s32 alphaVarBits;
    s32 childHandlerBits;
    F5_PTR_CELL(void) frames;
    F5_PTR_CELL(void) colors;
    u8 numFrames;
    u8 numColors;
    u16 pad6e;
    u16 sizeStart;
    u16 sizeEnd;
    u16 maxParticles;
    u16 pad76;
    u32 meshFlags;
    u16 flags;
    u16 pad7e;
} SfxEmitterParams;
typedef struct { f32 x, y, z; f32 pad; } Vec4;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    u16 type;
    u16 damage;
    s32 pos;
} ObjHitMsg;
typedef struct {
    u8 pad_0x00[0x28];
    u8 mtx[0x30];
} ModelInst;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    u8 pad_0x24[0x0c];
    F5_PTR_CELL(ModelInst) model;
    f32 size;
    f32 sizeRate;
    Vec3 rotAxis;
    f32 rotSpeed;
} DebrisObj;
typedef struct {
    u32 pad_0x00;
    F5_PTR_CELL(DebrisObj) obj;
} ActorArg;
typedef struct {
    u8 pad_0x00[4];
    Vec3 pos;
    u8 pad_0x10[0x60];
    u16 sizeStart;
    u16 sizeEnd;
} EmitterInfo;
typedef struct {
    u8 pad_0x00[4];
    Vec3 offset;
    u8 pad_0x10[0x0c];
    f32 life;
} PartInfo;
typedef struct {
    F5_PTR_CELL(EmitterInfo) em;
    F5_PTR_CELL(PartInfo) pt;
    f32 dt;
    F5_PTR_CELL(F5Ptr32) view;
} DebrisMsg;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 right;
} ObjFrame;
typedef struct {
    f32 radius;
    Vec3 pos;
    Vec3 vel;
    f32 speedVar;
    Vec3 dir;
    Vec3 side;
    f32 spawnRadius;
    u16 spreadDir;
    u16 spreadSide;
    f32 rate;
    f32 rateVar;
    f32 rateDecay;
    f32 life;
    f32 lifeVar;
    f32 drag;
    f32 alphaScale;
    f32 alphaVar;
    F5_PTR_CELL(void) childHandler;
    F5_PTR_CELL(void) frames;
    F5_PTR_CELL(void) colors;
    u8 numFrames;
    u8 numColors;
    u8 pad_6E[2];
    u16 sizeStart;
    u16 sizeEnd;
    u16 maxParticles;
    u16 pad_76;
    u32 meshFlags;
    u16 flags;
    u16 pad_7E;
} EmitterParams;

extern s32 g_Difficulty;
extern DevKindProjSlice k_devastator_gun_proj_params[];
extern u8 g_ScriptFlags[];
extern s32 g_GameCounters[];
extern Vec3 k_devastator_gun_fwd_axis;
extern u8 g_InFrontend;
extern F5_PTR_CELL(u8) g_ParticleSprites;
extern s32 g_dust_ramp_secondary;
extern s32 g_dust_ramp_primary;
extern F5_PTR_CELL(void) particle_colors;
extern DevKindInfo g_DevKinds[];
extern u8 g_HeightCache[];

extern s32 Ai_InitHealth(void *, void *, void *);
extern void ai_target_cone_init(AiState *, f32, f32, f32, f32);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern void Ai_SetMode(AiState *, s32);
extern void ai_set_weapon_sub_delay(void *, f32, s32);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern u8 ai_check_line_of_fire_offset(void *, void *, f32, s32, f32 *);
extern u16 ai_fire_projectile(void *, s32, void *, void *, u8, f32, f32);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern void *ai_get_target_pose(void *, void *);
extern s32 actor_send_msg(u16, u32, void *);
extern void hal_MtxTransformPoint(void *, Vec3 *, Vec3 *);
extern void hal_MtxInverse(void *, void *);
extern void quat_rotate_vector(void *, Vec3 *, Vec3 *);
extern f32 hal_VecNormalize(Vec3 *);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void drive_trig_pair_step(void *, Vec3 *, f32);
extern u16 particle_emitter_create(void *);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern s16 Rand_Next(void);
extern s16 ai_get_target_id(void *);
extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_neg_call(Mtx *, f32);
extern void sincos_rotate_buffer_apply(Mtx *, f32);
extern void rot_matrix_angle_fill_b(Mtx *, f32);
extern f32 hal_VecNormalizeTo(Vec3 *, Vec3 *);
extern f32 three_component_dot_product(Vec3 *, Vec3 *);
extern u8 ai_has_valid_target(void *);
extern u8 ai_is_target_in_cone(void *);
extern void ai_clear_target(void *);
extern void ai_predict_target_pos(DevTurretObj *, void *, f32, Vec3 *);
extern void *Actor_Find(void *);
extern u8 hob_hardpoint_iter_begin(void *, char *);
extern ActorInfo *Obj_Get(u16);
extern u16 actor_create(void *, void *, s32, u8);
extern u8 hob_hardpoint_iter_next(char *);
extern void c_memcpy(void *, void *, s32);
extern s32 Devastator_TurretHandler(void *, u16, void *);
extern s32 Devastator_ShieldGenActorHandler(void *, u16, void *);
extern u16 Attach_CreateRelative(u16, void *);
extern s32 sprintf(char *, const char *, ...);
extern s32 Devastator_VortexHandler(void *, u16, void *);
extern s32 Shield_FxHandler(void *, u16, void *);
extern void quat_slerp_step(Quat *, Quat *, f32, Quat *);
extern f32 __sinf(f32);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern void spark_arc_spawn_between(u16, Vec4 *, Vec4 *, Vec4 *, f32);
extern void actor_destroy(u16);
extern ModelInst *hob_inst_create(char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void particle_emitter_add_force_field(u16, ParticleForce *);
extern f64 fabs(f64);
s32 Devastator_AimGun_A(DevTurretFireArg *fireArg);
s32 Devastator_AimGun_B(DevTurretFireArg *fireArg);
s32 Devastator_AimGun_C(DevTurretFireArg *fireArg, s32 barrelIdx);
s32 Devastator_AimGun_D(DevTurretFireArg *fireArg, s32 barrelIdx);
s32 Devastator_AimGun_E(DevTurretArg *turretArg);

extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
extern f32 vec3_length(Vec3 *);
extern void basis_orthonormalize(DevVars *);

void Devastator_OnAiReset_B(DevTurretArg *turretArg) {
    DevTurretObj *obj = F5_PTR_GET(turretArg->obj, DevTurretObj);
    DevTurretActor *vars = F5_PTR_GET(obj->vars, DevTurretActor);
    f32 b, a, c, d;
    void *fn;

    obj->dying = 0;
    F5_PTR_GET(obj->ai, AiState)->healthIsValue = 1;
    Ai_InitHealth(F5_PTR_GET(obj->ai, AiState), vars->healthData, 0);

    obj->trackingSpeed = *(vars->trackSpeed + g_Difficulty) * 30.0f;
    obj->recoil = 0;
    obj->barrel = 0;
    obj->flash = 1.0f;

    a = *(vars->cone + g_Difficulty);
    b = *(vars->range + g_Difficulty);
    c = *(vars->playerCone + g_Difficulty);
    d = *(vars->playerRange + g_Difficulty);

    if (obj->weaponType != 4) {
        if (b > 50.0f) b = 50.0f;
        if (d > 50.0f) d = 50.0f;
        if (a > 70.0f) a = 70.0f;
        if (c > 70.0f) c = 70.0f;
    }

    ai_target_cone_init(F5_PTR_GET(obj->ai, AiState), a, b, c, d);

    switch (obj->weaponType) {
        case DEVTURRET_TPT:
            fn = Devastator_AimGun_A;
            goto common_fire;
        case DEVTURRET_BTG:
            fn = Devastator_AimGun_D;
            goto common_fire;
        case DEVTURRET_SDH:
            fn = Devastator_AimGun_B;
            goto common_fire;
        case DEVTURRET_SPT:
            fn = Devastator_AimGun_C;
        common_fire:
            ai_set_weapon_slot(F5_PTR_GET(obj->ai, AiState), vars->gunPeriod, vars->gunPause, vars->gunShots, vars->gunVariance, fn, 0, g_DevKinds[obj->weaponType].shotSpeed, 15.0f, 0);
            break;
        case DEVTURRET_BTM:
            ai_set_weapon_slot(F5_PTR_GET(obj->ai, AiState), vars->gunPeriod, vars->gunPause, vars->gunShots, vars->gunVariance, Devastator_AimGun_E, 0, g_DevKinds[obj->weaponType].shotSpeed, 50.0f, 0);
            obj->shotsLeft = *(vars->shots + g_Difficulty);
            break;
    }

    if ((((u32)vars << 1) & 1U)) { do { do { do { vars->shots[0] = (s32)vars; vars->cone[0] = (f32)(s32)vars; } while (0); } while (0); } while (0); }
    Ai_SetMode(F5_PTR_GET(obj->ai, AiState), 1);
}

s32 Devastator_AimGun_A(DevTurretFireArg *fireArg) {
    Mat43 muzzleA;
    Mat43 muzzleB;
    Mat43 hardpointScratch;
    f32 distA;
    f32 distB;
    DevTurretFireObj *obj = F5_PTR_GET(fireArg->obj, DevTurretFireObj);
    hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a_b", 0, &muzzleA, &hardpointScratch, 0);
    hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a_b", 1, &muzzleB, &hardpointScratch, 1);
    if (ai_check_line_of_fire_offset(F5_PTR_GET(obj->ai, void), &muzzleA, 0.5f, 0, &distA) == 1 &&
        ai_check_line_of_fire_offset(F5_PTR_GET(obj->ai, void), &muzzleB, 0.5f, 0, &distB) == 1) {
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 2, &muzzleA, &((DevKindProjTable *)g_DevKinds)->items[obj->weaponType], 0, ((DevKindProjTable *)g_DevKinds)->items[obj->weaponType].shotSpeed, distA);
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 2, &muzzleB, &((DevKindProjTable *)g_DevKinds)->items[obj->weaponType], 0, ((DevKindProjTable *)g_DevKinds)->items[obj->weaponType].shotSpeed, distB);
        sndAddEmitter(0, obj, obj->vel, 12.0f, 0.3f, 0, 21, 110, 60);
        obj->flashZero = 0;
    }
    return 0;
}

s32 Devastator_AimGun_B(DevTurretFireArg *fireArg) {
    Mat43 muzzleA;
    Mat43 muzzleB;
    Mat43 hardpointScratch;
    f32 distA;
    f32 distB;
    DevTurretFireObj *obj = F5_PTR_GET(fireArg->obj, DevTurretFireObj);
    hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a_b", 0, &muzzleA, &hardpointScratch, 0);
    hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a_b", 1, &muzzleB, &hardpointScratch, 1);
    if (ai_check_line_of_fire_offset(F5_PTR_GET(obj->ai, void), &muzzleA, 0.5f, 0, &distA) == 1 &&
        ai_check_line_of_fire_offset(F5_PTR_GET(obj->ai, void), &muzzleB, 0.5f, 0, &distB) == 1) {
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 2, &muzzleA, &((DevKindProjTable *)g_DevKinds)->items[obj->weaponType], 0, ((DevKindProjTable *)g_DevKinds)->items[obj->weaponType].shotSpeed, distA);
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 2, &muzzleB, &((DevKindProjTable *)g_DevKinds)->items[obj->weaponType], 0, ((DevKindProjTable *)g_DevKinds)->items[obj->weaponType].shotSpeed, distB);
        sndAddEmitter(0, obj, obj->vel, 12.0f, 0.3f, 0, 21, 110, 60);
        obj->flashZero = 0;
    }
    return 0;
}

s32 Devastator_AimGun_C(DevTurretFireArg *fireArg, s32 barrelIdx) {
    Mat43 muzzle;
    f32 dist;
    DevTurretFireObj *obj = F5_PTR_GET(fireArg->obj, DevTurretFireObj);
    if (barrelIdx != 2) {
        ai_set_weapon_sub_delay(F5_PTR_GET(obj->ai, void), 1.0f / 15.0f, 0);
        hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a_b_c", barrelIdx, &muzzle, NULL, 0);
    } else {
        hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a_b_c", 2, &muzzle, NULL, 0);
    }
    if (ai_check_line_of_fire_offset(F5_PTR_GET(obj->ai, void), &muzzle, 0.5f, 0, &dist) == 1) {
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 2, &muzzle, &k_devastator_gun_proj_params[obj->weaponType], 0, ((f32 *)&k_devastator_gun_proj_params[obj->weaponType])[3], dist);
        sndAddEmitter(0, obj, obj->vel, 12.0f, 0.3f, 0, 21, 110, 60);
        obj->flashZero = 0;
    }
    return 0;
}

s32 Devastator_AimGun_D(DevTurretFireArg *fireArg, s32 barrelIdx) {
    Mat43 muzzle;
    f32 dist;
    DevTurretFireObj *obj = F5_PTR_GET(fireArg->obj, DevTurretFireObj);
    switch (barrelIdx) {
    case DEVGUN_BARREL_A:
        ai_set_weapon_sub_delay(F5_PTR_GET(obj->ai, void), 1.0f / 30.0f, 0);
    case DEVGUN_BARREL_B:
        hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "a_b", barrelIdx, &muzzle, NULL, 0);
        break;
    }
    if (ai_check_line_of_fire_offset(F5_PTR_GET(obj->ai, void), &muzzle, 0.5f, 0, &dist) == 1) {
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 2, &muzzle, &k_devastator_gun_proj_params[obj->weaponType], 0, ((f32 *)&k_devastator_gun_proj_params[obj->weaponType])[3], dist);
        sndAddEmitter(0, obj, obj->vel, 12.0f, 0.3f, 0, 21, 110, 60);
        obj->flashZero = 0;
    }
    return 0;
}

s32 Devastator_AimGun_E(DevTurretArg *turretArg) {
    DevTurretObj *obj = F5_PTR_GET(turretArg->obj, DevTurretObj);
    Mat43 mtx;
    DevShellModMsg msg;
    f32 dist;
    s32 ret = 0;
    DevTurretActor *vars = F5_PTR_GET(obj->vars, DevTurretActor);
    Vec3 *v;
    char *bone;
    u16 proj;

    if ((vars->fireFlag != 0 && g_ScriptFlags[vars->fireFlag - 1] == 0) ||
        (vars->fireCounter != 0 && g_GameCounters[vars->fireCounter - 1] < vars->fireCount)) {
        return 0;
    }

    v = ai_get_target_pose(F5_PTR_GET(obj->ai, AiState), &mtx);
    if (F5_PTR_GET(obj->vars, DevTurretActor)->maxHeight * 0.25f < v->y) {
        return 0;
    }

    if (obj->barrel < 2) {
        bone = "a_b";
    } else {
        bone = "c_d";
    }
    hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), bone, (u16)(obj->barrel & 1), &mtx, NULL, 0);
    obj->barrel = (obj->barrel + 1) % 4;

    if (ai_check_line_of_fire_offset(F5_PTR_GET(obj->ai, AiState), &mtx, 0.5f, 0, &dist) != 1) {
        return ret;
    }

    msg.type = 0;
    msg.id = ai_get_target_id(F5_PTR_GET(obj->ai, AiState));
    msg.life = 0.0f;
    msg.life = (f32)(*(F5_PTR_GET(obj->vars, DevTurretActor)->shellLife + g_Difficulty)) * (1.0f / 30.0f);
    msg.param08 = 0.0f;
    msg.param0c = 0.0f;
    msg.homingLimit = -1.0f;
    msg.mode = 0;

    proj = ai_fire_projectile(F5_PTR_GET(obj->ai, AiState), 0xB, &mtx, &((DevKindProjTable *)g_DevKinds)->items[obj->weaponType], 0, ((DevKindProjTable *)g_DevKinds)->items[obj->weaponType].shotSpeed, dist);
    if (F5_PTR_GET(obj->vars, DevTurretActor)->homing != 0) {
        actor_send_msg(proj, 0xA, &msg);
        msg.type = 4;
        msg.homeDelay = F5_PTR_GET(obj->vars, DevTurretActor)->homeDelay;
        actor_send_msg(proj, 0xA, &msg);
    }

    sndAddEmitter(0, obj, &obj->body.vel, 12.0f, 0.3f, 0, 0x15, 0x6E, 0x3C);
    if (--obj->shotsLeft == 0) {
        ret = 1;
    }
    return ret;
}

void Devastator_UpdateMove(DevTurretObj *t, f32 dt) {
    Mtx m1;
    Mtx m2;
    Vec3 dir;
    Vec3 curDir;
    Vec3 lead;
    ObjBody targetBody;
    Vec3 axis;
    Quat q;
    Vec3 cross;
    Vec3 a;
    Vec3 b;

    if (ai_has_valid_target(F5_PTR_GET(t->ai, AiState)) == 1 && ai_is_target_in_cone(F5_PTR_GET(t->ai, AiState)) == 1) {
        f32 ang;

        ai_predict_target_pos(t, ai_get_target_pose(F5_PTR_GET(t->ai, AiState), &targetBody), ((DevTurretSpec *)g_DevKinds)[t->weaponType].speed, &lead);
        pose_to_mtx34_scaled(&m1, t, 1.0f);
        hal_MtxInverse(&m2, &m1);
        hal_MtxTransformPoint(&m2, &lead, &curDir);
        curDir.x += ((DevTurretSpec *)g_DevKinds)[t->weaponType].offset.x * t->scale;
        curDir.y += ((DevTurretSpec *)g_DevKinds)[t->weaponType].offset.y * t->scale;
        curDir.z += ((DevTurretSpec *)g_DevKinds)[t->weaponType].offset.z * t->scale;
        hal_VecNormalizeTo(&dir, &curDir);
        sincos_rotate_buffer_apply(&m1, t->pitch);
        rot_matrix_angle_neg_call(&m1, t->yaw);
        hal_MtxTransformPoint(&m1, &k_devastator_gun_fwd_axis, &curDir);
        ang = math_acos_via_asin_complement(three_component_dot_product(&curDir, &dir)) * 57.29578f;
        if (ang > 0.001f) {
            f32 maxStep = t->trackingSpeed * dt;
            f32 yaw;
            f32 pitch;

            if (maxStep < ang) {
                ang = maxStep;
            }
            hal_VecCross(&axis, &curDir, &dir);
            hal_VecNormalize(&axis);
            quat_from_unit_axis_angle(&q, &axis, ang);
            quat_rotate_vector(&q, &curDir, &dir);
            axis.x = dir.x;
            axis.y = 0.0f;
            axis.z = dir.z;
            yaw = math_acos_via_asin_complement(three_component_dot_product(&k_devastator_gun_fwd_axis, &axis) / (vec3_length(&k_devastator_gun_fwd_axis) * vec3_length(&axis))) * 57.29578f;
            a = k_devastator_gun_fwd_axis;
            a.y = 0.0f;
            b = axis;
            b.y = 0.0f;
            hal_VecCross(&cross, &a, &b);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            rot_matrix_angle_fill_b(&m1, -yaw);
            hal_MtxTransformPoint(&m1, &dir, &axis);
            axis.x = 0.0f;
            t->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&k_devastator_gun_fwd_axis, &axis) / (vec3_length(&k_devastator_gun_fwd_axis) * vec3_length(&axis))) * 57.29578f;
            if (!(axis.y <= 0.0f)) {
                pitch = -pitch;
            }
            t->pitch = pitch;
            if (t->yaw > ((DevTurretSpec *)g_DevKinds)[t->weaponType].maxYaw) {
                t->yaw = ((DevTurretSpec *)g_DevKinds)[t->weaponType].maxYaw;
            } else if (t->yaw < ((DevTurretSpec *)g_DevKinds)[t->weaponType].minYaw) {
                t->yaw = ((DevTurretSpec *)g_DevKinds)[t->weaponType].minYaw;
            }
            if (t->pitch > ((DevTurretSpec *)g_DevKinds)[t->weaponType].maxPitch) {
                t->pitch = ((DevTurretSpec *)g_DevKinds)[t->weaponType].maxPitch;
            } else if (t->pitch < ((DevTurretSpec *)g_DevKinds)[t->weaponType].minPitch) {
                t->pitch = ((DevTurretSpec *)g_DevKinds)[t->weaponType].minPitch;
            }
        }
    } else {
        ai_clear_target(F5_PTR_GET(t->ai, AiState));
    }
}

void Devastator_ShieldGenHandler(DevVars *obj) {
    char name[16];
    HardpointArg hpArg;
    ShieldArg shldArg;
    void *hpPtrs[5];
    f32 dt;
    s32 i;
    u16 id;

    dt = 1.0f / 30.0f;
    if (((u32)obj << 1) & 1U) { dt = 0.0f; }
    hpArg.scale = F5_PTR_GET(obj->vars, DevActor)->scale.x;
    hpPtrs[0] = Actor_Find(F5_PTR(void, (u32)F5_PTR_GET(obj->vars, DevActor)->hpOff[0] + F5_PTR_ADDR(F5_PTR_GET(obj->vars, DevActor))));
    hpPtrs[1] = Actor_Find(F5_PTR(void, (u32)F5_PTR_GET(obj->vars, DevActor)->hpOff[1] + F5_PTR_ADDR(F5_PTR_GET(obj->vars, DevActor))));
    hpPtrs[2] = Actor_Find(F5_PTR(void, (u32)F5_PTR_GET(obj->vars, DevActor)->hpOff[2] + F5_PTR_ADDR(F5_PTR_GET(obj->vars, DevActor))));
    hpPtrs[3] = Actor_Find(F5_PTR(void, (u32)F5_PTR_GET(obj->vars, DevActor)->hpOff[3] + F5_PTR_ADDR(F5_PTR_GET(obj->vars, DevActor))));
    hpPtrs[4] = Actor_Find(F5_PTR(void, (u32)F5_PTR_GET(obj->vars, DevActor)->hpOff[4] + F5_PTR_ADDR(F5_PTR_GET(obj->vars, DevActor))));
    hpArg.parentId = F5_PTR_GET(obj->ai, AiState)->actorId;

    for (i = 0; i < 5; i++) {
        if (hpPtrs[i] == NULL) {
            return;
        }
    }

    obj->numHardpoints = 0;
    if (hob_hardpoint_iter_begin(F5_PTR_GET(obj->model, void), name)) {
        HardpointArg *hp = &hpArg;
        do {
            u32 tag;
            hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), name, 0, &hpArg.mtx, 0, 0);
            if ((*(u32 *)name << 1) & 1U) { actor_create(Devastator_TurretHandler, hp, 2, 0); }
            tag = F5_BE32(*(u32 *)name) & 0xFFFFFF00;
            if (tag == 0x73707400) {
                hpArg.type = 3;
                F5_PTR_SET(hpArg.hpData, void, hpPtrs[4]);
            } else if (tag == 0x62746D00) {
                hpArg.type = 4;
                F5_PTR_SET(hpArg.hpData, void, hpPtrs[3]);
            } else if (tag == 0x73646800) {
                hpArg.type = 2;
                F5_PTR_SET(hpArg.hpData, void, hpPtrs[1]);
            } else if (tag == 0x74707400) {
                hpArg.type = 0;
                F5_PTR_SET(hpArg.hpData, void, hpPtrs[0]);
            } else if (tag == 0x62746700) {
                hpArg.type = 1;
                F5_PTR_SET(hpArg.hpData, void, hpPtrs[2]);
            } else {
                continue;
            }
            id = actor_create(Devastator_TurretHandler, hp, 2, (u8)(Obj_Get(F5_PTR_GET(obj->ai, AiState)->actorId)->prio + 1));
            if (id != 0xFFFF) {
                actor_send_msg(id, 3, &dt);
                obj->hardpoints[obj->numHardpoints++] = id;
            }
        } while (hob_hardpoint_iter_next(name));
    }

    c_memcpy(shldArg.cfg, F5_PTR_GET(obj->vars, DevActor)->shieldCfg, 0x10);
    shldArg.scale = F5_PTR_GET(obj->vars, DevActor)->scale.x;
    shldArg.parentId = F5_PTR_GET(obj->ai, AiState)->actorId;
    hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), "shld", 0, &shldArg.mtx, 0, 0);
    obj->shieldId = actor_create(Devastator_ShieldGenActorHandler, &shldArg, 2, (u8)(Obj_Get(F5_PTR_GET(obj->ai, AiState)->actorId)->prio + 1));
    actor_send_msg(obj->shieldId, 3, &dt);
}

void Devastator_SplitDebris(DevVars *obj, void *model) {
    char name[8];
    Vec3 diff;
    Mat43 m0;
    Mat43 m1;
    EngArg eng;
    ShldArg shld;
    f32 dt = 1.0f / 30.0f;
    s32 i;

    if (!g_InFrontend) {
        eng.scale.x = F5_PTR_GET(obj->vars, DevActor)->scale.x * 100.0f;
        eng.scale.y = F5_PTR_GET(obj->vars, DevActor)->scale.x * 100.0f;
        eng.scale.z = F5_PTR_GET(obj->vars, DevActor)->scale.x * 100.0f;
        eng.parentId = F5_PTR_GET(obj->ai, AiState)->actorId;
    } else {
        eng.parentId = 0xFFFF;
        F5_PTR_SET(eng.model, void, model);
        eng.scale.x = 5.0f;
        eng.scale.y = 5.0f;
        eng.scale.z = 5.0f;
    }

    for (i = 0; i < 4; i++) {
        name[0] = '0';
        name[1] = (char)(i + '1');
        name[2] = '\0';
        hob_inst_get_hardpoint(g_InFrontend ? model : F5_PTR_GET(obj->model, void), name, 0, &eng.mtx, 0, 0);
        eng.idx = i;
        eng.mtx.m[2][0] = -eng.mtx.m[2][0];
        eng.mtx.m[2][1] = -eng.mtx.m[2][1];
        eng.mtx.m[2][2] = -eng.mtx.m[2][2];

        if (!g_InFrontend) {
            obj->vortexIds[i] = actor_create(Devastator_VortexHandler, &eng, 4, (u8)(Obj_Get(F5_PTR_GET(obj->ai, AiState)->actorId)->prio + 1));
            actor_send_msg(obj->vortexIds[i], 3, &dt);
            obj->oldVortexIds[i] = 0xFFFF;
        } else {
            u16 id = actor_create(Devastator_VortexHandler, &eng, 4, 0x56);
            actor_send_msg(id, 3, &dt);
        }

        if (!g_InFrontend) {
            eng.mtx.m[0][1] -= eng.scale.y * 0.25f;
            obj->sectionIds[i] = Attach_CreateRelative(F5_PTR_GET(obj->ai, AiState)->actorId, &eng);
            pose_to_mtx34_scaled(&m0, obj, 1.0f);
            m0.m[3][0] = m0.m[3][1] = m0.m[3][2] = 0.0f;
            hal_MtxInverse(&m1, &m0);
            diff.x = eng.mtx.m[0][0] - obj->pos.x;
            diff.y = eng.mtx.m[0][1] - obj->pos.y;
            diff.z = eng.mtx.m[0][2] - obj->pos.z;
            hal_MtxTransformPoint(&m1, &diff, &obj->corners[i]);

            shld.scale.x = F5_PTR_GET(obj->vars, DevActor)->scale.x * 100.0f;
            shld.scale.y = F5_PTR_GET(obj->vars, DevActor)->scale.y * 100.0f;
            shld.scale.z = F5_PTR_GET(obj->vars, DevActor)->scale.z * 100.0f;
            shld.parentId = F5_PTR_GET(obj->ai, AiState)->actorId;
            F5_PTR_SET(shld.name, char, name);
            sprintf(name, "wshld%d", i + 1);
            shld.mtx = eng.mtx;
            shld.mtx.m[0][1] += shld.scale.y * 0.08f;
            obj->shieldGlowIds[i] = actor_create(Shield_FxHandler, &shld, 4, (u8)(Obj_Get(F5_PTR_GET(obj->ai, AiState)->actorId)->prio + 1));
            actor_send_msg(obj->shieldGlowIds[i], 3, &dt);
            obj->pieceIds[i] = 0xFFFF;
        }
    }
}

const char k_str_vacu0[] = "vacu0";

void Devastator_UpdateState(DevVars *dev, f32 dt) {
    Mat34 mtx;
    Quat blendQuat;
    Vec3 rotVec;
    Vec3 cornerA;
    Vec3 cornerB;

    pose_to_mtx34_scaled(&mtx, dev, 1.0f);
    switch (dev->numGone) {
    case DEV_SECTIONS_LOST_0:
        break;
    case DEV_SECTIONS_LOST_1: {
        dev->firstGone = dev->sectionsGone;
        if (dev->sectionsGone & 5) {
            if (dev->sectionsGone & 1) {
                hal_MtxTransformPoint(&mtx, &dev->corners[1], &cornerA);
                hal_MtxTransformPoint(&mtx, &dev->corners[3], &cornerB);
            } else {
                hal_MtxTransformPoint(&mtx, &dev->corners[1], &cornerB);
                hal_MtxTransformPoint(&mtx, &dev->corners[3], &cornerA);
            }
        } else if (dev->sectionsGone & 2) {
            hal_MtxTransformPoint(&mtx, &dev->corners[0], &cornerB);
            hal_MtxTransformPoint(&mtx, &dev->corners[2], &cornerA);
        } else {
            hal_MtxTransformPoint(&mtx, &dev->corners[0], &cornerA);
            hal_MtxTransformPoint(&mtx, &dev->corners[2], &cornerB);
        }
        dev->tiltAxis.x = cornerB.x - cornerA.x;
        dev->tiltAxis.y = cornerB.y - cornerA.y;
        dev->tiltAxis.z = cornerB.z - cornerA.z;
        dev->tiltPhase += dt * dev->tiltRate;
        if (dev->tiltPhase > 0.5f) {
            dev->tiltPhase = 0.5f;
        }
        dev->tilt = __sinf(dev->tiltPhase * 3.1415927f) * dev->tiltAngle;
        drive_trig_pair_step(&dev->tiltFrom, &dev->tiltAxis, dev->tilt);
        quat_rotate_vector(&dev->tiltFrom, &dev->fwd, &rotVec);
        dev->fwd = rotVec;
        quat_rotate_vector(&dev->tiltFrom, &dev->up, &rotVec);
        dev->up = rotVec;
        break;
    }
    case DEV_SECTIONS_LOST_2: {
        switch (dev->sectionsGone) {
        case DEV_SEC_MASK_01:
            hal_MtxTransformPoint(&mtx, &dev->corners[0], &cornerB);
            hal_MtxTransformPoint(&mtx, &dev->corners[1], &cornerA);
            dev->breaksUp = 1;
            break;
        case DEV_SEC_MASK_23:
            hal_MtxTransformPoint(&mtx, &dev->corners[0], &cornerA);
            hal_MtxTransformPoint(&mtx, &dev->corners[1], &cornerB);
            dev->breaksUp = 1;
            break;
        case DEV_SEC_MASK_12:
            hal_MtxTransformPoint(&mtx, &dev->corners[1], &cornerA);
            hal_MtxTransformPoint(&mtx, &dev->corners[2], &cornerB);
            dev->breaksUp = 1;
            break;
        case DEV_SEC_MASK_03:
            hal_MtxTransformPoint(&mtx, &dev->corners[1], &cornerB);
            hal_MtxTransformPoint(&mtx, &dev->corners[2], &cornerA);
            dev->breaksUp = 1;
            break;
        case DEV_SEC_MASK_02:
            if (dev->firstGone & 1) {
                hal_MtxTransformPoint(&mtx, &dev->corners[0], &cornerA);
                hal_MtxTransformPoint(&mtx, &dev->corners[2], &cornerB);
            } else {
                hal_MtxTransformPoint(&mtx, &dev->corners[0], &cornerB);
                hal_MtxTransformPoint(&mtx, &dev->corners[2], &cornerA);
            }
            break;
        case DEV_SEC_MASK_13:
            if (dev->firstGone & 2) {
                hal_MtxTransformPoint(&mtx, &dev->corners[1], &cornerB);
                hal_MtxTransformPoint(&mtx, &dev->corners[3], &cornerA);
            } else {
                hal_MtxTransformPoint(&mtx, &dev->corners[1], &cornerA);
                hal_MtxTransformPoint(&mtx, &dev->corners[3], &cornerB);
            }
            break;
        }
        dev->tiltAxis.x = cornerB.x - cornerA.x;
        dev->tiltAxis.y = cornerB.y - cornerA.y;
        dev->tiltAxis.z = cornerB.z - cornerA.z;
        dev->tiltPhase += dt * dev->tiltRate;
        if (dev->tiltPhase > 0.5f) {
            if (dev->breaksUp != 0) {
                dev->tiltPhase = 0.5f;
            } else {
                dev->tiltPhase -= 2.0f;
            }
        }
        {
            f32 angle = __sinf(dev->tiltPhase * 3.1415927f) * dev->tiltAngle;
            dev->tilt = angle;
            dev->tiltBlend += dt * dev->tiltRate;
            if (dev->tiltBlend < 1.0f) {
                drive_trig_pair_step(&dev->tiltTo, &dev->tiltAxis, angle);
                quat_slerp_step(&dev->tiltFrom, &dev->tiltTo, dev->tiltBlend, &blendQuat);
                quat_rotate_vector(&blendQuat, &dev->fwd, &rotVec);
                dev->fwd = rotVec;
                quat_rotate_vector(&blendQuat, &dev->up, &rotVec);
                dev->up = rotVec;
            } else {
                drive_trig_pair_step(&dev->tiltFrom, &dev->tiltAxis, dev->tilt);
                quat_rotate_vector(&dev->tiltFrom, &dev->fwd, &rotVec);
                dev->fwd = rotVec;
                quat_rotate_vector(&dev->tiltFrom, &dev->up, &rotVec);
                dev->up = rotVec;
            }
        }
        break;
    }
    case DEV_SECTIONS_LOST_3:
    case DEV_SECTIONS_LOST_4: {
        f32 angle;
        dev->breaksUp = 1;
        dev->tiltPhase += dt * dev->tiltRate;
        if (dev->tiltPhase > 0.5f) {
            dev->tiltPhase = 0.5f;
        }
        angle = __sinf(dev->tiltPhase * 3.1415927f) * dev->tiltAngle;
        dev->tilt = angle;
        dev->tiltBlend += dt * dev->tiltRate;
        if (dev->tiltBlend < 1.0f) {
            drive_trig_pair_step(&dev->tiltTo, &dev->tiltAxis, angle);
            quat_slerp_step(&dev->tiltFrom, &dev->tiltTo, dev->tiltBlend, &blendQuat);
            quat_rotate_vector(&blendQuat, &dev->fwd, &rotVec);
            dev->fwd = rotVec;
            quat_rotate_vector(&blendQuat, &dev->up, &rotVec);
            dev->up = rotVec;
            basis_orthonormalize(dev);
        } else {
            drive_trig_pair_step(&dev->tiltFrom, &dev->tiltAxis, dev->tilt);
            quat_rotate_vector(&dev->tiltFrom, &dev->fwd, &rotVec);
            dev->fwd = rotVec;
            quat_rotate_vector(&dev->tiltFrom, &dev->up, &rotVec);
            dev->up = rotVec;
            basis_orthonormalize(dev);
        }
        break;
    }
    }
}

void Devastator_SpawnEffects_B(Vec3 *pos) {
    SfxEmitterParams p;
    f32 s0 = 10.0f;
    f32 s1 = 15.0f;
    p.radius = 5.0f;
    p.pos = *pos;
    p.vel.x = 0.0f;
    p.vel.y = -3.0f;
    p.vel.z = 0.0f;
    p.speedVar = 0.0f;
    p.dir.x = 0.0f;
    p.dir.y = 0.0f;
    p.dir.z = 1.0f;
    p.side.x = 1.0f;
    p.side.y = 0.0f;
    p.side.z = 0.0f;
    p.spawnRadius = 0.1f;
    p.spreadDir = 0;
    p.spreadSide = 0;
    p.rate = 2.0f;
    p.rateVarBits = 0;
    p.rateDecayBits = 0;
    p.life = 3.0f;
    p.lifeVarBits = 0;
    p.drag = 0.8f;
    p.alphaScale = 1.0f;
    p.alphaVarBits = 0;
    F5_PTR_SET(p.frames, void, F5_PTR_GET(g_ParticleSprites, u8) + 0x1C);
    p.numFrames = 1;
    F5_PTR_SET(p.colors, void, (World_GetSurfaceType(pos->x, pos->z, g_HeightCache) == 0) ? &g_dust_ramp_primary : &g_dust_ramp_secondary);
    p.numColors = 0x10;
    p.sizeStart = (u16)(256.0f * s0);
    p.sizeEnd = (u16)(256.0f * s1);
    p.maxParticles = 4;
    p.meshFlags = 0x09000000;
    p.flags = 1;
    particle_emitter_create(&p);
}

void Devastator_SpawnEffects_A(DevVars *dev) {
    Vec4 base, dx, dz;
    Vec3 pt;
    s32 i;
    spark_arc_spawn_between(F5_PTR_GET(dev->ai, AiState)->actorId, &base, &dx, &dz, 1.05f);
    for (i = 0; i < 3; i++) {
        pt.x = base.x + (dx.x / 3.0f) * (f32)i;
        pt.z = base.z + (dx.z / 3.0f) * (f32)i;
        pt.y = World_GetHeight(pt.x, pt.z, g_HeightCache, NULL);
        Devastator_SpawnEffects_B(&pt);
        pt.x = base.x + dz.x + (dx.x / 3.0f) * (f32)i;
        pt.z = base.z + dz.z + (dx.z / 3.0f) * (f32)i;
        pt.y = World_GetHeight(pt.x, pt.z, g_HeightCache, NULL);
        Devastator_SpawnEffects_B(&pt);
    }
    for (i = 1; i < 4; i++) {
        pt.x = base.x + (dz.x / 5.0f) * (f32)i;
        pt.z = base.z + (dz.z / 5.0f) * (f32)i;
        pt.y = World_GetHeight(pt.x, pt.z, g_HeightCache, NULL);
        Devastator_SpawnEffects_B(&pt);
        pt.x = base.x + dx.x + (dz.x / 5.0f) * (f32)i;
        pt.z = base.z + dx.z + (dz.z / 5.0f) * (f32)i;
        pt.y = World_GetHeight(pt.x, pt.z, g_HeightCache, NULL);
        Devastator_SpawnEffects_B(&pt);
    }
}

static inline void call_sfx(DevVars *obj, f32 vol, s32 flag) {
    sndAddEmitter(0, obj, &obj->vel, 25.0f, vol, 0, 0x74, 0x7F, 0x64);
    if (flag) {
        obj->state = 4;
    }
    sndAddEmitter(0, obj, &obj->vel, 25.0f, vol, 0, 0x76, 0x7F, 0x64);
}

void Devastator_UpdateDebrisFall(DevVars *obj, f32 dt) {
    ObjHitMsg msg;
    f32 h;
    s32 i;

    c_memcpy(obj, obj->flown, 0x30);
    obj->vel.y += dt * 0.7f;
    obj->pos.x += obj->vel.x * dt;
    obj->pos.y += obj->vel.y * dt;
    obj->pos.z += obj->vel.z * dt;

    h = World_GetHeight(obj->pos.x, obj->pos.z, g_HeightCache, NULL);
    if (h <= obj->pos.y) {
        obj->pos.y = h;
        obj->state = 3;
        obj->scaleY = obj->scale;
        obj->restScaleY = obj->scale * 0.9f;
        for (i = 0; i < 4; i++) {
            if (obj->sectionIds[i] != 0xFFFF) {
                actor_destroy(obj->sectionIds[i]);
                obj->sectionIds[i] = 0xFFFF;
            }
        }
        msg.sourceId = 0xFFFF;
        msg.shooterId = 0xFFFF;
        msg.type = 7;
        msg.damage = 0xFFFF;
        msg.pos = 0;
        for (i = 0; i < obj->numHardpoints; i++) {
            if (obj->hardpoints[i] != 0xFFFF) {
                actor_send_msg(obj->hardpoints[i], 5, &msg);
                obj->hardpoints[i] = 0xFFFF;
            }
        }
        Devastator_SpawnEffects_A(obj);
        {
            f32 vol = 0.8f;
            call_sfx(obj, vol, 0);
        }
    }

    c_memcpy(obj->flown, obj, 0x30);
}

void Devastator_UpdateTilt(DevVars *dev, f32 dt) {
    Vec3 rotVec;
    Vec3 upAxis = { 0.0f, 1.0f, 0.0f };
    f32 ang;
    ang = three_component_dot_product(&upAxis, &dev->up);
    if (ang < 0.9996f) {
        hal_VecCross(&dev->tiltAxis, &dev->up, &upAxis);
        if (vec3_length(&dev->tiltAxis) > 0.00001f) {
            ang = math_acos_via_asin_complement(ang) * 57.29578f;
            if (ang > dt * 3.0f) {
                ang = dt * 3.0f;
            }
            drive_trig_pair_step(&dev->tiltFrom, &dev->tiltAxis, ang);
            quat_rotate_vector(&dev->tiltFrom, &dev->fwd, &rotVec);
            dev->fwd = rotVec;
            quat_rotate_vector(&dev->tiltFrom, &dev->up, &rotVec);
            dev->up = rotVec;
            basis_orthonormalize(dev);
            dev->scaleY -= (dev->scale - dev->restScaleY) * dt * 0.33f;
            if (dev->scaleY < dev->restScaleY) {
                dev->scaleY = dev->restScaleY;
            }
        }
    }
}

s32 Devastator_DebrisHandler(ActorArg *actorArg, u16 msg, DebrisMsg *debrisMsg) {
    DebrisObj *obj = F5_PTR_GET(actorArg->obj, DebrisObj);
    Quat q;

    switch (msg) {
        case MSG_CREATE: {
            f32 s0, s1;
            F5_PTR_SET(obj->model, ModelInst, hob_inst_create("debris1"));
            obj->pos.x = F5_PTR_GET(debrisMsg->em, EmitterInfo)->pos.x + F5_PTR_GET(debrisMsg->pt, PartInfo)->offset.x;
            obj->pos.y = F5_PTR_GET(debrisMsg->em, EmitterInfo)->pos.y + F5_PTR_GET(debrisMsg->pt, PartInfo)->offset.y;
            obj->pos.z = F5_PTR_GET(debrisMsg->em, EmitterInfo)->pos.z + F5_PTR_GET(debrisMsg->pt, PartInfo)->offset.z;
            obj->fwd.x = 0.0f;
            obj->fwd.y = 0.0f;
            obj->fwd.z = 1.0f;
            obj->up.x = 0.0f;
            obj->up.y = 1.0f;
            obj->up.z = 0.0f;

            s0 = (f32)F5_PTR_GET(debrisMsg->em, EmitterInfo)->sizeStart * (1.0f / 256.0f) * 0.2f;
            obj->size = s0;
            s1 = (f32)F5_PTR_GET(debrisMsg->em, EmitterInfo)->sizeEnd * (1.0f / 256.0f) * 0.2f;
            {
                f32 diff = s1 - s0;
                if (F5_PTR_GET(debrisMsg->pt, PartInfo)->life != 0.0f) {
                    obj->sizeRate = diff / F5_PTR_GET(debrisMsg->pt, PartInfo)->life;
                    if ((((u32)obj) << 1) & 1U) { obj->size = diff; }
                } else {
                    obj->sizeRate = 0.0f;
                }
            }

            do {
                obj->rotAxis.x = ((f32)(Rand_Next() & 0x7F) - 64.0f) * (1.0f / 64.0f);
                obj->rotAxis.y = ((f32)(Rand_Next() & 0x7F) - 64.0f) * (1.0f / 64.0f);
                obj->rotAxis.z = ((f32)(Rand_Next() & 0x7F) - 64.0f) * (1.0f / 64.0f);
            } while (vec3_length(&obj->rotAxis) == 0.0f);
            hal_VecNormalize(&obj->rotAxis);
            obj->rotSpeed = ((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / 180.0f);
            break;
        }
        case MSG_DESTROY:
            hob_inst_destroy(F5_PTR_GET(obj->model, ModelInst));
            break;
        case MSG_DRAW: {
            f32 dt = debrisMsg->dt;
            f32 sz;
            obj->pos.x = F5_PTR_GET(debrisMsg->em, EmitterInfo)->pos.x + F5_PTR_GET(debrisMsg->pt, PartInfo)->offset.x;
            obj->pos.y = F5_PTR_GET(debrisMsg->em, EmitterInfo)->pos.y + F5_PTR_GET(debrisMsg->pt, PartInfo)->offset.y;
            obj->pos.z = F5_PTR_GET(debrisMsg->em, EmitterInfo)->pos.z + F5_PTR_GET(debrisMsg->pt, PartInfo)->offset.z;
            quat_from_unit_axis_angle(&q, &obj->rotAxis, obj->rotSpeed * dt);
            quat_rotate_vector(&q, &obj->fwd, &obj->fwd);
            quat_rotate_vector(&q, &obj->up, &obj->up);
            sz = obj->size + obj->sizeRate * dt;
            if (sz != 0.0f) {
                pose_to_mtx34_scaled(F5_PTR_GET(obj->model, ModelInst)->mtx, obj, sz);
                Model_Draw(F5_PTR_LOAD(F5_PTR_GET(debrisMsg->view, F5Ptr32), void), F5_PTR_GET(obj->model, ModelInst), obj, 1.0f);
            }
            break;
        }
    }
    return 1;
}

void actor_delayed_fx_handler(DevVars *dev) {
    ObjFrame vent;
    Vec3 pos;
    u8 name[6];
    EmitterParams p;
    f32 sizeStart;
    f32 sizeEnd;
    u16 em;

    dev->smokeTimer -= 0.033333335f;
    if (dev->smokeTimer <= 0.0f) {
        dev->smokeTimer = 0.4f;
        name[0] = 'v';
        name[1] = 'a';
        name[2] = 'c';
        name[3] = 'u';
        name[4] = (Rand_Next() % 7) + '0';
        if (name[4] == '3' || name[4] == '6') {
            name[4] = '0';
        }
        name[5] = '\0';
        hob_inst_get_hardpoint(F5_PTR_GET(dev->model, void), name, 0, &vent, NULL, 0);
        pos.x = vent.pos.x + vent.fwd.x * 6.0f;
        pos.z = vent.pos.z + vent.fwd.z * 6.0f;
        pos.y = World_GetHeight(pos.x, pos.z, g_HeightCache, NULL);

        dev->smokeForce[0].pos = vent.pos;
        dev->smokeForce[0].accel.x = 0.0f;
        dev->smokeForce[0].accel.y = 0.0f;
        dev->smokeForce[0].accel.z = 0.0f;
        dev->smokeForce[0].radiusSq = 144.0f;
        dev->smokeForce[0].strength = 60.0f;
        dev->smokeForce[0].isPoint = 1;

        dev->smokeForce[1].pos.x = vent.pos.x + vent.fwd.x * 3.0f;
        dev->smokeForce[1].pos.y = vent.pos.y + vent.fwd.y * 3.0f;
        dev->smokeForce[1].pos.z = vent.pos.z + vent.fwd.z * 3.0f;
        dev->smokeForce[1].accel.x = 0.0f;
        dev->smokeForce[1].accel.y = 0.0f;
        dev->smokeForce[1].accel.z = 0.0f;
        dev->smokeForce[1].radiusSq = 60.0f;
        dev->smokeForce[1].strength = -24.0f;
        dev->smokeForce[1].isPoint = 1;

        dev->smokeForce[2].pos = vent.pos;
        dev->smokeForce[2].accel.x = 0.0f;
        dev->smokeForce[2].accel.y = 0.0f;
        dev->smokeForce[2].accel.z = 0.0f;
        dev->smokeForce[2].radiusSq = 160.0f;
        dev->smokeForce[2].strength = 80.0f;
        dev->smokeForce[2].isPoint = 1;

        dev->smokeForce[3].pos.x = vent.pos.x + vent.fwd.x * 3.0f;
        dev->smokeForce[3].pos.y = vent.pos.y + vent.fwd.y * 3.0f;
        dev->smokeForce[3].pos.z = vent.pos.z + vent.fwd.z * 3.0f;
        dev->smokeForce[3].accel.x = 0.0f;
        dev->smokeForce[3].accel.y = 0.0f;
        dev->smokeForce[3].accel.z = 0.0f;
        dev->smokeForce[3].radiusSq = 60.0f;
        dev->smokeForce[3].strength = -35.0f;
        dev->smokeForce[3].isPoint = 1;

        sizeStart = (f32)((fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 42.666668f) + 0.5) * 0.7f);
        sizeEnd = (f32)((fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 42.666668f) + 0.5) * 0.3f);
        p.radius = 5.0f;
        p.pos = pos;
        p.vel.x = 0.0f;
        p.vel.y = -2.0f;
        p.vel.z = 0.0f;
        p.speedVar = 0.0f;
        p.dir.x = 0.0f;
        p.dir.y = 0.0f;
        p.dir.z = 1.0f;
        p.side.x = 1.0f;
        p.side.y = 0.0f;
        p.side.z = 0.0f;
        p.spawnRadius = 2.0f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.rate = 10.0f;
        p.rateVar = 0.0f;
        p.rateDecay = 0.0f;
        p.life = 1.8f;
        p.lifeVar = 0.0f;
        p.drag = 0.8f;
        p.alphaScale = 1.0f;
        p.alphaVar = 0.0f;
        F5_PTR_SET(p.frames, void, F5_PTR_GET(g_ParticleSprites, u8) + 0x1C);
        p.numFrames = 1;
        F5_PTR_SET(p.colors, void, F5_PTR_GET(particle_colors, void));
        p.numColors = 16;
        p.sizeStart = (u16)(u32)(sizeStart * 256.0f);
        p.sizeEnd = (u16)(u32)(sizeEnd * 256.0f);
        p.maxParticles = (u16)(u32)p.rate;
        p.meshFlags = 0x09000000;
        p.flags = 0x41;
        F5_PTR_SET(p.childHandler, void, (void *)&Devastator_DebrisHandler);
        em = particle_emitter_create(&p);
        particle_emitter_add_force_field(em, &dev->smokeForce[0]);
        particle_emitter_add_force_field(em, &dev->smokeForce[1]);

        sizeStart = (f32)(fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f) + 0.6f) * 0.7f;
        sizeEnd = 0.1f;
        p.radius = 5.0f;
        p.pos = pos;
        p.vel.x = 0.0f;
        p.vel.y = -1.8f;
        p.vel.z = 0.0f;
        p.speedVar = 0.0f;
        p.dir.x = 0.0f;
        p.dir.y = 0.0f;
        p.dir.z = 1.0f;
        p.side.x = 1.0f;
        p.side.y = 0.0f;
        p.side.z = 0.0f;
        p.spawnRadius = 0.8f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.rate = 40.0f;
        p.rateVar = 0.0f;
        p.rateDecay = 0.0f;
        p.life = 1.0f;
        p.lifeVar = 0.0f;
        p.drag = 0.8f;
        p.alphaScale = 1.0f;
        p.alphaVar = 0.0f;
        F5_PTR_SET(p.frames, void, F5_PTR_GET(g_ParticleSprites, u8) + 0x1C);
        p.numFrames = 1;
        F5_PTR_SET(p.colors, void, F5_PTR_GET(particle_colors, void));
        p.numColors = 16;
        p.sizeStart = (u16)(u32)(sizeStart * 256.0f);
        p.sizeEnd = (u16)(u32)(sizeEnd * 256.0f);
        p.maxParticles = (u16)(u32)p.rate;
        p.meshFlags = 0x09000000;
        p.flags = 1;
        em = particle_emitter_create(&p);
        particle_emitter_add_force_field(em, &dev->smokeForce[2]);
        particle_emitter_add_force_field(em, &dev->smokeForce[3]);
    }
}
