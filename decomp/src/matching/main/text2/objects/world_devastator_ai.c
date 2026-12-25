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
    f32 cone;
    f32 trackSpeed;
    f32 range;
    f32 playerCone;
    f32 playerRange;
    f32 gunPeriod;
    f32 gunPause;
    f32 gunShots;
    f32 gunVariance;
    s32 shots;
    s32 homing;
    s32 shellLife;
    f32 maxHeight;
    f32 homeDelay;
    s32 fireFlag;
    s32 fireCounter;
    s32 fireCount;
} DevTurretActor;
typedef struct {
    ObjBody body;
    void *model;
    DevTurretActor *vars;
    AiState *ai;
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
    s32 model;
    u8 pad_34[4];
    s32 ai;
    u8 pad_3c[0x5c];
    s32 flashZero;
    u8 pad_9c[8];
    s16 weaponType;
} DevTurretFireObj;
typedef struct {
    u32 pad_0x00;
    DevTurretObj *obj;
} DevTurretArg;
typedef struct {
    u8 pad_0[4];
    DevTurretFireObj *obj;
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
    s32 speed;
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
    void *model;
    DevActor *vars;
    AiState *ai;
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
    void *hpData;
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
    void *model;
} EngArg;
typedef struct {
    Mat43 mtx;
    Vec3 scale;
    u16 parentId;
    u16 pad_0x3e;
    char *name;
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
    void *frames;
    void *colors;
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
    ModelInst *model;
    f32 size;
    f32 sizeRate;
    Vec3 rotAxis;
    f32 rotSpeed;
} DebrisObj;
typedef struct {
    u32 pad_0x00;
    DebrisObj *obj;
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
    EmitterInfo *em;
    PartInfo *pt;
    f32 dt;
    void **view;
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
    void *childHandler;
    void *frames;
    void *colors;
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
extern u8 *g_ParticleSprites;
extern s32 g_dust_ramp_secondary;
extern s32 g_dust_ramp_primary;
extern void *particle_colors;

extern void Ai_InitHealth(AiState *, void *, s32);
extern void ai_target_cone_init(AiState *, f32, f32, f32, f32);
extern void ai_set_weapon_slot(AiState *, f32, f32, f32, f32, void *, s32, f32, f32, s32);
extern void Ai_SetMode(AiState *, s32);
extern void ai_set_weapon_sub_delay(s32, f32, s32);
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
extern void ai_predict_target_pos(DevTurretObj *, void *, s32, Vec3 *);
extern void *Actor_Find(void *);
extern u8 hob_hardpoint_iter_begin(void *, char *);
extern ActorInfo *Obj_Get(u16);
extern u16 actor_create(void *, void *, s32, u8);
extern u8 hob_hardpoint_iter_next(char *);
extern void c_memcpy(void *, void *, s32);
extern void Devastator_TurretHandler(void);
extern void Devastator_ShieldGenActorHandler(void);
extern u16 Attach_CreateRelative(u16, void *);
extern s32 sprintf(char *, const char *, ...);
extern void Devastator_VortexHandler(void);
extern void Shield_FxHandler(void);
extern void quat_slerp_step(Quat *, Quat *, f32, Quat *);
extern f32 __sinf(f32);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern void spark_arc_spawn_between(u16, Vec4 *, Vec4 *, Vec4 *, f32);
extern void actor_destroy(u16);
extern ModelInst *hob_inst_create(char *);
extern void hob_inst_destroy(ModelInst *);
extern void Model_Draw(void *, ModelInst *, DebrisObj *, f32);
extern void particle_emitter_add_force_field(u16, ParticleForce *);
extern f64 fabs(f64);
s32 Devastator_AimGun_A(DevTurretFireArg *arg0);
s32 Devastator_AimGun_B(DevTurretFireArg *arg0);
s32 Devastator_AimGun_C(DevTurretFireArg *arg0, s32 arg1);
s32 Devastator_AimGun_D(DevTurretFireArg *arg0, s32 arg1);
s32 Devastator_AimGun_E(DevTurretArg *arg0);

void Devastator_OnAiReset_B(DevTurretArg *arg0) {
    extern DevKindInfo g_DevKinds[];

    DevTurretObj *obj = arg0->obj;
    DevTurretActor *vars = obj->vars;
    f32 b, a, c, d;
    void *fn;

    obj->dying = 0;
    obj->ai->healthIsValue = 1;
    Ai_InitHealth(obj->ai, vars->healthData, 0);

    obj->trackingSpeed = *(f32 *)((u8 *)vars + g_Difficulty * 4 + 0x88) * 30.0f;
    obj->recoil = 0;
    obj->barrel = 0;
    obj->flash = 1.0f;

    a = *(f32 *)((u8 *)vars + g_Difficulty * 4 + 0x84);
    b = *(f32 *)((u8 *)vars + g_Difficulty * 4 + 0x8c);
    c = *(f32 *)((u8 *)vars + g_Difficulty * 4 + 0x90);
    d = *(f32 *)((u8 *)vars + g_Difficulty * 4 + 0x94);

    if (obj->weaponType != 4) {
        if (b > 50.0f) b = 50.0f;
        if (d > 50.0f) d = 50.0f;
        if (a > 70.0f) a = 70.0f;
        if (c > 70.0f) c = 70.0f;
    }

    ai_target_cone_init(obj->ai, a, b, c, d);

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
            ai_set_weapon_slot(obj->ai, vars->gunPeriod, vars->gunPause, vars->gunShots, vars->gunVariance, fn, 0, g_DevKinds[obj->weaponType].shotSpeed, 15.0f, 0);
            break;
        case DEVTURRET_BTM:
            ai_set_weapon_slot(obj->ai, vars->gunPeriod, vars->gunPause, vars->gunShots, vars->gunVariance, Devastator_AimGun_E, 0, g_DevKinds[obj->weaponType].shotSpeed, 50.0f, 0);
            obj->shotsLeft = *(s32 *)((u8 *)vars + g_Difficulty * 4 + 0xa8);
            break;
    }

    if ((((u32)vars << 1) & 1U)) { do { do { do { vars->shots = (s32)vars; vars->cone = (f32)(s32)vars; } while (0); } while (0); } while (0); }
    Ai_SetMode(obj->ai, 1);
}

s32 Devastator_AimGun_A(DevTurretFireArg *arg0) {
    extern DevKindProjTable g_DevKinds;
    extern void hob_inst_get_hardpoint(s32, char *, s32, Mat43 *, Mat43 *, s32);
    extern u8 ai_check_line_of_fire_offset(s32, Mat43 *, f32, s32, f32 *);
    extern void ai_fire_projectile(s32, s32, Mat43 *, DevKindProjSlice *, s32, f32, f32);
    extern void sndAddEmitter(s32, DevTurretFireObj *, void *, f32, f32, s32, s32, s32, s32);

    Mat43 sp28;
    Mat43 sp58;
    Mat43 sp88;
    f32 spB8;
    f32 spBC;
    DevTurretFireObj *obj = arg0->obj;
    hob_inst_get_hardpoint(obj->model, "a_b", 0, &sp28, &sp88, 0);
    hob_inst_get_hardpoint(obj->model, "a_b", 1, &sp58, &sp88, 1);
    if (ai_check_line_of_fire_offset(obj->ai, &sp28, 0.5f, 0, &spB8) == 1 &&
        ai_check_line_of_fire_offset(obj->ai, &sp58, 0.5f, 0, &spBC) == 1) {
        ai_fire_projectile(obj->ai, 2, &sp28, &g_DevKinds.items[obj->weaponType], 0, g_DevKinds.items[obj->weaponType].shotSpeed, spB8);
        ai_fire_projectile(obj->ai, 2, &sp58, &g_DevKinds.items[obj->weaponType], 0, g_DevKinds.items[obj->weaponType].shotSpeed, spBC);
        sndAddEmitter(0, obj, obj->vel, 12.0f, 0.3f, 0, 21, 110, 60);
        obj->flashZero = 0;
    }
    return 0;
}

s32 Devastator_AimGun_B(DevTurretFireArg *arg0) {
    extern DevKindProjTable g_DevKinds;
    extern void hob_inst_get_hardpoint(s32, char *, s32, Mat43 *, Mat43 *, s32);
    extern u8 ai_check_line_of_fire_offset(s32, Mat43 *, f32, s32, f32 *);
    extern void ai_fire_projectile(s32, s32, Mat43 *, DevKindProjSlice *, s32, f32, f32);
    extern void sndAddEmitter(s32, DevTurretFireObj *, void *, f32, f32, s32, s32, s32, s32);

    Mat43 sp28;
    Mat43 sp58;
    Mat43 sp88;
    f32 spB8;
    f32 spBC;
    DevTurretFireObj *obj = arg0->obj;
    hob_inst_get_hardpoint(obj->model, "a_b", 0, &sp28, &sp88, 0);
    hob_inst_get_hardpoint(obj->model, "a_b", 1, &sp58, &sp88, 1);
    if (ai_check_line_of_fire_offset(obj->ai, &sp28, 0.5f, 0, &spB8) == 1 &&
        ai_check_line_of_fire_offset(obj->ai, &sp58, 0.5f, 0, &spBC) == 1) {
        ai_fire_projectile(obj->ai, 2, &sp28, &g_DevKinds.items[obj->weaponType], 0, g_DevKinds.items[obj->weaponType].shotSpeed, spB8);
        ai_fire_projectile(obj->ai, 2, &sp58, &g_DevKinds.items[obj->weaponType], 0, g_DevKinds.items[obj->weaponType].shotSpeed, spBC);
        sndAddEmitter(0, obj, obj->vel, 12.0f, 0.3f, 0, 21, 110, 60);
        obj->flashZero = 0;
    }
    return 0;
}

s32 Devastator_AimGun_C(DevTurretFireArg *arg0, s32 arg1) {
    extern void hob_inst_get_hardpoint(s32, char *, s32, Mat43 *, s32, s32);
    extern u8 ai_check_line_of_fire_offset(s32, Mat43 *, f32, s32, f32 *);
    extern void ai_fire_projectile(s32, s32, Mat43 *, DevKindProjSlice *, s32, f32, f32);
    extern void sndAddEmitter(s32, DevTurretFireObj *, void *, f32, f32, s32, s32, s32, s32);

    Mat43 sp28;
    f32 sp58;
    DevTurretFireObj *obj = arg0->obj;
    if (arg1 != 2) {
        ai_set_weapon_sub_delay(obj->ai, 1.0f / 15.0f, 0);
        hob_inst_get_hardpoint(obj->model, "a_b_c", arg1, &sp28, 0, 0);
    } else {
        hob_inst_get_hardpoint(obj->model, "a_b_c", 2, &sp28, 0, 0);
    }
    if (ai_check_line_of_fire_offset(obj->ai, &sp28, 0.5f, 0, &sp58) == 1) {
        ai_fire_projectile(obj->ai, 2, &sp28, &k_devastator_gun_proj_params[obj->weaponType], 0, ((f32 *)&k_devastator_gun_proj_params[obj->weaponType])[3], sp58);
        sndAddEmitter(0, obj, obj->vel, 12.0f, 0.3f, 0, 21, 110, 60);
        obj->flashZero = 0;
    }
    return 0;
}

s32 Devastator_AimGun_D(DevTurretFireArg *arg0, s32 arg1) {
    extern void hob_inst_get_hardpoint(s32, char *, s32, Mat43 *, s32, s32);
    extern u8 ai_check_line_of_fire_offset(s32, Mat43 *, f32, s32, f32 *);
    extern void ai_fire_projectile(s32, s32, Mat43 *, DevKindProjSlice *, s32, f32, f32);
    extern void sndAddEmitter(s32, DevTurretFireObj *, void *, f32, f32, s32, s32, s32, s32);

    Mat43 sp28;
    f32 sp58;
    DevTurretFireObj *obj = arg0->obj;
    switch (arg1) {
    case DEVGUN_BARREL_A:
        ai_set_weapon_sub_delay(obj->ai, 1.0f / 30.0f, 0);
    case DEVGUN_BARREL_B:
        hob_inst_get_hardpoint(obj->model, "a_b", arg1, &sp28, 0, 0);
        break;
    }
    if (ai_check_line_of_fire_offset(obj->ai, &sp28, 0.5f, 0, &sp58) == 1) {
        ai_fire_projectile(obj->ai, 2, &sp28, &k_devastator_gun_proj_params[obj->weaponType], 0, ((f32 *)&k_devastator_gun_proj_params[obj->weaponType])[3], sp58);
        sndAddEmitter(0, obj, obj->vel, 12.0f, 0.3f, 0, 21, 110, 60);
        obj->flashZero = 0;
    }
    return 0;
}

s32 Devastator_AimGun_E(DevTurretArg *arg0) {
    extern DevKindProjTable g_DevKinds;
    extern Vec3 *ai_get_target_pose(void *, Mat43 *);
    extern void hob_inst_get_hardpoint(void *, char *, u16, Mat43 *, s32, s32);
    extern u8 ai_check_line_of_fire_offset(void *, Mat43 *, f32, s32, f32 *);
    extern u16 ai_fire_projectile(void *, s32, Mat43 *, DevKindProjSlice *, s32, f32, f32);
    extern void actor_send_msg(u16, s32, void *);
    extern void sndAddEmitter(s32, DevTurretObj *, Vec3 *, f32, f32, s32, s32, s32, s32);

    DevTurretObj *obj = arg0->obj;
    Mat43 mtx;
    DevShellModMsg msg;
    f32 dist;
    s32 ret = 0;
    DevTurretActor *vars = obj->vars;
    Vec3 *v;
    char *bone;
    u16 proj;

    if ((vars->fireFlag != 0 && g_ScriptFlags[vars->fireFlag - 1] == 0) ||
        (vars->fireCounter != 0 && g_GameCounters[vars->fireCounter - 1] < vars->fireCount)) {
        return 0;
    }

    v = ai_get_target_pose(obj->ai, &mtx);
    if (obj->vars->maxHeight * 0.25f < v->y) {
        return 0;
    }

    if (obj->barrel < 2) {
        bone = "a_b";
    } else {
        bone = "c_d";
    }
    hob_inst_get_hardpoint(obj->model, bone, (u16)(obj->barrel & 1), &mtx, 0, 0);
    obj->barrel = (obj->barrel + 1) % 4;

    if (ai_check_line_of_fire_offset(obj->ai, &mtx, 0.5f, 0, &dist) != 1) {
        return ret;
    }

    msg.type = 0;
    msg.id = ai_get_target_id(obj->ai);
    msg.life = 0.0f;
    msg.life = (f32)(*(s32 *)((u8 *)obj->vars + g_Difficulty * 4 + 0xb0)) * (1.0f / 30.0f);
    msg.param08 = 0.0f;
    msg.param0c = 0.0f;
    msg.homingLimit = -1.0f;
    msg.mode = 0;

    proj = ai_fire_projectile(obj->ai, 0xB, &mtx, &g_DevKinds.items[obj->weaponType], 0, g_DevKinds.items[obj->weaponType].shotSpeed, dist);
    if (obj->vars->homing != 0) {
        actor_send_msg(proj, 0xA, &msg);
        msg.type = 4;
        msg.homeDelay = obj->vars->homeDelay;
        actor_send_msg(proj, 0xA, &msg);
    }

    sndAddEmitter(0, obj, &obj->body.vel, 12.0f, 0.3f, 0, 0x15, 0x6E, 0x3C);
    if (--obj->shotsLeft == 0) {
        ret = 1;
    }
    return ret;
}

void Devastator_UpdateMove(DevTurretObj *t, f32 dt) {
    extern void hal_MtxTransformPoint(Mtx *, Vec3 *, Vec3 *);
    extern void hal_MtxInverse(Mtx *, Mtx *);
    extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
    extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
    extern f32 vec3_length(Vec3 *);
    extern f32 hal_VecNormalize(Vec3 *);
    extern void pose_to_mtx34_scaled(Mtx *, DevTurretObj *, f32);
    extern void *ai_get_target_pose(void *, ObjBody *);
    extern DevTurretSpec g_DevKinds[];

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

    if (ai_has_valid_target(t->ai) == 1 && ai_is_target_in_cone(t->ai) == 1) {
        f32 ang;

        ai_predict_target_pos(t, ai_get_target_pose(t->ai, &targetBody), g_DevKinds[t->weaponType].speed, &lead);
        pose_to_mtx34_scaled(&m1, t, 1.0f);
        hal_MtxInverse(&m2, &m1);
        hal_MtxTransformPoint(&m2, &lead, &curDir);
        curDir.x += g_DevKinds[t->weaponType].offset.x * t->scale;
        curDir.y += g_DevKinds[t->weaponType].offset.y * t->scale;
        curDir.z += g_DevKinds[t->weaponType].offset.z * t->scale;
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
            if (t->yaw > g_DevKinds[t->weaponType].maxYaw) {
                t->yaw = g_DevKinds[t->weaponType].maxYaw;
            } else if (t->yaw < g_DevKinds[t->weaponType].minYaw) {
                t->yaw = g_DevKinds[t->weaponType].minYaw;
            }
            if (t->pitch > g_DevKinds[t->weaponType].maxPitch) {
                t->pitch = g_DevKinds[t->weaponType].maxPitch;
            } else if (t->pitch < g_DevKinds[t->weaponType].minPitch) {
                t->pitch = g_DevKinds[t->weaponType].minPitch;
            }
        }
    } else {
        ai_clear_target(t->ai);
    }
}

void Devastator_ShieldGenHandler(DevVars *obj) {
    extern void hob_inst_get_hardpoint(void *, char *, s32, Mat43 *, s32, s32);
    extern void actor_send_msg(u16, s32, f32 *);

    char name[16];
    HardpointArg hpArg;
    ShieldArg shldArg;
    void *hpPtrs[5];
    f32 dt;
    s32 i;
    u16 id;

    dt = 1.0f / 30.0f;
    if (((u32)obj << 1) & 1U) { dt = 0.0f; }
    hpArg.scale = obj->vars->scale.x;
    hpPtrs[0] = Actor_Find((void *)((u32)obj->vars->hpOff[0] + (u32)obj->vars));
    hpPtrs[1] = Actor_Find((void *)((u32)obj->vars->hpOff[1] + (u32)obj->vars));
    hpPtrs[2] = Actor_Find((void *)((u32)obj->vars->hpOff[2] + (u32)obj->vars));
    hpPtrs[3] = Actor_Find((void *)((u32)obj->vars->hpOff[3] + (u32)obj->vars));
    hpPtrs[4] = Actor_Find((void *)((u32)obj->vars->hpOff[4] + (u32)obj->vars));
    hpArg.parentId = obj->ai->actorId;

    for (i = 0; i < 5; i++) {
        if (hpPtrs[i] == NULL) {
            return;
        }
    }

    obj->numHardpoints = 0;
    if (hob_hardpoint_iter_begin(obj->model, name)) {
        HardpointArg *hp = &hpArg;
        do {
            u32 tag;
            hob_inst_get_hardpoint(obj->model, name, 0, &hpArg.mtx, 0, 0);
            if ((*(u32 *)name << 1) & 1U) { actor_create(Devastator_TurretHandler, hp, 2, 0); }
            tag = *(u32 *)name & 0xFFFFFF00;
            if (tag == 0x73707400) {
                hpArg.type = 3;
                hpArg.hpData = hpPtrs[4];
            } else if (tag == 0x62746D00) {
                hpArg.type = 4;
                hpArg.hpData = hpPtrs[3];
            } else if (tag == 0x73646800) {
                hpArg.type = 2;
                hpArg.hpData = hpPtrs[1];
            } else if (tag == 0x74707400) {
                hpArg.type = 0;
                hpArg.hpData = hpPtrs[0];
            } else if (tag == 0x62746700) {
                hpArg.type = 1;
                hpArg.hpData = hpPtrs[2];
            } else {
                continue;
            }
            id = actor_create(Devastator_TurretHandler, hp, 2, (u8)(Obj_Get(obj->ai->actorId)->prio + 1));
            if (id != 0xFFFF) {
                actor_send_msg(id, 3, &dt);
                obj->hardpoints[obj->numHardpoints++] = id;
            }
        } while (hob_hardpoint_iter_next(name));
    }

    c_memcpy(shldArg.cfg, obj->vars->shieldCfg, 0x10);
    shldArg.scale = obj->vars->scale.x;
    shldArg.parentId = obj->ai->actorId;
    hob_inst_get_hardpoint(obj->model, "shld", 0, &shldArg.mtx, 0, 0);
    obj->shieldId = actor_create(Devastator_ShieldGenActorHandler, &shldArg, 2, (u8)(Obj_Get(obj->ai->actorId)->prio + 1));
    actor_send_msg(obj->shieldId, 3, &dt);
}

void Devastator_SplitDebris(DevVars *obj, void *model) {
    extern void hob_inst_get_hardpoint(void *, char *, s32, Mat43 *, s32, s32);
    extern void actor_send_msg(u16, s32, f32 *);
    extern void pose_to_mtx34_scaled(Mat43 *, DevVars *, f32);
    extern void hal_MtxInverse(Mat43 *, Mat43 *);
    extern void hal_MtxTransformPoint(Mat43 *, Vec3 *, Vec3 *);

    char name[8];
    Vec3 diff;
    Mat43 m0;
    Mat43 m1;
    EngArg eng;
    ShldArg shld;
    f32 dt = 1.0f / 30.0f;
    s32 i;

    if (!g_InFrontend) {
        eng.scale.x = obj->vars->scale.x * 100.0f;
        eng.scale.y = obj->vars->scale.x * 100.0f;
        eng.scale.z = obj->vars->scale.x * 100.0f;
        eng.parentId = obj->ai->actorId;
    } else {
        eng.parentId = 0xFFFF;
        eng.model = model;
        eng.scale.x = 5.0f;
        eng.scale.y = 5.0f;
        eng.scale.z = 5.0f;
    }

    for (i = 0; i < 4; i++) {
        name[0] = '0';
        name[1] = (char)(i + '1');
        name[2] = '\0';
        hob_inst_get_hardpoint(g_InFrontend ? model : obj->model, name, 0, &eng.mtx, 0, 0);
        eng.idx = i;
        eng.mtx.m[2][0] = -eng.mtx.m[2][0];
        eng.mtx.m[2][1] = -eng.mtx.m[2][1];
        eng.mtx.m[2][2] = -eng.mtx.m[2][2];

        if (!g_InFrontend) {
            obj->vortexIds[i] = actor_create(Devastator_VortexHandler, &eng, 4, (u8)(Obj_Get(obj->ai->actorId)->prio + 1));
            actor_send_msg(obj->vortexIds[i], 3, &dt);
            obj->oldVortexIds[i] = 0xFFFF;
        } else {
            u16 id = actor_create(Devastator_VortexHandler, &eng, 4, 0x56);
            actor_send_msg(id, 3, &dt);
        }

        if (!g_InFrontend) {
            eng.mtx.m[0][1] -= eng.scale.y * 0.25f;
            obj->sectionIds[i] = Attach_CreateRelative(obj->ai->actorId, &eng);
            pose_to_mtx34_scaled(&m0, obj, 1.0f);
            m0.m[3][0] = m0.m[3][1] = m0.m[3][2] = 0.0f;
            hal_MtxInverse(&m1, &m0);
            diff.x = eng.mtx.m[0][0] - obj->pos.x;
            diff.y = eng.mtx.m[0][1] - obj->pos.y;
            diff.z = eng.mtx.m[0][2] - obj->pos.z;
            hal_MtxTransformPoint(&m1, &diff, &obj->corners[i]);

            shld.scale.x = obj->vars->scale.x * 100.0f;
            shld.scale.y = obj->vars->scale.y * 100.0f;
            shld.scale.z = obj->vars->scale.z * 100.0f;
            shld.parentId = obj->ai->actorId;
            shld.name = name;
            sprintf(name, "wshld%d", i + 1);
            shld.mtx = eng.mtx;
            shld.mtx.m[0][1] += shld.scale.y * 0.08f;
            obj->shieldGlowIds[i] = actor_create(Shield_FxHandler, &shld, 4, (u8)(Obj_Get(obj->ai->actorId)->prio + 1));
            actor_send_msg(obj->shieldGlowIds[i], 3, &dt);
            obj->pieceIds[i] = 0xFFFF;
        }
    }
}

const char k_str_vacu0[] = "vacu0";

void Devastator_UpdateState(DevVars *arg0, f32 arg1) {
    extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
    extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
    extern void drive_trig_pair_step(Quat *, Vec3 *, f32);
    extern void pose_to_mtx34_scaled(Mat34 *, DevVars *, f32);
    extern void basis_orthonormalize(DevVars *);

    Mat34 sp10;
    Quat sp40;
    Vec3 sp50;
    Vec3 sp60;
    Vec3 sp70;

    pose_to_mtx34_scaled(&sp10, arg0, 1.0f);
    switch (arg0->numGone) {
    case DEV_SECTIONS_LOST_0:
        break;
    case DEV_SECTIONS_LOST_1: {
        arg0->firstGone = arg0->sectionsGone;
        if (arg0->sectionsGone & 5) {
            if (arg0->sectionsGone & 1) {
                hal_MtxTransformPoint(&sp10, &arg0->corners[1], &sp60);
                hal_MtxTransformPoint(&sp10, &arg0->corners[3], &sp70);
            } else {
                hal_MtxTransformPoint(&sp10, &arg0->corners[1], &sp70);
                hal_MtxTransformPoint(&sp10, &arg0->corners[3], &sp60);
            }
        } else if (arg0->sectionsGone & 2) {
            hal_MtxTransformPoint(&sp10, &arg0->corners[0], &sp70);
            hal_MtxTransformPoint(&sp10, &arg0->corners[2], &sp60);
        } else {
            hal_MtxTransformPoint(&sp10, &arg0->corners[0], &sp60);
            hal_MtxTransformPoint(&sp10, &arg0->corners[2], &sp70);
        }
        arg0->tiltAxis.x = sp70.x - sp60.x;
        arg0->tiltAxis.y = sp70.y - sp60.y;
        arg0->tiltAxis.z = sp70.z - sp60.z;
        arg0->tiltPhase += arg1 * arg0->tiltRate;
        if (arg0->tiltPhase > 0.5f) {
            arg0->tiltPhase = 0.5f;
        }
        arg0->tilt = __sinf(arg0->tiltPhase * 3.1415927f) * arg0->tiltAngle;
        drive_trig_pair_step(&arg0->tiltFrom, &arg0->tiltAxis, arg0->tilt);
        quat_rotate_vector(&arg0->tiltFrom, &arg0->fwd, &sp50);
        arg0->fwd = sp50;
        quat_rotate_vector(&arg0->tiltFrom, &arg0->up, &sp50);
        arg0->up = sp50;
        break;
    }
    case DEV_SECTIONS_LOST_2: {
        switch (arg0->sectionsGone) {
        case DEV_SEC_MASK_01:
            hal_MtxTransformPoint(&sp10, &arg0->corners[0], &sp70);
            hal_MtxTransformPoint(&sp10, &arg0->corners[1], &sp60);
            arg0->breaksUp = 1;
            break;
        case DEV_SEC_MASK_23:
            hal_MtxTransformPoint(&sp10, &arg0->corners[0], &sp60);
            hal_MtxTransformPoint(&sp10, &arg0->corners[1], &sp70);
            arg0->breaksUp = 1;
            break;
        case DEV_SEC_MASK_12:
            hal_MtxTransformPoint(&sp10, &arg0->corners[1], &sp60);
            hal_MtxTransformPoint(&sp10, &arg0->corners[2], &sp70);
            arg0->breaksUp = 1;
            break;
        case DEV_SEC_MASK_03:
            hal_MtxTransformPoint(&sp10, &arg0->corners[1], &sp70);
            hal_MtxTransformPoint(&sp10, &arg0->corners[2], &sp60);
            arg0->breaksUp = 1;
            break;
        case DEV_SEC_MASK_02:
            if (arg0->firstGone & 1) {
                hal_MtxTransformPoint(&sp10, &arg0->corners[0], &sp60);
                hal_MtxTransformPoint(&sp10, &arg0->corners[2], &sp70);
            } else {
                hal_MtxTransformPoint(&sp10, &arg0->corners[0], &sp70);
                hal_MtxTransformPoint(&sp10, &arg0->corners[2], &sp60);
            }
            break;
        case DEV_SEC_MASK_13:
            if (arg0->firstGone & 2) {
                hal_MtxTransformPoint(&sp10, &arg0->corners[1], &sp70);
                hal_MtxTransformPoint(&sp10, &arg0->corners[3], &sp60);
            } else {
                hal_MtxTransformPoint(&sp10, &arg0->corners[1], &sp60);
                hal_MtxTransformPoint(&sp10, &arg0->corners[3], &sp70);
            }
            break;
        }
        arg0->tiltAxis.x = sp70.x - sp60.x;
        arg0->tiltAxis.y = sp70.y - sp60.y;
        arg0->tiltAxis.z = sp70.z - sp60.z;
        arg0->tiltPhase += arg1 * arg0->tiltRate;
        if (arg0->tiltPhase > 0.5f) {
            if (arg0->breaksUp != 0) {
                arg0->tiltPhase = 0.5f;
            } else {
                arg0->tiltPhase -= 2.0f;
            }
        }
        {
            f32 angle = __sinf(arg0->tiltPhase * 3.1415927f) * arg0->tiltAngle;
            arg0->tilt = angle;
            arg0->tiltBlend += arg1 * arg0->tiltRate;
            if (arg0->tiltBlend < 1.0f) {
                drive_trig_pair_step(&arg0->tiltTo, &arg0->tiltAxis, angle);
                quat_slerp_step(&arg0->tiltFrom, &arg0->tiltTo, arg0->tiltBlend, &sp40);
                quat_rotate_vector(&sp40, &arg0->fwd, &sp50);
                arg0->fwd = sp50;
                quat_rotate_vector(&sp40, &arg0->up, &sp50);
                arg0->up = sp50;
            } else {
                drive_trig_pair_step(&arg0->tiltFrom, &arg0->tiltAxis, arg0->tilt);
                quat_rotate_vector(&arg0->tiltFrom, &arg0->fwd, &sp50);
                arg0->fwd = sp50;
                quat_rotate_vector(&arg0->tiltFrom, &arg0->up, &sp50);
                arg0->up = sp50;
            }
        }
        break;
    }
    case DEV_SECTIONS_LOST_3:
    case DEV_SECTIONS_LOST_4: {
        f32 angle;
        arg0->breaksUp = 1;
        arg0->tiltPhase += arg1 * arg0->tiltRate;
        if (arg0->tiltPhase > 0.5f) {
            arg0->tiltPhase = 0.5f;
        }
        angle = __sinf(arg0->tiltPhase * 3.1415927f) * arg0->tiltAngle;
        arg0->tilt = angle;
        arg0->tiltBlend += arg1 * arg0->tiltRate;
        if (arg0->tiltBlend < 1.0f) {
            drive_trig_pair_step(&arg0->tiltTo, &arg0->tiltAxis, angle);
            quat_slerp_step(&arg0->tiltFrom, &arg0->tiltTo, arg0->tiltBlend, &sp40);
            quat_rotate_vector(&sp40, &arg0->fwd, &sp50);
            arg0->fwd = sp50;
            quat_rotate_vector(&sp40, &arg0->up, &sp50);
            arg0->up = sp50;
            basis_orthonormalize(arg0);
        } else {
            drive_trig_pair_step(&arg0->tiltFrom, &arg0->tiltAxis, arg0->tilt);
            quat_rotate_vector(&arg0->tiltFrom, &arg0->fwd, &sp50);
            arg0->fwd = sp50;
            quat_rotate_vector(&arg0->tiltFrom, &arg0->up, &sp50);
            arg0->up = sp50;
            basis_orthonormalize(arg0);
        }
        break;
    }
    }
}

void Devastator_SpawnEffects_B(Vec3 *pos) {
    extern s32 g_HeightCache;
    extern u16 particle_emitter_create(SfxEmitterParams *);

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
    p.frames = g_ParticleSprites + 0x1C;
    p.numFrames = 1;
    p.colors = (World_GetSurfaceType(pos->x, pos->z, &g_HeightCache) == 0) ? &g_dust_ramp_primary : &g_dust_ramp_secondary;
    p.numColors = 0x10;
    p.sizeStart = (u16)(256.0f * s0);
    p.sizeEnd = (u16)(256.0f * s1);
    p.maxParticles = 4;
    p.meshFlags = 0x09000000;
    p.flags = 1;
    particle_emitter_create(&p);
}

void Devastator_SpawnEffects_A(DevVars *arg0) {
    extern s32 g_HeightCache;
    extern f32 World_GetHeight(f32, f32, void *, s32);

    Vec4 base, dx, dz;
    Vec3 pt;
    s32 i;
    spark_arc_spawn_between(arg0->ai->actorId, &base, &dx, &dz, 1.05f);
    for (i = 0; i < 3; i++) {
        pt.x = base.x + (dx.x / 3.0f) * (f32)i;
        pt.z = base.z + (dx.z / 3.0f) * (f32)i;
        pt.y = World_GetHeight(pt.x, pt.z, &g_HeightCache, 0);
        Devastator_SpawnEffects_B(&pt);
        pt.x = base.x + dz.x + (dx.x / 3.0f) * (f32)i;
        pt.z = base.z + dz.z + (dx.z / 3.0f) * (f32)i;
        pt.y = World_GetHeight(pt.x, pt.z, &g_HeightCache, 0);
        Devastator_SpawnEffects_B(&pt);
    }
    for (i = 1; i < 4; i++) {
        pt.x = base.x + (dz.x / 5.0f) * (f32)i;
        pt.z = base.z + (dz.z / 5.0f) * (f32)i;
        pt.y = World_GetHeight(pt.x, pt.z, &g_HeightCache, 0);
        Devastator_SpawnEffects_B(&pt);
        pt.x = base.x + dx.x + (dz.x / 5.0f) * (f32)i;
        pt.z = base.z + dx.z + (dz.z / 5.0f) * (f32)i;
        pt.y = World_GetHeight(pt.x, pt.z, &g_HeightCache, 0);
        Devastator_SpawnEffects_B(&pt);
    }
}

static inline void call_sfx(DevVars *obj, f32 vol, s32 flag) {
    extern void sndAddEmitter(s32, DevVars *, Vec3 *, f32, f32, s32, s32, s32, s32);

    sndAddEmitter(0, obj, &obj->vel, 25.0f, vol, 0, 0x74, 0x7F, 0x64);
    if (flag) {
        obj->state = 4;
    }
    sndAddEmitter(0, obj, &obj->vel, 25.0f, vol, 0, 0x76, 0x7F, 0x64);
}

void Devastator_UpdateDebrisFall(DevVars *obj, f32 dt) {
    extern u8 g_HeightCache[];
    extern f32 World_GetHeight(f32, f32, void *, s32);
    extern void actor_send_msg(u16, s32, ObjHitMsg *);

    ObjHitMsg msg;
    f32 h;
    s32 i;

    c_memcpy(obj, obj->flown, 0x30);
    obj->vel.y += dt * 0.7f;
    obj->pos.x += obj->vel.x * dt;
    obj->pos.y += obj->vel.y * dt;
    obj->pos.z += obj->vel.z * dt;

    h = World_GetHeight(obj->pos.x, obj->pos.z, g_HeightCache, 0);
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

void Devastator_UpdateTilt(DevVars *arg0, f32 arg1) {
    extern void quat_rotate_vector(void *, Vec3 *, Vec3 *);
    extern void drive_trig_pair_step(void *, Vec3 *, f32);
    extern f32 vec3_length(Vec3 *);
    extern void basis_orthonormalize(DevVars *);

    Vec3 sp10;
    Vec3 sp20 = { 0.0f, 1.0f, 0.0f };
    f32 ang;
    ang = three_component_dot_product(&sp20, &arg0->up);
    if (ang < 0.9996f) {
        hal_VecCross(&arg0->tiltAxis, &arg0->up, &sp20);
        if (vec3_length(&arg0->tiltAxis) > 0.00001f) {
            ang = math_acos_via_asin_complement(ang) * 57.29578f;
            if (ang > arg1 * 3.0f) {
                ang = arg1 * 3.0f;
            }
            drive_trig_pair_step(&arg0->tiltFrom, &arg0->tiltAxis, ang);
            quat_rotate_vector(&arg0->tiltFrom, &arg0->fwd, &sp10);
            arg0->fwd = sp10;
            quat_rotate_vector(&arg0->tiltFrom, &arg0->up, &sp10);
            arg0->up = sp10;
            basis_orthonormalize(arg0);
            arg0->scaleY -= (arg0->scale - arg0->restScaleY) * arg1 * 0.33f;
            if (arg0->scaleY < arg0->restScaleY) {
                arg0->scaleY = arg0->restScaleY;
            }
        }
    }
}

s32 Devastator_DebrisHandler(ActorArg *arg0, u16 msg, DebrisMsg *arg2) {
    extern s32 Rand_Next(void);
    extern f32 vec3_length(Vec3 *);
    extern void hal_VecNormalize(Vec3 *);
    extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
    extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
    extern void pose_to_mtx34_scaled(void *, DebrisObj *, f32);

    DebrisObj *obj = arg0->obj;
    Quat q;

    switch (msg) {
        case MSG_CREATE: {
            f32 s0, s1;
            obj->model = hob_inst_create("debris1");
            obj->pos.x = arg2->em->pos.x + arg2->pt->offset.x;
            obj->pos.y = arg2->em->pos.y + arg2->pt->offset.y;
            obj->pos.z = arg2->em->pos.z + arg2->pt->offset.z;
            obj->fwd.x = 0.0f;
            obj->fwd.y = 0.0f;
            obj->fwd.z = 1.0f;
            obj->up.x = 0.0f;
            obj->up.y = 1.0f;
            obj->up.z = 0.0f;

            s0 = (f32)arg2->em->sizeStart * (1.0f / 256.0f) * 0.2f;
            obj->size = s0;
            s1 = (f32)arg2->em->sizeEnd * (1.0f / 256.0f) * 0.2f;
            {
                f32 diff = s1 - s0;
                if (arg2->pt->life != 0.0f) {
                    obj->sizeRate = diff / arg2->pt->life;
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
            hob_inst_destroy(obj->model);
            break;
        case MSG_DRAW: {
            f32 dt = arg2->dt;
            f32 sz;
            obj->pos.x = arg2->em->pos.x + arg2->pt->offset.x;
            obj->pos.y = arg2->em->pos.y + arg2->pt->offset.y;
            obj->pos.z = arg2->em->pos.z + arg2->pt->offset.z;
            quat_from_unit_axis_angle(&q, &obj->rotAxis, obj->rotSpeed * dt);
            quat_rotate_vector(&q, &obj->fwd, &obj->fwd);
            quat_rotate_vector(&q, &obj->up, &obj->up);
            sz = obj->size + obj->sizeRate * dt;
            if (sz != 0.0f) {
                pose_to_mtx34_scaled(obj->model->mtx, obj, sz);
                Model_Draw(*arg2->view, obj->model, obj, 1.0f);
            }
            break;
        }
    }
    return 1;
}

void actor_delayed_fx_handler(DevVars *arg0) {
    extern s16 Rand_Next(void);
    extern u16 particle_emitter_create(EmitterParams *);
    extern s32 hob_inst_get_hardpoint(void *, u8 *, s32, ObjFrame *, void *, s32);
    extern f32 World_GetHeight(f32, f32, void *, void *);
    extern s32 g_HeightCache;

    ObjFrame vent;
    Vec3 pos;
    u8 name[6];
    EmitterParams p;
    f32 sizeStart;
    f32 sizeEnd;
    u16 em;

    arg0->smokeTimer -= 0.033333335f;
    if (arg0->smokeTimer <= 0.0f) {
        arg0->smokeTimer = 0.4f;
        name[0] = 'v';
        name[1] = 'a';
        name[2] = 'c';
        name[3] = 'u';
        name[4] = (Rand_Next() % 7) + '0';
        if (name[4] == '3' || name[4] == '6') {
            name[4] = '0';
        }
        name[5] = '\0';
        hob_inst_get_hardpoint(arg0->model, name, 0, &vent, NULL, 0);
        pos.x = vent.pos.x + vent.fwd.x * 6.0f;
        pos.z = vent.pos.z + vent.fwd.z * 6.0f;
        pos.y = World_GetHeight(pos.x, pos.z, &g_HeightCache, NULL);

        arg0->smokeForce[0].pos = vent.pos;
        arg0->smokeForce[0].accel.x = 0.0f;
        arg0->smokeForce[0].accel.y = 0.0f;
        arg0->smokeForce[0].accel.z = 0.0f;
        arg0->smokeForce[0].radiusSq = 144.0f;
        arg0->smokeForce[0].strength = 60.0f;
        arg0->smokeForce[0].isPoint = 1;

        arg0->smokeForce[1].pos.x = vent.pos.x + vent.fwd.x * 3.0f;
        arg0->smokeForce[1].pos.y = vent.pos.y + vent.fwd.y * 3.0f;
        arg0->smokeForce[1].pos.z = vent.pos.z + vent.fwd.z * 3.0f;
        arg0->smokeForce[1].accel.x = 0.0f;
        arg0->smokeForce[1].accel.y = 0.0f;
        arg0->smokeForce[1].accel.z = 0.0f;
        arg0->smokeForce[1].radiusSq = 60.0f;
        arg0->smokeForce[1].strength = -24.0f;
        arg0->smokeForce[1].isPoint = 1;

        arg0->smokeForce[2].pos = vent.pos;
        arg0->smokeForce[2].accel.x = 0.0f;
        arg0->smokeForce[2].accel.y = 0.0f;
        arg0->smokeForce[2].accel.z = 0.0f;
        arg0->smokeForce[2].radiusSq = 160.0f;
        arg0->smokeForce[2].strength = 80.0f;
        arg0->smokeForce[2].isPoint = 1;

        arg0->smokeForce[3].pos.x = vent.pos.x + vent.fwd.x * 3.0f;
        arg0->smokeForce[3].pos.y = vent.pos.y + vent.fwd.y * 3.0f;
        arg0->smokeForce[3].pos.z = vent.pos.z + vent.fwd.z * 3.0f;
        arg0->smokeForce[3].accel.x = 0.0f;
        arg0->smokeForce[3].accel.y = 0.0f;
        arg0->smokeForce[3].accel.z = 0.0f;
        arg0->smokeForce[3].radiusSq = 60.0f;
        arg0->smokeForce[3].strength = -35.0f;
        arg0->smokeForce[3].isPoint = 1;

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
        p.frames = g_ParticleSprites + 0x1C;
        p.numFrames = 1;
        p.colors = particle_colors;
        p.numColors = 16;
        p.sizeStart = (u16)(u32)(sizeStart * 256.0f);
        p.sizeEnd = (u16)(u32)(sizeEnd * 256.0f);
        p.maxParticles = (u16)(u32)p.rate;
        p.meshFlags = 0x09000000;
        p.flags = 0x41;
        p.childHandler = (void *)&Devastator_DebrisHandler;
        em = particle_emitter_create(&p);
        particle_emitter_add_force_field(em, &arg0->smokeForce[0]);
        particle_emitter_add_force_field(em, &arg0->smokeForce[1]);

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
        p.frames = g_ParticleSprites + 0x1C;
        p.numFrames = 1;
        p.colors = particle_colors;
        p.numColors = 16;
        p.sizeStart = (u16)(u32)(sizeStart * 256.0f);
        p.sizeEnd = (u16)(u32)(sizeEnd * 256.0f);
        p.maxParticles = (u16)(u32)p.rate;
        p.meshFlags = 0x09000000;
        p.flags = 1;
        em = particle_emitter_create(&p);
        particle_emitter_add_force_field(em, &arg0->smokeForce[2]);
        particle_emitter_add_force_field(em, &arg0->smokeForce[3]);
    }
}
