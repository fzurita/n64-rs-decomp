/* @rodata_base_mod8 4 */
/* Merged Pure-C TU: ovl0/actors/actor_turret (16 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum TrainType {
    TRAIN_ENGINE       = 0,
    TRAIN_DEFENSE      = 1,
    TRAIN_CONTAINER    = 2,
    TRAIN_REBEL_ENGINE = 3,
    TRAIN_REBEL_CARGO  = 4
} TrainType;

typedef enum TrainState {
    TRAIN_NEW           = 0,
    TRAIN_RUNNING       = 1,
    TRAIN_BLOWING_UP    = 2,
    TRAIN_WRECK_MOVING  = 3,
    TRAIN_WRECK_FALLING = 4
} TrainState;

typedef enum TrainGunSlot {
    TRAINGUN_FRONT = 0,
    TRAINGUN_REAR  = 1,
    TRAINGUN_HEAVY = 2
} TrainGunSlot;

typedef enum TrainHatchTick {
    TRAIN_HATCH_STOP = 3,
    TRAIN_HATCH_OPEN = 4
} TrainHatchTick;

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
    Vec3 fwd;
    Vec3 up;
} ObjFrame;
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
    ModelDef *def;
    void *lodDist;
    u8 pad8[0x20];
    Mat34 local;
} ModelInst;
typedef struct {
    u8 pad0[0x1C];
    f32 mat[12];
} ModelNode;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3 pivot;
    Vec3 scale;
    f32 rot[4];
    Vec3 trans;
} ModelNodeInfo;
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
} TrainShadowInfo;
typedef struct {
    Vec3 spread[3];
    f32 speed[3];
} TrainGunTable;
typedef struct {
    const char *base[3];
    const char *barrel[3];
    const char *muzzle[3];
    Vec3 aimOfs[3];
    f32 baseAngle[3];
    f32 yawMax[3];
    f32 yawMin[3];
    f32 pitchMax[3];
    f32 pitchMin[3];
    f32 recoilScale[3];
} TrainAimTable;
typedef struct {
    u16 cat;
    u16 idx;
} ActorLink;
typedef struct {
    u16 baseType;
    u8 pad2[4];
    u16 objId;
    u8 pad8[8];
    Vec3 pos;
    Vec3 euler;
    Vec3 scale;
    u8 zones[0x38];
    s32 health;
    s32 ev70;
    s32 ev74;
    s32 ev78;
    s32 ev7C;
    s32 ev80;
    s32 ev84;
    s32 removeWhenFar;
    s32 pathNameOfs;
    f32 moveSpeed;
    f32 pathLiftDist;
    f32 pathLiftRoll;
    s32 pathStart;
    f32 rollHeight;
    s32 side;
    s32 inRadarList;
    s32 gunsEvAC;
    s32 gunsEvB0;
    s32 gunsEvB4;
    s32 gunsEvB8;
    s32 gunsEvBC;
    s32 gunsEvC0;
    union {
        s32 gunHealth[3];
        struct {
            s32 padC4;
            s32 targetMode1;
            s32 targetMode2;
            s32 cone;
            s32 range;
            union {
                f32 f;
                s32 i;
            } trackSpeed;
            s32 playerCone;
            f32 playerRange;
            s32 gunPeriod;
            s32 gunPause;
            s32 gunShots;
            f32 gunVariance;
            f32 aimTurn;
            s32 rearRange;
            s32 rearCone;
            f32 rearFireRange;
            f32 rearFireCone;
            s32 heavyPeriod;
            s32 heavyPause;
            s32 heavyShots;
            f32 heavyVariance;
            s32 pad118;
            s32 hitFlag;
            s32 hitCounter;
            s32 hitCount;
            s32 heavyFlag;
            s32 heavyCounter;
            s32 heavyCount;
            s32 engineLinksCount;
            s32 engineLinksOfs;
        } extra;
    } u;
} TrainActor;
typedef struct {
    s32 count;
    TrainActor **actors;
} LevelActors;
typedef struct {
    f32 rollPhase;
    f32 rollRate;
    f32 trackingSpeed;
    f32 moveSpeed;
    union {
        f32 f[3];
        s32 i[3];
    } flash;
    union {
        f32 f[3];
        s32 i[3];
    } recoil;
    u8 turnSound[0x44];
    u8 engineSound[0x44];
    u8 turnSoundOn;
    u8 engineSoundOn;
    u8 engineVolume;
    u8 heavyStarted;
    u8 heavyGun[0x2C];
} TrainAi;
typedef struct {
    u8 pad0[0x198];
    u16 myId;
    u8 pad19A[0xE];
    TrainAi *vars;
} AiRec;
typedef struct {
    ObjBody body;
    ModelInst *inst;
    TrainActor *actor;
    AiRec *ai;
    ModelNode *base[3];
    ModelNode *barrel[3];
    ModelNode *muzzle[3];
    ModelNodeInfo *baseInfo[3];
    ModelNodeInfo *barrelInfo[3];
    ModelNodeInfo *muzzleInfo[3];
    f32 radius;
    f32 scale;
    union {
        f32 f[3];
        s32 i[3];
    } yaw;
    union {
        f32 f[3];
        s32 i[3];
    } pitch;
    Shadow *shadow;
    u16 objNode;
    u16 sideNode;
    u16 groupNode;
    u16 radarNode;
    u8 farTicks;
    u8 gunsLost;
    u8 type;
    s8 explosionsLeft;
    s16 state;
    s16 heavyBarrel;
    f32 fallSpeed;
    f32 spin;
    f32 explosionTimer;
    u8 spinAxis;
    u8 smokeStarted;
    u8 wreckWanted;
    u8 hatchTicks;
    u16 hatchAnimId;
    u16 linkId[16];
    u8 carAlive[16];
    s16 numCars;
    s8 linkDelay;
    u8 linked;
} TrainVars;
typedef struct {
    u8 pad0[4];
    TrainVars *data;
    TrainVars *frame;
    ModelInst *inst;
    AiRec *ai;
    u8 pad14[2];
    u16 id;
} GameObj;
typedef struct {
    s16 type;
    s16 targetId;
    f32 delay;
    f32 speed;
    f32 turnRate;
    f32 life;
    s8 mode;
    u8 pad15[0xB];
} ShotModifyMsg;
typedef struct {
    u8 pad0[0x10];
    Vec3 vel;
    u8 pad1C[0x1C];
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    f32 rateVar;
    f32 rateDecay;
    u8 pad4C[8];
    f32 drag;
    f32 speedScale;
    u8 pad5C[8];
    s32 frames;
    s32 colors;
    s8 numFrames;
    s8 numColors;
    u8 pad6E[2];
    s16 sizeStart;
    s16 sizeEnd;
    u8 pad74[4];
    s32 meshFlags;
    u16 flags;
    u16 pad7E;
} ParticleEmitterParams;
typedef struct {
    void *view;
    u8 pad4[4];
    void *drawList;
} DrawMsgArgs;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    u16 type;
    u16 damage;
    void *pos;
} HitMsg;
typedef struct {
    union {
        struct {
            f32 waitTime;
            s32 count;
            u8 counter;
            u8 flag;
            u8 flagValue;
            u8 padB;
        } wait;
        struct {
            u32 flags;
            s32 speed;
            s32 minSpeed;
            s32 blendTime;
            u8 relative;
        } speed;
        s32 side;
    } u;
    u8 pad14[4];
    u8 kind;
} NoteMsg;

extern s32 g_Difficulty;
extern s32 g_GameCounters[];
extern u8 g_ScriptFlags[];
extern Vec3 g_train_forward;
extern LevelActors *g_TrigGrid;
extern s32 g_HeightCache;
extern s32 particle_colors;
extern s32 g_ParticleSprites;
extern u8 g_InFrontend;
extern f32 g_MissionTime;
extern u16 g_ObjListIds[];
extern s32 g_train_lod_dist;
extern TrainShadowInfo g_TrainShadow[];

extern s32 Ai_InitHealth(AiRec *, void *, TrainActor *);
extern s32 ai_set_weapon_slot(AiRec *, s32, s32, s32, f32, void *, s32, f32, f32, s32);
extern s32 ai_weapon_slot_init(void *, s32, s32, s32, f32, void *, f32, f32, s32);
extern s16 ai_get_target_id(void *);
extern void TexAnim_Play(u16, f32, u16);
extern s32 TexAnim_SetSpeed(u16, s32);
extern u8 ai_is_target_in_alt_cone(AiRec *);
extern s32 ai_weapon_burst_update(AiRec *, void *, f32, f32);
extern s32 ai_update_weapon(AiRec *, f32, f32, s32);
extern void hal_MtxInverse(Mat34 *, Mat34 *);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_fill_b(Mat34 *, f32);
extern void hal_VecNormalize(Vec3 *);
extern f32 hal_VecNormalizeTo(Vec3 *, Vec3 *);
extern void _sndRemoveEmitter(void *);
extern void hal_MtxIdentity(f32 *);
extern s32 matrix_scale_mul(f32 *, f32, f32, f32);
extern s32 quat_to_matrix_convert_b(f32 *, f32 *);
extern void quat_from_cardinal_axis_angle(Quat *, s32, f32);
extern void hal_QuatMul(Quat *, Quat *, Quat *);
extern void basis_orthonormalize(TrainVars *);
extern f32 World_GetHeight(f32, f32, void *, s32);
extern s32 particle_emitter_cfg_init(void *, void *, s32);
extern u16 particle_emitter_create(void *);
extern void Particle_AttachEmitter(u16, u16, void *, f32);
extern void heap_free(void *);
extern s32 Rand_Next(void);
extern void c_memcpy(void *, void *, s32);
extern void rot_matrix_angle_fill(Mat34 *, f32);
extern void hal_MtxSetScale(Mat34 *, f32, f32, f32);
extern f32 __sinf(f32);
extern u16 actor_list_add(u16, GameObj *);
extern void actor_list_remove(u16, GameObj *);
extern void actor_destroy(u16);
extern GameObj *Obj_Get(u16);
extern void *Actor_Find(const u8 *);
extern s32 level_obj_in_despawn_range(TrainVars *);
extern s16 TexAnim_Load(const char *, const char *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern void Model_Draw(void *, ModelInst *, TrainVars *, f32);
extern ModelNode *hob_inst_find_node_by_name(ModelInst *, const char *, ModelNodeInfo **);
extern void pose_set_euler(TrainVars *, f32, f32, f32);
extern void ion_spark_spawn(Vec3 *, f32);
extern void explosion_spawn_tiny(Vec3 *, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void Speech_Queue(s32, s32, s32, s32);
extern Shadow *shadow_mesh_alloc(f32, f32, u16);
extern void shadow_mesh_submit(void *, void *, TrainVars *, Shadow *);
extern u16 Player_GetObjId(s32);
extern void random_cone_dir(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3 *, f32, f32);
extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);
extern void shockwave_spawn_raw(s32, ObjBody *, s32, f32, f32, f32);
extern void dust_cloud_emitter_spawn(TrainVars *, s32, f32, f32, f32, f32);
extern void actor_local_to_world_pos(u16, Vec3 *, Vec3 *);
extern void weapon_hit_fx_spawn(void *);
extern void spark_arc_actor_spawn(s32, u16, f32, s32);
extern void fx_predict_position(void *, s32, Vec3 *, f32);
extern void sndUpdateEmitter(void *, TrainVars *, Vec3 *, u32);
extern void L3d_CheckZone(TrainVars *, f32, u8 *);
extern void actor_ai_create(AiRec **, s32, GameObj *, void (*)(GameObj *, TrainAi *), void *);
extern void actor_ai_destroy(AiRec **);
extern void actor_ai_despawn_if_flagged(AiRec *);
extern void Speech_Stub(s32);
extern void Ai_ForwardHit(GameObj *, void *);
extern void ai_acquire_target(AiRec *, s32, s32, f32);
extern void Ai_OnDestroyed(AiRec *, s32, TrainActor *, s32, s32 *);
extern s32 ai_sub_hp(AiRec *, u16);
extern s32 ai_get_faction(AiRec *);
extern void ai_clear_target(AiRec *);
extern void actor_entry_mark_dead(GameObj *);
extern void Ai_CountMode1(GameObj *);
extern void ai_path_attach_ex(AiRec *, void *, f32, s32, f32, f32, s32);
extern void AiMove_Update(AiRec *, f32);
extern void ai_path_set_trail_params(AiRec *, f32, u8, u8, u8, s32);
extern void ai_path_update_flags(AiRec *, s32, s32);
extern void ai_path_set_speed(AiRec *, s32, s32, s32, s32);
extern f64 fabs(f64);
extern f32 fabsf(f32);
s32 Train_AimGun_A(GameObj *arg0, s32 arg1);
s32 Train_AimGun_B(GameObj *arg0, s32 arg1);
s32 Train_AimGun_C(GameObj *arg0);
s32 Train_AimGun_E(GameObj *arg0);
void Train_AimGunCallback0(GameObj *arg0, s32 arg1);
void Train_AimGunCallback1(GameObj *arg0, s32 arg1);

void Train_OnAiReset(GameObj *arg0, TrainAi *arg1) {
    extern void Ai_SetMode(AiRec *, s32);
    extern s32 ai_target_cone_init(AiRec *, s32, s32, s32, f32);
    extern TrainGunTable g_TrainGuns[];
    extern s32 g_TrainSpeechTimeB;
    extern s32 g_TrainSpeechTimeA;

    TrainVars *s1 = arg0->data;
    TrainActor *s2 = s1->actor;
    s32 i;

    s1->state = 0;
    for (i = 0; i < 3; i++) {
        s1->yaw.i[i] = 0;
        s1->pitch.i[i] = 0;
        arg1->flash.f[i] = 1.0f;
        arg1->recoil.i[i] = 0;
    }
    s1->heavyBarrel = 0;
    arg1->heavyStarted = 0;
    arg1->moveSpeed = s1->actor->moveSpeed;
    s1->wreckWanted = 0;
    s1->gunsLost = 0;
    Ai_InitHealth(s1->ai, &s1->actor->health, s1->actor);
    Ai_SetMode(s1->ai, s1->actor->side);
    switch (s1->type) {
    case TRAIN_ENGINE:
        arg1->trackingSpeed = ((TrainActor *)((u32)(g_Difficulty * 4) + (u32)s1->actor))->u.extra.trackSpeed.f;
        ai_target_cone_init(s1->ai,
                           ((TrainActor *)((u32)(g_Difficulty * 4) + (u32)s1->actor))->u.extra.cone,
                           ((TrainActor *)((u32)(g_Difficulty * 4) + (u32)s1->actor))->u.extra.range,
                           ((TrainActor *)((u32)(g_Difficulty * 4) + (u32)s1->actor))->u.extra.playerCone,
                           ((TrainActor *)((u32)(g_Difficulty * 4) + (u32)s1->actor))->u.extra.playerRange);
        ai_set_weapon_slot(s1->ai, s2->u.extra.gunPeriod, s2->u.extra.gunPause, s2->u.extra.gunShots, s2->u.extra.gunVariance, Train_AimGun_A, 0,
                           g_TrainGuns[s1->type].speed[0], 15.0f, 0);
        ai_set_weapon_slot(s1->ai, s2->u.extra.gunPeriod, s2->u.extra.gunPause, s2->u.extra.gunShots, s2->u.extra.gunVariance, Train_AimGun_B, 1,
                           g_TrainGuns[s1->type].speed[1], 15.0f, 0);
        ai_weapon_slot_init(arg1->heavyGun, s2->u.extra.heavyPeriod, s2->u.extra.heavyPause, s2->u.extra.heavyShots, s2->u.extra.heavyVariance, Train_AimGun_C,
                           g_TrainGuns[s1->type].speed[2], 50.0f, 0);
        s1->linkDelay = 3;
        s1->linked = 0;
        g_TrainSpeechTimeA = 0;
        break;
    case TRAIN_DEFENSE:
        arg1->trackingSpeed = ((TrainActor *)((u32)(g_Difficulty * 4) + (u32)s1->actor))->u.extra.trackSpeed.f;
        ai_target_cone_init(s1->ai,
                           ((TrainActor *)((u32)(g_Difficulty * 4) + (u32)s1->actor))->u.extra.cone,
                           ((TrainActor *)((u32)(g_Difficulty * 4) + (u32)s1->actor))->u.extra.range,
                           ((TrainActor *)((u32)(g_Difficulty * 4) + (u32)s1->actor))->u.extra.playerCone,
                           ((TrainActor *)((u32)(g_Difficulty * 4) + (u32)s1->actor))->u.extra.playerRange);
        ai_set_weapon_slot(s1->ai, s2->u.extra.gunPeriod, s2->u.extra.gunPause, s2->u.extra.gunShots, s2->u.extra.gunVariance, Train_AimGunCallback0, 0,
                           g_TrainGuns[s1->type].speed[0], 15.0f, 0);
        ai_set_weapon_slot(s1->ai, s2->u.extra.gunPeriod, s2->u.extra.gunPause, s2->u.extra.gunShots, s2->u.extra.gunVariance, Train_AimGunCallback1, 1,
                           g_TrainGuns[s1->type].speed[1], 15.0f, 0);
        ai_weapon_slot_init(arg1->heavyGun, s2->u.extra.heavyPeriod, s2->u.extra.heavyPause, s2->u.extra.heavyShots, s2->u.extra.heavyVariance, Train_AimGun_E,
                           g_TrainGuns[s1->type].speed[2], 50.0f, 0);
        break;
    case TRAIN_REBEL_ENGINE:
        s1->linkDelay = 3;
        s1->linked = 0;
        g_TrainSpeechTimeB = 0;
        break;
    }
}

s32 Train_AimGun_A(GameObj *arg0, s32 arg1) {
    extern s32 hob_inst_get_hardpoint();
    extern s32 ai_turn_toward_lead_target(void *, void *, f32, f32);
    extern s32 ai_check_line_of_fire(void *, void *, s32, f32 *);
    extern void ai_set_weapon_sub_delay(void *, f32, s32);
    extern s32 ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
    extern TrainGunTable g_TrainGuns[];

    ObjBody sp28;
    f32 sp58;
    f32 temp_f2;
    TrainVars *s0;
    TrainAi *s2;

    s0 = arg0->data;
    s2 = s0->ai->vars;
    hob_inst_get_hardpoint(s0->inst, "a", arg1, &sp28, 0, 0);
    if (arg1 != 3) {
        ai_set_weapon_sub_delay(s0->ai, 1.0f / 30.0f, 0);
        if (arg1 == 0) {
            s2->flash.i[0] = 0;
        }
    }
    temp_f2 = ((TrainActor *)((u32)(g_Difficulty * 4) + (u32)s0->actor))->u.extra.aimTurn;
    if (temp_f2 != 0.0f) {
        ai_turn_toward_lead_target(s0->ai, &sp28, g_TrainGuns[s0->type].speed[0], temp_f2);
    }
    if ((ai_check_line_of_fire(s0->ai, &sp28, 0, &sp58) & 0xFF) == 1) {
        ai_fire_projectile(s0->ai, 2, &sp28, &g_TrainGuns[s0->type].spread[0], 0, g_TrainGuns[s0->type].speed[0], sp58);
        sndAddEmitter(0, s0, &s0->body.vel, 15.0f, 0.31f, 0, 0x1C, 0x6E, 0x28);
    }
    return 0;
}

s32 Train_AimGun_B(GameObj *arg0, s32 arg1) {
    extern s32 hob_inst_get_hardpoint(ModelInst *, void *, s32, void *, s32, s32);
    extern s32 ai_turn_toward_lead_target(void *, void *, f32, f32);
    extern s32 ai_check_line_of_fire(void *, void *, s32, f32 *);
    extern f32 ai_set_weapon_sub_delay(void *, f32, s32);
    extern s32 ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
    extern TrainGunTable g_TrainGuns[];

    TrainVars *s1 = arg0->data;
    TrainAi *s2 = s1->ai->vars;
    ObjBody sp28;
    f32 sp58;
    f32 f;

    hob_inst_get_hardpoint(s1->inst, "b", arg1, &sp28, 0, 0);
    if (arg1 == 0) {
        ai_set_weapon_sub_delay(s1->ai, 1.0f / 30.0f, 1);
        s2->flash.i[1] = 0;
    }
    f = ((TrainActor *)((u32)(g_Difficulty * 4) + (u32)s1->actor))->u.extra.aimTurn;
    if (f != 0.0f) {
        ai_turn_toward_lead_target(s1->ai, &sp28, g_TrainGuns[s1->type].speed[1], f);
    }
    if ((ai_check_line_of_fire(s1->ai, &sp28, 1, &sp58) & 0xFF) == 1) {
        ai_fire_projectile(s1->ai, 2, &sp28, &g_TrainGuns[s1->type].spread[1], 0, g_TrainGuns[s1->type].speed[1], sp58);
        sndAddEmitter(0, s1, &s1->body.vel, 15.0f, 0.3f, 0, 12, 110, 40);
    }
    return 0;
}

s32 Train_AimGun_C(GameObj *arg0) {
    extern s32 actor_send_msg(u16, s32, void *);
    extern s32 hob_inst_get_hardpoint(ModelInst *, void *, s32, void *, s32, s32);
    extern u8 ai_check_line_of_fire(void *, void *, void *, f32 *);
    extern u16 ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
    extern TrainGunTable g_TrainGuns[];

    TrainVars *s1 = arg0->data;
    TrainAi *extra = s1->ai->vars;
    ObjBody sp28;
    ShotModifyMsg sp58;
    f32 sp78;
    s32 res;

    hob_inst_get_hardpoint(s1->inst, "c", s1->heavyBarrel, &sp28, 0, 0);
    s1->heavyBarrel = (s1->heavyBarrel + 1) % 5;
    res = ai_check_line_of_fire(s1->ai, &sp28, extra->heavyGun, &sp78);
    if (res == 1) {
        u16 id;
        sp58.type = 0;
        sp58.targetId = ai_get_target_id(s1->ai);
        sp58.mode = res;
        sp58.delay = 1.0f / 30.0f;
        sp58.speed = 5.0f;
        sp58.turnRate = 6.0f;
        sp58.life = 10.0f;
        id = ai_fire_projectile(s1->ai, 11, &sp28, NULL, 0, g_TrainGuns[s1->type].speed[2], sp78);
        if (id != 0xFFFF) {
            actor_send_msg(id, 10, &sp58);
        }
        sndAddEmitter(0, s1, &s1->body.vel, 15.0f, 0.3f, 0, 0x2F, 110, 40);
    }
    return 0;
}

s32 Train_AimGun_D(GameObj *arg0, s32 arg1, s32 arg2) {
    extern s32 hob_inst_get_hardpoint(ModelInst *, void *, s32, ObjBody *, ObjBody *, s32);
    extern void ai_turn_toward_lead_target(AiRec *, ObjBody *, f32, f32);
    extern u8 ai_check_line_of_fire(AiRec *, ObjBody *, s32, f32 *);
    extern u16 ai_fire_projectile(AiRec *, s32, ObjBody *, Vec3 *, s32, f32, f32);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
    extern TrainGunTable g_TrainGuns[];

    ObjBody b0;
    ObjBody b1;
    ObjBody b2;
    Vec3 savedDir;
    f32 dist0;
    f32 dist1;
    TrainVars *s3 = arg0->data;
    TrainAi *s6 = s3->ai->vars;
    f32 lead;
    u8 canFire;

    hob_inst_get_hardpoint(s3->inst, arg2 == 0 ? "a" : "b", 0, &b0, &b2, 0);
    hob_inst_get_hardpoint(s3->inst, arg2 == 0 ? "a" : "b", 1, &b1, &b2, 1);
    lead = ((TrainActor *)((u32)(g_Difficulty * 4) + (u32)s3->actor))->u.extra.aimTurn;
    if (lead != 0.0f) {
        ai_turn_toward_lead_target(s3->ai, &b0, g_TrainGuns[s3->type].speed[arg2], lead);
        ai_turn_toward_lead_target(s3->ai, &b1, g_TrainGuns[s3->type].speed[arg2], lead);
    }
    canFire = 0;
    if (arg2 == 0) {
        if (ai_check_line_of_fire(s3->ai, &b0, 0, &dist0) == 1) {
            canFire = ai_check_line_of_fire(s3->ai, &b1, 0, &dist1) == 1;
        }
    } else {
        savedDir = s3->body.fwd;
        s3->body.fwd.x = -s3->body.fwd.x;
        s3->body.fwd.y = -s3->body.fwd.y;
        s3->body.fwd.z = -s3->body.fwd.z;
        if (ai_check_line_of_fire(s3->ai, &b0, 1, &dist0) == 1) {
            canFire = ai_check_line_of_fire(s3->ai, &b1, 1, &dist1) == 1;
        }
        s3->body.fwd = savedDir;
    }
    if (canFire == 1) {
        s6->flash.i[arg2] = 0;
        ai_fire_projectile(s3->ai, 2, &b0, &g_TrainGuns[s3->type].spread[arg2], 0,
                           g_TrainGuns[s3->type].speed[arg2], dist0);
        ai_fire_projectile(s3->ai, 2, &b1, &g_TrainGuns[s3->type].spread[arg2], 0,
                           g_TrainGuns[s3->type].speed[arg2], dist1);
        sndAddEmitter(0, s3, &s3->body.vel, 15.0f, 0.3f, 0, 0xC, 0x6E, 0x28);
    }
    return 0;
}

s32 Train_AimGun_E(GameObj *arg0) {
    extern s32 hob_inst_get_hardpoint(ModelInst *, void *, s32, void *, s32, s32);
    extern void ai_turn_toward_lead_target(void *, void *, f32, f32);
    extern u8 ai_check_line_of_fire(void *, void *, void *, f32 *);
    extern u16 ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
    extern TrainGunTable g_TrainGuns[];

    TrainVars *s0 = arg0->data;
    TrainAi *extra = s0->ai->vars;
    ObjBody sp28;
    Vec3 saved;
    f32 sp68;
    f32 f;
    u8 res;

    saved = s0->body.fwd;
    s0->body.fwd.x = -s0->body.fwd.x;
    s0->body.fwd.y = -s0->body.fwd.y;
    s0->body.fwd.z = -s0->body.fwd.z;
    hob_inst_get_hardpoint(s0->inst, "c", s0->heavyBarrel, &sp28, 0, 0);
    f = ((TrainActor *)((u32)(g_Difficulty * 4) + (u32)s0->actor))->u.extra.aimTurn;
    if (f != 0.0f) {
        ai_turn_toward_lead_target(s0->ai, &sp28, g_TrainGuns[s0->type].speed[2], f);
    }
    res = ai_check_line_of_fire(s0->ai, &sp28, extra->heavyGun, &sp68);
    s0->body.fwd = saved;
    s0->heavyBarrel ^= 1;
    if (res == 1) {
        ai_fire_projectile(s0->ai, 11, &sp28, NULL, 0, g_TrainGuns[s0->type].speed[2], sp68);
        sndAddEmitter(0, s0, &s0->body.vel, 15.0f, 0.3f, 0, 0x2F, 110, 40);
    }
    return 0;
}

void Train_UpdateFollow(TrainVars *arg0, f32 arg1) {
    extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
    extern s32 rot_matrix_angle_neg_call(Mat34 *, f32);
    extern s32 sincos_rotate_buffer_apply(Mat34 *, f32);
    extern u8 ai_has_valid_target(AiRec *);
    extern u8 Ai_TargetInCone(AiRec *, f32, f32);
    extern s32 ai_target_cone_init(AiRec *, f32, s32, s32, f32);

    ObjBody saved;
    Mat34 mat;
    Vec3 savedDir;
    TrainAi *s5;
    s32 i;
    u8 res;

    switch (arg0->type) {
    case TRAIN_CONTAINER:
    case TRAIN_REBEL_ENGINE:
    case TRAIN_REBEL_CARGO:
        return;
    }
    s5 = arg0->ai->vars;
    for (i = 0; (arg0->type == 0) ? (i < 2) : (i < 3); i++) {
        if (ai_has_valid_target(arg0->ai) == 1) {
            res = 0;
            saved = arg0->body;
            sincos_rotate_buffer_apply(&mat, arg0->pitch.f[i]);
            rot_matrix_angle_neg_call(&mat, arg0->yaw.f[i]);
            hal_MtxTransformPoint(&mat, &saved.fwd, &arg0->body.fwd);
            hal_MtxTransformPoint(&mat, &saved.up, &arg0->body.up);
            switch (arg0->type) {
            case TRAIN_ENGINE:
                if (i == 0) {
                    res = ai_is_target_in_alt_cone(arg0->ai);
                } else if (i == 1) {
                    TrainActor *p = (TrainActor *)((u32)(g_Difficulty * 4) + (u32)arg0->actor);
                    res = Ai_TargetInCone(arg0->ai, p->u.extra.rearFireCone, p->u.extra.rearFireRange);
                }
                break;
            case TRAIN_DEFENSE:
                if (i == 0) {
                    res = ai_is_target_in_alt_cone(arg0->ai);
                } else {
                    TrainActor *p;
                    savedDir = arg0->body.fwd;
                    p = (TrainActor *)((u32)(g_Difficulty * 4) + (u32)arg0->actor);
                    arg0->body.fwd.x = -arg0->body.fwd.x;
                    arg0->body.fwd.y = -arg0->body.fwd.y;
                    arg0->body.fwd.z = -arg0->body.fwd.z;
                    res = Ai_TargetInCone(arg0->ai, p->u.extra.rearFireCone, p->u.extra.rearFireRange);
                    arg0->body.fwd = savedDir;
                }
                break;
            default:
                continue;
            }
            if (res == 1) {
                switch (i) {
                case TRAINGUN_FRONT:
                    ai_update_weapon(arg0->ai, arg1, 0.0f, 0);
                    break;
                case TRAINGUN_REAR:
                    ai_update_weapon(arg0->ai, arg1, 0.0f, 1);
                    break;
                case TRAINGUN_HEAVY:
                    ai_weapon_burst_update(arg0->ai, s5->heavyGun, arg1, 0.0f);
                    break;
                }
            }
            arg0->body = saved;
        }
    }
    if (arg0->type == 0) {
        TrainActor *a0 = arg0->actor;
        if (a0->u.extra.heavyFlag != 0 && g_ScriptFlags[a0->u.extra.heavyFlag - 1] == 0) {
            return;
        }
        if (a0->u.extra.heavyCounter != 0 && g_GameCounters[a0->u.extra.heavyCounter - 1] < a0->u.extra.heavyCount) {
            return;
        }
        if (s5->heavyStarted == 0) {
            TrainActor *p;
            s5->heavyStarted = 1;
            p = (TrainActor *)((u32)(g_Difficulty * 4) + (u32)arg0->actor);
            ai_target_cone_init(arg0->ai, 180.0f, p->u.extra.range, p->u.extra.playerCone, p->u.extra.playerRange);
            TexAnim_Play(arg0->hatchAnimId, 5000.0f, 0);
            arg0->hatchTicks = 0;
        }
        switch (arg0->hatchTicks) {
        case TRAIN_HATCH_STOP:
            TexAnim_SetSpeed(arg0->hatchAnimId, 0);
            arg0->hatchTicks++;
            break;
        case TRAIN_HATCH_OPEN:
            break;
        default:
            arg0->hatchTicks++;
            break;
        }
        ai_weapon_burst_update(arg0->ai, s5->heavyGun, arg1, 0.0f);
    }
}

static inline f32 SignedAngleXZ(Vec3 *v1, Vec3 *v2) {
    extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
    extern f32 vec3_length(Vec3 *);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);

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
    extern f32 vec3_length(Vec3 *);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);

    f32 angle;

    angle = math_acos_via_asin_complement(three_component_dot_product(v1, v2) / (vec3_length(v1) * vec3_length(v2))) * 57.29578f;
    if (!(v2->y <= 0.0f)) {
        angle = -angle;
    }
    return angle;
}

void Train_UpdateMove_B(TrainVars *arg0, f32 arg1) {
    extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
    extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
    extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
    extern void rot_matrix_angle_neg_call(Mat34 *, f32);
    extern void sincos_rotate_buffer_apply(Mat34 *, f32);
    extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);
    extern void pose_to_mtx34_scaled(Mat34 *, TrainVars *, f32);
    extern void sndAddEmitterEx(void *, TrainVars *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
    extern u8 ai_has_valid_target(AiRec *);
    extern u8 ai_is_target_in_cone(AiRec *);
    extern Vec3 *ai_get_target_pose(AiRec *, Mat34 *);
    extern TrainAimTable g_TrainAim[];

    s32 i;
    TrainAi *sfx;

    Mat34 m0;
    Mat34 m1;
    Vec3 dir;
    Vec3 cur;
    Mat34 tgtFrame;

    sfx = arg0->ai->vars;
    for (i = 0; ; i++) {
        if (arg0->type == 0) { if (i >= 2) break; } else { if (i >= 3) break; }

        pose_to_mtx34_scaled(&m0, arg0, 1.0f);
        hal_MtxInverse(&m1, &m0);
        if (ai_has_valid_target(arg0->ai) == 1 && ai_is_target_in_cone(arg0->ai) == 1) {
            f32 angle;

            hal_MtxTransformPoint(&m1, ai_get_target_pose(arg0->ai, &tgtFrame), &cur);
            cur.x = 0.0f;
            cur.y += g_TrainAim[arg0->type].aimOfs[i].y * arg0->scale;
            cur.z += g_TrainAim[arg0->type].aimOfs[i].z * arg0->scale;
            hal_VecNormalizeTo(&dir, &cur);
            sincos_rotate_buffer_apply(&m0, arg0->pitch.f[i]);
            rot_matrix_angle_neg_call(&m0, arg0->yaw.f[i]);
            hal_MtxTransformPoint(&m0, &g_train_forward, &cur);
            angle = math_acos_via_asin_complement(three_component_dot_product(&cur, &dir)) * 57.29578f;
            if (angle > 0.001f) {
                u8 startSfx;
                f32 maxTurn;
                Vec3 axis;
                Quat q;

                startSfx = 0;
                if (angle > 10.0f) {
                    do { startSfx = 1; } while (0);
                }
                maxTurn = sfx->trackingSpeed * (arg1 * 30.0f);
                if (maxTurn < angle) {
                    angle = maxTurn;
                }
                hal_VecCross(&axis, &cur, &dir);
                hal_VecNormalize(&axis);
                quat_from_unit_axis_angle(&q, &axis, angle);
                quat_rotate_vector(&q, &cur, &dir);
                { u32 _p = (u32)arg0; if ((_p << 1) & 1U) { do { do { hal_VecNormalize(&cur); hal_VecNormalize(&dir); } while (0); } while (0); } }
                arg0->yaw.f[i] = 0.0f;
                {
                    f32 val = SignedAnglePitch(&g_train_forward, &dir);
                    TrainVars *op = (TrainVars *)((u32)((u8 *)arg0 + i * 4) | ((((u32)((u8 *)arg0 + i * 4)) << 1) & 1U));
                    op->pitch.f[0] = val;
                    if (val > g_TrainAim[arg0->type].pitchMax[i]) {
                        op->pitch.f[0] = g_TrainAim[arg0->type].pitchMax[i];
                        startSfx = 0;
                    } else if (val < g_TrainAim[arg0->type].pitchMin[i]) {
                        arg0->pitch.f[i] = g_TrainAim[arg0->type].pitchMin[i];
                        startSfx = 0;
                    }
                }
                if (startSfx != 0) {
                    TrainAi *s = arg0->ai->vars;
                    if (s->turnSoundOn == 0) {
                        s->turnSoundOn = 1;
                        sndAddEmitterEx(s->turnSound, arg0, &arg0->body.vel, 8.0f, 0.1f, 7, 0x26, 1, 0x6E, 0x28);
                    }
                }
            } else {
                TrainAi *s = arg0->ai->vars;
                if (s->turnSoundOn == 1) {
                    s->turnSoundOn = 0;
                    _sndRemoveEmitter(s->turnSound);
                }
            }
        } else {
            Vec3 dir2;
            Vec3 cur2;
            Mat34 m2;
            f32 angle;

            sincos_rotate_buffer_apply(&m2, arg0->pitch.f[i]);
            rot_matrix_angle_neg_call(&m2, arg0->yaw.f[i]);
            hal_MtxTransformPoint(&m2, &g_train_forward, &cur2);
            angle = math_acos_via_asin_complement(three_component_dot_product(&g_train_forward, &cur2)) * 57.29578f;
            if (angle > 0.001f) {
                f32 maxTurn;
                Vec3 axis;
                Quat q;
                f32 yaw;

                if (angle > 10.0f) {
                    TrainAi *s = arg0->ai->vars;
                    if (s->turnSoundOn == 0) {
                        s->turnSoundOn = 1;
                        sndAddEmitterEx(s->turnSound, arg0, &arg0->body.vel, 8.0f, 0.1f, 7, 0x26, 1, 0x6E, 0x28);
                    }
                }
                maxTurn = sfx->trackingSpeed * (arg1 * 30.0f);
                if (maxTurn < angle) {
                    angle = maxTurn;
                }
                hal_VecCross(&axis, &cur2, &g_train_forward);
                hal_VecNormalize(&axis);
                quat_from_unit_axis_angle(&q, &axis, angle);
                quat_rotate_vector(&q, &cur2, &dir2);
                axis.x = dir2.x;
                axis.y = 0.0f;
                axis.z = dir2.z;
                yaw = SignedAngleXZ(&g_train_forward, &axis);
                rot_matrix_angle_fill_b(&m2, -yaw);
                hal_MtxTransformPoint(&m2, &dir2, &axis);
                axis.x = 0.0f;
                arg0->yaw.f[i] = yaw;
                arg0->pitch.f[i] = SignedAnglePitch(&g_train_forward, &axis);
            } else {
                TrainAi *s = arg0->ai->vars;
                if (s->turnSoundOn == 1) {
                    s->turnSoundOn = 0;
                    _sndRemoveEmitter(s->turnSound);
                }
            }
        }
    }
}

void Train_UpdateMove_A(TrainVars *arg0, f32 arg1) {
    extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
    extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
    extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
    extern void rot_matrix_angle_neg_call(Mat34 *, f32);
    extern void sincos_rotate_buffer_apply(Mat34 *, f32);
    extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);
    extern void pose_to_mtx34_scaled(Mat34 *, TrainVars *, f32);
    extern void sndAddEmitterEx(void *, TrainVars *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
    extern u8 ai_has_valid_target(AiRec *);
    extern u8 ai_is_target_in_cone(AiRec *);
    extern u8 Ai_TargetInCone(AiRec *, s32, s32);
    extern Vec3 *ai_get_target_pose(AiRec *, Mat34 *);
    extern TrainAimTable g_TrainAim[];

    TrainAi *snd = arg0->ai->vars;
    s32 i;
    Mat34 m0;
    Mat34 m1;
    Vec3 dir;
    Vec3 cur;
    Mat34 tgtFrame;

    {
        s32 k = arg0->type;
        if (k < 5) {
            if (k >= 2) {
                return;
            }
        }
        if (k == 0) {
            Train_UpdateMove_B(arg0, arg1);
            return;
        }
    }
    for (i = 0; i < 3; i++) {
        u8 hasTarget;

        pose_to_mtx34_scaled(&m0, arg0, 1.0f);
        hal_MtxInverse(&m1, &m0);
        if (arg0->type != 1) {
            break;
        }
        switch (i) {
            case TRAINGUN_FRONT:
                hasTarget = 0;
                if (ai_has_valid_target(arg0->ai) == 1) {
                    hasTarget = (ai_is_target_in_cone(arg0->ai) == 1);
                }
                break;
            case TRAINGUN_REAR:
            case TRAINGUN_HEAVY:
                hasTarget = 0;
                dir = arg0->body.fwd;
                arg0->body.fwd.x = -arg0->body.fwd.x;
                arg0->body.fwd.y = -arg0->body.fwd.y;
                arg0->body.fwd.z = -arg0->body.fwd.z;
                if (ai_has_valid_target(arg0->ai) == 1) {
                    TrainActor *p = (TrainActor *)((u32)(g_Difficulty * 4) + (u32)arg0->actor);
                    hasTarget = (Ai_TargetInCone(arg0->ai, p->u.extra.rearCone, p->u.extra.rearRange) == 1);
                }
                arg0->body.fwd = dir;
                break;
            default:
                continue;
        }
        if (hasTarget == 1) {
            f32 angle;

            hal_MtxTransformPoint(&m1, ai_get_target_pose(arg0->ai, &tgtFrame), &cur);
            cur.x += g_TrainAim[arg0->type].aimOfs[i].x * arg0->scale;
            cur.y += g_TrainAim[arg0->type].aimOfs[i].y * arg0->scale;
            cur.z += g_TrainAim[arg0->type].aimOfs[i].z * arg0->scale;
            hal_VecNormalizeTo(&dir, &cur);
            sincos_rotate_buffer_apply(&m0, arg0->pitch.f[i] + g_TrainAim[arg0->type].baseAngle[i]);
            rot_matrix_angle_neg_call(&m0, arg0->yaw.f[i]);
            hal_MtxTransformPoint(&m0, &g_train_forward, &cur);
            angle = math_acos_via_asin_complement(three_component_dot_product(&cur, &dir)) * 57.29578f;
            if (angle > 0.001f) {
                u8 play = 0;
                f32 maxTurn;
                union {
                    Vec3 v;
                    struct {
                        s32 xBits;
                        f32 y;
                        f32 z;
                    } raw;
                } axis;
                Quat q;
                f32 yaw;
                f32 pitch;

                if (angle > 10.0f) {
                    play = 1;
                }
                maxTurn = snd->trackingSpeed * (arg1 * 30.0f);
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
                yaw = SignedAngleXZ(&g_train_forward, &axis.v);
                rot_matrix_angle_fill_b(&m0, -yaw + g_TrainAim[arg0->type].baseAngle[i]);
                hal_MtxTransformPoint(&m0, &dir, &axis.v);
                axis.raw.xBits = 0;
                arg0->yaw.f[i] = yaw + g_TrainAim[arg0->type].baseAngle[i];
                pitch = SignedAnglePitch(&g_train_forward, &axis.v);
                arg0->pitch.f[i] = pitch + g_TrainAim[arg0->type].baseAngle[i];
                if (g_TrainAim[arg0->type].baseAngle[i] == 0.0f) {
                    if (arg0->yaw.f[i] > g_TrainAim[arg0->type].yawMax[i]) {
                        arg0->yaw.f[i] = g_TrainAim[arg0->type].yawMax[i];
                        play = 0;
                    } else if (arg0->yaw.f[i] < g_TrainAim[arg0->type].yawMin[i]) {
                        arg0->yaw.f[i] = g_TrainAim[arg0->type].yawMin[i];
                        play = 0;
                    }
                    if (arg0->pitch.f[i] > g_TrainAim[arg0->type].pitchMax[i]) {
                        arg0->pitch.f[i] = g_TrainAim[arg0->type].pitchMax[i];
                        play = 0;
                    } else if (arg0->pitch.f[i] < g_TrainAim[arg0->type].pitchMin[i]) {
                        arg0->pitch.f[i] = g_TrainAim[arg0->type].pitchMin[i];
                        play = 0;
                    }
                } else {
                    if (arg0->yaw.f[i] > 180.0f) {
                        if (360.0f - arg0->yaw.f[i] > g_TrainAim[arg0->type].yawMax[i]) {
                            arg0->yaw.f[i] = 360.0f - g_TrainAim[arg0->type].yawMax[i];
                            play = 0;
                        }
                    } else {
                        if (arg0->yaw.f[i] > g_TrainAim[arg0->type].yawMax[i]) {
                            arg0->yaw.f[i] = g_TrainAim[arg0->type].yawMax[i];
                            play = 0;
                        }
                    }
                    if (arg0->pitch.f[i] > 180.0f) {
                        if (360.0f - arg0->pitch.f[i] > g_TrainAim[arg0->type].pitchMax[i]) {
                            arg0->pitch.f[i] = 360.0f - g_TrainAim[arg0->type].pitchMax[i];
                            play = 0;
                        }
                    } else {
                        if (-arg0->pitch.f[i] < g_TrainAim[arg0->type].pitchMin[i]) {
                            arg0->pitch.f[i] = -g_TrainAim[arg0->type].pitchMin[i];
                            play = 0;
                        }
                    }
                }
                if (play != 0) {
                    TrainAi *s = arg0->ai->vars;
                    if (s->turnSoundOn == 0) {
                        s->turnSoundOn = 1;
                        sndAddEmitterEx(s->turnSound, arg0, &arg0->body.vel, 8.0f, 0.1f, 7, 0x26, 1, 0x6E, 0x28);
                    }
                }
            } else {
                TrainAi *s = arg0->ai->vars;
                if (s->turnSoundOn == 1) {
                    s->turnSoundOn = 0;
                    _sndRemoveEmitter(s->turnSound);
                }
            }
        } else {
            Mat34 m2;
            Vec3 dir2;
            Vec3 cur2;
            f32 angle;

            sincos_rotate_buffer_apply(&m2, arg0->pitch.f[i]);
            rot_matrix_angle_neg_call(&m2, arg0->yaw.f[i]);
            hal_MtxTransformPoint(&m2, &g_train_forward, &cur2);
            angle = math_acos_via_asin_complement(three_component_dot_product(&g_train_forward, &cur2)) * 57.29578f;
            if (angle > 0.001f) {
                f32 maxTurn;
                Vec3 axis;
                Quat q;
                f32 yaw;

                if (angle > 10.0f) {
                    TrainAi *s = arg0->ai->vars;
                    if (s->turnSoundOn == 0) {
                        s->turnSoundOn = 1;
                        sndAddEmitterEx(s->turnSound, arg0, &arg0->body.vel, 8.0f, 0.1f, 7, 0x26, 1, 0x6E, 0x28);
                    }
                }
                maxTurn = snd->trackingSpeed * (arg1 * 30.0f);
                if (maxTurn < angle) {
                    angle = maxTurn;
                }
                hal_VecCross(&axis, &cur2, &g_train_forward);
                hal_VecNormalize(&axis);
                quat_from_unit_axis_angle(&q, &axis, angle);
                do {
                    quat_rotate_vector(&q, &cur2, &dir2);
                    axis.y = 0.0f;
                    axis.x = dir2.x;
                    axis.z = dir2.z;
                    yaw = SignedAngleXZ(&g_train_forward, &axis);
                } while (0);
                rot_matrix_angle_fill_b(&m2, -yaw);
                hal_MtxTransformPoint(&m2, &dir2, &axis);
                axis.x = 0.0f;
                arg0->yaw.f[i] = yaw;
                arg0->pitch.f[i] = SignedAnglePitch(&g_train_forward, &axis);
            } else {
                TrainAi *s = arg0->ai->vars;
                if (s->turnSoundOn == 1) {
                    s->turnSoundOn = 0;
                    _sndRemoveEmitter(s->turnSound);
                }
            }
        }
    }
}

void Train_FindLinkedCars(TrainVars *arg0) {
    if (arg0->linked == 0) {
        if (--arg0->linkDelay <= 0) {
            ActorLink *ref;
            s32 i;
            s32 hasNext;

            arg0->linked = 1;
            if (arg0->type == 0) {
                TrainActor *sub = arg0->actor;
                if (sub->u.extra.engineLinksCount == 0) {
                    arg0->numCars = 0;
                    return;
                }
                ref = (ActorLink *)((u8 *)sub + (sub->u.extra.engineLinksOfs + 0x134));
            } else {
                TrainActor *sub = arg0->actor;
                if (sub->u.extra.range == 0) {
                    arg0->numCars = 0;
                    return;
                }
                ref = (ActorLink *)((u8 *)sub + (sub->u.extra.trackSpeed.i + 0xD4));
            }

            for (i = 0, hasNext = 1; i < 16 && hasNext != 0; i++) {
                TrainActor *node = g_TrigGrid->actors[ref->idx];
                arg0->linkId[i] = node->objId;
                arg0->carAlive[i] = 1;
                switch (node->baseType) {
                case ACTORTYPE_TRAIN_ENGINE:
                    hasNext = node->u.extra.engineLinksCount;
                    ref = (ActorLink *)((u8 *)node + (node->u.extra.engineLinksOfs + 0x134));
                    break;
                case ACTORTYPE_TRAIN_DEFENSE:
                    hasNext = node->u.extra.hitFlag;
                    ref = (ActorLink *)((u8 *)node + (node->u.extra.hitCounter + 0x11C));
                    break;
                case ACTORTYPE_REBEL_TRAIN_ENGINE:
                    hasNext = node->u.extra.range;
                    ref = (ActorLink *)((u8 *)node + (node->u.extra.trackSpeed.i + 0xD4));
                    break;
                case ACTORTYPE_TRAIN_CONTAINER:
                case ACTORTYPE_REBEL_TRAIN_CARGO:
                    hasNext = node->u.extra.targetMode1;
                    ref = (ActorLink *)((u8 *)node + (node->u.extra.targetMode2 + 0xC8));
                    break;
                }
            }
            arg0->numCars = i;
        }
    }
}

static inline void train_node_mtx_begin(f32 *m, ModelNodeInfo *a) {
    extern s32 vec3_add_inplace(f32 *, f32, f32, f32);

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

static inline void train_node_mtx_end(f32 *m, ModelNodeInfo *a) {
    extern s32 vec3_add_inplace(f32 *, f32, f32, f32);

    if ((a->flags & 9) == 9) {
        vec3_add_inplace(m, a->trans.x + a->pivot.x, a->trans.y + a->pivot.y, a->trans.z + a->pivot.z);
    } else if ((a->flags & 9) == 8) {
        vec3_add_inplace(m, a->trans.x, a->trans.y, a->trans.z);
    } else if ((a->flags & 1) != 0) {
        vec3_add_inplace(m, a->pivot.x, a->pivot.y, a->pivot.z);
    }
}

void actor_turret_update_state(TrainVars *arg0, f32 arg1) {
    extern s32 vec3_add_inplace(f32 *, f32, f32, f32);
    extern s32 sincos_rotate_buffer_scaled(f32 *, f32);
    extern s32 rot_matrix_angle_neg_call(f32 *, f32);
    extern void pose_to_mtx34_scaled(void *, void *, f32);
    extern s32 ai_get_hp(AiRec *);
    extern TrainAimTable g_TrainAim[];

    TrainAi *sub = arg0->ai->vars;
    s32 i;

    if (ai_get_hp(arg0->ai) > 0) {
        for (i = 0; i < 3; i++) {
            if (arg0->base[i] != NULL) {
                f32 *m = arg0->base[i]->mat;
                ModelNodeInfo *a = arg0->baseInfo[i];
                train_node_mtx_begin(m, a);
                rot_matrix_angle_neg_call(m, arg0->yaw.f[i]);
                train_node_mtx_end(m, a);
            }
            if (arg0->barrel[i] != NULL) {
                f32 *m = arg0->barrel[i]->mat;
                ModelNodeInfo *a = arg0->barrelInfo[i];
                train_node_mtx_begin(m, a);
                if (arg0->muzzle[i] == NULL) {
                    vec3_add_inplace(m, 0.0f, 0.0f, -sub->recoil.f[i] * g_TrainAim[arg0->type].recoilScale[i]);
                }
                sincos_rotate_buffer_scaled(m, arg0->pitch.f[i]);
                train_node_mtx_end(m, a);
            }
            if (arg0->muzzle[i] != NULL) {
                f32 *m = arg0->muzzle[i]->mat;
                ModelNodeInfo *a = arg0->muzzleInfo[i];
                train_node_mtx_begin(m, a);
                vec3_add_inplace(m, 0.0f, 0.0f, -sub->recoil.f[i] * g_TrainAim[arg0->type].recoilScale[i]);
                train_node_mtx_end(m, a);
            }
        }
    }
    pose_to_mtx34_scaled(&arg0->inst->local, arg0, arg0->scale);
}

s32 Train_UpdateSlope(TrainVars *arg0, f32 arg1) {
    extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
    extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
    extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
    extern f32 vec3_length(Vec3 *);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);

    Vec3 down = { 0.0f, 1.0f, 0.0f };
    Quat q1;
    Vec3 v;
    Quat q2;
    Quat q3;
    f32 angle;

    angle = math_acos_via_asin_complement(three_component_dot_product(&down, &arg0->body.fwd)) * 57.29578f;
    if (fabs((f64)angle) > 1.0) {
        hal_VecCross(&v, &arg0->body.fwd, &down);
        if (vec3_length(&v) > 0.00001f) {
            if (angle < 0.0f) {
                quat_from_unit_axis_angle(&q1, &v, angle < -5.0f ? -5.0f : angle);
            } else if (angle > 0.0f) {
                quat_from_unit_axis_angle(&q1, &v, angle > 5.0f ? 5.0f : angle);
            }
            quat_from_cardinal_axis_angle(&q2, arg0->spinAxis, arg0->spin);
            arg0->spin += arg1 * 10.0f;
            hal_QuatMul(&q2, &q1, &q3);
            quat_rotate_vector(&q3, &arg0->body.fwd, &v);
            arg0->body.fwd = v;
            quat_rotate_vector(&q3, &arg0->body.up, &v);
            arg0->body.up = v;
            basis_orthonormalize(arg0);
        }
    }
    arg0->fallSpeed += arg1 * 0.6f;
    arg0->body.vel.y += arg0->fallSpeed;
    arg0->body.pos.x += arg0->body.vel.x * arg1;
    arg0->body.pos.y += arg0->body.vel.y * arg1;
    arg0->body.pos.z += arg0->body.vel.z * arg1;
    angle = World_GetHeight(arg0->body.pos.x, arg0->body.pos.z, &g_HeightCache, 0);
    if (angle <= arg0->body.pos.y) {
        arg0->body.pos.y = angle;
        return 1;
    }
    return 0;
}
static const char s_r_tr_dst[] = "r_tr_dst";
static const char s_tr_destro[] = "tr_destro";


void Train_SpawnEffects(TrainVars *arg0) {
    ParticleEmitterParams em;
    Vec3 pos;
    f32 one = 1.0f;
    f32 z = 0.0f;
    u16 id;

    particle_emitter_cfg_init(&em, arg0, 0);
    em.numFrames = 2;
    em.numColors = 16;
    em.sizeStart = 128;
    em.sizeEnd = 1024;
    em.frames = g_ParticleSprites + 0x18;
    em.vel.y = -3.0f;
    em.spreadDir = 0;
    em.spreadSide = 0;
    em.colors = particle_colors;
    em.flags |= 2;
    em.speedScale = one;
    em.vel.z = z;
    em.vel.x = z;
    em.rate = 4.0f;
    em.spawnRadius = 0.1f;
    em.drag = 0.8f;
    em.rateDecay = one;
    em.meshFlags |= 0x09000000;

    id = particle_emitter_create(&em);
    pos.x = z;
    pos.z = z;
    pos.y = -0.1f;
    Particle_AttachEmitter(id, arg0->ai->myId, &pos, 0.3f);

    id = particle_emitter_create(&em);
    pos.x = z;
    pos.y = -0.1f;
    pos.z = -0.6f;
    Particle_AttachEmitter(id, arg0->ai->myId, &pos, 0.3f);

    id = particle_emitter_create(&em);
    pos.x = z;
    pos.y = -0.1f;
    pos.z = 0.6f;
    Particle_AttachEmitter(id, arg0->ai->myId, &pos, 0.3f);
}

static inline void Train_StartLoopSfx_45(TrainVars *train) {
    extern void sndAddEmitterEx(void *, TrainVars *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);

    TrainAi *p = train->ai->vars;
    switch (train->type) {
        case TRAIN_ENGINE:
        case TRAIN_REBEL_ENGINE:
            p->engineSoundOn = 1;
            p->engineVolume = 0x78;
            sndAddEmitterEx(p->engineSound, train, &train->body.vel, 10.0f, 0.6f, 0xF, 0x44, 1, 0x78, 0);
            break;
    }
}

static inline void Train_SwapModel(TrainVars *train) {
    extern void pose_to_mtx34_scaled(Mat34 *, TrainVars *, f32);

    hob_inst_destroy(train->inst);
    if (train->type == 3 || train->type == 4) {
        train->inst = hob_inst_create(s_r_tr_dst);
    } else {
        train->inst = hob_inst_create(s_tr_destro);
    }
    Obj_Get(train->ai->myId)->inst = train->inst;
    pose_to_mtx34_scaled(&train->inst->local, train, train->scale);
}

static inline void Train_StopLoopSfx_A(TrainVars *train) {
    TrainAi *p = train->ai->vars;
    if (p->turnSoundOn == 1) {
        p->turnSoundOn = 0;
        _sndRemoveEmitter(p->turnSound);
    }
}

static inline void Train_StopLoopSfx_B(TrainVars *train) {
    TrainAi *p = train->ai->vars;
    if (p->engineSoundOn == 1) {
        p->engineSoundOn = 0;
        _sndRemoveEmitter(p->engineSound);
    }
}

static inline void Train_UpdateWheelRoll(TrainVars *train, f32 dt) {
    TrainAi *p = train->ai->vars;
    p->rollPhase += dt * p->rollRate;
    if (p->rollPhase > 1.0f) {
        p->rollPhase -= 2.0f;
    }
    train->body.pos.y += __sinf(p->rollPhase * 3.1415927f) * train->actor->rollHeight * 0.25f;
}

static inline void Train_ChainExplosion(TrainVars *train) {
    extern void actor_send_msg(u16, s32, void *);
    extern s32 ai_get_hp(AiRec *);

    if ((train->type == 0 || train->type == 3) && train->linked == 1) {
        s32 i;
        for (i = train->numCars - 1; i >= 0; i--) {
            if (train->carAlive[i] == 1) {
                AiRec *ai = Obj_Get(train->linkId[i])->ai;
                if (ai_get_hp(ai) > 0) {
                    return;
                } else {
                    NoteMsg note;
                    note.kind = 10;
                    train->carAlive[i] = 0;
                    actor_send_msg(train->linkId[i], 9, &note);
                }
            }
        }
    }
}

s32 Train_Handler(GameObj *obj, u16 msg, void *data) {
    extern void vec3_add_inplace(Mat34 *, f32, f32, f32);
    extern void sincos_rotate_buffer_scaled(Mat34 *, f32);
    extern void rot_matrix_angle_neg_call(Mat34 *, f32);
    extern void actor_send_msg(u16, s32, void *);
    extern void sndAddEmitter(s32, TrainVars *, Vec3 *, f32, f32, s32, s32, s32, s32);
    extern s32 ai_get_hp(AiRec *);
    extern void Ai_SetMode(AiRec *, s32);
    extern TrainAimTable g_TrainAim[];
    extern f32 g_TrainSpeechTimeB;
    extern f32 g_TrainSpeechTimeA;

    TrainVars *train = obj->data;

    switch (msg) {
        case MSG_CREATE: {
            TrainActor *a = (TrainActor *)data;
            const char *modelName;
            f32 inv;
            s32 i;
            TrainAi *user;
            const u8 *pathName;
            TrainShadowInfo *si;

            train->actor = a;
            switch (a->baseType) {
                default:
                case ACTORTYPE_TRAIN_ENGINE:
                    train->type = 0;
                    modelName = "tr_engine";
                    break;
                case ACTORTYPE_TRAIN_DEFENSE:
                    train->type = 1;
                    modelName = "tr_defense";
                    break;
                case ACTORTYPE_TRAIN_CONTAINER:
                    train->type = 2;
                    modelName = "tr_container";
                    break;
                case ACTORTYPE_REBEL_TRAIN_ENGINE:
                    train->type = 3;
                    modelName = "r_tr_engine";
                    break;
                case ACTORTYPE_REBEL_TRAIN_CARGO:
                    train->type = 4;
                    modelName = "r_tr_cargo";
                    break;
            }
            train->inst = hob_inst_create(modelName);
            train->inst->lodDist = &g_train_lod_dist;
            if (train->type == 0) {
                train->hatchAnimId = TexAnim_Load("trn_eng_topmain", "imp_stuff/trainhatch");
            }
            train->body.pos.x = a->pos.x;
            train->body.pos.y = a->pos.y;
            train->body.pos.z = a->pos.z;
            pose_set_euler(train, a->euler.x, a->euler.y, a->euler.z);
            train->body.vel.x = train->body.vel.y = train->body.vel.z = 0.0f;
            inv = 1.0f / train->inst->def->radius;
            train->scale = inv * a->scale.x;
            hal_MtxSetScale(&train->inst->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
            sincos_rotate_buffer_scaled(&train->inst->local, a->euler.x);
            rot_matrix_angle_neg_call(&train->inst->local, a->euler.y);
            rot_matrix_angle_fill(&train->inst->local, a->euler.z);
            vec3_add_inplace(&train->inst->local, train->body.pos.x, train->body.pos.y, train->body.pos.z);
            train->radius = train->inst->def->sphereScale * train->scale;
            obj->frame = train;
            obj->inst = train->inst;
            train->farTicks = 0;
            for (i = 0; i < 3; i++) {
                if (g_TrainAim[train->type].base[i] != NULL) {
                    train->base[i] = hob_inst_find_node_by_name(train->inst, g_TrainAim[train->type].base[i], &train->baseInfo[i]);
                } else {
                    train->base[i] = NULL;
                }
                if (g_TrainAim[train->type].barrel[i] != NULL) {
                    train->barrel[i] = hob_inst_find_node_by_name(train->inst, g_TrainAim[train->type].barrel[i], &train->barrelInfo[i]);
                } else {
                    train->barrel[i] = NULL;
                }
                if (g_TrainAim[train->type].muzzle[i] != NULL) {
                    train->muzzle[i] = hob_inst_find_node_by_name(train->inst, g_TrainAim[train->type].muzzle[i], &train->muzzleInfo[i]);
                } else {
                    train->muzzle[i] = NULL;
                }
            }
            train->objNode = actor_list_add(g_ObjListIds[0xE], obj);
            train->sideNode = actor_list_add(g_ObjListIds[a->side == 1 ? 0x17 : 0x16], obj);
            train->groupNode = actor_list_add(g_ObjListIds[a->side == 1 ? 7 : 9], obj);
            if (a->inRadarList != 0) {
                train->radarNode = actor_list_add(g_ObjListIds[a->side == 1 ? 0xD : 0xC], obj);
            } else {
                train->radarNode = 0xFFFF;
            }
            actor_ai_create(&train->ai, 0xE0, obj, Train_OnAiReset, NULL);
            user = train->ai->vars;
            user->rollPhase = fabsf(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f);
            user->rollRate = 1.0f;
            user->turnSoundOn = 0;
            user->engineSoundOn = 0;
            pathName = (u8 *)(a->pathNameOfs + (u32)a);
            if (*pathName != '-') {
                ai_path_attach_ex(train->ai, Actor_Find(pathName), user->moveSpeed, train->actor->pathStart, train->actor->pathLiftDist, train->actor->pathLiftRoll, 0);
                ai_path_update_flags(train->ai, 3, 0);
                Train_StartLoopSfx_45(train);
            }
            si = g_TrainShadow;
            train->shadow = shadow_mesh_alloc(si[train->type].halfWidth * train->scale, si[train->type].halfLength * train->scale, si[train->type].type);
            train->shadow->fadeHeight = si[train->type].fadeHeight;
            train->shadow->offsFwd = si[train->type].offsFwd * train->scale;
            train->shadow->heightShift = si[train->type].heightShift;
            train->shadow->maxAlpha = si[train->type].maxAlpha;
            break;
        }
        case MSG_DESTROY: {
            Train_StopLoopSfx_A(train);
            Train_StopLoopSfx_B(train);
            if (train->shadow != NULL) {
                heap_free(train->shadow);
            }
            Ai_OnDestroyed(train->ai, ai_get_hp(train->ai) <= 0, train->actor, 0, &train->actor->ev70);
            actor_ai_destroy(&train->ai);
            hob_inst_destroy(train->inst);
            break;
        }
        case MSG_UPDATE: {
            f32 dt = *(f32 *)data;
            f32 step = dt * 4.0f;
            TrainAi *t = train->ai->vars;
            s32 i;
            for (i = 0; i < 3; i++) {
                if (t->flash.f[i] < 1.0f) {
                    t->flash.f[i] += step;
                    if (t->flash.f[i] > 1.0f) {
                        t->flash.f[i] = 1.0f;
                        t->recoil.f[i] = 0.0f;
                    } else if (t->flash.f[i] < 0.2f) {
                        t->recoil.f[i] = t->flash.f[i] * 5.0f;
                    } else {
                        t->recoil.f[i] = 1.0f - (t->flash.f[i] - 0.2f) * 1.25f;
                    }
                }
            }
            switch (train->state) {
                case TRAIN_NEW:
                    train->state = 1;
                case TRAIN_RUNNING:
                    L3d_CheckZone(train, dt, train->actor->zones);
                    AiMove_Update(train->ai, dt);
                    Train_UpdateWheelRoll(train, dt);
                    actor_turret_update_state(train, dt);
                    switch (train->type) {
                        case TRAIN_REBEL_ENGINE:
                            Train_FindLinkedCars(train);
                            Train_ChainExplosion(train);
                            break;
                        case TRAIN_ENGINE:
                            Train_FindLinkedCars(train);
                            Train_ChainExplosion(train);
                        case TRAIN_DEFENSE:
                            if (train->gunsLost == 0) {
                                ai_acquire_target(train->ai, train->actor->u.extra.targetMode1, train->actor->u.extra.targetMode2, dt);
                                Train_UpdateMove_A(train, dt);
                                Train_UpdateFollow(train, dt);
                            }
                            break;
                        default:
                            break;
                    }
                    break;
                case TRAIN_BLOWING_UP:
                    AiMove_Update(train->ai, dt);
                    Train_UpdateWheelRoll(train, dt);
                    actor_turret_update_state(train, dt);
                    if (train->smokeStarted == 0) {
                        train->smokeStarted = 1;
                        Train_SpawnEffects(train);
                    } else {
                        train->explosionTimer -= dt;
                        if (train->explosionTimer <= 0.0f) {
                            s16 r = Rand_Next();
                            train->explosionTimer = (f32)(s16)(r % 4) * 0.033333335f;
                            train->explosionsLeft--;
                            if (train->explosionsLeft > 0) {
                                Vec3 p;
                                f32 sz;
                                p.x = train->body.pos.x + (((f32)(Rand_Next() & 0x7F) - 64.0f) / 640.0f);
                                p.y = train->body.pos.y - 0.6f;
                                p.z = train->body.pos.z + (((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f);
                                sz = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f)) + 1.0);
                                ion_spark_spawn(&p, sz);
                                sndAddEmitter(0, train, &train->body.vel, 24.0f, 0.4f, 0, 0x29, 0x6E, 0x50);
                            } else {
                                ion_spark_spawn(&train->body.pos, train->radius * 3.0f);
                                sndAddEmitter(0, train, &train->body.vel, 24.0f, 0.5f, 0, 0x22, 0x7D, 0x50);
                                if (train->type == 0 || train->type == 3) {
                                    train->wreckWanted = 1;
                                } else {
                                    Train_SwapModel(train);
                                }
                                if (train->wreckWanted == 0) {
                                    train->state = 3;
                                } else {
                                    train->state = 4;
                                }
                                train->fallSpeed = 0.0f;
                                train->spin = 0.0f;
                                train->spinAxis = (Rand_Next() & 1) ? 2 : 5;
                            }
                        }
                    }
                    break;
                case TRAIN_WRECK_FALLING: {
                    u8 stopped = Train_UpdateSlope(train, dt);
                    actor_turret_update_state(train, dt);
                    if (stopped == 1) {
                        Vec3 p;
                        Vec3 v;
                        ObjBody frame;
                        s16 r = Rand_Next();
                        s32 count = (s16)(r % 5) + 5;
                        s32 j;
                        for (j = 0; j < count; j++) {
                            f32 spin;
                            f32 life;
                            f32 sc;
                            random_cone_dir(&p, &v, train->radius * 0.5f, 0x5A, 0, 0);
                            p.x += train->body.pos.x;
                            p.y += train->body.pos.y;
                            p.z += train->body.pos.z;
                            vec3_scale_random_range(&v, 3.0f, 4.0f);
                            spin = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.03125f * 5.0f)) + 20.0);
                            life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 25.6f)) + 2.0);
                            sc = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 213.33333f)) + 0.30000001192092896);
                            Sfx_SpawnDebris(&p, &v, spin, life, sc);
                        }
                        dust_cloud_emitter_spawn(train, 0xFFFF, 2.0f, 1.5f, 1.2f, 0.8f);
                        c_memcpy(&frame, train, 0x30);
                        actor_local_to_world_pos(obj->id, &frame.vel, &p);
                        frame.pos.x += p.x;
                        frame.pos.y += p.y;
                        frame.pos.z += p.z;
                        shockwave_spawn_raw(2, &frame, 0, train->radius * 0.7f, train->radius * 1.1f, 0.5f);
                        ion_spark_spawn(&train->body.pos, train->radius * 3.5f);
                        sndAddEmitter(0, train, &train->body.vel, 24.0f, 0.5f, 0, 0x22, 0x7D, 0x50);
                        actor_destroy(obj->id);
                        return 1;
                    }
                    break;
                }
                case TRAIN_WRECK_MOVING:
                    AiMove_Update(train->ai, dt);
                    Train_UpdateWheelRoll(train, dt);
                    actor_turret_update_state(train, dt);
                    if (train->wreckWanted != 0) {
                        train->state = 4;
                    }
                    break;
                default:
                    break;
            }
            if (train->actor->removeWhenFar == 0 || level_obj_in_despawn_range(train) != 0) {
                train->farTicks = 0;
            } else {
                train->farTicks++;
                if ((s8)train->farTicks > 0x14) {
                    actor_destroy(obj->id);
                    return 1;
                }
            }
            actor_ai_despawn_if_flagged(train->ai);
            break;
        }
        case MSG_DRAW: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            TrainAi *user = train->ai->vars;
            if (user->turnSoundOn != 0) {
                sndUpdateEmitter(user->turnSound, train, &train->body.vel, 0x6E);
            }
            if (user->engineSoundOn != 0) {
                sndUpdateEmitter(user->engineSound, train, &train->body.vel, user->engineVolume);
            }
            Model_Draw(args->view, train->inst, train, train->radius);
            if (train->shadow != NULL) {
                shadow_mesh_submit(args->drawList, args->view, train, train->shadow);
            }
            break;
        }
        case MSG_HIT: {
            HitMsg *hit = (HitMsg *)data;
            if (hit->sourceId != 0xFFFF) {
                s32 id = -1;
                f32 *clock = NULL;
                switch (train->type) {
                    case TRAIN_ENGINE:
                    case TRAIN_DEFENSE:
                    case TRAIN_CONTAINER:
                        if (hit->type != 0xC && (Player_GetObjId(0) & 0xFFFF) == hit->shooterId) {
                            id = 0x15D;
                            clock = &g_TrainSpeechTimeA;
                        }
                        break;
                    case TRAIN_REBEL_ENGINE:
                    case TRAIN_REBEL_CARGO:
                        if ((Player_GetObjId(0) & 0xFFFF) == hit->shooterId) {
                            id = (Rand_Next() & 1) ? 0xAA : 0xC4;
                            clock = &g_TrainSpeechTimeB;
                        }
                        break;
                    default:
                        goto done_speech;
                }
                if (id != -1 && (g_MissionTime - *clock) >= 10.0f) {
                    *clock = g_MissionTime;
                    Speech_Queue(id, 0x73, 0, 2);
                }
            }
        done_speech:
            switch (hit->type) {
                case SHOT_ION:
                    if (hit->pos != NULL) {
                        Vec3 at;
                        fx_predict_position(hit->pos, 0, &at, 0.05f);
                        explosion_spawn_tiny(&at, 0.4f);
                    }
                    sndAddEmitter(0, train, &train->body.vel, 18.0f, 0.3f, 0, 0x34, 0x78, 0x50);
                    if (ai_get_faction(train->ai) == 1 && g_InFrontend == 0) {
                        Speech_Stub(0x1F4);
                    }
                    {
                        s32 *health = train->actor->u.gunHealth;
                        if (train->gunsLost == 0) {
                            health[g_Difficulty] -= hit->damage;
                            if (health[g_Difficulty] <= 0) {
                                s32 i;
                                train->gunsLost = 1;
                                Actor_ApplyFlags(train->actor->gunsEvB4, train->actor->gunsEvB8, train->actor->gunsEvAC, train->actor->gunsEvB0, train->actor->gunsEvBC, train->actor->gunsEvC0);
                                for (i = 0; i < 6; i++) {
                                    spark_arc_actor_spawn(0, obj->id, 0.4f, 1);
                                }
                            }
                        }
                    }
                    break;
                case SHOT_AI_MISSILE:
                    if (hit->shooterId == obj->id) {
                        break;
                    }
                default:
                    if (ai_get_hp(train->ai) > 0) {
                        weapon_hit_fx_spawn(hit);
                        sndAddEmitter(0, train, &train->body.vel, 24.0f, 0.4f, 0, 0x29, 0x6E, 0x50);
                        if (train->type == 0) {
                            if (train->actor->u.extra.hitFlag != 0 && g_ScriptFlags[train->actor->u.extra.hitFlag - 1] == 0) {
                                goto hit_done;
                            }
                            if (train->actor->u.extra.hitCounter != 0 && g_GameCounters[train->actor->u.extra.hitCounter - 1] < train->actor->u.extra.hitCount) {
                                goto hit_done;
                            }
                        }
                        if (train->type == 3) {
                            if (train->actor->u.extra.targetMode1 != 0 && g_ScriptFlags[train->actor->u.extra.targetMode1 - 1] == 0) {
                                goto hit_done;
                            }
                            if (train->actor->u.extra.targetMode2 != 0 && g_GameCounters[train->actor->u.extra.targetMode2 - 1] < train->actor->u.extra.cone) {
                                goto hit_done;
                            }
                        }
                        if (ai_get_faction(train->ai) == 1 && g_InFrontend == 0) {
                            Speech_Stub(0x1F4);
                        }
                        if (ai_sub_hp(train->ai, hit->damage) <= 0) {
                            s16 r;
                            train->state = 2;
                            r = Rand_Next();
                            train->explosionsLeft = (s16)(r % 8) + 10;
                            train->smokeStarted = 0;
                            train->explosionTimer = 0.0f;
                            actor_list_remove(train->objNode, obj);
                            if (train->radarNode != 0xFFFF) {
                                actor_list_remove(train->radarNode, obj);
                            }
                            Actor_ApplyFlags(train->actor->ev78, train->actor->ev7C, train->actor->ev70, train->actor->ev74, train->actor->ev80, train->actor->ev84);
                            Ai_CountMode1(obj);
                            ai_clear_target(train->ai);
                            actor_entry_mark_dead(obj);
                            Train_StopLoopSfx_A(train);
                            Train_StopLoopSfx_B(train);
                        }
                    }
                    break;
            }
        hit_done:
            if (hit->sourceId != 0xFFFF) {
                actor_destroy(hit->sourceId);
            }
            break;
        }
        case MSG_NOTE: {
            NoteMsg *note = (NoteMsg *)data;
            switch (note->kind) {
                case NOTE_PATH_WAIT:
                    ai_path_set_trail_params(train->ai, note->u.wait.waitTime, note->u.wait.flag, note->u.wait.flagValue, note->u.wait.counter, note->u.wait.count);
                    break;
                case NOTE_CLIP_SPEED:
                case NOTE_WALK:
                case NOTE_WEAPON:
                case NOTE_RELAY_HIT:
                case NOTE_FOLLOW:
                case NOTE_STOMP:
                    break;
                case NOTE_WRECK:
                    train->wreckWanted = 1;
                    break;
                case NOTE_SPEED: {
                    if ((train->type == 0 || train->type == 3) && train->linked != 0) {
                        s32 i;
                        for (i = 0; i < train->numCars; i++) {
                            if (train->carAlive[i] == 1) {
                                actor_send_msg(train->linkId[i], 9, note);
                            }
                        }
                    }
                    ai_path_set_speed(train->ai, note->u.speed.speed, note->u.speed.minSpeed, note->u.speed.blendTime, note->u.speed.relative);
                    break;
                }
                case NOTE_SIDE:
                    if (ai_get_hp(train->ai) > 0) {
                        actor_list_remove(train->sideNode, obj);
                        train->sideNode = actor_list_add(g_ObjListIds[note->u.side == 1 ? 0x17 : 0x16], obj);
                        actor_list_remove(train->groupNode, obj);
                        train->groupNode = actor_list_add(g_ObjListIds[note->u.side == 1 ? 7 : 9], obj);
                        if (train->radarNode != 0xFFFF) {
                            actor_list_remove(train->radarNode, obj);
                            if (train->actor->inRadarList != 0) {
                                train->radarNode = actor_list_add(g_ObjListIds[note->u.side == 1 ? 0xD : 0xC], obj);
                            }
                        }
                        Ai_SetMode(train->ai, note->u.side);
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

void Train_AimGunCallback0(GameObj *arg0, s32 arg1) {
    Train_AimGun_D(arg0, arg1, 0);
}

void Train_AimGunCallback1(GameObj *arg0, s32 arg1) {
    Train_AimGun_D(arg0, arg1, 1);
}
