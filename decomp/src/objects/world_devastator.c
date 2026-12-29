/* Merged Pure-C TU: main/text2/objects/world_devastator (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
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
    F5_PTR_CELL(ModelDef) def;
    u8 pad4[0x24];
    Mat34 local;
} ModelInst;
typedef struct {
    u8 pad0[0x112];
    u8 moveMode;
    u8 pad113[0x94];
    s8 healthIsValue;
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
    f32 pathStart;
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
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(DevActor) actor;
    F5_PTR_CELL(AiSys) ai;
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
    F5_PTR_CELL(void) pad0;
    F5_PTR_CELL(DevVars) data;
    F5_PTR_CELL(ObjFrame) frame;
    F5_PTR_CELL(ModelInst) inst;
    u32 pad10;
    u16 flags;
    u16 id;
} GameObj;
typedef struct {
    F5_PTR_CELL(void) view;
} DrawMsg;
typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(u8) partName;
} WorldHit;
typedef struct {
    u16 sourceId;
    u16 pad2;
    u16 pad4;
    u16 damage;
    F5_PTR_CELL(WorldHit) pos;
} HitMsg;
typedef struct {
    u16 id;
    s16 what;
    f32 param;
    u8 counter;
    u8 flag;
    u8 flagValue;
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
    F5_PTR_CELL(void) names[3];
    f32 params[11];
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
    F5_PTR_CELL(DevTurretActor) actor;
    ObjBody body;
    f32 scale;
    u16 owner;
    s16 kind;
} DevTurretInit;
typedef struct {
    ObjBody body;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(DevTurretActor) actor;
    F5_PTR_CELL(void) ai;
    F5_PTR_CELL(ModelNode) node[3];
    F5_PTR_CELL(NodeInfo) nodeInfo[3];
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
    F5_PTR_CELL(void) pad0;
    F5_PTR_CELL(WdevGunVars) data;
    F5_PTR_CELL(ObjFrame) frame;
    F5_PTR_CELL(ModelInst) inst;
    u32 pad10;
    u16 flags;
    u16 id;
} DevTurretObj;
typedef struct {
    u16 sourceId;
    u16 pad2;
    u16 pad4;
    u16 damage;
    F5_PTR_CELL(void) pos;
} TurretHitMsg;
typedef struct {
    ObjBody body;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(AiSys) ai;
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
    u8 healthCfg[0x10];
    u16 owner;
} ShieldGenInit;
typedef struct {
    u32 handler;
    F5_PTR_CELL(ShieldGenVars) data;
    F5_PTR_CELL(ObjFrame) frame;
    F5_PTR_CELL(ModelInst) inst;
    u8 pad10[6];
    u16 id;
} DevShieldGenObj;
typedef struct {
    F5_PTR_CELL(void) view;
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
    F5_PTR_CELL(HalDrawNode) drawNext;
    F5_PTR_CELL(HalDrawNode) drawPrev;
};
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    u8 pad04[0x08];
    HalDrawNode node;
    u8 pad14[0x14];
    u32 local;
} VortexModelInst;
typedef struct {
    ObjBody body;
    F5_PTR_CELL(VortexModelInst) inst;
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
    F5_PTR_CELL(VortexModelInst) hullInst;
} DevVortexVars;
typedef struct {
    ObjBody body;
    f32 scale[3];
    u16 owner;
    u16 locator;
    F5_PTR_CELL(VortexModelInst) ownerInst;
} DevVortexInit;
typedef struct {
    u32 handler;
    F5_PTR_CELL(DevVortexVars) data;
    F5_PTR_CELL(ObjFrame) frame;
    F5_PTR_CELL(VortexModelInst) inst;
    u32 pad10;
    u16 flags;
    u16 id;
} DevVortexObj;
typedef struct {
    F5_PTR_CELL(HalDrawNode) root;
} HalView;
typedef struct {
    F5_PTR_CELL(HalView) view;
} VortexDrawMsgArgs;
typedef struct {
    u16 sourceId;
    u16 pad02;
    u16 type;
    u16 pad06;
    F5_PTR_CELL(Vec3) pos;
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
    F5_PTR_CELL(DevActorResetInfo) actor;
    F5_PTR_CELL(void) ai;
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
    u32 handler;
    F5_PTR_CELL(DevVarsReset) inst;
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
extern s32 actor_send_msg(u16, u32, void *);
extern void actor_destroy(u16);
extern void *Actor_Find(u8 *);
extern s32 level_obj_in_despawn_range(Vec3 *);
extern u16 TexAnim_Add(const char *, u8, u8, f32, u16);
extern void pose_set_euler(ObjFrame *, f32, f32, f32);
extern void Shockwave_Spawn(Vec3 *);
extern void ion_flash_spawn(Vec3 *, f32, f32, void *);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void coll_model_world_center_get(ModelInst *, Vec3 *);
extern Vec3 *Player_GetFrame(s32);
extern s32 Sfx_AttachCraftGlows(void *, void *);
extern void model_flares_submit(void *, ModelInst *, void *);
extern void Sfx_FreeGlows(void *, ModelInst *);
extern void Sfx_AnimateGlows(void *, ModelInst *, f32);
extern void fx_predict_position(void *, void *, void *, f32);
extern void SfxObj_GetWorldMatrix(void *, Mat34 *);
extern void SfxObj_InitDetachParams(f32 *);
extern u16 SfxObj_Detach(f32 *, GameObj *, u8 *);
extern void Devastator_ShieldGenHandler(DevVars *);
extern void Devastator_SplitDebris(void *, void *);
extern void Devastator_UpdateState(DevVars *, f32);
extern void Devastator_UpdateDebrisFall(DevVars *, f32);
extern void Devastator_UpdateTilt(DevVars *, f32);
extern void actor_delayed_fx_handler(DevVars *);
extern s32 _sndRemoveEmitter(void *);
extern s32 L3d_CheckZone(void *, f32, void *);
extern void Craft_SetKnockback(s32, Vec3 *);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern void Ai_CountMode1(GameObj *);
extern s32 ai_path_attach_ex(AiSys *, void *, f32, f32, f32, f32, f32);
extern f32 ai_path_set_hover_height(void *, f32);
extern void AiMove_Update(AiSys *, f32);
extern s32 ai_path_set_trail_params(void *, f32, u8, u8, u8, s32);
extern void ai_path_update_flags(AiSys *, s32, s32);
extern void hal_MtxIdentity(Mat34 *);
extern void matrix_scale_mul(Mat34 *, f32, f32, f32);
extern void sincos_rotate_buffer_apply(Mat34 *, f32);
extern void quat_to_matrix_convert_b(Mat34 *, f32 *);
extern void explosion_spawn(Vec3 *);
extern void Devastator_OnAiReset_B(void *);
extern void Devastator_UpdateMove(WdevGunVars *, f32);
extern s32 ai_acquire_target(void *, s32, s32, f32);
extern u8 ai_has_valid_target(void *);
extern u8 ai_is_target_in_alt_cone(void *);
extern void ai_clear_target(void *);
extern void ai_update_weapon(void *, f32, f32, s32);
extern u16 Sfx_SpawnSmokePuff(void *, f32, f32);
extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
extern f32 float_fmod_wrap(f32, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
extern DevVortexObj *Obj_Get(u16);
extern void Model_SetDrawFlags(VortexModelInst *, void *, u32, s32);
extern void explosion_spawn_tiny(Vec3 *, f32);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern u16 water_spray_spawn_at_actor(u16, f32 *);
extern f32 __cosf(f32);
extern s32 Ai_ForwardHit(void *, void *);
extern s32 Ai_InitHealth(void *, void *, void *);
extern void Ai_SetMode(void *, s32);
extern s32 Model_Draw(void *, void *, ObjFrame *, f32);
extern void *Obj_GetFrame(u16);
extern s16 Rand_Next(void);
extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern void actor_ai_despawn_if_flagged(void *);
extern s32 actor_ai_destroy(void *);
extern void actor_entry_mark_dead(void *);
extern u16 actor_list_add(u16, void *);
extern void actor_list_remove(u16, void *);
extern s32 ai_get_hp(void *);
extern s32 ai_sub_hp(void *, s32);
extern void hal_MtxInverse(Mat34 *, Mat34 *);
extern void hal_MtxMul(Mat34 *, Mat34 *, Mat34 *);
extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
extern void *hob_inst_create(const void *);
extern void hob_inst_destroy(void *);
extern void *hob_inst_find_node_by_name(ModelInst *, void *, void *);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern void ion_spark_spawn(Vec3 *, f32);
extern void matrix_scatter_copy_orthonormalize(ObjFrame *, Mat34 *);
extern void pose_to_mtx34_scaled(Mat34 *, ObjFrame *, f32);
extern void pose_to_mtx34_vec_scale(void *, ObjFrame *, Vec3 *);
extern void random_cone_dir(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void shockwave_spawn(s32, Vec3 *, void *, void *, f32, f32, f32, f32);
extern void sndAddEmitter(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern void sndAddEmitterEx(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern void vec3_scale_random_range(Vec3 *, f32, f32);
extern void weapon_hit_fx_spawn(void *);
void Devastator_OnAiReset_A(ObjArg *objArg);
void Devastator_OnTurretAiReset(DevShieldGenObj *obj, s32 unused, ShieldGenInit *init);

static __inline__ void Devastator_UpdateSpin(DevVars *wdev, f32 dt) {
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
    in.y = __sinf(wdev->spinPhase * 3.1415927f) * F5_PTR_GET(wdev->actor, DevActor)->spinAmp * 0.25f;
    hal_MtxTransformPoint(&m, &in, &out);
    wdev->body.frame.pos.x += out.x;
    wdev->body.frame.pos.y += out.y;
    wdev->body.frame.pos.z += out.z;
}

static __inline__ void Devastator_UpdateVacuumPull(DevVars *wdev) {
    ObjBody vent;
    Vec3 diff;
    Vec3 *playerPos;
    f32 dist;
    hob_inst_get_hardpoint(F5_PTR_GET(wdev->inst, ModelInst), k_str_vacu0, 0, &vent.frame, 0, 0);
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
    Vec3 scale;
    Devastator_UpdateTilt(wdev, dt);
    scale.x = scale.z = wdev->scale;
    scale.y = wdev->scaleY;
    pose_to_mtx34_vec_scale(&F5_PTR_GET(wdev->inst, ModelInst)->local, &wdev->body.frame, &scale);
}

s32 actor_comm_tower_handler(GameObj *obj, u16 msg, void *data) {
    DevVars *wdev = F5_PTR_GET(obj->data, DevVars);
    switch (msg) {
    case MSG_CREATE: {
        DevActor *a = (DevActor *)data;
        f32 inv;
        u8 *pathName;
        wdev = (DevVars *)heap_alloc(sizeof(DevVars), 0);
        F5_PTR_SET(obj->data, DevVars, wdev);
        obj->flags |= 0x100;
        F5_PTR_SET(wdev->actor, DevActor, a);
        F5_PTR_SET(wdev->inst, ModelInst, hob_inst_create("wrld_dvstr"));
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
        inv = 1.0f / F5_PTR_GET(F5_PTR_GET(wdev->inst, ModelInst)->def, ModelDef)->radius;
        wdev->scale = inv * a->scale.x;
        hal_MtxSetScale(&F5_PTR_GET(wdev->inst, ModelInst)->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        sincos_rotate_buffer_scaled(&F5_PTR_GET(wdev->inst, ModelInst)->local, a->euler.x);
        rot_matrix_angle_neg_call(&F5_PTR_GET(wdev->inst, ModelInst)->local, a->euler.y);
        rot_matrix_angle_fill(&F5_PTR_GET(wdev->inst, ModelInst)->local, a->euler.z);
        vec3_add_inplace(&F5_PTR_GET(wdev->inst, ModelInst)->local, wdev->body.frame.pos.x, wdev->body.frame.pos.y, wdev->body.frame.pos.z);
        F5_PTR_SET(obj->frame, ObjFrame, &wdev->body.frame);
        F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(wdev->inst, ModelInst));
        wdev->objNode = actor_list_add(g_ObjListIds[14], obj);
        wdev->sideNode = actor_list_add(g_ObjListIds[(a->side == 1) ? 25 : 24], obj);
        wdev->groupNode = actor_list_add(g_ObjListIds[5], obj);
        if (a->inRadarList != 0) {
            wdev->radarNode = actor_list_add(g_ObjListIds[(a->side == 1) ? 13 : 12], obj);
        } else {
            wdev->radarNode = 0xFFFF;
        }
        wdev->radius = F5_PTR_GET(F5_PTR_GET(wdev->inst, ModelInst)->def, ModelDef)->sphereScale * wdev->scale;
        wdev->farTicks = 0;
        actor_ai_create(&wdev->ai, 0, obj, Devastator_OnAiReset_A, 0);
        Devastator_ShieldGenHandler(wdev);
        Devastator_SplitDebris(wdev, 0);
        pathName = F5_PTR(u8, a->pathName + F5_PTR_ADDR(a));
        if (*pathName != '-') {
            void *spline = Actor_Find(pathName);
            ai_path_attach_ex(F5_PTR_GET(wdev->ai, AiSys), spline, F5_PTR_GET(wdev->actor, DevActor)->moveSpeed, F5_PTR_GET(wdev->actor, DevActor)->pathStart, F5_PTR_GET(wdev->actor, DevActor)->pathLiftDist, F5_PTR_GET(wdev->actor, DevActor)->pathLiftRoll, 0.0f);
            ai_path_set_hover_height(F5_PTR_GET(wdev->ai, AiSys), F5_PTR_GET(wdev->actor, DevActor)->path_a0);
            ai_path_update_flags(F5_PTR_GET(wdev->ai, AiSys), 4, 0);
        }
        wdev->engineSoundOn = 1;
        sndAddEmitterEx(&wdev->engineSound, &wdev->body.frame.pos, &wdev->body.vel, 34.0f, 0.8f, 7, 0x37, 1, 0x7F, 0x50);
        wdev->vacuumSoundOn = 1;
        sndAddEmitterEx(&wdev->vacuumSound, &wdev->body.frame.pos, &wdev->body.vel, 14.0f, 0.6f, 7, 0x13, 1, 0x78, 0x28);
        Sfx_AttachCraftGlows(&wdev->glowsType, F5_PTR_GET(wdev->inst, ModelInst));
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
        Ai_OnDestroyed(F5_PTR_GET(wdev->ai, AiSys), ai_get_hp(F5_PTR_GET(wdev->ai, AiSys)) <= 0, F5_PTR_GET(wdev->actor, DevActor), 0, &F5_PTR_GET(wdev->actor, DevActor)->evt0);
        actor_ai_destroy(&wdev->ai);
        Sfx_FreeGlows(&wdev->glowsType, F5_PTR_GET(wdev->inst, ModelInst));
        hob_inst_destroy(F5_PTR_GET(wdev->inst, ModelInst));
        break;
    }
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        switch (wdev->state) {
        case DEV_NEW:
            wdev->state = 1;
        case DEV_FLYING:
            L3d_CheckZone(&wdev->body, dt, F5_PTR_GET(wdev->actor, DevActor)->zones);
            AiMove_Update(F5_PTR_GET(wdev->ai, AiSys), dt);
            if (F5_PTR_GET(wdev->ai, AiSys)->moveMode == 0) {
                pose_set_euler(&wdev->body.frame, F5_PTR_GET(wdev->actor, DevActor)->euler.x, F5_PTR_GET(wdev->actor, DevActor)->euler.y, F5_PTR_GET(wdev->actor, DevActor)->euler.z);
            }
            wdev->flown = wdev->body;
            Devastator_UpdateState(wdev, dt);
            Devastator_UpdateSpin(wdev, dt);
            pose_to_mtx34_scaled(&F5_PTR_GET(wdev->inst, ModelInst)->local, &wdev->body.frame, wdev->scale);
            actor_delayed_fx_handler(wdev);
            Devastator_UpdateVacuumPull(wdev);
            if (wdev->breaksUp != 0) {
                Devastator_SendFadeNote(obj, wdev);
                wdev->state = 2;
                if (wdev->vacuumSoundOn == 1) {
                    wdev->vacuumSoundOn = 0;
                    _sndRemoveEmitter(&wdev->vacuumSound);
                }
                Actor_ApplyFlags(F5_PTR_GET(wdev->actor, DevActor)->evt2, F5_PTR_GET(wdev->actor, DevActor)->evt3, F5_PTR_GET(wdev->actor, DevActor)->evt0, F5_PTR_GET(wdev->actor, DevActor)->evt1, F5_PTR_GET(wdev->actor, DevActor)->evt4, F5_PTR_GET(wdev->actor, DevActor)->evt5);
                actor_list_remove(wdev->sideNode, obj);
                wdev->sideNode = 0xFFFF;
                actor_entry_mark_dead(obj);
                Ai_CountMode1(obj);
            }
            break;
        case DEV_FALLING:
            L3d_CheckZone(&wdev->body, dt, F5_PTR_GET(wdev->actor, DevActor)->zones);
            Devastator_UpdateDebrisFall(wdev, dt);
            Devastator_UpdateState(wdev, dt);
            pose_to_mtx34_scaled(&F5_PTR_GET(wdev->inst, ModelInst)->local, &wdev->body.frame, wdev->scale);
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
        if (F5_PTR_GET(wdev->actor, DevActor)->removeWhenFar == 0 || level_obj_in_despawn_range(&wdev->body.frame.pos) != 0) {
            wdev->farTicks = 0;
        } else {
            wdev->farTicks++;
            if (wdev->farTicks > 0x14) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        if (wdev->glowsType != 0xFF) {
            Sfx_AnimateGlows(&wdev->glowsType, F5_PTR_GET(wdev->inst, ModelInst), *(f32 *)data);
        }
        actor_ai_despawn_if_flagged(F5_PTR_GET(wdev->ai, AiSys));
        break;
    }
    case MSG_DRAW: {
        DrawMsg *args = (DrawMsg *)data;
        ObjBody vent;
        Vec3 center;
        s32 i;
        if (Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(wdev->inst, ModelInst), &wdev->body.frame, wdev->radius) != 0 && wdev->glowsType != 0xFF) {
            model_flares_submit(&wdev->glowsType, F5_PTR_GET(wdev->inst, ModelInst), data);
        }
        if (wdev->engineSoundOn != 0) {
            coll_model_world_center_get(F5_PTR_GET(wdev->inst, ModelInst), &center);
            sndUpdateEmitter(&wdev->engineSound, &center, &wdev->body.vel, 0x7F);
        }
        if (wdev->vacuumSoundOn != 0) {
            hob_inst_get_hardpoint(F5_PTR_GET(wdev->inst, ModelInst), k_str_vacu0, 0, &vent.frame, 0, 0);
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
        if (F5_PTR_GET(hit->pos, WorldHit) != NULL) {
            if (wdev->shielded == 0) {
                weapon_hit_fx_spawn(hit);
                sndAddEmitter(NULL, &wdev->body.frame.pos, &wdev->body.vel, 24.0f, 0.7f, 0, 0x29, 0x7F, 0x50);
            } else {
                Vec3 point;
                fx_predict_position(F5_PTR_GET(hit->pos, WorldHit), 0, &point, 0.2f);
                ion_flash_spawn(&point, 0.2f, 0.8f, NULL);
                sndAddEmitter(NULL, &wdev->body.frame.pos, &wdev->body.vel, 24.0f, 0.3f, 0, 0x34, 0x7F, 0x46);
            }
            if (wdev->state < 3) {
                u8 *name = F5_PTR_GET(F5_PTR_GET(hit->pos, WorldHit)->partName, u8);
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
                                SfxObj_GetWorldMatrix(hob_inst_find_node_by_name(F5_PTR_GET(wdev->inst, ModelInst), name, 0), &world);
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
            ai_path_set_trail_params(F5_PTR_GET(wdev->ai, AiSys), wn->waitTime, wn->flag, wn->flagValue, wn->counter, wn->count);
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
                Actor_ApplyFlags(F5_PTR_GET(wdev->actor, DevActor)->genEvt2, F5_PTR_GET(wdev->actor, DevActor)->genEvt3, F5_PTR_GET(wdev->actor, DevActor)->genEvt0, F5_PTR_GET(wdev->actor, DevActor)->genEvt1, F5_PTR_GET(wdev->actor, DevActor)->genEvt4, F5_PTR_GET(wdev->actor, DevActor)->genEvt5);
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
    s32 res = 0;
    if (ai_has_valid_target(F5_PTR_GET(wgun->ai, void)) == 1) {
        ObjBody saved = wgun->body;
        Mat34 rot;
        sincos_rotate_buffer_apply(&rot, wgun->pitch);
        rot_matrix_angle_neg_call(&rot, wgun->yaw);
        hal_MtxTransformPoint(&rot, &saved.frame.fwd, &wgun->body.frame.fwd);
        hal_MtxTransformPoint(&rot, &saved.frame.up, &wgun->body.frame.up);
        if (ai_is_target_in_alt_cone(F5_PTR_GET(wgun->ai, void)) == 1) {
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
    WdevGunVars *wgun = F5_PTR_GET(obj->data, WdevGunVars);
    switch (msg) {
    case MSG_CREATE: {
        DevTurretInit *init = (DevTurretInit *)data;
        void *modelName = NULL;
        ObjBody *hull;
        Mat34 hullM;
        Mat34 inv2;
        Vec3 d;
        ObjBody rel;
        F5_PTR_SET(wgun->actor, DevTurretActor, F5_PTR_GET(init->actor, DevTurretActor));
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
        F5_PTR_SET(wgun->inst, ModelInst, hob_inst_create(modelName));
        wgun->kind = init->kind;
        wgun->body = init->body;
        wgun->body.vel.x = wgun->body.vel.y = wgun->body.vel.z = 0.0f;
        wgun->scale = (1.0f / F5_PTR_GET(F5_PTR_GET(wgun->inst, ModelInst)->def, ModelDef)->radius) * init->scale;
        pose_to_mtx34_scaled(&F5_PTR_GET(wgun->inst, ModelInst)->local, &wgun->body.frame, wgun->scale);
        F5_PTR_SET(obj->frame, ObjFrame, &wgun->body.frame);
        F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(wgun->inst, ModelInst));
        wgun->objNode = actor_list_add(g_ObjListIds[14], obj);
        wgun->groupNode = actor_list_add(g_ObjListIds[6], obj);
        F5_PTR_SET(wgun->node[0], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(wgun->inst, ModelInst), F5_PTR_GET(g_DevKinds[wgun->kind].names[0], void), &wgun->nodeInfo[0]));
        F5_PTR_SET(wgun->node[1], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(wgun->inst, ModelInst), F5_PTR_GET(g_DevKinds[wgun->kind].names[1], void), &wgun->nodeInfo[1]));
        F5_PTR_SET(wgun->node[2], ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(wgun->inst, ModelInst), F5_PTR_GET(g_DevKinds[wgun->kind].names[2], void), &wgun->nodeInfo[2]));
        wgun->yaw = 0.0f;
        wgun->pitch = 0.0f;
        wgun->radius = F5_PTR_GET(F5_PTR_GET(wgun->inst, ModelInst)->def, ModelDef)->sphereScale * wgun->scale;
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
        hob_inst_destroy(F5_PTR_GET(wgun->inst, ModelInst));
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
            ai_acquire_target(F5_PTR_GET(wgun->ai, void), F5_PTR_GET(wgun->actor, DevTurretActor)->targetMode1, F5_PTR_GET(wgun->actor, DevTurretActor)->targetMode2, dt);
            Devastator_UpdateMove(wgun, dt);
            if (Devastator_UpdateFollowLeader(wgun) == 1) {
                ai_update_weapon(F5_PTR_GET(wgun->ai, void), dt, 0.0f, 0);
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
        actor_ai_despawn_if_flagged(F5_PTR_GET(wgun->ai, void));
        break;
    }
    case MSG_DRAW: {
        DrawMsg *args = (DrawMsg *)data;
        Mat34 *m;
        NodeInfo *info;
        pose_to_mtx34_scaled(&F5_PTR_GET(wgun->inst, ModelInst)->local, &wgun->body.frame, wgun->scale);
        switch (wgun->kind) {
        default:
            m = &F5_PTR_GET(wgun->node[0], ModelNode)->local;
            info = F5_PTR_GET(wgun->nodeInfo[0], NodeInfo);
            Obj_NodeMatrixBegin(m, info);
            rot_matrix_angle_neg_call(m, wgun->yaw);
            Obj_NodeMatrixEnd(m, info);
            m = &F5_PTR_GET(wgun->node[1], ModelNode)->local;
            info = F5_PTR_GET(wgun->nodeInfo[1], NodeInfo);
            Obj_NodeMatrixBegin(m, info);
            sincos_rotate_buffer_scaled(m, wgun->pitch);
            Obj_NodeMatrixEnd(m, info);
            m = &F5_PTR_GET(wgun->node[2], ModelNode)->local;
            info = F5_PTR_GET(wgun->nodeInfo[2], NodeInfo);
            Obj_NodeMatrixBegin(m, info);
            vec3_add_inplace(m, 0.0f, 0.0f, wgun->recoil * g_DevKinds[wgun->kind].recoilDist);
            Obj_NodeMatrixEnd(m, info);
            break;
        case DEVTURRET_BTM:
            m = &F5_PTR_GET(wgun->node[0], ModelNode)->local;
            info = F5_PTR_GET(wgun->nodeInfo[0], NodeInfo);
            Obj_NodeMatrixBegin(m, info);
            rot_matrix_angle_neg_call(m, wgun->yaw);
            Obj_NodeMatrixEnd(m, info);
            m = &F5_PTR_GET(wgun->node[1], ModelNode)->local;
            info = F5_PTR_GET(wgun->nodeInfo[1], NodeInfo);
            Obj_NodeMatrixBegin(m, info);
            sincos_rotate_buffer_scaled(m, wgun->pitch);
            Obj_NodeMatrixEnd(m, info);
            m = &F5_PTR_GET(wgun->node[2], ModelNode)->local;
            info = F5_PTR_GET(wgun->nodeInfo[2], NodeInfo);
            Obj_NodeMatrixBegin(m, info);
            sincos_rotate_buffer_scaled(m, wgun->pitch);
            Obj_NodeMatrixEnd(m, info);
            break;
        case DEVTURRET_SDH:
            m = &F5_PTR_GET(wgun->node[1], ModelNode)->local;
            info = F5_PTR_GET(wgun->nodeInfo[1], NodeInfo);
            Obj_NodeMatrixBegin(m, info);
            sincos_rotate_buffer_scaled(m, wgun->pitch);
            rot_matrix_angle_neg_call(m, wgun->yaw);
            Obj_NodeMatrixEnd(m, info);
            m = &F5_PTR_GET(wgun->node[2], ModelNode)->local;
            info = F5_PTR_GET(wgun->nodeInfo[2], NodeInfo);
            Obj_NodeMatrixBegin(m, info);
            vec3_add_inplace(m, 0.0f, 0.0f, wgun->recoil * g_DevKinds[wgun->kind].recoilDist);
            Obj_NodeMatrixEnd(m, info);
            break;
        }
        Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(wgun->inst, ModelInst), &wgun->body.frame, wgun->radius);
        break;
    }
    case MSG_HIT: {
        TurretHitMsg *hit = (TurretHitMsg *)data;
        if (ai_get_hp(F5_PTR_GET(wgun->ai, void)) > 0) {
            weapon_hit_fx_spawn(hit);
            sndAddEmitter(NULL, &wgun->body.frame.pos, &wgun->body.vel, 24.0f, 0.4f, 0, 0x29, 0x7E, 0x3C);
            if (ai_sub_hp(F5_PTR_GET(wgun->ai, void), hit->damage) <= 0) {
                ActorNote note;
                wgun->dying = 1;
                wgun->explosionsLeft = 3;
                wgun->explosionTimer = 0.0f;
                actor_list_remove(wgun->objNode, obj);
                actor_list_remove(wgun->groupNode, obj);
                actor_list_add(g_ObjListIds[10], obj);
                Actor_ApplyFlags(F5_PTR_GET(wgun->actor, DevTurretActor)->evt2, F5_PTR_GET(wgun->actor, DevTurretActor)->evt3, F5_PTR_GET(wgun->actor, DevTurretActor)->evt0, F5_PTR_GET(wgun->actor, DevTurretActor)->evt1, F5_PTR_GET(wgun->actor, DevTurretActor)->evt4, F5_PTR_GET(wgun->actor, DevTurretActor)->evt5);
                ai_clear_target(F5_PTR_GET(wgun->ai, void));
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
    ShieldGenVars *wgen = F5_PTR_GET(obj->data, ShieldGenVars);

    switch (msg) {
    case MSG_CREATE: {
        ShieldGenInit *init = (ShieldGenInit *)data;
        ObjBody *hull;
        Mat34 hullM, inv;
        Vec3 d;
        ObjBody rel;

        F5_PTR_SET(wgen->inst, ModelInst, hob_inst_create("shldgen"));
        wgen->body = init->body;
        wgen->body.vel.x = wgen->body.vel.y = wgen->body.vel.z = 0.0f;
        wgen->scale = (1.0f / F5_PTR_GET(F5_PTR_GET(wgen->inst, ModelInst)->def, ModelDef)->radius) * init->scale;
        pose_to_mtx34_scaled(&F5_PTR_GET(wgen->inst, ModelInst)->local, &wgen->body.frame, wgen->scale);
        F5_PTR_SET(obj->frame, ObjFrame, &wgen->body.frame);
        F5_PTR_SET(obj->inst, ModelInst, F5_PTR_GET(wgen->inst, ModelInst));
        wgen->objNode = actor_list_add(g_ObjListIds[14], obj);
        wgen->groupNode = actor_list_add(g_ObjListIds[6], obj);
        wgen->radius = F5_PTR_GET(F5_PTR_GET(wgen->inst, ModelInst)->def, ModelDef)->sphereScale * wgen->scale;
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
        hob_inst_destroy(F5_PTR_GET(wgen->inst, ModelInst));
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
            actor_ai_despawn_if_flagged(F5_PTR_GET(wgen->ai, void));
            return 1;
        }
    }
    case MSG_DRAW: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;

        pose_to_mtx34_scaled(&F5_PTR_GET(wgen->inst, ModelInst)->local, &wgen->body.frame, wgen->scale);
        Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(wgen->inst, ModelInst), &wgen->body.frame, wgen->radius);
        if (wgen->soundOn != 0) {
            sndUpdateEmitter(wgen->sound, &wgen->body.frame.pos, &wgen->body.vel, 0x7D);
            return 1;
        }
        break;
    }
    case MSG_HIT: {
        ObjHitMsg *hit = (ObjHitMsg *)data;
        if (hit->type != 7 || ai_get_hp(F5_PTR_GET(wgen->ai, void)) >= 0) {
            weapon_hit_fx_spawn(hit);
            sndAddEmitter(NULL, &wgen->body.frame.pos, &wgen->body.vel, 20.0f, 0.4f, 0, 0x29, 0x78, 0x3C);
            if (ai_sub_hp(F5_PTR_GET(wgen->ai, void), hit->damage) <= 0) {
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
    DevVortexVars *vortex = F5_PTR_GET(obj->data, DevVortexVars);

    switch (msg) {
    case MSG_CREATE: {
        DevVortexInit *init = (DevVortexInit *)data;
        f32 modelScale;
        f32 dims[3];

        vortex = (DevVortexVars *)heap_alloc(0xA0, 0);
        F5_PTR_SET(obj->data, DevVortexVars, vortex);
        obj->flags |= 0x100;
        F5_PTR_SET(vortex->inst, VortexModelInst, hob_inst_create("vortex"));
        Model_SetDrawFlags(F5_PTR_GET(vortex->inst, VortexModelInst), NULL, 0x10000, 0);
        vortex->body = init->body;
        vortex->body.vel.x = vortex->body.vel.y = vortex->body.vel.z = 0.0f;
        modelScale = F5_PTR_GET(F5_PTR_GET(vortex->inst, VortexModelInst)->def, ModelDef)->radius;
        vortex->modelScale = modelScale * init->scale[0];
        vortex->scale.x = modelScale * init->scale[0];
        vortex->scale.y = modelScale * init->scale[1];
        vortex->scale.z = modelScale * init->scale[2];
        pose_to_mtx34_vec_scale(&F5_PTR_GET(vortex->inst, VortexModelInst)->local, &vortex->body.frame, &vortex->scale);
        F5_PTR_SET(obj->frame, ObjFrame, &vortex->body.frame);
        F5_PTR_SET(obj->inst, VortexModelInst, F5_PTR_GET(vortex->inst, VortexModelInst));
        vortex->objNode = actor_list_add(g_ObjListIds[14], obj);
        vortex->groupNode = actor_list_add(g_ObjListIds[6], obj);
        vortex->radius = F5_PTR_GET(F5_PTR_GET(vortex->inst, VortexModelInst)->def, ModelDef)->sphereScale * modelScale * init->scale[1] * 100.0f;
        vortex->fading = 0;
        vortex->hull = init->owner;
        F5_PTR_SET(vortex->hullInst, VortexModelInst, F5_PTR_GET(init->ownerInst, VortexModelInst));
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
        hob_inst_destroy(F5_PTR_GET(vortex->inst, VortexModelInst));
        return 1;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        char name[3];
        Quat q;
        VortexModelInst *ownerInst;

        name[0] = '0';
        name[1] = vortex->locator + '1';
        name[2] = '\0';
        ownerInst = (g_InFrontend != 0) ? F5_PTR_GET(vortex->hullInst, VortexModelInst) : F5_PTR_GET(Obj_Get(vortex->hull)->inst, VortexModelInst);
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
        vortex->radius = F5_PTR_GET(F5_PTR_GET(vortex->inst, VortexModelInst)->def, ModelDef)->sphereScale * vortex->scale.y;
        break;
    }
    case MSG_DRAW: {
        VortexDrawMsgArgs *args = (VortexDrawMsgArgs *)data;

        pose_to_mtx34_vec_scale(&F5_PTR_GET(vortex->inst, VortexModelInst)->local, &vortex->body.frame, &vortex->scale);
        if (g_InFrontend != 0) {
            if (F5_PTR_SET(F5_PTR_GET(vortex->inst, VortexModelInst)->node.drawNext, HalDrawNode, F5_PTR_GET(F5_PTR_GET(args->view, HalView)->root, HalDrawNode)) != NULL) {
                F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(vortex->inst, VortexModelInst)->node.drawNext, HalDrawNode)->drawPrev, HalDrawNode, &F5_PTR_GET(vortex->inst, VortexModelInst)->node);
            }
            F5_PTR_SET(F5_PTR_GET(vortex->inst, VortexModelInst)->node.drawPrev, HalDrawNode, NULL);
            F5_PTR_SET(F5_PTR_GET(args->view, HalView)->root, HalDrawNode, &F5_PTR_GET(vortex->inst, VortexModelInst)->node);
        } else {
            Model_Draw(F5_PTR_GET(args->view, HalView), F5_PTR_GET(vortex->inst, VortexModelInst), &vortex->body.frame, 100.0f);
        }
        if (vortex->soundOn != 0) {
            sndUpdateEmitter(vortex->sound, &vortex->body.frame.pos, &vortex->body.vel, 0x78);
            return 1;
        }
        break;
    }
    case MSG_HIT: {
        VortexHitMsg *hit = (VortexHitMsg *)data;
        if (F5_PTR_GET(hit->pos, Vec3) != NULL) {
            explosion_spawn_tiny(F5_PTR_GET(hit->pos, Vec3), 0.4f);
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

void Devastator_OnAiReset_A(ObjArg *objArg) {
    DevVarsReset *vars = F5_PTR_GET(objArg->inst, DevVarsReset);
    DevActorResetInfo *actorInfo;
    s32 hp;

    actorInfo = F5_PTR_GET(vars->actor, DevActorResetInfo);
    vars->state = 0;
    hp = Ai_InitHealth(F5_PTR_GET(vars->ai, void), F5_PTR_GET(vars->actor, DevActorResetInfo)->healthRec, F5_PTR_GET(vars->actor, DevActorResetInfo));
    vars->sectionHealth3 = hp;
    vars->sectionHealth2 = hp;
    vars->sectionHealth1 = hp;
    vars->sectionHealth0 = hp;
    vars->sectionsGone = 0;
    vars->numGone = 0;
    vars->shielded = 1;
    vars->hoverPhase = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.064064f;
    vars->hoverRate = actorInfo->hoverRate;
    vars->tilt = 0.0f;
    vars->tiltPhase = 0.0f;
    vars->tiltRate = 1.0f / actorInfo->damageTiltTime;
    vars->tiltAngle = actorInfo->tiltAngle;
    vars->firstGone = 0;
    vars->breaksUp = 0;
    vars->tiltBlend = 0.0f;
    vars->smokeTimerBits = 0;
    vars->pullCone = __cosf(*(actorInfo->pullCone + g_Difficulty) * 0.017453292f);
    vars->pullRange = *(actorInfo->pullRange + g_Difficulty);
    vars->pullForce = *(actorInfo->pullForce + g_Difficulty);
    Ai_SetMode(F5_PTR_GET(vars->ai, void), F5_PTR_GET(vars->actor, DevActorResetInfo)->side);
}

void Devastator_OnTurretAiReset(DevShieldGenObj *obj, s32 unused, ShieldGenInit *init) {
    ShieldGenVars *wgen = F5_PTR_GET(obj->data, ShieldGenVars);
    F5_PTR_GET(wgen->ai, AiSys)->healthIsValue = 1;
    Ai_InitHealth(F5_PTR_GET(wgen->ai, AiSys), init->healthCfg, 0);
    Ai_SetMode(F5_PTR_GET(wgen->ai, AiSys), 1);
    wgen->destroyed = 0;
}
