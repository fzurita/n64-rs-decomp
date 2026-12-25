/* Merged Pure-C TU: main/engine/game/actor_comm_tower (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum DevState {
    DEV_NEW     = 0,
    DEV_FLYING  = 1,
    DEV_FALLING = 2,
    DEV_LANDED  = 3,
    DEV_DONE    = 4
} DevState;

typedef enum DevTurretKind {
    DEVTURRET_TPT = 0,
    DEVTURRET_BTG = 1,
    DEVTURRET_SDH = 2,
    DEVTURRET_SPT = 3,
    DEVTURRET_BTM = 4
} DevTurretKind;

typedef enum DevChildKind {
    DEVCHILD_TURRET    = 0,
    DEVCHILD_GENERATOR = 1,
    DEVCHILD_VORTEX    = 2
} DevChildKind;

typedef enum DevSubState {
    DEVSUB_ACTIVE = 0,
    DEVSUB_DYING  = 1
} DevSubState;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} ObjFrame;
typedef struct {
    ObjFrame frame;
    Vec3 vel;
} ObjBody;
typedef struct {
    f32 m[9];
    Vec3 t;
} Mat34;
typedef struct {
    u8 pad0[0x34];
    f32 radius;
    u8 pad38[0xC];
    f32 sphereScale;
} ModelDef;
typedef struct {
    ModelDef *def;
    u8 pad4[0x24];
    Mat34 local;
} ModelInst;
typedef struct {
    u8 pad0[0x112];
    u8 moveMode;
} AiSys;
typedef struct {
    u8 pad0[0x10];
    Vec3 pos;
    Vec3 euler;
    Vec3 scale;
    u8 zones[0x3C];
    s32 evt0;
    s32 evt1;
    s32 evt2;
    s32 evt3;
    s32 evt4;
    s32 evt5;
    s32 removeWhenFar;
    s32 pathName;
    f32 moveSpeed;
    f32 pathLiftDist;
    f32 pathLiftRoll;
    s32 pathStart;
    f32 path_a0;
    f32 spinAmp;
    u8 padA8[0xC];
    s32 side;
    s32 inRadarList;
    u8 padBC[0x4];
    s32 genEvt0;
    s32 genEvt1;
    s32 genEvt2;
    s32 genEvt3;
    s32 genEvt4;
    s32 genEvt5;
} DevActor;
typedef struct {
    ObjBody body;
    ModelInst *inst;
    DevActor *actor;
    AiSys *ai;
    f32 radius;
    f32 scale;
    f32 scaleY;
    u8 pad48[0x4];
    u16 objNode;
    u16 sideNode;
    u16 groupNode;
    u16 radarNode;
    f32 spinPhase;
    f32 spinRate;
    u8 pad5C[0x7D];
    u8 breaksUp;
    u8 padDA[0x2];
    f32 vacDotMin;
    f32 vacMaxDist;
    f32 vacStrength;
    s32 sectionHealth[4];
    u8 shielded;
    u8 sectionsGone;
    u16 numGone;
    u16 vortexIds[4];
    u16 oldVortex[4];
    u16 shieldGlow[4];
    u16 section[4];
    u16 piece[4];
    s32 farTicks;
    u8 engineSound[0x44];
    u8 vacuumSound[0x44];
    u8 engineSoundOn;
    u8 vacuumSoundOn;
    s16 state;
    s16 numChildren;
    u16 turrets[0x20];
    u16 generatorId;
    ObjBody flown;
    u8 pad228[0x94];
    u8 glowsType;
    u8 glowsRest[0x37];
} DevVars;
typedef struct {
    void *pad0;
    DevVars *data;
    ObjFrame *frame;
    ModelInst *inst;
    u32 pad10;
    u16 flags;
    u16 id;
} GameObj;
typedef struct {
    void *view;
} DrawMsg;
typedef struct {
    u8 pad0[0x24];
    u8 *partName;
} WorldHit;
typedef struct {
    u16 sourceId;
    u16 pad2;
    u16 pad4;
    u16 damage;
    WorldHit *pos;
} HitMsg;
typedef struct {
    u16 id;
    s16 what;
    f32 f4;
    u8 b8;
    u8 b9;
    u8 bA;
    u8 padB[0xD];
    u8 kind;
    u8 pad19[0x3];
} ActorNote;
typedef struct {
    f32 waitTime;
    s32 count;
    u8 counter;
    u8 flag;
    u8 flagValue;
    u8 padB[0xD];
    u8 kind;
    u8 pad19[0x3];
} WaitNote;
typedef struct {
    u16 objId;
    u16 pad2;
    Vec3 pos;
} LandedMsg;
typedef struct {
    u8 pad0[0x1C];
    Mat34 local;
} ModelNode;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3 pivot;
    Vec3 scale;
    f32 rot[4];
    Vec3 offset;
} NodeInfo;
typedef struct {
    void *names[3];
    f32 f0C[11];
    f32 recoilDist;
} DevKindInfo;
typedef struct {
    u8 pad0[0x64];
    s32 evt0;
    s32 evt1;
    s32 evt2;
    s32 evt3;
    s32 evt4;
    s32 evt5;
    s32 targetMode1;
    s32 targetMode2;
} DevTurretActor;
typedef struct {
    DevTurretActor *actor;
    ObjBody body;
    f32 scale;
    u16 owner;
    s16 kind;
} DevTurretInit;
typedef struct {
    ObjBody body;
    ModelInst *inst;
    DevTurretActor *actor;
    void *ai;
    ModelNode *node[3];
    NodeInfo *nodeInfo[3];
    Mat34 onHull;
    f32 scale;
    f32 radius;
    f32 yaw;
    f32 pitch;
    u32 pad94;
    f32 recoilTimer;
    f32 recoil;
    u32 padA0;
    s16 kind;
    u16 hull;
    u16 objNode;
    u16 groupNode;
    s16 dying;
    u16 padAE;
    f32 explosionTimer;
    s16 explosionsLeft;
    u16 padB6;
} WdevGunVars;
typedef struct {
    void *pad0;
    WdevGunVars *data;
    ObjFrame *frame;
    ModelInst *inst;
    u32 pad10;
    u16 flags;
    u16 id;
} DevTurretObj;
typedef struct {
    u16 sourceId;
    u16 pad2;
    u16 pad4;
    u16 damage;
    void *pos;
} TurretHitMsg;
typedef struct {
    ObjBody body;
    ModelInst *inst;
    void *ai;
    f32 radius;
    f32 scale;
    Mat34 onHull;
    u16 hull;
    u8 pad72[6];
    u16 objNode;
    u16 groupNode;
    s16 destroyed;
    u16 pad7E;
    u8 sound[0x44];
    u8 soundOn;
} ShieldGenVars;
typedef struct {
    ObjBody body;
    f32 scale;
    u8 pad34[0x10];
    u16 owner;
} ShieldGenInit;
typedef struct {
    u32 f00;
    ShieldGenVars *data;
    ObjFrame *frame;
    ModelInst *inst;
    u8 pad10[6];
    u16 id;
} DevShieldGenObj;
typedef struct {
    void *view;
} DrawMsgArgs;
typedef struct {
    u16 sourceId;
    u16 pad02;
    u16 type;
    u16 damage;
} ObjHitMsg;
typedef struct {
    u16 id;
    s16 what;
    u8 pad04[0x14];
    u8 kind;
} ChildGoneNote;
typedef struct {
    f32 x, y, z, w;
} Quat;
typedef struct HalDrawNode HalDrawNode;
struct HalDrawNode {
    HalDrawNode *drawNext;
    HalDrawNode *drawPrev;
};
typedef struct {
    ModelDef *def;
    u8 pad04[0x08];
    HalDrawNode node;
    u8 pad14[0x14];
    u32 local;
} VortexModelInst;
typedef struct {
    ObjBody body;
    VortexModelInst *inst;
    f32 modelScale;
    Vec3 scale;
    f32 radius;
    f32 spin;
    u16 hull;
    u16 objNode;
    u16 groupNode;
    u16 locator;
    u8 sound[0x44];
    u8 soundOn;
    u8 fading;
    u16 spray;
    VortexModelInst *hullInst;
} DevVortexVars;
typedef struct {
    ObjBody body;
    f32 scale[3];
    u16 owner;
    u16 locator;
    VortexModelInst *ownerInst;
} DevVortexInit;
typedef struct {
    u32 f00;
    DevVortexVars *data;
    ObjFrame *frame;
    VortexModelInst *inst;
    u32 pad10;
    u16 flags;
    u16 id;
} DevVortexObj;
typedef struct {
    HalDrawNode *root;
} HalView;
typedef struct {
    HalView *view;
} VortexDrawMsgArgs;
typedef struct {
    u16 sourceId;
    u16 pad02;
    u16 type;
    u16 pad06;
    Vec3 *pos;
} VortexHitMsg;
typedef struct {
    u8 pad_0[0x6C];
    u8 healthRec[0x3C];
    f32 hoverRate;
    f32 tiltAngle;
    f32 damageTiltTime;
    s32 side;
    u8 pad_B8[0x20];
    f32 pullRange[1];
    f32 pullCone[1];
    f32 pullForce[1];
} DevActorResetInfo;
typedef struct {
    u8 pad_0[0x34];
    DevActorResetInfo *actor;
    s32 ai;
    u8 pad_1[0x18];
    f32 hoverPhase;
    f32 hoverRate;
    f32 tilt;
    f32 tiltPhase;
    f32 tiltRate;
    f32 tiltAngle;
    f32 tiltBlend;
    u8 pad_2[0x68];
    s8 firstGone;
    s8 breaksUp;
    u8 pad_3[0x2];
    f32 pullCone;
    f32 pullRange;
    f32 pullForce;
    s32 sectionHealth0;
    s32 sectionHealth1;
    s32 sectionHealth2;
    s32 sectionHealth3;
    s8 shielded;
    s8 sectionsGone;
    s16 numGone;
    u8 pad_4[0xB6];
    s16 state;
    u8 pad_5[0x104];
    s32 smokeTimerBits;
} DevVarsReset;
typedef struct {
    u32 f0;
    DevVarsReset *inst;
} ObjArg;

extern u8 k_str_vacu0[];
extern u16 g_ObjListIds[];
extern u8 g_DevastatorLevelState;
extern DevKindInfo g_DevKinds[];
extern u16 g_ObjListMisc[1];
extern u8 g_InFrontend;
extern f32 g_MissionTime;
extern s32 g_HeightCache;
extern s32 g_Difficulty;

extern f64 fabs(f64);
extern void *heap_alloc(s32, s32);
extern void vec3_add_inplace(Mat34 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat34 *, f32);
extern void rot_matrix_angle_neg_call(Mat34 *, f32);
extern void rot_matrix_angle_fill(Mat34 *, f32);
extern void hal_MtxSetScale(Mat34 *, f32, f32, f32);
extern f32 hal_VecNormalize(Vec3 *);
extern f32 three_component_dot_product(Vec3 *, Vec3 *);
extern f32 __sinf(f32);
extern void actor_send_msg(u16, s32, void *);
extern void actor_destroy(u16);
extern void *Actor_Find(u8 *);
extern s32 level_obj_in_despawn_range(Vec3 *);
extern void TexAnim_Add(void *, s32, s32, f32, s32);
extern void pose_set_euler(ObjFrame *, f32, f32, f32);
extern void Shockwave_Spawn(Vec3 *);
extern void ion_flash_spawn(Vec3 *, f32, f32, void *);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void coll_model_world_center_get(ModelInst *, Vec3 *);
extern Vec3 *Player_GetFrame(s32);
extern void Sfx_AttachCraftGlows(void *, ModelInst *);
extern void model_flares_submit(void *, ModelInst *, void *);
extern void Sfx_FreeGlows(void *, ModelInst *);
extern void Sfx_AnimateGlows(void *, ModelInst *, f32);
extern void fx_predict_position(WorldHit *, s32, Vec3 *, f32);
extern void SfxObj_GetWorldMatrix(void *, Mat34 *);
extern void SfxObj_InitDetachParams(f32 *);
extern u16 SfxObj_Detach(f32 *, GameObj *, u8 *);
extern void Devastator_ShieldGenHandler(DevVars *);
extern void Devastator_SplitDebris(DevVars *, s32);
extern void Devastator_UpdateState(DevVars *, f32);
extern void Devastator_UpdateDebrisFall(DevVars *, f32);
extern void Devastator_UpdateTilt(DevVars *, f32);
extern void actor_delayed_fx_handler(DevVars *);
extern void _sndRemoveEmitter(void *);
extern void L3d_CheckZone(ObjBody *, f32, void *);
extern void Craft_SetKnockback(s32, Vec3 *);
extern void Ai_OnDestroyed(AiSys *, s32, DevActor *, s32, s32 *);
extern void Ai_CountMode1(GameObj *);
extern void ai_path_attach_ex(AiSys *, void *, f32, s32, f32, f32, s32);
extern void ai_path_set_hover_height(AiSys *, f32);
extern void AiMove_Update(AiSys *, f32);
extern void ai_path_set_trail_params(AiSys *, f32, u8, u8, s32, s32);
extern void ai_path_update_flags(AiSys *, s32, s32);
extern void hal_MtxIdentity(Mat34 *);
extern void matrix_scale_mul(Mat34 *, f32, f32, f32);
extern void sincos_rotate_buffer_apply(Mat34 *, f32);
extern void quat_to_matrix_convert_b(Mat34 *, f32 *);
extern void explosion_spawn(Vec3 *);
extern void Devastator_OnAiReset_B(void);
extern void Devastator_UpdateMove(WdevGunVars *, f32);
extern void ai_acquire_target(void *, s32, s32, f32);
extern u8 ai_has_valid_target(void *);
extern u8 ai_is_target_in_alt_cone(void *);
extern void ai_clear_target(void *);
extern void ai_update_weapon(void *, f32, f32, s32);
extern void Sfx_SpawnSmokePuff(Vec3 *, f32, f32);
extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
extern f32 float_fmod_wrap(f32, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
extern DevVortexObj *Obj_Get(u16);
extern void Model_SetDrawFlags(VortexModelInst *, void *, u32, s32);
extern void explosion_spawn_tiny(Vec3 *, f32);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern u16 water_spray_spawn_at_actor(u16, f32 *);
extern f32 __cosf(f32);
void Devastator_OnAiReset_A(ObjArg *arg0);
void Devastator_OnTurretAiReset(void *arg0, s32 arg1, s32 arg2);

static __inline__ void Devastator_UpdateSpin(DevVars *wdev, f32 dt) {
    extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
    extern void pose_to_mtx34_scaled(Mat34 *, ObjFrame *, f32);

    Mat34 m;
    Vec3 in;
    Vec3 out;
    wdev->spinPhase += dt * wdev->spinRate;
    if (wdev->spinPhase > 1.0f) {
        wdev->spinPhase -= 2.0f;
    }
    pose_to_mtx34_scaled(&m, &wdev->body.frame, 1.0f);
    m.t.z = 0.0f;
    m.t.y = 0.0f;
    m.t.x = 0.0f;
    in.z = 0.0f;
    in.x = 0.0f;
    in.y = __sinf(wdev->spinPhase * 3.1415927f) * wdev->actor->spinAmp * 0.25f;
    hal_MtxTransformPoint(&m, &in, &out);
    wdev->body.frame.pos.x += out.x;
    wdev->body.frame.pos.y += out.y;
    wdev->body.frame.pos.z += out.z;
}

static __inline__ void Devastator_UpdateVacuumPull(DevVars *wdev) {
    extern void hob_inst_get_hardpoint(ModelInst *, void *, s32, ObjFrame *, s32, s32);

    ObjBody vent;
    Vec3 diff;
    Vec3 *playerPos;
    f32 dist;
    hob_inst_get_hardpoint(wdev->inst, k_str_vacu0, 0, &vent.frame, 0, 0);
    playerPos = Player_GetFrame(0);
    diff.x = playerPos->x - vent.frame.pos.x;
    diff.y = playerPos->y - vent.frame.pos.y;
    diff.z = playerPos->z - vent.frame.pos.z;
    dist = hal_VecNormalize(&diff);
    if (three_component_dot_product(&vent.frame.fwd, &diff) > wdev->vacDotMin) {
        if (dist < wdev->vacMaxDist) {
            dist = wdev->vacMaxDist - dist;
            dist *= wdev->vacStrength;
            dist = dist * -dist;
            diff.x *= dist;
            diff.y *= dist;
            diff.z *= dist;
            Craft_SetKnockback(0, &diff);
        }
    }
}

static __inline__ void Devastator_SendFadeNote(GameObj *obj, DevVars *wdev) {
    ActorNote note;
    s32 i;
    note.kind = 0x10;
    note.id = obj->id;
    note.what = 0;
    for (i = 0; i < 4; i++) {
        if (wdev->vortexIds[i] != 0xFFFF) {
            actor_send_msg(wdev->vortexIds[i], 9, &note);
            wdev->vortexIds[i] = 0xFFFF;
        }
    }
}

static __inline__ void Devastator_UpdateLanded(DevVars *wdev, f32 dt) {
    extern void pose_to_mtx34_vec_scale(Mat34 *, ObjFrame *, Vec3 *);

    Vec3 scale;
    Devastator_UpdateTilt(wdev, dt);
    scale.x = scale.z = wdev->scale;
    scale.y = wdev->scaleY;
    pose_to_mtx34_vec_scale(&wdev->inst->local, &wdev->body.frame, &scale);
}

s32 actor_comm_tower_handler(GameObj *obj, u16 msg, void *data) {
    extern s16 Rand_Next(void);
    extern u16 actor_list_add(u16, GameObj *);
    extern void actor_list_remove(u16, GameObj *);
    extern ObjFrame *Obj_GetFrame(u16);
    extern ModelInst *hob_inst_create(void *);
    extern void hob_inst_destroy(ModelInst *);
    extern s32 Model_Draw(void *, ModelInst *, ObjFrame *, f32);
    extern void hob_inst_get_hardpoint(ModelInst *, void *, s32, ObjFrame *, s32, s32);
    extern void *hob_inst_find_node_by_name(ModelInst *, u8 *, s32);
    extern void pose_to_mtx34_scaled(Mat34 *, ObjFrame *, f32);
    extern void ion_spark_spawn(Vec3 *, f32);
    extern void random_cone_dir(Vec3 *, Vec3 *, f32, s32, s32, s32);
    extern void vec3_scale_random_range(Vec3 *, f32, f32);
    extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);
    extern void shockwave_spawn(s32, Vec3 *, s32, void *, f32, f32, f32, f32);
    extern void weapon_hit_fx_spawn(HitMsg *);
    extern void sndAddEmitter(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
    extern void sndAddEmitterEx(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
    extern void sndUpdateEmitter(void *, Vec3 *, Vec3 *, s32);
    extern void actor_ai_create(AiSys **, s32, GameObj *, void (*)(void), s32);
    extern void actor_ai_destroy(AiSys **);
    extern void actor_ai_despawn_if_flagged(AiSys *);
    extern void Ai_ForwardHit(GameObj *, void *);
    extern s32 ai_get_hp(AiSys *);
    extern void actor_entry_mark_dead(GameObj *);

    DevVars *wdev = obj->data;
    switch (msg) {
    case MSG_CREATE: {
        DevActor *a = (DevActor *)data;
        f32 inv;
        u8 *pathName;
        wdev = (DevVars *)heap_alloc(sizeof(DevVars), 0);
        obj->data = wdev;
        obj->flags |= 0x100;
        wdev->actor = a;
        wdev->inst = hob_inst_create("wrld_dvstr");
        if (g_DevastatorLevelState == 0) {
            g_DevastatorLevelState = 1;
            TexAnim_Add("vacuum", 0x80, 0x10, 10.0f, 1);
            TexAnim_Add("vacuum", 0x90, 0x10, 25.0f, 1);
            TexAnim_Add("vacuum", 0xA0, 0x10, 25.0f, 1);
            TexAnim_Add("vacuum", 0xB0, 0x10, 25.0f, 1);
        }
        wdev->body.frame.pos.x = a->pos.x;
        wdev->body.frame.pos.y = a->pos.y;
        wdev->body.frame.pos.z = a->pos.z;
        pose_set_euler(&wdev->body.frame, a->euler.x, a->euler.y, a->euler.z);
        wdev->body.vel.x = wdev->body.vel.y = wdev->body.vel.z = 0.0f;
        inv = 1.0f / wdev->inst->def->radius;
        wdev->scale = inv * a->scale.x;
        hal_MtxSetScale(&wdev->inst->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        sincos_rotate_buffer_scaled(&wdev->inst->local, a->euler.x);
        rot_matrix_angle_neg_call(&wdev->inst->local, a->euler.y);
        rot_matrix_angle_fill(&wdev->inst->local, a->euler.z);
        vec3_add_inplace(&wdev->inst->local, wdev->body.frame.pos.x, wdev->body.frame.pos.y, wdev->body.frame.pos.z);
        obj->frame = &wdev->body.frame;
        obj->inst = wdev->inst;
        wdev->objNode = actor_list_add(g_ObjListIds[14], obj);
        wdev->sideNode = actor_list_add(g_ObjListIds[(a->side == 1) ? 25 : 24], obj);
        wdev->groupNode = actor_list_add(g_ObjListIds[5], obj);
        if (a->inRadarList != 0) {
            wdev->radarNode = actor_list_add(g_ObjListIds[(a->side == 1) ? 13 : 12], obj);
        } else {
            wdev->radarNode = 0xFFFF;
        }
        wdev->radius = wdev->inst->def->sphereScale * wdev->scale;
        wdev->farTicks = 0;
        actor_ai_create(&wdev->ai, 0, obj, Devastator_OnAiReset_A, 0);
        Devastator_ShieldGenHandler(wdev);
        Devastator_SplitDebris(wdev, 0);
        pathName = (u8 *)(a->pathName + (u32)a);
        if (*pathName != '-') {
            void *spline = Actor_Find(pathName);
            ai_path_attach_ex(wdev->ai, spline, wdev->actor->moveSpeed, wdev->actor->pathStart, wdev->actor->pathLiftDist, wdev->actor->pathLiftRoll, 0);
            ai_path_set_hover_height(wdev->ai, wdev->actor->path_a0);
            ai_path_update_flags(wdev->ai, 4, 0);
        }
        wdev->engineSoundOn = 1;
        sndAddEmitterEx(&wdev->engineSound, &wdev->body.frame.pos, &wdev->body.vel, 34.0f, 0.8f, 7, 0x37, 1, 0x7F, 0x50);
        wdev->vacuumSoundOn = 1;
        sndAddEmitterEx(&wdev->vacuumSound, &wdev->body.frame.pos, &wdev->body.vel, 14.0f, 0.6f, 7, 0x13, 1, 0x78, 0x28);
        Sfx_AttachCraftGlows(&wdev->glowsType, wdev->inst);
        break;
    }
    case MSG_DESTROY: {
        s32 i;
        for (i = 0; i < wdev->numChildren; i++) {
            if (wdev->turrets[i] != 0xFFFF) {
                actor_destroy(wdev->turrets[i]);
            }
        }
        for (i = 0; i < 4; i++) {
            if (wdev->shieldGlow[i] != 0xFFFF) {
                actor_destroy(wdev->shieldGlow[i]);
            }
            if (wdev->vortexIds[i] != 0xFFFF) {
                actor_destroy(wdev->vortexIds[i]);
            }
        }
        if (wdev->generatorId != 0xFFFF) {
            actor_destroy(wdev->generatorId);
        }
        if (wdev->engineSoundOn == 1) {
            _sndRemoveEmitter(&wdev->engineSound);
        }
        if (wdev->vacuumSoundOn == 1) {
            _sndRemoveEmitter(&wdev->vacuumSound);
        }
        Ai_OnDestroyed(wdev->ai, ai_get_hp(wdev->ai) <= 0, wdev->actor, 0, &wdev->actor->evt0);
        actor_ai_destroy(&wdev->ai);
        Sfx_FreeGlows(&wdev->glowsType, wdev->inst);
        hob_inst_destroy(wdev->inst);
        break;
    }
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        switch (wdev->state) {
        case DEV_NEW:
            wdev->state = 1;
        case DEV_FLYING:
            L3d_CheckZone(&wdev->body, dt, wdev->actor->zones);
            AiMove_Update(wdev->ai, dt);
            if (wdev->ai->moveMode == 0) {
                pose_set_euler(&wdev->body.frame, wdev->actor->euler.x, wdev->actor->euler.y, wdev->actor->euler.z);
            }
            wdev->flown = wdev->body;
            Devastator_UpdateState(wdev, dt);
            Devastator_UpdateSpin(wdev, dt);
            pose_to_mtx34_scaled(&wdev->inst->local, &wdev->body.frame, wdev->scale);
            actor_delayed_fx_handler(wdev);
            Devastator_UpdateVacuumPull(wdev);
            if (wdev->breaksUp != 0) {
                Devastator_SendFadeNote(obj, wdev);
                wdev->state = 2;
                if (wdev->vacuumSoundOn == 1) {
                    wdev->vacuumSoundOn = 0;
                    _sndRemoveEmitter(&wdev->vacuumSound);
                }
                Actor_ApplyFlags(wdev->actor->evt2, wdev->actor->evt3, wdev->actor->evt0, wdev->actor->evt1, wdev->actor->evt4, wdev->actor->evt5);
                actor_list_remove(wdev->sideNode, obj);
                wdev->sideNode = 0xFFFF;
                actor_entry_mark_dead(obj);
                Ai_CountMode1(obj);
            }
            break;
        case DEV_FALLING:
            L3d_CheckZone(&wdev->body, dt, wdev->actor->zones);
            Devastator_UpdateDebrisFall(wdev, dt);
            Devastator_UpdateState(wdev, dt);
            pose_to_mtx34_scaled(&wdev->inst->local, &wdev->body.frame, wdev->scale);
            break;
        case DEV_LANDED:
            Devastator_UpdateLanded(wdev, dt);
            break;
        case DEV_DONE:
            ion_spark_spawn(&wdev->body.frame.pos, wdev->radius * 3.0f);
            sndAddEmitter(NULL, &wdev->body.frame.pos, &wdev->body.vel, 25.0f, 0.8f, 0, 0x22, 0x7F, 0x64);
            actor_destroy(obj->id);
            return 1;
        default:
            break;
        }
        if (wdev->actor->removeWhenFar == 0 || level_obj_in_despawn_range(&wdev->body.frame.pos) != 0) {
            wdev->farTicks = 0;
        } else {
            wdev->farTicks++;
            if (wdev->farTicks > 0x14) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        if (wdev->glowsType != 0xFF) {
            Sfx_AnimateGlows(&wdev->glowsType, wdev->inst, *(f32 *)data);
        }
        actor_ai_despawn_if_flagged(wdev->ai);
        break;
    }
    case MSG_DRAW: {
        DrawMsg *args = (DrawMsg *)data;
        ObjBody vent;
        Vec3 center;
        s32 i;
        if (Model_Draw(args->view, wdev->inst, &wdev->body.frame, wdev->radius) != 0 && wdev->glowsType != 0xFF) {
            model_flares_submit(&wdev->glowsType, wdev->inst, data);
        }
        if (wdev->engineSoundOn != 0) {
            coll_model_world_center_get(wdev->inst, &center);
            sndUpdateEmitter(&wdev->engineSound, &center, &wdev->body.vel, 0x7F);
        }
        if (wdev->vacuumSoundOn != 0) {
            hob_inst_get_hardpoint(wdev->inst, k_str_vacu0, 0, &vent.frame, 0, 0);
            sndUpdateEmitter(&wdev->vacuumSound, &vent.frame.pos, &wdev->body.vel, 0x78);
        }
        for (i = 0; i < 4; i++) {
            if (wdev->piece[i] != 0xFFFF) {
                actor_send_msg(wdev->piece[i], 0xE, data);
            }
        }
        break;
    }
    case MSG_HIT: {
        HitMsg *hit = (HitMsg *)data;
        if (hit->pos != NULL) {
            if (wdev->shielded == 0) {
                weapon_hit_fx_spawn(hit);
                sndAddEmitter(NULL, &wdev->body.frame.pos, &wdev->body.vel, 24.0f, 0.7f, 0, 0x29, 0x7F, 0x50);
            } else {
                Vec3 point;
                fx_predict_position(hit->pos, 0, &point, 0.2f);
                ion_flash_spawn(&point, 0.2f, 0.8f, NULL);
                sndAddEmitter(NULL, &wdev->body.frame.pos, &wdev->body.vel, 24.0f, 0.3f, 0, 0x34, 0x7F, 0x46);
            }
            if (wdev->state < 3) {
                u8 *name = hit->pos->partName;
                if (name != NULL && name[0] == 'f' && name[1] == '_' && wdev->shielded == 0) {
                    s32 which = (u8)name[3] - 0x31;
                    if (wdev->sectionHealth[which] > 0) {
                        wdev->sectionHealth[which] -= hit->damage;
                        if (wdev->sectionHealth[which] <= 0) {
                            if (wdev->vortexIds[which] != 0xFFFF) {
                                ActorNote note;
                                note.kind = 0x10;
                                note.id = obj->id;
                                note.what = 0;
                                actor_send_msg(wdev->vortexIds[which], 9, &note);
                                wdev->oldVortex[which] = wdev->vortexIds[which];
                                wdev->vortexIds[which] = 0xFFFF;
                            }
                            if (wdev->section[which] != 0xFFFF) {
                                f32 params[12];
                                ObjFrame *piece;
                                Mat34 world;
                                SfxObj_InitDetachParams(params);
                                piece = Obj_GetFrame(wdev->section[which]);
                                SfxObj_GetWorldMatrix(hob_inst_find_node_by_name(wdev->inst, name, 0), &world);
                                params[8] = piece->pos.x - world.t.x;
                                params[9] = piece->pos.y - world.t.y;
                                params[10] = piece->pos.z - world.t.z;
                                params[2] = 0.0f;
                                params[3] = 0.3f;
                                params[4] = 0.0f;
                                params[5] = 1.2f;
                                params[11] = 45.0f;
                                params[6] = -1.0f;
                                wdev->piece[which] = SfxObj_Detach(params, obj, name);
                                actor_destroy(wdev->section[which]);
                                wdev->section[which] = 0xFFFF;
                                wdev->sectionsGone |= (u8)(1 << which);
                                wdev->numGone++;
                            }
                        }
                    }
                }
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    case MSG_PIECE_LANDED: {
        LandedMsg *landed = (LandedMsg *)data;
        s32 i;
        for (i = 0; i < 4; i++) {
            if (wdev->piece[i] == landed->objId) {
                Vec3 p0, p, v;
                u8 color[4] = { 0xFF, 0xFF, 0xFF, 0xFF };
                f32 big;
                f32 three;
                s32 k;
                s32 count;
                wdev->piece[i] = 0xFFFF;
                if (wdev->oldVortex[i] != 0xFFFF) {
                    actor_destroy(wdev->oldVortex[i]);
                    wdev->oldVortex[i] = 0xFFFF;
                }
                p0 = landed->pos;
                big = 4.0f;
                three = 3.0f;
                ion_spark_spawn(&p0, 15.0f);
                count = 0x28;
                Shockwave_Spawn(&p0);
                sndAddEmitter(NULL, &wdev->body.frame.pos, &wdev->body.vel, 25.0f, 0.8f, 0, 0x22, 0x7F, 0x64);
                shockwave_spawn(2, &p0, 0, NULL, 0.75f * three, 1.2f * three, 1.0f, 0.6f);
                shockwave_spawn(1, &p0, 0, color, 0.75f * three, 1.9f * three, 2.0f, 1.0f);
                for (k = 0; k < count; k++) {
                    f32 spin, life, scale;
                    random_cone_dir(&p, &v, big * 0.5f, 0x3C, 0, 0);
                    p.x += p0.x;
                    p.y += p0.y;
                    p.z += p0.z;
                    vec3_scale_random_range(&v, 1.5f, 2.8f);
                    spin = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0f);
                    life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 25.6f)) + 2.8f);
                    scale = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + 0.2f);
                    Sfx_SpawnDebris(&p, &v, spin, life, scale);
                }
                break;
            }
        }
        break;
    }
    case MSG_NOTE: {
        ActorNote *note = (ActorNote *)data;
        s32 i;
        switch (note->kind) {
        case NOTE_PATH_WAIT: {
            WaitNote *wn = (WaitNote *)data;
            ai_path_set_trail_params(wdev->ai, wn->waitTime, wn->flag, wn->flagValue, wn->counter, wn->count);
            break;
        }
        case NOTE_CHILD_GONE:
            switch (note->what) {
            case DEVCHILD_TURRET:
                for (i = 0; i < wdev->numChildren; i++) {
                    if (wdev->turrets[i] == note->id) {
                        wdev->turrets[i] = 0xFFFF;
                    }
                }
                break;
            case DEVCHILD_GENERATOR:
                wdev->generatorId = 0xFFFF;
                wdev->shielded = 0;
                for (i = 0; i < 4; i++) {
                    if (wdev->shieldGlow[i] != 0xFFFF) {
                        actor_destroy(wdev->shieldGlow[i]);
                        wdev->shieldGlow[i] = 0xFFFF;
                    }
                }
                Actor_ApplyFlags(wdev->actor->genEvt2, wdev->actor->genEvt3, wdev->actor->genEvt0, wdev->actor->genEvt1, wdev->actor->genEvt4, wdev->actor->genEvt5);
                break;
            case DEVCHILD_VORTEX:
                for (i = 0; i < 4; i++) {
                    if (wdev->oldVortex[i] == note->id) {
                        wdev->oldVortex[i] = 0xFFFF;
                    }
                }
                break;
            }
            break;
        }
        break;
    }
    case MSG_FORWARD_HIT:
        Ai_ForwardHit(obj, data);
        break;
    }
    return 1;
}

static __inline__ void Devastator_UpdateTimers(WdevGunVars *wgun, f32 step) {
    if (wgun->recoilTimer < 1.0f) {
        wgun->recoilTimer += step;
        if (wgun->recoilTimer > 1.0f) {
            wgun->recoilTimer = 1.0f;
            wgun->recoil = 0.0f;
        } else if (wgun->recoilTimer < 0.2f) {
            wgun->recoil = wgun->recoilTimer * 5.0f;
        } else {
            wgun->recoil = 1.0f - (wgun->recoilTimer - 0.2f) * 1.25f;
        }
    }
}

static __inline__ s32 Devastator_UpdateFollowLeader(WdevGunVars *wgun) {
    extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);

    s32 res = 0;
    if (ai_has_valid_target(wgun->ai) == 1) {
        ObjBody saved = wgun->body;
        Mat34 rot;
        sincos_rotate_buffer_apply(&rot, wgun->pitch);
        rot_matrix_angle_neg_call(&rot, wgun->yaw);
        hal_MtxTransformPoint(&rot, &saved.frame.fwd, &wgun->body.frame.fwd);
        hal_MtxTransformPoint(&rot, &saved.frame.up, &wgun->body.frame.up);
        if (ai_is_target_in_alt_cone(wgun->ai) == 1) {
            res = 1;
        }
        wgun->body = saved;
    }
    return res;
}

static __inline__ void Obj_NodeMatrixBegin(Mat34 *m, NodeInfo *info) {
    hal_MtxIdentity(m);
    if (info->flags & 1) {
        vec3_add_inplace(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
    }
    if (info->flags & 2) {
        matrix_scale_mul(m, info->scale.x, info->scale.y, info->scale.z);
    }
    if (info->flags & 4) {
        quat_to_matrix_convert_b(m, info->rot);
    }
}

static __inline__ void Obj_NodeMatrixEnd(Mat34 *m, NodeInfo *info) {
    if ((info->flags & 9) == 9) {
        vec3_add_inplace(m, info->offset.x + info->pivot.x, info->offset.y + info->pivot.y, info->offset.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        vec3_add_inplace(m, info->offset.x, info->offset.y, info->offset.z);
    } else if (info->flags & 1) {
        vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

s32 Devastator_TurretHandler(DevTurretObj *obj, u16 msg, void *data) {
    extern s16 Rand_Next(void);
    extern void hal_MtxMul(Mat34 *, Mat34 *, Mat34 *);
    extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
    extern void hal_MtxInverse(Mat34 *, Mat34 *);
    extern u16 actor_list_add(u16, DevTurretObj *);
    extern void actor_list_remove(u16, DevTurretObj *);
    extern ObjBody *Obj_GetFrame(u16);
    extern ModelInst *hob_inst_create(void *);
    extern void hob_inst_destroy(ModelInst *);
    extern s32 Model_Draw(void *, ModelInst *, ObjFrame *, f32);
    extern ModelNode *hob_inst_find_node_by_name(ModelInst *, void *, NodeInfo **);
    extern void pose_to_mtx34_scaled(Mat34 *, ObjFrame *, f32);
    extern void matrix_scatter_copy_orthonormalize(ObjFrame *, Mat34 *);
    extern void ion_spark_spawn(Vec3 *, f32);
    extern void weapon_hit_fx_spawn(TurretHitMsg *);
    extern void sndAddEmitter(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
    extern void actor_ai_create(void **, s32, DevTurretObj *, void (*)(void), s32);
    extern void actor_ai_destroy(void **);
    extern void actor_ai_despawn_if_flagged(void *);
    extern void Ai_ForwardHit(DevTurretObj *, void *);
    extern s32 ai_get_hp(void *);
    extern s32 ai_sub_hp(void *, s32);
    extern void actor_entry_mark_dead(DevTurretObj *);

    WdevGunVars *wgun = obj->data;
    switch (msg) {
    case MSG_CREATE: {
        DevTurretInit *init = (DevTurretInit *)data;
        void *modelName = NULL;
        ObjBody *hull;
        Mat34 hullM;
        Mat34 inv2;
        Vec3 d;
        ObjBody rel;
        wgun->actor = init->actor;
        switch (init->kind) {
        case DEVTURRET_TPT:
            modelName = "tpt";
            break;
        case DEVTURRET_BTG:
            modelName = "btg";
            break;
        case DEVTURRET_SDH:
            modelName = "sdh";
            break;
        case DEVTURRET_SPT:
            modelName = "spt";
            break;
        case DEVTURRET_BTM:
            modelName = "btm";
            break;
        }
        wgun->inst = hob_inst_create(modelName);
        wgun->kind = init->kind;
        wgun->body = init->body;
        wgun->body.vel.x = wgun->body.vel.y = wgun->body.vel.z = 0.0f;
        wgun->scale = (1.0f / wgun->inst->def->radius) * init->scale;
        pose_to_mtx34_scaled(&wgun->inst->local, &wgun->body.frame, wgun->scale);
        obj->frame = &wgun->body.frame;
        obj->inst = wgun->inst;
        wgun->objNode = actor_list_add(g_ObjListIds[14], obj);
        wgun->groupNode = actor_list_add(g_ObjListIds[6], obj);
        wgun->node[0] = hob_inst_find_node_by_name(wgun->inst, g_DevKinds[wgun->kind].names[0], &wgun->nodeInfo[0]);
        wgun->node[1] = hob_inst_find_node_by_name(wgun->inst, g_DevKinds[wgun->kind].names[1], &wgun->nodeInfo[1]);
        wgun->node[2] = hob_inst_find_node_by_name(wgun->inst, g_DevKinds[wgun->kind].names[2], &wgun->nodeInfo[2]);
        wgun->yaw = 0.0f;
        wgun->pitch = 0.0f;
        wgun->radius = wgun->inst->def->sphereScale * wgun->scale;
        actor_ai_create(&wgun->ai, 0, obj, Devastator_OnAiReset_B, 0);
        wgun->hull = init->owner;
        hull = Obj_GetFrame(init->owner);
        pose_to_mtx34_scaled(&hullM, &hull->frame, 1.0f);
        hullM.t.x = hullM.t.y = hullM.t.z = 0.0f;
        hal_MtxInverse(&inv2, &hullM);
        d.x = wgun->body.frame.pos.x - hull->frame.pos.x;
        d.y = wgun->body.frame.pos.y - hull->frame.pos.y;
        d.z = wgun->body.frame.pos.z - hull->frame.pos.z;
        hal_MtxTransformPoint(&inv2, &d, &rel.frame.pos);
        hal_MtxTransformPoint(&inv2, &wgun->body.frame.fwd, &rel.frame.fwd);
        hal_MtxTransformPoint(&inv2, &wgun->body.frame.up, &rel.frame.up);
        pose_to_mtx34_scaled(&wgun->onHull, &rel.frame, 1.0f);
        break;
    }
    case MSG_DESTROY:
        actor_ai_destroy(&wgun->ai);
        hob_inst_destroy(wgun->inst);
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        ObjBody *hull = Obj_GetFrame(wgun->hull);
        Mat34 hullM;
        Mat34 world;
        pose_to_mtx34_scaled(&hullM, &hull->frame, 1.0f);
        hal_MtxMul(&hullM, &wgun->onHull, &world);
        matrix_scatter_copy_orthonormalize(&wgun->body.frame, &world);
        wgun->body.vel = hull->vel;
        switch (wgun->dying) {
        case DEVSUB_ACTIVE:
            Devastator_UpdateTimers(wgun, dt * 4.0f);
            ai_acquire_target(wgun->ai, wgun->actor->targetMode1, wgun->actor->targetMode2, dt);
            Devastator_UpdateMove(wgun, dt);
            if (Devastator_UpdateFollowLeader(wgun) == 1) {
                ai_update_weapon(wgun->ai, dt, 0.0f, 0);
            }
            break;
        case DEVSUB_DYING:
            Devastator_UpdateTimers(wgun, dt * 4.0f);
            wgun->explosionTimer -= dt;
            if (wgun->explosionTimer <= 0.0f) {
                wgun->explosionsLeft--;
                if (wgun->explosionsLeft <= 0) {
                    ion_spark_spawn(&wgun->body.frame.pos, wgun->radius * 5.0f);
                    sndAddEmitter(NULL, &wgun->body.frame.pos, &wgun->body.vel, 24.0f, 0.6f, 0, 0x21, 0x7D, 0x50);
                    actor_destroy(obj->id);
                    return 1;
                }
                wgun->explosionTimer = (f32)(Rand_Next() % 3) * 0.033333335f;
                sndAddEmitter(NULL, &wgun->body.frame.pos, &wgun->body.vel, 24.0f, 0.4f, 0, 0x29, 0x7E, 0x3C);
                {
                    Vec3 p;
                    p.x = wgun->body.frame.pos.x + ((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / (wgun->radius * 0.5f));
                    p.y = (f32)((f64)wgun->body.frame.pos.y - fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / (wgun->radius * 0.5f)))));
                    p.z = wgun->body.frame.pos.z + ((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / (wgun->radius * 0.5f));
                    explosion_spawn(&p);
                }
            }
            break;
        }
        actor_ai_despawn_if_flagged(wgun->ai);
        break;
    }
    case MSG_DRAW: {
        DrawMsg *args = (DrawMsg *)data;
        Mat34 *m;
        NodeInfo *info;
        pose_to_mtx34_scaled(&wgun->inst->local, &wgun->body.frame, wgun->scale);
        switch (wgun->kind) {
        default:
            m = &wgun->node[0]->local;
            info = wgun->nodeInfo[0];
            Obj_NodeMatrixBegin(m, info);
            rot_matrix_angle_neg_call(m, wgun->yaw);
            Obj_NodeMatrixEnd(m, info);
            m = &wgun->node[1]->local;
            info = wgun->nodeInfo[1];
            Obj_NodeMatrixBegin(m, info);
            sincos_rotate_buffer_scaled(m, wgun->pitch);
            Obj_NodeMatrixEnd(m, info);
            m = &wgun->node[2]->local;
            info = wgun->nodeInfo[2];
            Obj_NodeMatrixBegin(m, info);
            vec3_add_inplace(m, 0.0f, 0.0f, wgun->recoil * g_DevKinds[wgun->kind].recoilDist);
            Obj_NodeMatrixEnd(m, info);
            break;
        case DEVTURRET_BTM:
            m = &wgun->node[0]->local;
            info = wgun->nodeInfo[0];
            Obj_NodeMatrixBegin(m, info);
            rot_matrix_angle_neg_call(m, wgun->yaw);
            Obj_NodeMatrixEnd(m, info);
            m = &wgun->node[1]->local;
            info = wgun->nodeInfo[1];
            Obj_NodeMatrixBegin(m, info);
            sincos_rotate_buffer_scaled(m, wgun->pitch);
            Obj_NodeMatrixEnd(m, info);
            m = &wgun->node[2]->local;
            info = wgun->nodeInfo[2];
            Obj_NodeMatrixBegin(m, info);
            sincos_rotate_buffer_scaled(m, wgun->pitch);
            Obj_NodeMatrixEnd(m, info);
            break;
        case DEVTURRET_SDH:
            m = &wgun->node[1]->local;
            info = wgun->nodeInfo[1];
            Obj_NodeMatrixBegin(m, info);
            sincos_rotate_buffer_scaled(m, wgun->pitch);
            rot_matrix_angle_neg_call(m, wgun->yaw);
            Obj_NodeMatrixEnd(m, info);
            m = &wgun->node[2]->local;
            info = wgun->nodeInfo[2];
            Obj_NodeMatrixBegin(m, info);
            vec3_add_inplace(m, 0.0f, 0.0f, wgun->recoil * g_DevKinds[wgun->kind].recoilDist);
            Obj_NodeMatrixEnd(m, info);
            break;
        }
        Model_Draw(args->view, wgun->inst, &wgun->body.frame, wgun->radius);
        break;
    }
    case MSG_HIT: {
        TurretHitMsg *hit = (TurretHitMsg *)data;
        if (ai_get_hp(wgun->ai) > 0) {
            weapon_hit_fx_spawn(hit);
            sndAddEmitter(NULL, &wgun->body.frame.pos, &wgun->body.vel, 24.0f, 0.4f, 0, 0x29, 0x7E, 0x3C);
            if (ai_sub_hp(wgun->ai, hit->damage) <= 0) {
                ActorNote note;
                wgun->dying = 1;
                wgun->explosionsLeft = 3;
                wgun->explosionTimer = 0.0f;
                actor_list_remove(wgun->objNode, obj);
                actor_list_remove(wgun->groupNode, obj);
                actor_list_add(g_ObjListIds[10], obj);
                Actor_ApplyFlags(wgun->actor->evt2, wgun->actor->evt3, wgun->actor->evt0, wgun->actor->evt1, wgun->actor->evt4, wgun->actor->evt5);
                ai_clear_target(wgun->ai);
                actor_entry_mark_dead(obj);
                note.kind = 0xF;
                note.id = obj->id;
                note.what = 0;
                actor_send_msg(wgun->hull, 9, &note);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    case MSG_FORWARD_HIT:
        Ai_ForwardHit(obj, data);
        break;
    }
    return 1;
}

s32 Devastator_ShieldGenActorHandler(DevShieldGenObj *obj, u16 msg, void *data) {
    extern s16 Rand_Next(void);
    extern void hal_MtxMul(Mat34 *, Mat34 *, Mat34 *);
    extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
    extern void hal_MtxInverse(Mat34 *, Mat34 *);
    extern u16 actor_list_add(u16, DevShieldGenObj *);
    extern void actor_list_remove(u16, DevShieldGenObj *);
    extern ObjBody *Obj_GetFrame(u16);
    extern ModelInst *hob_inst_create(char *);
    extern void hob_inst_destroy(ModelInst *);
    extern void Model_Draw(void *, ModelInst *, ObjFrame *, f32);
    extern void pose_to_mtx34_scaled(Mat34 *, ObjFrame *, f32);
    extern void matrix_scatter_copy_orthonormalize(ObjFrame *, Mat34 *);
    extern void ion_spark_spawn(Vec3 *, f32);
    extern void random_cone_dir(Vec3 *, Vec3 *, f32, s32, s32, s32);
    extern void vec3_scale_random_range(Vec3 *, f32, f32);
    extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);
    extern void shockwave_spawn(s32, Vec3 *, void *, void *, f32, f32, f32, f32);
    extern void weapon_hit_fx_spawn(ObjHitMsg *);
    extern void sndAddEmitter(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
    extern void sndAddEmitterEx(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
    extern void sndUpdateEmitter(void *, Vec3 *, Vec3 *, s32);
    extern void actor_ai_create(void **, s32, DevShieldGenObj *, void *, void *);
    extern void actor_ai_destroy(void **);
    extern void actor_ai_despawn_if_flagged(void *);
    extern void Ai_ForwardHit(DevShieldGenObj *, void *);
    extern s32 ai_get_hp(void *);
    extern s32 ai_sub_hp(void *, u16);
    extern void actor_entry_mark_dead(DevShieldGenObj *);

    ShieldGenVars *wgen = obj->data;

    switch (msg) {
    case MSG_CREATE: {
        ShieldGenInit *init = (ShieldGenInit *)data;
        ObjBody *hull;
        Mat34 hullM, inv;
        Vec3 d;
        ObjBody rel;

        wgen->inst = hob_inst_create("shldgen");
        wgen->body = init->body;
        wgen->body.vel.x = wgen->body.vel.y = wgen->body.vel.z = 0.0f;
        wgen->scale = (1.0f / wgen->inst->def->radius) * init->scale;
        pose_to_mtx34_scaled(&wgen->inst->local, &wgen->body.frame, wgen->scale);
        obj->frame = &wgen->body.frame;
        obj->inst = wgen->inst;
        wgen->objNode = actor_list_add(g_ObjListIds[14], obj);
        wgen->groupNode = actor_list_add(g_ObjListIds[6], obj);
        wgen->radius = wgen->inst->def->sphereScale * wgen->scale;
        actor_ai_create(&wgen->ai, 0, obj, &Devastator_OnTurretAiReset, init);
        wgen->hull = init->owner;
        hull = Obj_GetFrame(init->owner);
        pose_to_mtx34_scaled(&hullM, &hull->frame, 1.0f);
        hullM.t.x = hullM.t.y = hullM.t.z = 0.0f;
        hal_MtxInverse(&inv, &hullM);
        d.x = wgen->body.frame.pos.x - hull->frame.pos.x;
        d.y = wgen->body.frame.pos.y - hull->frame.pos.y;
        d.z = wgen->body.frame.pos.z - hull->frame.pos.z;
        hal_MtxTransformPoint(&inv, &d, &rel.frame.pos);
        hal_MtxTransformPoint(&inv, &wgen->body.frame.fwd, &rel.frame.fwd);
        hal_MtxTransformPoint(&inv, &wgen->body.frame.up, &rel.frame.up);
        pose_to_mtx34_scaled(&wgen->onHull, &rel.frame, 1.0f);
        wgen->soundOn = 1;
        sndAddEmitterEx(wgen->sound, &wgen->body.frame.pos, &wgen->body.vel, 18.0f, 0.6f, 7, 0x65, 1, 0x7D, 0x50);
        return 1;
    }
    case MSG_DESTROY:
        if (wgen->soundOn == 1) {
            _sndRemoveEmitter(wgen->sound);
        }
        actor_ai_destroy(&wgen->ai);
        hob_inst_destroy(wgen->inst);
        return 1;
    case MSG_UPDATE: {
        ObjBody *hull = Obj_GetFrame(wgen->hull);
        Mat34 hullM, world;

        pose_to_mtx34_scaled(&hullM, &hull->frame, 1.0f);
        hal_MtxMul(&hullM, &wgen->onHull, &world);
        matrix_scatter_copy_orthonormalize(&wgen->body.frame, &world);
        wgen->body.vel = hull->vel;
        switch (wgen->destroyed) {
        case DEVSUB_DYING: {
            s32 i;
            s32 pieces = (s16)(Rand_Next() % 3) + 7;

            for (i = 0; i < pieces; i++) {
                Vec3 p, v;
                f32 spin, life, scale;

                random_cone_dir(&p, &v, wgen->radius / 3.0f, 0x3C, 0, 0);
                p.x += wgen->body.frame.pos.x;
                p.y += wgen->body.frame.pos.y;
                p.z += wgen->body.frame.pos.z;
                vec3_scale_random_range(&v, 1.5f, 3.0f);
                spin = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f)) + 1.5);
                scale = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + 0.20000000298023224);
                Sfx_SpawnDebris(&p, &v, spin, life, scale);
                Sfx_SpawnSmokePuff(&p, 0.1f, 2.0f);
            }
            shockwave_spawn(2, &wgen->body.frame.pos, NULL, NULL, wgen->scale * 25.0f, wgen->scale * 30.0f, 1.0f, 1.0f);
            shockwave_spawn(3, &wgen->body.frame.pos, NULL, NULL, wgen->scale * 22.0f, wgen->scale * 34.0f, 1.0f, 0.8f);
            ion_spark_spawn(&wgen->body.frame.pos, wgen->radius * 4.0f);
            sndAddEmitter(NULL, &wgen->body.frame.pos, &wgen->body.vel, 24.0f, 0.7f, 0, 0x21, 0x7F, 0x50);
            actor_destroy(obj->id);
            return 1;
        }
        case DEVSUB_ACTIVE:
        default:
            actor_ai_despawn_if_flagged(wgen->ai);
            return 1;
        }
    }
    case MSG_DRAW: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;

        pose_to_mtx34_scaled(&wgen->inst->local, &wgen->body.frame, wgen->scale);
        Model_Draw(args->view, wgen->inst, &wgen->body.frame, wgen->radius);
        if (wgen->soundOn != 0) {
            sndUpdateEmitter(wgen->sound, &wgen->body.frame.pos, &wgen->body.vel, 0x7D);
            return 1;
        }
        break;
    }
    case MSG_HIT: {
        ObjHitMsg *hit = (ObjHitMsg *)data;
        if (hit->type != 7 || ai_get_hp(wgen->ai) >= 0) {
            weapon_hit_fx_spawn(hit);
            sndAddEmitter(NULL, &wgen->body.frame.pos, &wgen->body.vel, 20.0f, 0.4f, 0, 0x29, 0x78, 0x3C);
            if (ai_sub_hp(wgen->ai, hit->damage) <= 0) {
                ChildGoneNote note;
                wgen->destroyed = 1;
                actor_list_remove(wgen->objNode, obj);
                actor_list_remove(wgen->groupNode, obj);
                actor_list_add(g_ObjListMisc[0], obj);
                actor_entry_mark_dead(obj);
                note.kind = 0xF;
                note.id = obj->id;
                note.what = 1;
                actor_send_msg(wgen->hull, 9, &note);
                if (wgen->soundOn == 1) {
                    _sndRemoveEmitter(wgen->sound);
                }
                wgen->soundOn = 0;
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
            return 1;
        }
        return 1;
    }
    case MSG_FORWARD_HIT:
        Ai_ForwardHit(obj, data);
        break;
    default:
        break;
    }
    return 1;
}

s32 Devastator_VortexHandler(DevVortexObj *obj, u16 msg, void *data) {
    extern u16 actor_list_add(u16, DevVortexObj *);
    extern ObjBody *Obj_GetFrame(u16);
    extern VortexModelInst *hob_inst_create(char *);
    extern void hob_inst_destroy(VortexModelInst *);
    extern void Model_Draw(HalView *, VortexModelInst *, ObjFrame *, f32);
    extern void hob_inst_get_hardpoint(VortexModelInst *, char *, s32, ObjFrame *, void *, s32);
    extern void pose_to_mtx34_vec_scale(void *, ObjFrame *, Vec3 *);
    extern void sndAddEmitter(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
    extern void sndAddEmitterEx(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
    extern void sndUpdateEmitter(void *, Vec3 *, Vec3 *, s32);

    DevVortexVars *vortex = obj->data;

    switch (msg) {
    case MSG_CREATE: {
        DevVortexInit *init = (DevVortexInit *)data;
        f32 modelScale;
        f32 dims[3];

        vortex = (DevVortexVars *)heap_alloc(0xA0, 0);
        obj->data = vortex;
        obj->flags |= 0x100;
        vortex->inst = hob_inst_create("vortex");
        Model_SetDrawFlags(vortex->inst, NULL, 0x10000, 0);
        vortex->body = init->body;
        vortex->body.vel.x = vortex->body.vel.y = vortex->body.vel.z = 0.0f;
        modelScale = vortex->inst->def->radius;
        vortex->modelScale = modelScale * init->scale[0];
        vortex->scale.x = modelScale * init->scale[0];
        vortex->scale.y = modelScale * init->scale[1];
        vortex->scale.z = modelScale * init->scale[2];
        pose_to_mtx34_vec_scale(&vortex->inst->local, &vortex->body.frame, &vortex->scale);
        obj->frame = &vortex->body.frame;
        obj->inst = vortex->inst;
        vortex->objNode = actor_list_add(g_ObjListIds[14], obj);
        vortex->groupNode = actor_list_add(g_ObjListIds[6], obj);
        vortex->radius = vortex->inst->def->sphereScale * modelScale * init->scale[1] * 100.0f;
        vortex->fading = 0;
        vortex->hull = init->owner;
        vortex->hullInst = init->ownerInst;
        vortex->locator = init->locator;
        vortex->soundOn = 1;
        vortex->spin = 0.0f;
        sndAddEmitterEx(vortex->sound, &vortex->body.frame.pos, &vortex->body.vel, 10.0f, 0.6f, 15, 0x65, 1, 0x78, 0x28);
        dims[0] = vortex->modelScale * 0.9f;
        dims[1] = vortex->modelScale * 0.6f;
        dims[2] = vortex->modelScale * 0.9f;
        vortex->spray = water_spray_spawn_at_actor(obj->id, dims);
        break;
    }
    case MSG_DESTROY:
        if (vortex->soundOn == 1) {
            _sndRemoveEmitter(vortex->sound);
        }
        hob_inst_destroy(vortex->inst);
        return 1;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        char name[3];
        Quat q;
        VortexModelInst *ownerInst;

        name[0] = '0';
        name[1] = vortex->locator + '1';
        name[2] = '\0';
        ownerInst = (g_InFrontend != 0) ? vortex->hullInst : Obj_Get(vortex->hull)->inst;
        hob_inst_get_hardpoint(ownerInst, name, 0, &vortex->body.frame, NULL, 0);
        vortex->body.frame.up.x = -vortex->body.frame.up.x;
        vortex->body.frame.up.y = -vortex->body.frame.up.y;
        vortex->body.frame.up.z = -vortex->body.frame.up.z;
        if (g_InFrontend == 0) {
            ObjBody *ownerFrame = Obj_GetFrame(vortex->hull);
            vortex->body.vel = ownerFrame->vel;
        } else {
            vortex->body.vel.x = 0.0f;
            vortex->body.vel.y = 0.0f;
            vortex->body.vel.z = 0.0f;
        }
        vortex->spin = float_fmod_wrap(vortex->spin + 2.0f, 360.0f);
        quat_from_unit_axis_angle(&q, &vortex->body.frame.up, vortex->spin);
        quat_rotate_vector(&q, &vortex->body.frame.fwd, &vortex->body.frame.fwd);
        if (vortex->fading == 0) {
            vortex->scale.y = (World_GetHeight(vortex->body.frame.pos.x, vortex->body.frame.pos.z, &g_HeightCache, NULL) - vortex->body.frame.pos.y + 0.7f) / vortex->modelScale;
            if (g_InFrontend != 0) {
                vortex->scale.y *= __sinf(g_MissionTime * 3.0f) * 0.3f + 2.5f;
            }
            if (vortex->scale.y <= 0.0f) {
                vortex->scale.y = 0.001f;
            }
        } else {
            if (vortex->spray != 0xFFFF) {
                actor_destroy(vortex->spray);
                vortex->spray = 0xFFFF;
            }
            vortex->scale.y -= dt * 3.0f;
            if (vortex->scale.y <= 0.0f) {
                if (g_InFrontend == 0) {
                    ChildGoneNote note;
                    note.kind = 0xF;
                    note.id = obj->id;
                    note.what = 2;
                    actor_send_msg(vortex->hull, 9, &note);
                }
                actor_destroy(obj->id);
                return 1;
            }
        }
        vortex->radius = vortex->inst->def->sphereScale * vortex->scale.y;
        break;
    }
    case MSG_DRAW: {
        VortexDrawMsgArgs *args = (VortexDrawMsgArgs *)data;

        pose_to_mtx34_vec_scale(&vortex->inst->local, &vortex->body.frame, &vortex->scale);
        if (g_InFrontend != 0) {
            if ((vortex->inst->node.drawNext = args->view->root) != NULL) {
                vortex->inst->node.drawNext->drawPrev = &vortex->inst->node;
            }
            vortex->inst->node.drawPrev = NULL;
            args->view->root = &vortex->inst->node;
        } else {
            Model_Draw(args->view, vortex->inst, &vortex->body.frame, 100.0f);
        }
        if (vortex->soundOn != 0) {
            sndUpdateEmitter(vortex->sound, &vortex->body.frame.pos, &vortex->body.vel, 0x78);
            return 1;
        }
        break;
    }
    case MSG_HIT: {
        VortexHitMsg *hit = (VortexHitMsg *)data;
        if (hit->pos != NULL) {
            explosion_spawn_tiny(hit->pos, 0.4f);
        }
        sndAddEmitter(NULL, &vortex->body.frame.pos, &vortex->body.vel, 20.0f, 0.4f, 0, 0x29, 0x78, 0x50);
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
            return 1;
        }
        return 1;
    }
    case MSG_NOTE:
        if (((ChildGoneNote *)data)->kind == 0x10) {
            vortex->fading = 1;
        }
        return 1;
    default:
        break;
    }
    return 1;
}

void Devastator_ResetLevel(void) {
    g_DevastatorLevelState = 0;
}

void Devastator_OnAiReset_A(ObjArg *arg0) {
    extern s32 Rand_Next(void);
    extern s32 Ai_InitHealth(s32, void *, DevActorResetInfo *);
    extern void Ai_SetMode(s32, s32);

    DevVarsReset *s0 = arg0->inst;
    DevActorResetInfo *s1;
    s32 v;

    s1 = s0->actor;
    s0->state = 0;
    v = Ai_InitHealth(s0->ai, s0->actor->healthRec, s0->actor);
    s0->sectionHealth3 = v;
    s0->sectionHealth2 = v;
    s0->sectionHealth1 = v;
    s0->sectionHealth0 = v;
    s0->sectionsGone = 0;
    s0->numGone = 0;
    s0->shielded = 1;
    s0->hoverPhase = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.064064f;
    s0->hoverRate = s1->hoverRate;
    s0->tilt = 0.0f;
    s0->tiltPhase = 0.0f;
    s0->tiltRate = 1.0f / s1->damageTiltTime;
    s0->tiltAngle = s1->tiltAngle;
    s0->firstGone = 0;
    s0->breaksUp = 0;
    s0->tiltBlend = 0.0f;
    s0->smokeTimerBits = 0;
    s0->pullCone = __cosf(((DevActorResetInfo *)((u32)(g_Difficulty * 4) + (u32)s1))->pullCone[0] * 0.017453292f);
    {
        DevActorResetInfo *p = (DevActorResetInfo *)((u32)(g_Difficulty * 4) + (u32)s1);
        s0->pullRange = p->pullRange[0];
        s0->pullForce = p->pullForce[0];
    }
    Ai_SetMode(s0->ai, s0->actor->side);
}

void Devastator_OnTurretAiReset(void *arg0, s32 arg1, s32 arg2) {
    extern s32 Ai_InitHealth();
    extern s32 Ai_SetMode();

    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (4)));
    (*(s8 *)((s8 *)((*(s32 **)((s8 *)(temp_s0) + (0x34)))) + (0x1A7))) = 1;
    Ai_InitHealth((*(s32 **)((s8 *)(temp_s0) + (0x34))), arg2 + 0x34, 0);
    Ai_SetMode((*(s32 **)((s8 *)(temp_s0) + (0x34))), 1);
    (*(s16 *)((s8 *)(temp_s0) + (0x7C))) = 0;
}
