/* Merged Pure-C TU: ovl0/hud/hud_radar_arrow (13 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum WalkerAnimClip {
    ANIM_TYPE_WALK  = 0,
    ANIM_TYPE_START = 1,
    ANIM_TYPE_STOP  = 2
} WalkerAnimClip;

typedef enum WalkerRequest {
    WALKER_REQ_NONE  = 0,
    WALKER_REQ_STOP  = 1,
    WALKER_REQ_START = 2,
    WALKER_REQ_WALK  = 3
} WalkerRequest;

typedef enum AtstState {
    ATST_NEW     = 0,
    ATST_WALKING = 1,
    ATST_WRECK   = 2,
    ATST_GONE    = 3
} AtstState;

typedef enum AtstWreckMode {
    ATST_WRECK_MODEL = 0,
    ATST_WRECK_DECAL = 1
} AtstWreckMode;

typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x18];
    f32 vel[3];
    s32 model;
    void *cfg;
    void *ai;
    u8 pad3C[0x64 - 0x3C];
    s32 flash;
    s32 pad68;
    f32 gunHeight;
} AiObj;
typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 q[4];
} Quat;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    u8 pad30[8];
    s32 ai;
    u8 pad3C[0x1C];
    f32 yaw;
    f32 pitch;
    f32 turn_rate;
    u8 pad64[8];
    f32 pivot_y;
    u8 pad70[0xB4 - 0x70];
    s32 snd_handle;
    u8 padB8[0xF8 - 0xB8];
    u8 snd_active;
} TurretObj;
typedef struct {
    u8 pad0[0xA8];
    s32 kind;
} ObjCfg;
typedef struct {
    u8 pad0[0x198];
    u16 obj_id;
} ObjAI;
typedef struct {
    u8 pad0[0xC];
    s32 model;
} GameObj;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    s32 model;
    ObjCfg *cfg;
    ObjAI *ai;
    u8 pad3C[0x50 - 0x3C];
    f32 radius;
    f32 scale;
    u8 pad58[0x80 - 0x58];
    s32 animData0;
    u8 pad84[8];
    s32 animObj;
    s32 animTrack;
    u8 pad94[0xFA - 0x94];
    s8 state;
} TargetObj;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;
typedef struct {
    u8 pad0[0x18];
    s32 rootNode;
} AtstAnimModel;
typedef struct {
    u8 pad0[0x30];
    AtstAnimModel *inst;
    u8 pad34[0x20];
    f32 f54;
    u8 pad58[0x26];
    s16 f7E;
    s32 f80[3];
    s32 f8C;
    s32 f90;
    s32 f94;
    f32 f98;
    f32 f9C;
    u8 padA0[0xB];
    u8 fAB;
} S_c1670;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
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
    u8 pad8[0x10];
    void *rootNode;
    u8 pad1C[0xC];
    Mat3x4 mat;
} ModelInst;
typedef struct {
    u8 pad0[0x1C];
    Mat3x4 mat;
} ModelNode;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 quat[4];
    Vec3f trans;
} NodeInfo;
typedef struct {
    u8 pad0[4];
    f32 offsFwd;
    u8 pad8[8];
    f32 heightShift;
    f32 fadeHeight;
    f32 maxAlpha;
} ShadowObj;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f rot;
    Vec3f scale;
    u8 zones[0x6C - 0x34];
    s32 health[1];
    s32 destroyed[6];
    s32 removeWhenFar;
    s32 path_off;
    f32 splineSpeed;
    f32 liftDist;
    f32 liftRoll;
    s32 pathStart;
    s32 side;
    s32 in_radar;
    s32 wreck;
    s32 targetMode1;
    s32 targetMode2;
    s32 cone;
    s32 range;
    f32 trackSpeed;
    s32 playerCone;
    f32 playerRange;
    s32 gunPeriod;
    s32 gunPause;
    s32 gunShots;
    f32 gunVariance;
    f32 aimTurn;
} AtstActor;
typedef struct {
    u8 pad0[2];
    u8 noHealth;
} AppearObj;
typedef struct {
    u8 *name;
    AppearObj *appearObj;
    Vec3f *appearPos;
    AtstActor *cloneParam;
} SpawnAltParams;
typedef struct {
    u16 sourceId;
    u16 pad2;
    u16 type;
    u16 damage;
    Vec3f *pos;
} HitMsg;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} DrawArg;
typedef struct {
    union {
        s32 i;
        f32 f;
    } u;
    s32 f4;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB[0x18 - 0xB];
    u8 kind;
} NoteMsg;
typedef struct {
    u8 pad0[0x28];
    Mat3x4 view;
} ViewportCam;
typedef struct {
    ObjBody body;
    ModelInst *inst;
    AtstActor *actor;
    s32 ai;
    ModelNode *tnode_Body;
    ModelNode *tnode_Guns;
    NodeInfo *headInfo;
    NodeInfo *gunsInfo;
    ShadowObj *shadow;
    f32 radius;
    f32 scale;
    f32 yaw;
    f32 pitch;
    f32 trackingSpeed;
    f32 flash;
    f32 recoil;
    f32 gunHeight;
    u16 objNode;
    u16 targetNode;
    u16 pad74;
    u16 sideNode;
    u16 radarNode;
    u16 center;
    s8 animReady;
    u8 pad7D;
    s16 clip;
    void *animData[3];
    s32 animObj;
    s32 animTrack;
    f32 phase;
    f32 clipLength;
    f32 stride;
    f32 waitTime;
    s32 waitCount;
    u8 waitCounter;
    u8 waitFlag;
    u8 waitFlagValue;
    u8 request;
    f32 soundPhase;
    f32 nextSound;
    s32 turnSound;
    u8 padB8[0xF8 - 0xB8];
    u8 turnSoundOn;
    u8 farTicks;
    u8 state;
    u8 soundIndex;
} AtstVars;
typedef struct {
    u8 pad0[4];
    AtstVars *data;
    AtstVars *frame;
    ModelInst *inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} AtstGameObj;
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
    f32 invulnTimer;
    f32 pad188;
    f32 explodeTimer;
    f32 boostTimer;
    s32 walkerMode;
    u8 pad198[0x2A0 - 0x198];
} CraftVarsReset;
typedef struct { u8 pad[0xC]; s32 fC; } GameInfoFlags;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
} ObjPoseMtx;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    f32 coneDeg;
    f32 maxRange;
    s32 minRange;
    u8 *types;
    u16 self_id;
    s8 skipFlag100;
    u8 pad2B;
    u16 hit_id;
    u8 pad2E[0x70 - 0x2E];
} SearchQuery;
typedef struct {
    u8 pad0[8];
    ObjPoseMtx *vars;
    s32 model;
} TargetGameObj;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    s32 model;
    u8 pad34[0x1C];
    s32 recoilT;
    u8 pad54[0x1E];
    u16 obj_id;
} GunObj;
typedef struct {
    u8 raw[0x28];
} RayHit;
typedef struct {
    s32 a;
    s32 b;
} Iter;
typedef struct {
    u8 pad0[0xC];
    void *inst;
} ObjRef;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    u8 pad18[0x60 - 0x18];
    f32 speed;
    u8 pad64[0x72 - 0x64];
    u16 obj_id;
} VehicleObj;
typedef struct {
    f32 x;
    f32 y;
} StickXY;
typedef struct {
    u8 pad0[6];
    u16 btn;
    u8 pad8[0xA];
    u16 btn_aim;
    u8 pad14[4];
    u16 btn_run;
    u16 btn_fire;
    u8 pad1C[8];
} InputCfg;
typedef struct {
    u16 held;
    u16 pad2;
    u16 pad4;
} PadState;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad30[0x18];
    f32 yaw;
    f32 pitch;
    f32 recoil_t;
    f32 recoil_z;
    f32 fire_cd;
    u8 fire_side;
    u8 pad5D[3];
    union {
        f32 f;
        s32 raw;
    } speed;
    f32 aim_cd;
    f32 target_yaw;
    f32 target_pitch;
    u8 pad70[0x10];
    s32 anim_inst;
    s32 anim_f84;
    f32 anim_t;
    f32 anim_rate;
    f32 inv_scale;
    u8 pad94[0xE];
    u8 blk_fwd;
    u8 blk_back;
    u8 padA4[6];
    u8 step_a;
    u8 step_b;
    u8 padAC[2];
    u8 auto_step;
} AtstData;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} PhysState;
typedef struct {
    u8 pad0[0x34];
    f32 radius_inv_base;
} PlayerAtstModelDef;
typedef struct {
    PlayerAtstModelDef *def;
    void *cb;
    u8 pad8[0x10];
    s32 skel;
    u8 pad1C[0xC];
    Mat3x4 mat;
} PlayerAtstModelInst;
typedef struct {
    u8 pad0[0x1C];
    Mat3x4 mat;
} PartInst;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    f32 rot[4];
    Vec3f trans;
} PartDef;
typedef struct {
    u8 pad0[4];
    f32 f4;
    u8 pad8[8];
    s32 f10;
    f32 f14;
    f32 f18;
} ShadowCfg;
typedef struct {
    PhysState phys;
    PlayerAtstModelInst *model;
    PartInst *part1;
    PartInst *part2;
    PartDef *part1_def;
    PartDef *part2_def;
    f32 scale;
    f32 yaw;
    f32 pitch;
    f32 recoil_t;
    f32 recoil_z;
    f32 fire_cd;
    s8 fire_side;
    u8 pad5D[3];
    f32 speed;
    f32 f64;
    f32 f68;
    f32 f6C;
    u8 pad70[2];
    u16 obj_id;
    s32 anims[3];
    s32 anim_inst;
    s32 anim_f84;
    f32 anim_t;
    f32 anim_rate;
    f32 inv_scale;
    u8 pad94[0xB];
    s8 f9F;
    s16 anim_idx;
    s8 fA2;
    s8 fA3;
    void *saved_cam;
    u16 saved_btn;
    s8 fAA;
    s8 fAB;
    u16 fire_obj;
    s8 fAE;
    u8 saved_flag;
    s32 hp;
} PlayerAtstVars;
typedef struct {
    u8 pad0[4];
    PlayerAtstVars *data;
    PhysState *pos_ptr;
    PlayerAtstModelInst *model_ptr;
    u8 pad10[4];
    u16 flags;
    u16 id;
} ObjHandle;
typedef struct {
    u16 obj_id;
    u16 pad2;
    u16 pad4;
    u16 dmg;
    s32 hit_ptr;
} HitArg;
typedef struct {
    s32 f0;
    s32 f4;
    Vec3f vel;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
} FireFxInit;
typedef struct {
    u8 pad0[0xC];
    s32 flags;
    u8 pad10[0x10];
} GlobalFlags;
typedef struct {
    u8 pad0[4];
    struct {
        u8 pad0[4];
        u16 mode;
    } *view;
    u8 pad8[0x144 - 8];
} PlayerViewWrap;
typedef struct {
    PlayerAtstModelInst *model;
    PhysState phys;
    u8 pad34[0xB6 - 0x34];
    u16 id_b6;
    s32 player_idx;
    ShadowCfg *shadow;
    u8 padC0[0x180 - 0xC0];
    u16 flags;
} Player0Craft;
typedef struct {
    u32 pad[0x18];
    f32 speed;
} PlayerAtstCamVars;

extern f32 g_atst_walk_sfx_times[];
extern u8 g_atst_walk_sfx_kinds[];
extern f32 g_atst_start_sfx_times[];
extern u8 g_atst_start_sfx_kinds[];
extern f32 g_atst_stop_sfx_times[];
extern u8 g_atst_stop_sfx_kinds[];
extern s32 g_atst_shot_spread;
extern s32 g_Difficulty;
extern Vec3f g_atst_forward;
extern s32 g_CurrentLevelId;
extern s32 g_atst_lod_dist_lores;
extern u8 g_InFrontend;
extern s32 g_HeightCache;
extern ViewportCam *g_ViewCamera;
extern u16 g_ObjListIds[];
extern u16 g_ObjListMisc;
extern u16 g_ObjListSolid;
extern StickXY g_CtrlAxes[];
extern InputCfg g_CtrlBindings[];
extern u8 g_Pad1Connected;
extern u8 g_craft_cam_table_xwing[];
extern u8 g_player_atst_cam_cfg[];
extern u16 g_CtrlBindingsAtstSavedBtn;
extern s32 g_LoopEvents;
extern s32 g_LoopFlags;
extern PlayerViewWrap g_Viewports[];

extern void ai_turn_toward_lead_target(void *, Mat3x4 *, f32, f32);
extern u8 ai_check_line_of_fire(void *, Mat3x4 *, s32, f32 *);
extern void ai_set_weapon_sub_delay(void *, f32, s32);
extern void ai_apply_aim_spread(void *, Mat3x4 *, s32);
extern u16 ai_fire_projectile(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void hal_MtxTransformPoint(Mat3x4 *, Vec3f *, Vec3f *);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void hal_MtxInverse(Mat3x4 *, Mat3x4 *);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_neg_call(Mat3x4 *, f32);
extern void sincos_rotate_buffer_apply(Mat3x4 *, f32);
extern void rot_matrix_angle_fill_b(Mat3x4 *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern void hal_VecNormalizeTo(Vec3f *, Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void sndAddEmitterEx(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern void _sndRemoveEmitter(s32 *);
extern u8 ai_has_valid_target(s32);
extern u8 ai_is_target_in_cone(s32);
extern Vec3f *ai_get_target_pose(s32, Mat3x4 *);
extern f64 fabs(f64);
extern void ion_spark_spawn(Vec3f *, f32);
extern void shadow_spawn_static_decal(TargetObj *, f32, f32, s32);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void Sfx_SpawnDebris(Vec3f *, Vec3f *, f32, f32, f32);
extern void shockwave_spawn(s32, Vec3f *, void *, void *, f32, f32, f32, f32);
extern void asys_Free(s32);
extern void asys_DisableTrack(s32);
extern void Ai_SaveState(ObjAI *, ObjCfg *);
extern s32 asys_EnableTrack(s32, s32);
extern void asys_SetLength(s32, f32);
extern float fabsf(float);
extern void heap_free(void *);
extern void hal_MtxMul(Mat3x4 *, Mat3x4 *, Mat3x4 *);
extern void hal_MtxIdentity(Mat3x4 *);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void matrix_scale_mul(Mat3x4 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat3x4 *, f32);
extern void rot_matrix_angle_fill(Mat3x4 *, f32);
extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);
extern void quat_to_matrix_convert_b(Mat3x4 *, f32 *);
extern void c_memcpy(void *, void *, s32);
extern void actor_list_remove(u16, AtstGameObj *);
extern void actor_destroy(u16);
extern u16 Attach_CreateOffset(u16, Vec3f *);
extern void *Actor_Find(u8 *);
extern s32 level_obj_in_despawn_range(AtstVars *);
extern s32 Model_IsVisible(s32, ModelInst *, AtstVars *, f32);
extern void pose_set_euler(AtstVars *, f32, f32, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern s32 World_LineOfSight(Vec3f *, Vec3f *, void *, s32);
extern void weapon_hit_fx_spawn(void *);
extern void spark_arc_actor_spawn(Vec3f *, u16, f32, s32);
extern void asys_SetTime(s32, f32);
extern void asys_Apply(s32);
extern void sndUpdateEmitter(s32 *, Vec3f *, Vec3f *, s32);
extern void L3d_CheckZone(AtstVars *, f32, u8 *);
extern void actor_ai_create(s32 *, s32, AtstGameObj *, void (*)(AtstGameObj *), void *);
extern void actor_ai_destroy(s32 *);
extern void actor_ai_despawn_if_flagged(s32);
extern void Speech_Stub(s32);
extern void Ai_ForwardHit(AtstGameObj *, void *);
extern u8 ai_acquire_target(s32, s32, s32, f32);
extern u8 ai_is_target_in_alt_cone(s32);
extern void Ai_OnDestroyed(s32, s32, AtstActor *, s32, s32 *);
extern s32 ai_get_hp(s32);
extern s32 ai_sub_hp(s32, u16);
extern s32 ai_get_faction(s32);
extern void ai_clear_target(s32);
extern void actor_entry_mark_dead(AtstGameObj *);
extern void ai_update_weapon(s32, f32, f32, s32);
extern void Ai_CountMode1(AtstGameObj *);
extern void ai_path_attach_ex(s32, void *, f32, s32, f32, f32, f32);
extern void AiMove_Update(s32, f32);
extern void ai_path_set_trail_params(s32, f32, u8, u8, s32, s32);
extern void ai_path_update_flags(s32, s32, s32);
extern void Craft_InitSpeed(void *);
extern u8 hud_target_craft_state(s32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern s32 weapon_fire_projectile(s32, u16, ObjPoseMtx *, Vec3f *, u16, f32, f32);
extern s32 spatial_cone_query_entities(SearchQuery *);
extern f32 pose_angle_and_axis_to_point(ObjPoseMtx *, ObjPoseMtx *, Vec3f *);
extern void ai_predict_target_pos(ObjPoseMtx *, ObjPoseMtx *, f32, Vec3f *);
extern u16 List_Next(Iter *);
extern u16 actor_list_iter_begin(u16, Iter *);
extern s32 coll_ray_vs_model(void *, Vec3f *, Vec3f *, RayHit *);
extern void pose_orthonormalize_clamp(AtstData *);
extern void *heap_alloc(s32, s32);
extern void actor_send_msg(u16, s32, void *);
extern void Sfx_SpawnSmokePuff(Vec3f *, f32, f32);
extern void fx_random_dir_toward_camera(s32, Vec3f *, f32, s32, s32, s32);
extern void fx_predict_position(s32, s32, Vec3f *, f32);
extern u16 SfxObj_Detach(FireFxInit *, ObjHandle *, const char *);
extern void Craft_PlaceAtStart(PlayerAtstModelInst **, PhysState *);
extern void actor_entry_clear_dead(ObjHandle *);
extern void hud_target_reticle_update(s32, void *, PhysState *);
extern void hud_target_emitter_cleanup(void);
extern void hud_target_entry_reset(void);
extern s32 Ai_InitHealth();
extern s32 ai_target_cone_init(s32, s32, s32, s32, f32);
extern s32 ai_set_weapon_slot(s32, s32, s32, s32, f32, s32 *, s32, f32, f32, s32);
void Atst_OnAiReset(AtstGameObj *arg0);

void Atst_AdvanceAnim(AtstVars *arg0, f32 arg1, u8 arg2) {
    extern s32 sndAddEmitter(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);

    u8 *kinds;
    f32 *times;
    f32 soundPhase;
    u8 idx;

    switch (arg0->clip) {
    case ANIM_TYPE_WALK:
        times = g_atst_walk_sfx_times;
        kinds = g_atst_walk_sfx_kinds;
        break;
    case ANIM_TYPE_START:
        times = g_atst_start_sfx_times;
        kinds = g_atst_start_sfx_kinds;
        break;
    case ANIM_TYPE_STOP:
        times = g_atst_stop_sfx_times;
        kinds = g_atst_stop_sfx_kinds;
        break;
    default:
        return;
    }
    soundPhase = arg0->soundPhase + (arg1 / arg0->clipLength);
    arg0->soundPhase = soundPhase;
    if (soundPhase > 1.0f) {
        arg0->soundIndex = 0;
        arg0->soundPhase = arg0->phase;
        arg0->nextSound = times[0];
    }
    if (!arg2 && arg0->soundPhase >= arg0->nextSound) {
        idx = arg0->soundIndex;
        arg0->soundIndex = idx + 1;
        if (kinds[idx] == 0) {
            sndAddEmitter(0, &arg0->body.pos, &arg0->body.vel, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
        } else {
            sndAddEmitter(0, &arg0->body.pos, &arg0->body.vel, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
        }
        arg0->nextSound = times[arg0->soundIndex];
    }
}

s32 Atst_AimGun(AiWrap *arg0, s32 arg1) {
    extern void hob_inst_get_hardpoint(s32, void *, s32, Mat3x4 *, s32, s32);
    extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);

    Mat3x4 mat;
    f32 spd;
    AiObj *obj = arg0->obj;
    f32 val;

    if (arg1 == 0) {
        hob_inst_get_hardpoint(obj->model, "a", 0, &mat, 0, 0);
        ai_set_weapon_sub_delay(obj->ai, 1.0f / 15.0f, 0);
        obj->gunHeight = mat.m[1] - obj->y;
        obj->flash = 0;
    } else {
        hob_inst_get_hardpoint(obj->model, "b", 0, &mat, 0, 0);
    }
    val = *(f32 *)((u32)(g_Difficulty * 4) + (u32)obj->cfg + 0xD8);
    if (val != 0.0f) {
        ai_turn_toward_lead_target(obj->ai, &mat, 10.0f, val);
    }
    ai_apply_aim_spread(obj->ai, &mat, 0);
    if (ai_check_line_of_fire(obj->ai, &mat, 0, &spd) == 1) {
        ai_fire_projectile(obj->ai, 3, &mat, &g_atst_shot_spread, 1, 10.0f, spd);
        sndAddEmitter(NULL, obj, obj->vel, 20.0f, 0.4f, 0, 12, 120, 40);
    }
    return 0;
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

void Atst_UpdateMove(TurretObj *arg0, f32 arg1) {
    extern void pose_to_mtx34_scaled(Mat3x4 *, TurretObj *, f32);

    Mat3x4 mat;
    Mat3x4 inv;
    Vec3f dir;
    Vec3f cur;
    Mat3x4 dummy_m;

    if (ai_has_valid_target(arg0->ai) == 1 && ai_is_target_in_cone(arg0->ai) == 1) {
        Vec3f *target;
        f32 ang;
        f32 max_ang;
        f32 yaw;
        f32 pitch;

        target = ai_get_target_pose(arg0->ai, &dummy_m);
        pose_to_mtx34_scaled(&mat, arg0, 1.0f);
        hal_MtxInverse(&inv, &mat);
        hal_MtxTransformPoint(&inv, target, &cur);
        cur.y -= arg0->pivot_y;
        hal_VecNormalizeTo(&dir, &cur);
        sincos_rotate_buffer_apply(&mat, arg0->pitch);
        rot_matrix_angle_neg_call(&mat, arg0->yaw);
        hal_MtxTransformPoint(&mat, &g_atst_forward, &cur);
        ang = math_acos_via_asin_complement(three_component_dot_product(&cur, &dir)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3f tmp;
            Quat q;
            if (ang > 5.0f && arg0->snd_active == 0) {
                arg0->snd_active = 1;
                sndAddEmitterEx(&arg0->snd_handle, &arg0->pos, &arg0->vel, 8.0f, 0.5f, 7, 0x48, 1, 0x6E, 0x28);
            }
            max_ang = arg0->turn_rate * (arg1 * 30.0f);
            if (ang > max_ang) {
                ang = max_ang;
            }
            hal_VecCross(&tmp, &cur, &dir);
            hal_VecNormalize(&tmp);
            quat_from_unit_axis_angle(&q, &tmp, ang);
            quat_rotate_vector(&q, &cur, &dir);
            tmp.x = dir.x;
            tmp.y = 0.0f;
            tmp.z = dir.z;
            yaw = signed_angle(&g_atst_forward, &tmp);
            rot_matrix_angle_fill_b(&mat, -yaw);
            hal_MtxTransformPoint(&mat, &dir, &tmp);
            tmp.x = 0.0f;
            arg0->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_atst_forward, &tmp) / (vec3_length(&g_atst_forward) * vec3_length(&tmp))) * 57.29578f;
            if (!(tmp.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch;
            if (arg0->yaw > 360.0f) {
                arg0->yaw = 360.0f;
            } else if (arg0->yaw < -360.0f) {
                arg0->yaw = -360.0f;
            }
            if (arg0->pitch > 20.0f) {
                arg0->pitch = 20.0f;
            } else if (arg0->pitch < -20.0f) {
                arg0->pitch = -20.0f;
            }
        } else {
            if (arg0->snd_active == 1) {
                arg0->snd_active = 0;
                _sndRemoveEmitter(&arg0->snd_handle);
            }
        }
    } else {
        Mat3x4 m2;
        Vec3f dir2;
        Vec3f cur2;
        f32 ang;
        f32 max_ang;
        f32 yaw;
        f32 pitch;

        sincos_rotate_buffer_apply(&m2, arg0->pitch);
        rot_matrix_angle_neg_call(&m2, arg0->yaw);
        hal_MtxTransformPoint(&m2, &g_atst_forward, &cur2);
        ang = math_acos_via_asin_complement(three_component_dot_product(&g_atst_forward, &cur2)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3f tmp2;
            Quat q2;
            if (ang > 5.0f && arg0->snd_active == 0) {
                arg0->snd_active = 1;
                sndAddEmitterEx(&arg0->snd_handle, &arg0->pos, &arg0->vel, 8.0f, 0.5f, 7, 0x48, 1, 0x6E, 0x28);
            }
            max_ang = arg0->turn_rate * (arg1 * 30.0f);
            if (ang > max_ang) {
                ang = max_ang;
            }
            hal_VecCross(&tmp2, &cur2, &g_atst_forward);
            hal_VecNormalize(&tmp2);
            quat_from_unit_axis_angle(&q2, &tmp2, ang);
            quat_rotate_vector(&q2, &cur2, &dir2);
            tmp2.x = dir2.x;
            tmp2.y = 0.0f;
            tmp2.z = dir2.z;
            yaw = signed_angle(&g_atst_forward, &tmp2);
            rot_matrix_angle_fill_b(&m2, -yaw);
            hal_MtxTransformPoint(&m2, &dir2, &tmp2);
            tmp2.x = 0.0f;
            arg0->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_atst_forward, &tmp2) / (vec3_length(&g_atst_forward) * vec3_length(&tmp2))) * 57.29578f;
            if (!(tmp2.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch;
        } else {
            if (arg0->snd_active == 1) {
                arg0->snd_active = 0;
                _sndRemoveEmitter(&arg0->snd_handle);
            }
        }
    }
}

void Atst_SwapModel(TargetObj *arg0) {
    extern s32 Rand_Next(void);
    extern GameObj *Obj_Get(u16);
    extern s32 hob_inst_create(void *);
    extern void hob_inst_destroy(s32);
    extern void pose_to_mtx34_scaled(s32, TargetObj *, f32);
    extern void Shockwave_Spawn(TargetObj *);
    extern void coll_model_world_center_get(s32, Vec3f *);
    extern u16 dust_cloud_emitter_spawn(Vec3f *, u16, f32, f32, f32, f32);
    extern void sndAddEmitter(void *, TargetObj *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern u8 g_ExpansionPakPresent;

    Vec3f p;
    Vec3f v;
    Vec3f center;
    Color4 color = { 0x9C, 0x52, 0x10, 0xFF };
    f32 sz;
    s32 i;
    s32 count;

    if (arg0->animData0 != 0) {
        arg0->animData0 = 0;
        asys_DisableTrack(arg0->animTrack);
        asys_Free(arg0->animObj);
    }
    center = arg0->pos;
    if (arg0->cfg->kind == 0) {
        coll_model_world_center_get(arg0->model, &center);
    }
    sz = arg0->scale * 2.0f;
    ion_spark_spawn(&center, arg0->radius * 4.0f);
    Shockwave_Spawn(arg0);
    sndAddEmitter(NULL, arg0, &arg0->vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
    if (g_ExpansionPakPresent != 0) {
    do_fx:
        shockwave_spawn(0x8002, &center, NULL, NULL, sz * 0.75f, sz * 1.2f, 1.0f, 0.6f);
        shockwave_spawn(0x8001, &center, NULL, &color, sz * 0.75f, sz * 0.9f, 1.0f, 0.4f);
    } else {
        switch (g_CurrentLevelId) {
        case LEVEL_CORELLIA:
        case LEVEL_CONSTRUCTION_YARDS:
        case LEVEL_KESSEL_2:
        case LEVEL_SULLUST:
            break;
        default:
            goto do_fx;
        }
    }
    dust_cloud_emitter_spawn(&center, 0xFFFF, 1.6f, sz * 0.5f, 1.5f, 1.0f);
    count = ((s16)Rand_Next() % 3) + 5;
    for (i = 0; i < count; i++) {
        f32 a;
        f32 b;
        f32 c;
        random_cone_dir(&p, &v, arg0->radius * 0.5f, 0x3C, 0, 0);
        p.x += center.x;
        p.y += center.y;
        p.z += center.z;
        vec3_scale_random_range(&v, 3.0f, 4.0f);
        a = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
        b = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 128.0f)) + (f64)1.8f);
        c = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + (f64)0.2f);
        Sfx_SpawnDebris(&p, &v, a, b, c);
    }
    switch (arg0->cfg->kind) {
    case ATST_WRECK_MODEL:
        hob_inst_destroy(arg0->model);
        arg0->model = hob_inst_create("atstdest");
        pose_to_mtx34_scaled(arg0->model + 0x28, arg0, arg0->scale);
        Obj_Get(arg0->ai->obj_id)->model = arg0->model;
        arg0->state = 2;
        Ai_SaveState(arg0->ai, arg0->cfg);
        break;
    case ATST_WRECK_DECAL:
        shadow_spawn_static_decal(arg0, arg0->scale * 1.75f, arg0->scale * 2.25f, 0xC);
    default:
        arg0->state = 3;
        break;
    }
}

void Atst_SwitchAnim(S_c1670 *arg0) {
    extern s32 asys_Create(s32, s32);

    f32 prod;
    asys_DisableTrack(arg0->f90);
    asys_Free(arg0->f8C);
    switch (arg0->fAB) {
    case WALKER_REQ_STOP:
        arg0->f98 = 1.0f / (arg0->f98 * arg0->f9C);
        arg0->f9C = 0.35576922f / arg0->f54;
        arg0->f7E = 2;
        break;
    case WALKER_REQ_START:
        arg0->f98 = 1.0f / (arg0->f98 * arg0->f9C);
        arg0->f9C = 1.6818181f / arg0->f54;
        arg0->f94 = 0;
        arg0->f7E = 1;
        break;
    case WALKER_REQ_WALK:
        arg0->f98 = 1.0f / (arg0->f98 * arg0->f9C);
        arg0->f9C = 0.5f / arg0->f54;
        arg0->f7E = 0;
        break;
    default:
        return;
    }
    arg0->f98 = 1.0f / (arg0->f98 * arg0->f9C);
    arg0->f8C = asys_Create(arg0->inst->rootNode, arg0->f80[arg0->f7E]);
    arg0->f90 = asys_EnableTrack(arg0->f8C, 0);
    asys_SetLength(arg0->f8C, arg0->f98);
    Atst_AdvanceAnim(arg0, 10.0f, 1);
    arg0->fAB = 0;
}

static __inline__ void update_timers(AtstVars *atst, f32 step) {
    if (atst->flash < 1.0f) {
        atst->flash += step;
        if (atst->flash > 1.0f) {
            atst->flash = 1.0f;
            atst->recoil = 0.0f;
        } else if (atst->flash < 0.2f) {
            atst->recoil = atst->flash * 5.0f;
        } else {
            atst->recoil = 1.0f - (atst->flash - 0.2f) * 1.25f;
        }
    }
}

static __inline__ s32 update_follow(AtstVars *atst) {
    s32 ret = 0;
    if (ai_has_valid_target(atst->ai) == 1) {
        ObjBody saved;
        Mat3x4 m;
        saved = atst->body;
        sincos_rotate_buffer_apply(&m, atst->pitch);
        rot_matrix_angle_neg_call(&m, atst->yaw);
        hal_MtxTransformPoint(&m, &saved.fwd, &atst->body.fwd);
        hal_MtxTransformPoint(&m, &saved.up, &atst->body.up);
        if (ai_is_target_in_alt_cone(atst->ai) == 1) {
            ret = 1;
        }
        atst->body = saved;
    }
    return ret;
}

static __inline__ void node_mtx_begin(Mat3x4 *m, NodeInfo *info) {
    hal_MtxIdentity(m);
    if (info->flags & 1) {
        vec3_add_inplace(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
    }
    if (info->flags & 2) {
        matrix_scale_mul(m, info->scale.x, info->scale.y, info->scale.z);
    }
    if (info->flags & 4) {
        quat_to_matrix_convert_b(m, info->quat);
    }
}

static __inline__ void node_mtx_end(Mat3x4 *m, NodeInfo *info) {
    if ((info->flags & 9) == 9) {
        vec3_add_inplace(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        vec3_add_inplace(m, info->trans.x, info->trans.y, info->trans.z);
    } else if (info->flags & 1) {
        vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

s32 Atst_Handler(AtstGameObj *arg0, u16 arg1, void *arg2) {
    extern s16 Rand_Next(void);
    extern u16 actor_list_add(u16, AtstGameObj *);
    extern ModelInst *hob_inst_create(const char *);
    extern void hob_inst_destroy(ModelInst *);
    extern s32 Model_Draw(s32, ModelInst *, AtstVars *, f32);
    extern ModelNode *hob_inst_find_node_by_name(ModelInst *, const char *, NodeInfo **);
    extern void hob_inst_release_slot(ModelInst *);
    extern void pose_to_mtx34_scaled(Mat3x4 *, AtstVars *, f32);
    extern ShadowObj *shadow_mesh_alloc(f32, f32, s32);
    extern void shadow_mesh_submit(s32, s32, AtstVars *, ShadowObj *);
    extern s32 asys_Create(void *, void *);
    extern void sndAddEmitter(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
    extern void Ai_SetMode(s32, s32);
    extern void *AnimSystem_Load(const char *);
extern s32 g_atst_lod_dist_hires;
    extern u8 g_ExpansionPakPresent[1];

    AtstVars *atst = arg0->data;

    switch (arg1) {
    case MSG_CREATE:
    case MSG_CREATE_ALT: {
        AtstActor *a = (AtstActor *)arg2;
        SpawnAltParams *alt = (SpawnAltParams *)arg2;
        u8 *pathName;
        s32 health;
        f32 inv;

        arg0->flags |= 0x100;
        if ((arg0->flags & 0x20) == 0) {
            atst->actor = a;
            atst->body.pos.x = a->pos.x;
            atst->body.pos.y = a->pos.y;
            atst->body.pos.z = a->pos.z;
            pathName = (u8 *)((u32)a->path_off + (u32)a);
        } else {
            a = alt->cloneParam;
            atst->actor = a;
            if (alt->appearObj->noHealth == 3) {
                atst->body.pos = *alt->appearPos;
                pathName = alt->name;
            } else {
                atst->body.pos.x = 0.0f;
                atst->body.pos.y = 0.0f;
                atst->body.pos.z = 0.0f;
                pathName = (u8 *)"-";
            }
        }
        health = *(s32 *)((u32)(g_Difficulty * 4) + (u32)atst->actor + 0x6C);
        atst->inst = hob_inst_create((health > 0) ? "atst" : "atstdest");
        atst->inst->lodDist = (g_ExpansionPakPresent[0] != 0) ? (void *)&g_atst_lod_dist_hires : (void *)&g_atst_lod_dist_lores;
        pose_set_euler(atst, a->rot.x, a->rot.y, a->rot.z);
        atst->body.vel.x = atst->body.vel.y = atst->body.vel.z = 0.0f;
        inv = 1.0f / atst->inst->def->radius;
        atst->scale = inv * a->scale.x;
        atst->gunHeight = (atst->scale / 0.25f) * -0.520477f;
        hal_MtxSetScale(&atst->inst->mat, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        sincos_rotate_buffer_scaled(&atst->inst->mat, a->rot.x);
        rot_matrix_angle_neg_call(&atst->inst->mat, a->rot.y);
        rot_matrix_angle_fill(&atst->inst->mat, a->rot.z);
        vec3_add_inplace(&atst->inst->mat, atst->body.pos.x, atst->body.pos.y, atst->body.pos.z);
        arg0->frame = atst;
        arg0->inst = atst->inst;
        if (health > 0) {
            Vec3f off;
            atst->objNode = actor_list_add(g_ObjListIds[0x1C / 2], arg0);
            atst->targetNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
            atst->tnode_Body = hob_inst_find_node_by_name(atst->inst, "atst_hed", &atst->headInfo);
            atst->tnode_Guns = hob_inst_find_node_by_name(atst->inst, "atst_chn", &atst->gunsInfo);
            atst->sideNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
            if (a->in_radar != 0) {
                atst->radarNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
            } else {
                atst->radarNode = 0xFFFF;
            }
            off.x = 0.0f * atst->scale;
            off.y = -1.8f * atst->scale;
            off.z = 0.0f * atst->scale;
            atst->center = Attach_CreateOffset(arg0->id, &off);
        } else {
            actor_list_add(g_ObjListIds[0x14 / 2], arg0);
            atst->objNode = actor_list_add(g_ObjListIds[0x1C / 2], arg0);
            atst->center = 0xFFFF;
        }
        atst->radius = atst->inst->def->sphereScale * atst->scale;
        atst->yaw = 0.0f;
        atst->pitch = 0.0f;
        atst->farTicks = 0;
        atst->turnSoundOn = 0;
        atst->shadow = shadow_mesh_alloc(atst->scale * 0.7f, atst->scale * 0.9f, 0xA);
        atst->shadow->fadeHeight = 1.0f;
        atst->shadow->offsFwd = atst->scale * -0.65f;
        atst->shadow->heightShift = 0.0f;
        atst->shadow->maxAlpha = 0.6f;
        actor_ai_create(&atst->ai, 0, arg0, Atst_OnAiReset, (arg1 != 1) ? (void *)alt : NULL);
        if (health > 0) {
            if (*pathName != '-') {
                ai_path_attach_ex(atst->ai, Actor_Find(pathName), atst->actor->splineSpeed, atst->actor->pathStart,
                                   atst->actor->liftDist, atst->actor->liftRoll, 0.0f);
                ai_path_update_flags(atst->ai, 7, 0);
            }
            atst->clip = 0;
            atst->stride = 0.5f / atst->scale;
            atst->soundPhase = 0.0f;
            atst->nextSound = g_atst_walk_sfx_times[0];
            atst->soundIndex = 0;
            atst->request = 0;
            atst->animData[0] = AnimSystem_Load("imp_stuff/atst_walk");
            atst->animData[1] = AnimSystem_Load("imp_stuff/atst_start");
            atst->animData[2] = AnimSystem_Load("imp_stuff/atst_stop");
            atst->animObj = asys_Create(atst->inst->rootNode, atst->animData[atst->clip]);
            atst->animTrack = asys_EnableTrack(atst->animObj, 0);
            atst->phase = fabsf(((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f);
            atst->clipLength = 1.0f / (atst->actor->splineSpeed * atst->stride);
            asys_SetLength(atst->animObj, atst->clipLength);
            asys_SetTime(atst->animObj, 0.0f);
        } else {
            atst->animData[2] = NULL;
            atst->animData[1] = NULL;
            atst->animData[0] = NULL;
        }
        break;
    }
    case MSG_DESTROY:
        if (atst->animData[0] != NULL) {
            atst->animData[0] = NULL;
            asys_DisableTrack(atst->animTrack);
            asys_Free(atst->animObj);
        }
        if (atst->turnSoundOn == 1) {
            atst->turnSoundOn = 0;
            _sndRemoveEmitter(&atst->turnSound);
        }
        if (atst->shadow != NULL) {
            heap_free(atst->shadow);
        }
        if (atst->center != 0xFFFF) {
            actor_destroy(atst->center);
            atst->center = 0xFFFF;
        }
        if ((arg0->flags & 0x20) == 0) {
            Ai_OnDestroyed(atst->ai, atst->actor->wreck != 0, atst->actor, 0, atst->actor->destroyed);
        } else {
            Ai_OnDestroyed(atst->ai, ai_get_hp(atst->ai) <= 0, atst->actor, 0, atst->actor->destroyed);
        }
        actor_ai_destroy(&atst->ai);
        hob_inst_destroy(atst->inst);
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)arg2;
        update_timers(atst, dt * 4.0f);
        switch (atst->state) {
        case ATST_NEW:
            atst->state = 1;
        case ATST_WALKING:
            switch (atst->clip) {
            case ANIM_TYPE_WALK:
                L3d_CheckZone(atst, dt, atst->actor->zones);
                AiMove_Update(atst->ai, dt);
                atst->phase += dt / atst->clipLength;
                if (atst->phase > 1.0f) {
                    atst->phase -= 1.0f;
                    if (atst->request != 0) {
                        Atst_SwitchAnim(atst);
                    }
                }
                Atst_AdvanceAnim(atst, dt, 0);
                break;
            case ANIM_TYPE_START:
                L3d_CheckZone(atst, dt, atst->actor->zones);
                AiMove_Update(atst->ai, dt);
                atst->phase += dt / atst->clipLength;
                if (atst->phase > 1.0f) {
                    atst->phase -= 1.0f;
                    atst->request = 3;
                    Atst_SwitchAnim(atst);
                }
                Atst_AdvanceAnim(atst, dt, 0);
                break;
            case ANIM_TYPE_STOP:
                if (atst->phase < 1.0f) {
                    atst->phase += dt / atst->clipLength;
                    if (atst->phase >= 1.0f) {
                        atst->phase = 1.0f;
                        ai_path_set_trail_params(atst->ai, atst->waitTime, atst->waitFlag, atst->waitFlagValue,
                                           atst->waitCounter, atst->waitCount);
                    } else if (atst->phase < 0.25f) {
                        L3d_CheckZone(atst, dt, atst->actor->zones);
                        AiMove_Update(atst->ai, dt);
                        Atst_AdvanceAnim(atst, dt, 0);
                    }
                } else {
                    AiMove_Update(atst->ai, dt);
                    if (atst->request != 0) {
                        Atst_SwitchAnim(atst);
                    }
                }
                break;
            default:
                break;
            }
            asys_SetTime(atst->animObj, atst->phase * atst->clipLength);
            if (ai_acquire_target(atst->ai, atst->actor->targetMode1, atst->actor->targetMode2, dt) != 0) {
                atst->state = 1;
            }
            Atst_UpdateMove(atst, dt);
            if (update_follow(atst) == 1) {
                ai_update_weapon(atst->ai, dt, 0.0f, 0);
            }
            break;
        case ATST_GONE:
            actor_destroy(arg0->id);
            return 1;
        case ATST_WRECK:
        default:
            break;
        }
        if (atst->actor->removeWhenFar == 0 || level_obj_in_despawn_range(atst) != 0) {
            atst->farTicks = 0;
        } else {
            atst->farTicks++;
            if (atst->farTicks > 0x14) {
                actor_destroy(arg0->id);
                return 1;
            }
        }
        actor_ai_despawn_if_flagged(atst->ai);
        break;
    }
    case MSG_DRAW: {
        DrawArg *args = (DrawArg *)arg2;
        if (Model_IsVisible(args->f0, atst->inst, atst, atst->radius) != 0) {
            if (atst->state != 2) {
                Mat3x4 rot;
                Mat3x4 node;
                Vec3f target;
                Vec3f from;
                Vec3f delta;
                Mat3x4 *m;
                NodeInfo *info;

                target.x = atst->body.pos.x - (atst->body.fwd.x * atst->scale * 0.3f);
                target.y = atst->body.pos.y - (atst->scale * 2.6f);
                target.z = atst->body.pos.z - (atst->body.fwd.z * atst->scale * 0.3f);
                m = &g_ViewCamera->view;
                from.x = m->m[9];
                from.y = m->m[10];
                from.z = m->m[11];
                delta.x = target.x - from.x;
                delta.y = target.y - from.y;
                delta.z = target.z - from.z;
                if (World_LineOfSight(&from, &delta, &g_HeightCache, 0) == 0) {
                    asys_Apply(atst->animObj);
                }
                m = &atst->tnode_Body->mat;
                sincos_rotate_buffer_apply(&rot, -atst->pitch);
                rot_matrix_angle_neg_call(&rot, atst->yaw);
                c_memcpy(&node, m, 0x30);
                hal_MtxMul(&node, &rot, m);

                m = &atst->tnode_Guns->mat;
                info = atst->gunsInfo;
                node_mtx_begin(m, info);
                vec3_add_inplace(m, 0.0f, 0.0f, atst->recoil * 8.0f);
                node_mtx_end(m, info);
            }
            if (atst->turnSoundOn != 0) {
                sndUpdateEmitter(&atst->turnSound, &atst->body.pos, &atst->body.vel, 0x64);
            }
            pose_to_mtx34_scaled(&atst->inst->mat, atst, atst->scale);
            Model_Draw(args->f0, atst->inst, atst, atst->radius);
        } else {
            if (atst->turnSoundOn != 0) {
                sndUpdateEmitter(&atst->turnSound, &atst->body.pos, &atst->body.vel, 0x64);
            }
            hob_inst_release_slot(atst->inst);
            pose_to_mtx34_scaled(&atst->inst->mat, atst, atst->scale);
        }
        if (atst->shadow != NULL) {
            shadow_mesh_submit(args->f8, args->f0, atst, atst->shadow);
        }
        break;
    }
    case MSG_HIT: {
        HitMsg *hit = (HitMsg *)arg2;
        if (atst->state == 2) {
            if (hit->pos != NULL) {
                f32 size = 0.15f;
                if (hit->type != 0xC) {
                    ion_spark_spawn(hit->pos, size);
                } else {
                    spark_arc_actor_spawn(hit->pos, 0xFFFF, size, 0);
                }
            }
        } else {
            weapon_hit_fx_spawn(hit);
        }
        if (ai_get_hp(atst->ai) > 0) {
            sndAddEmitter(0, &atst->body.pos, &atst->body.vel, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
            if (ai_get_faction(atst->ai) == 1 && g_InFrontend == 0) {
                Speech_Stub(0x1F4);
            }
            if (ai_sub_hp(atst->ai, hit->damage) <= 0) {
                Atst_SwapModel(atst);
                if (atst->shadow != NULL) {
                    heap_free(atst->shadow);
                }
                atst->shadow = NULL;
                actor_list_remove(atst->targetNode, arg0);
                actor_list_remove(atst->sideNode, arg0);
                if (atst->radarNode != 0xFFFF) {
                    actor_list_remove(atst->radarNode, arg0);
                }
                actor_list_add(g_ObjListMisc, arg0);
                Actor_ApplyFlags(atst->actor->destroyed[2], atst->actor->destroyed[3], atst->actor->destroyed[0],
                              atst->actor->destroyed[1], atst->actor->destroyed[4], atst->actor->destroyed[5]);
                Ai_CountMode1(arg0);
                ai_clear_target(atst->ai);
                actor_entry_mark_dead(arg0);
                if (atst->center != 0xFFFF) {
                    actor_destroy(atst->center);
                    atst->center = 0xFFFF;
                }
                if (atst->turnSoundOn == 1) {
                    atst->turnSoundOn = 0;
                    _sndRemoveEmitter(&atst->turnSound);
                }
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    case MSG_NOTE: {
        NoteMsg *ev = (NoteMsg *)arg2;
        switch (ev->kind) {
        case NOTE_PATH_WAIT:
            atst->waitFlag = ev->f9;
            atst->waitFlagValue = ev->fA;
            atst->waitCounter = ev->f8;
            atst->waitCount = ev->f4;
            atst->waitTime = ev->u.f;
            atst->request = 1;
            break;
        case NOTE_CLIP_SPEED:
            atst->clipLength = 1.0f / (ev->u.f * atst->stride);
            asys_SetLength(atst->animObj, atst->clipLength);
            break;
        case NOTE_WALK:
            atst->request = 2;
            break;
        case NOTE_SIDE:
            if (ai_get_hp(atst->ai) > 0) {
                actor_list_remove(atst->targetNode, arg0);
                atst->targetNode = actor_list_add(g_ObjListIds[(ev->u.i == 1) ? (0x2E / 2) : (0x2C / 2)], arg0);
                actor_list_remove(atst->sideNode, arg0);
                atst->sideNode = actor_list_add(g_ObjListIds[(ev->u.i == 1) ? (0xE / 2) : (0x12 / 2)], arg0);
                if (atst->radarNode != 0xFFFF) {
                    actor_list_remove(atst->radarNode, arg0);
                    if (atst->actor->in_radar != 0) {
                        atst->radarNode = actor_list_add(g_ObjListIds[(ev->u.i == 1) ? (0x1A / 2) : (0x18 / 2)], arg0);
                    }
                }
                Ai_SetMode(atst->ai, ev->u.i);
            }
            break;
        default:
            break;
        }
        break;
    }
    case MSG_FORWARD_HIT:
        Ai_ForwardHit(arg0, arg2);
        break;
    default:
        break;
    }
    return 1;
}

void PlayerAtst_Reset(void *arg0, s16 arg1) {
    extern GameInfoFlags g_GameInfo;
    extern CraftVarsReset g_PlayerCraftVars[];

    CraftVarsReset *cv = &g_PlayerCraftVars[0];
    cv->statusFlags = arg1;
    cv->craftType = 0;
    Craft_InitSpeed(cv);
    cv->health = 150.0f;
    cv->maxHealth = 150.0f;
    cv->rollImpulse = 0.0f;
    cv->pitchImpulse = 0.0f;
    cv->turnDamping = 0.0f;
    cv->yawRate = 0.0f;
    cv->pitchRate = 0.0f;
    cv->rollRate = 0.0f;
    cv->speed = 2.625f;
    cv->targetSpeed = 2.625f;
    cv->accelStep = 0.11875f;
    cv->decelStep = 0.11875f;
    cv->turnScale = 1.4f;
    cv->bankTurnGain = 1.8f;
    cv->ceilingHeight = 15.0f;
    cv->hoverHeight = 10.0f;
    cv->groundFollowScale = 1.0f;
    cv->rollGain = -40.0f;
    cv->pitchGain = -40.0f;
    cv->yawGain = 35.0f;
    cv->bankLimit = 35.0f;
    cv->pitchLimit = 35.0f;
    cv->pitchRecoverRate = 0.75f;
    cv->levelRate = 3.0f;
    cv->hitRollKick = 20.0f;
    cv->rollImpulseDecay = 10.0f;
    cv->rollImpulseLimit = 60.0f;
    cv->hitPitchKick = 10.0f;
    cv->pitchImpulseDecay = 5.0f;
    cv->pitchImpulseLimit = 40.0f;
    cv->deadzoneX = 0.2f;
    cv->deadzoneY = 0.15f;
    cv->gunIndex = 0;
    cv->refireTimer = 0.0f;
    cv->secondaryTimer = 0.0f;
    cv->refireDelay = 0.0f;
    cv->refireDelayMulti = 0.0f;
    cv->secondaryDelay = 0.0f;
    cv->walkerMode = 4;
    g_GameInfo.fC &= ~0x01000000;
    cv->secondaryType = hud_target_craft_state(0);
}

s32 PlayerAtst_Fire(GunObj *arg0, s32 arg1) {
    extern TargetGameObj *Obj_Get(u16);
    extern void hob_inst_get_hardpoint(s32, void *, s32, ObjPoseMtx *, s32, s32);
    extern void coll_model_world_center_get(s32, ObjPoseMtx *);
    extern void sndAddEmitter(void *, GunObj *, Vec3f *, f32, f32, s32, s32, s32, s32);

    ObjPoseMtx mat;
    Vec3f params = { 1.0f, 1.0f, 1.5f };
    SearchQuery query;
    u8 types[2];
    ObjPoseMtx target_mat;
    Vec3f aim;
    Quat q;

    types[0] = 0xE;
    types[1] = 0xFF;
    if (arg1 == 0) {
        hob_inst_get_hardpoint(arg0->model, "a", 0, &mat, 0, 0);
    } else {
        hob_inst_get_hardpoint(arg0->model, "b", 0, &mat, 0, 0);
    }
    arg0->recoilT = 0;
    mat.pos.x -= mat.fwd.x * 0.2f;
    mat.pos.y -= mat.fwd.y * 0.2f;
    mat.pos.z -= mat.fwd.z * 0.2f;
    query.pos = mat.pos;
    query.fwd = mat.fwd;
    query.coneDeg = 6.0f;
    query.maxRange = 15.0f;
    query.minRange = 0;
    query.types = types;
    query.self_id = arg0->obj_id;
    query.skipFlag100 = 0;
    if (spatial_cone_query_entities(&query) == 0) {
        weapon_fire_projectile(3, arg0->obj_id, &mat, &params, 1, 10.0f, 1.0f);
    } else {
        TargetGameObj *obj = Obj_Get(query.hit_id);
        f32 max_ang = 3.5f;
        f32 ang;
        if (obj->model == 0) {
            target_mat = *obj->vars;
        } else {
            target_mat = *obj->vars;
            coll_model_world_center_get(obj->model, &target_mat);
        }
        ai_predict_target_pos(&mat, &target_mat, 10.0f, &aim);
        target_mat.pos = aim;
        ang = pose_angle_and_axis_to_point(&mat, &target_mat, &aim);
        if (fabs((f64)ang) > (f64)0.01f) {
            if (ang > max_ang) {
                ang = max_ang;
            } else if (ang < -max_ang) {
                ang = -max_ang;
            }
            drive_trig_pair_step(&q, &aim, ang);
            quat_rotate_vector(&q, &mat.fwd, &mat.fwd);
            quat_rotate_vector(&q, &mat.up, &mat.up);
        }
        weapon_fire_projectile(3, arg0->obj_id, &mat, &params, 1, 10.0f, 1.0f);
    }
    sndAddEmitter(NULL, arg0, &arg0->vel, 20.0f, 0.4f, 0, 0xC, 0x78, 0x28);
    return 0;
}

u8 PlayerAtst_IsBlocked(VehicleObj *arg0, f32 arg1) {
    extern ObjRef *Obj_Get(u16);
    extern f32 World_GetHeight(f32, f32, void *, void *);

    RayHit hit;
    Vec3f p;
    Vec3f d;
    Iter iter;
    u16 id;
    void *inst;

    if (arg0->speed >= 0.0f) {
        p.x = arg0->pos.x + arg0->fwd.x;
        p.z = arg0->pos.z + arg0->fwd.z;
    } else {
        f32 nx = -arg0->fwd.x;
        p.x = arg0->pos.x + nx;
        { f32 nz = -arg0->fwd.z; p.z = arg0->pos.z + nz; }
    }
    if (World_GetHeight(p.x, p.z, &g_HeightCache, NULL) < 0.8f) {
        return 1;
    }
    p = arg0->pos;
    p.y -= 0.12f;
    d.x = arg0->fwd.x * 0.2f;
    d.y = arg0->fwd.y * 0.2f;
    d.z = arg0->fwd.z * 0.2f;
    if (arg0->speed < 0.0f) {
        d.x = -d.x;
        d.y = -d.y;
        d.z = -d.z;
    }
    for (id = actor_list_iter_begin(g_ObjListSolid, &iter); id != 0xFFFF; id = List_Next(&iter)) {
        if (id != arg0->obj_id) {
            inst = Obj_Get(id)->inst;
            if (inst != NULL && coll_ray_vs_model(inst, &p, &d, &hit) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

void PlayerAtst_Control(AtstData *arg0, f32 arg1) {
    extern f32 World_GetHeight(f32, f32, s32 *, s32);
    extern void sndAddEmitter(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
    extern PadState g_PadStates[];

    s32 fire_pad = 0;

    u16 held = g_PadStates[0].held;
    if (!(held & g_CtrlBindings[0].btn_aim)) {
        f32 sy = g_CtrlAxes[0].y;
        f32 sx = g_CtrlAxes[0].x;
        if (arg0->aim_cd == 0.0f) {
            if (((u32)arg0 << 1) & 1U) {
                arg0->speed.f = sx - arg1;
            }
            {
                f64 lim;
                do { lim = (f64)0.1f; } while (0);
                if (fabs((f64)sy) < lim) {
                    sy = 0.0f;
                }
            }
            arg0->speed.f = sy * ((held & g_CtrlBindings[0].btn_run) ? 5.0f : 3.0f);
        } else {
            arg0->aim_cd -= arg1;
            if (arg0->aim_cd < 0.0f) {
                arg0->aim_cd = 0.0f;
            }
        }
        if (arg0->blk_fwd != 0 && arg0->speed.f > 0.0f) {
            arg0->speed.raw = 0;
        } else if (arg0->blk_back != 0 && arg0->speed.f < 0.0f) {
            arg0->speed.raw = 0;
        } else if (arg0->speed.f > 0.0f && arg0->blk_back != 0) {
            arg0->blk_back = 0;
        } else if (arg0->speed.f < 0.0f && arg0->blk_fwd != 0) {
            arg0->blk_fwd = 0;
        }
        if (PlayerAtst_IsBlocked(arg0, arg1)) {
            if (arg0->speed.f > 0.0f) {
                arg0->blk_fwd = 1;
            } else if (arg0->speed.f < 0.0f) {
                arg0->blk_back = 1;
            }
            arg0->speed.f = 0.0f;
        }
        if (fabs((f64)arg0->speed.f) > 0.05000000074505805) {
            Quat q;
            quat_from_unit_axis_angle(&q, &arg0->up, g_CtrlAxes[0].x * sy);
            quat_rotate_vector(&q, &arg0->fwd, &arg0->fwd);
            quat_rotate_vector(&q, &arg0->up, &arg0->up);
            pose_orthonormalize_clamp(arg0);
        }
        if (g_Pad1Connected != 1) {
            arg0->target_yaw = 0.0f;
            arg0->target_pitch = 0.0f;
        } else {
            arg0->target_yaw = g_CtrlAxes[1].x * 80.0f;
            arg0->target_pitch = g_CtrlAxes[1].y * -30.0f;
            fire_pad = 1;
        }
    } else {
        if (arg0->blk_fwd != 0 && arg0->speed.f > 0.0f) {
            arg0->speed.raw = 0;
        } else if (arg0->blk_back != 0 && arg0->speed.f < 0.0f) {
            arg0->speed.raw = 0;
        } else if (arg0->speed.f > 0.0f && arg0->blk_back != 0) {
            arg0->blk_back = 0;
        } else if (arg0->speed.f < 0.0f && arg0->blk_fwd != 0) {
            arg0->blk_fwd = 0;
        }
        if (PlayerAtst_IsBlocked(arg0, arg1)) {
            if (arg0->speed.f > 0.0f) {
                arg0->blk_fwd = 1;
            } else if (arg0->speed.f < 0.0f) {
                arg0->blk_back = 1;
            }
            arg0->speed.f = 0.0f;
        }
        if (arg0->auto_step != 0) {
            arg0->speed.f = 0.0f;
        }
        arg0->target_yaw = g_CtrlAxes[fire_pad].x * 80.0f;
        arg0->target_pitch = g_CtrlAxes[fire_pad].y * -30.0f;
        arg0->aim_cd = 0.06f;
    }

    if (arg0->speed.f == 0.0f) {
        arg0->auto_step = 0;
        arg0->aim_cd = 0.0f;
        if (arg0->anim_t > 0.83f || arg0->anim_t < 0.36f) {
            if (arg0->anim_t > 0.13f && arg0->anim_t < 0.36f) {
                arg0->speed.f = -2.0f;
                arg0->auto_step = 1;
            } else if (arg0->anim_t > 0.83f) {
                arg0->speed.f = 2.0f;
                arg0->auto_step = 1;
            }
        } else {
            if (arg0->anim_t <= 0.83f && arg0->anim_t > 0.6f) {
                arg0->speed.f = -2.0f;
                arg0->auto_step = 1;
            } else if (arg0->anim_t < 0.53f) {
                arg0->speed.f = 2.0f;
                arg0->auto_step = 1;
            }
        }
    }

    if (arg0->speed.f > 0.5f) {
        if (arg0->anim_t >= 0.0176f && arg0->anim_t < 0.16f && arg0->step_b == 0) {
            arg0->step_b = 1;
            sndAddEmitter(0, &arg0->pos, &arg0->vel, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
            arg0->step_a = 0;
        } else if (arg0->anim_t >= 0.16f && arg0->anim_t < 0.545f && arg0->step_a == 0) {
            arg0->step_a = 1;
            sndAddEmitter(0, &arg0->pos, &arg0->vel, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
            arg0->step_b = 0;
        } else if (arg0->anim_t >= 0.545f && arg0->anim_t < 0.625f && arg0->step_b == 0) {
            arg0->step_b = 1;
            sndAddEmitter(0, &arg0->pos, &arg0->vel, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
            arg0->step_a = 0;
        } else if (arg0->anim_t >= 0.625f && arg0->anim_t < 1.0f && arg0->step_a == 0) {
            arg0->step_a = 1;
            sndAddEmitter(0, &arg0->pos, &arg0->vel, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
            arg0->step_b = 0;
        }
    } else if (arg0->speed.f < -0.5f) {
        if (arg0->anim_t < 1.0f && arg0->anim_t > 0.625f && arg0->step_a == 0) {
            arg0->step_a = 1;
            sndAddEmitter(0, &arg0->pos, &arg0->vel, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
            arg0->step_b = 0;
        } else if (arg0->anim_t < 0.59f && arg0->anim_t > 0.545f && arg0->step_b == 0) {
            arg0->step_b = 1;
            sndAddEmitter(0, &arg0->pos, &arg0->vel, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
            arg0->step_a = 0;
        } else if (arg0->anim_t < 0.53f && arg0->anim_t > 0.16f && arg0->step_a == 0) {
            arg0->step_a = 1;
            sndAddEmitter(0, &arg0->pos, &arg0->vel, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
            arg0->step_b = 0;
        } else if (arg0->anim_t < 0.12f && arg0->anim_t > 0.0176f && arg0->step_b == 0) {
            arg0->step_b = 1;
            sndAddEmitter(0, &arg0->pos, &arg0->vel, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
            arg0->step_a = 0;
        }
    }

    if (arg0->yaw != arg0->target_yaw) {
        arg0->yaw += (arg0->target_yaw - arg0->yaw) * arg1 * 3.0f;
    }
    if (arg0->pitch != arg0->target_pitch) {
        arg0->pitch += (arg0->target_pitch - arg0->pitch) * arg1 * 3.0f;
    }

    if (arg0->speed.f > 0.0f) {
        arg0->anim_rate = 1.0f / (arg0->speed.f * arg0->inv_scale);
        asys_SetLength(arg0->anim_inst, arg0->anim_rate);
        arg0->anim_t += arg1 / arg0->anim_rate;
        if (arg0->anim_t > 1.0f) {
            arg0->anim_t -= 1.0f;
        }
        asys_SetTime(arg0->anim_inst, arg0->anim_t * arg0->anim_rate);
    } else if (arg0->speed.f < 0.0f) {
        arg0->anim_rate = -1.0f / (arg0->speed.f * arg0->inv_scale);
        asys_SetLength(arg0->anim_inst, arg0->anim_rate);
        arg0->anim_t -= arg1 / arg0->anim_rate;
        if (arg0->anim_t < 0.0f) {
            arg0->anim_t += 1.0f;
        }
        asys_SetTime(arg0->anim_inst, arg0->anim_t * arg0->anim_rate);
    }

    arg0->vel.x = arg0->fwd.x * arg0->speed.f * 0.1f;
    arg0->vel.y = arg0->fwd.y * arg0->speed.f * 0.1f;
    arg0->vel.z = arg0->fwd.z * arg0->speed.f * 0.1f;
    arg0->pos.x += arg0->vel.x * arg1;
    arg0->pos.z += arg0->vel.z * arg1;
    arg0->pos.y = World_GetHeight(arg0->pos.x, arg0->pos.z, &g_HeightCache, 0);

    if (arg0->fire_cd != 0.0f) {
        arg0->fire_cd -= arg1;
        if (arg0->fire_cd < 0.0f) {
            arg0->fire_cd = 0.0f;
        }
    }
    if (arg0->fire_cd == 0.0f && ((g_PadStates[fire_pad].held & g_CtrlBindings[fire_pad].btn_fire) || arg0->fire_side == 1)) {
        PlayerAtst_Fire(arg0, arg0->fire_side);
        arg0->fire_side ^= 1;
        arg0->fire_cd = (arg0->fire_side != 0) ? 0.1f : 0.4f;
    }

    if (arg0->recoil_t < 1.0f) {
        arg0->recoil_t += arg1 * 5.0f;
        if (arg0->recoil_t > 1.0f) {
            arg0->recoil_t = 1.0f;
            arg0->recoil_z = 0.0f;
            return;
        }
        if (arg0->recoil_t < 0.2f) {
            arg0->recoil_z = arg0->recoil_t * 5.0f;
        } else {
            arg0->recoil_z = 1.0f - (arg0->recoil_t - 0.2f) * 1.25f;
        }
    }
}

static __inline__ void call_47084(s32 a, f32 s, f32 d, f32 *p) {
    extern void Camera_UpdateCraft(s32, f32, f32, Mat3x4 *, f32, f32);
    extern Mat3x4 g_PlayerOrientMtx;
 f32 dt = *p; if (((u32)p << 1) & 1U) { dt = 0.0f; } Camera_UpdateCraft(a, s, s, &g_PlayerOrientMtx, d, dt); }


s32 PlayerAtst_Handler(ObjHandle *arg0, u16 arg1, void *arg2) {
    extern void actor_list_add(u16, ObjHandle *);
    extern Mat3x4 g_PlayerOrientMtx;
    extern PlayerAtstModelInst *hob_inst_create(const char *);
    extern void hob_inst_destroy(PlayerAtstModelInst *);
    extern void Model_Draw(s32, PlayerAtstModelInst *, PhysState *, f32);
    extern PartInst *hob_inst_find_node_by_name(PlayerAtstModelInst *, const char *, PartDef **);
    extern void hob_inst_release_slot(PlayerAtstModelInst *);
    extern void pose_to_mtx34_scaled(Mat3x4 *, PhysState *, f32);
    extern void Shockwave_Spawn(PlayerAtstVars *);
    extern void coll_model_world_center_get(PlayerAtstModelInst *, Vec3f *);
    extern ShadowCfg *shadow_mesh_alloc(f32, f32, s32);
    extern void shadow_mesh_submit(s32, s32, PhysState *, ShadowCfg *);
    extern void dust_cloud_emitter_spawn(Vec3f *, s32, f32, f32, f32, f32);
    extern s32 asys_Create(s32, s32);
    extern void sndAddEmitter(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
    extern s32 AnimSystem_Load(const char *);
    extern u8 g_atst_lod_dist_hires[];
    extern GlobalFlags g_GameInfo;
    extern u16 g_PadStates;
    extern Player0Craft g_PlayerCraftVars;

    PlayerAtstVars *data = arg0->data;
    Vec3f hit_pos;
    union { FireFxInit fx; Mat3x4 rot; } u;
    Vec3f center;
    Mat3x4 tmp;

    if (arg1 != 2 && (g_LoopFlags & 4)) {
        return 1;
    }
    {
        Player0Craft *pc = &g_PlayerCraftVars;
        switch (arg1) {
        case MSG_CREATE: {
            ShadowCfg *sh;
            f32 rate;
            data->saved_cam = heap_alloc(0x168, 0);
            c_memcpy(data->saved_cam, g_craft_cam_table_xwing, 0x168);
            c_memcpy(g_craft_cam_table_xwing, g_player_atst_cam_cfg, 0x168);
            data->saved_btn = g_CtrlBindings[0].btn;
            pc = &g_PlayerCraftVars;
            g_CtrlBindings[0].btn = 0;
            data->saved_flag = ((g_GameInfo.flags & 0x80) != 0);
            g_GameInfo.flags &= ~0x80;
            g_PlayerCraftVars.model = hob_inst_create("atst");
            data->model = g_PlayerCraftVars.model;
            g_PlayerCraftVars.model->cb = g_atst_lod_dist_hires;
            pc->id_b6 = arg0->id;
            arg0->model_ptr = g_PlayerCraftVars.model;
            arg0->pos_ptr = &pc->phys;
            ((u16 *)pc)[-1] = arg0->id;
            pc->player_idx = 0;
            Craft_PlaceAtStart(&pc->model, NULL);
            PlayerAtst_Reset(data, 1);
            actor_list_add(g_ObjListIds[1], arg0);
            actor_list_add(g_ObjListIds[0x1C / 2], arg0);
            data->scale = (1.0f / data->model->def->radius_inv_base) * 0.2f;
            sh = shadow_mesh_alloc(0.18f, 0.18f, 0xA);
            sh->f14 = 1.0f;
            sh->f10 = 0;
            sh->f4 = -0.08f;
            sh->f18 = 0.5f;
            pc->shadow = sh;
            data->part1 = hob_inst_find_node_by_name(data->model, "atst_hed", &data->part1_def);
            data->part2 = hob_inst_find_node_by_name(data->model, "atst_chn", &data->part2_def);
            data->yaw = 0.0f;
            data->pitch = 0.0f;
            data->speed = 0.1f;
            data->obj_id = arg0->id;
            data->fAA = 1;
            data->inv_scale = 0.5f / data->scale;
            data->hp = 0x28;
            data->recoil_t = 1.0f;
            data->recoil_z = 0.0f;
            data->fire_cd = 0.0f;
            data->fire_side = 0;
            data->f68 = 0.0f;
            data->f6C = 0.0f;
            data->f64 = 0.0f;
            data->fA3 = 0;
            data->fA2 = 0;
            data->fAB = 0;
            data->fire_obj = 0xFFFF;
            data->fAE = 0;
            data->f9F = 0;
            data->anim_idx = 0;
            data->anims[0] = AnimSystem_Load("imp_stuff/atst_walk");
            data->anims[1] = 0;
            data->anims[2] = 0;
            data->anim_inst = asys_Create(data->model->skel, data->anims[data->anim_idx]);
            data->anim_f84 = asys_EnableTrack(data->anim_inst, 0);
            rate = 1.0f / (data->speed * data->inv_scale);
            data->anim_t = 0.0f;
            data->anim_rate = rate;
            asys_SetLength(data->anim_inst, rate);
            asys_SetTime(data->anim_inst, 0.0f);
            actor_entry_clear_dead(arg0);
            arg0->flags |= 0xC0;
            data->phys = pc->phys;
            return 1;
        }
        case MSG_RESET:
            Craft_PlaceAtStart(&pc->model, &pc->phys);
            PlayerAtst_Reset(data, 0x40);
            hud_target_entry_reset();
            return 1;
        case MSG_DESTROY:
            c_memcpy(g_craft_cam_table_xwing, data->saved_cam, 0x168);
            heap_free(data->saved_cam);
            g_CtrlBindingsAtstSavedBtn = data->saved_btn;
            if (data->saved_flag != 0) {
                g_GameInfo.flags |= 0x80;
            }
            heap_free(pc->shadow);
            hob_inst_destroy(pc->model);
            hud_target_emitter_cleanup();
            return 1;
        case MSG_UPDATE: {
            f32 *pdt = (f32 *)arg2;
            g_PadStates &= 0xF0FF;
            g_GameInfo.flags &= ~0x80;
            if (data->hp > 0) {
                PlayerAtst_Control(data, *(f32 *)arg2);
            }
            pc->phys = data->phys;
            call_47084(0, 0.046875f, 1.0f, pdt);
            return 1;
        }
        case MSG_HIT: {
            HitArg *hit = (HitArg *)arg2;
            if (hit->hit_ptr != 0) {
                fx_predict_position(hit->hit_ptr, 0, &hit_pos, -0.1f);
                Sfx_SpawnSmokePuff(&hit_pos, 0.05f, 0.2f);
                ion_spark_spawn(&hit_pos, 0.2f);
            }
            if (data->hp > 0) {
                data->hp -= hit->dmg;
                if (data->hp <= 0) {
                    coll_model_world_center_get(data->model, &center);
                    center.y -= 0.12f;
                    Shockwave_Spawn(data);
                    dust_cloud_emitter_spawn(&center, 0xFFFF, 1.2f, 0.5f, 0.6f, 10.0f);
                    ion_spark_spawn(&center, 3.0f);
                    sndAddEmitter(0, &data->phys.pos, &data->phys.vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
                    fx_random_dir_toward_camera(0, &u.fx.vel, 0.0f, 5, -0xF, 1);
                    u.fx.f2C = 180.0f;
                    u.fx.f24 = -0.05f;
                    u.fx.f1C = 0.5f;
                    u.fx.f20 = 0.0f;
                    u.fx.f28 = 0.0f;
                    u.fx.vel.x *= -2.0f;
                    u.fx.vel.y *= -2.0f;
                    u.fx.vel.z *= -2.0f;
                    u.fx.f14 = 4.0f;
                    u.fx.f18 = -3.0f;
                    data->fire_obj = SfxObj_Detach(&u.fx, arg0, "atst_hed");
                    g_LoopEvents |= 2;
                }
            }
            if (hit->obj_id != 0xFFFF) {
                actor_destroy(hit->obj_id);
            }
            return 1;
        }
        case MSG_PIECE_LANDED:
            *(u16 *)arg2 = 0xFFFF;
            return 1;
        case MSG_DRAW: {
            DrawArg *da = (DrawArg *)arg2;
            if (data->hp > 0) {
                PartDef *pd;
                Mat3x4 *pm;

                asys_Apply(data->anim_inst);
                pm = &data->part1->mat;
                sincos_rotate_buffer_apply(&u.rot, -data->pitch);
                rot_matrix_angle_neg_call(&u.rot, data->yaw);
                c_memcpy(&tmp, pm, 0x30);
                hal_MtxMul(&tmp, &u.rot, pm);

                pd = data->part2_def;
                pm = &data->part2->mat;
                hal_MtxIdentity(pm);
                if (pd->flags & 1) {
                    vec3_add_inplace(pm, -pd->pivot.x, -pd->pivot.y, -pd->pivot.z);
                }
                if (pd->flags & 2) {
                    matrix_scale_mul(pm, pd->scale.x, pd->scale.y, pd->scale.z);
                }
                if (pd->flags & 4) {
                    quat_to_matrix_convert_b(pm, pd->rot);
                }
                vec3_add_inplace(pm, 0.0f, 0.0f, data->recoil_z * 8.0f);
                if ((pd->flags & 9) == 9) {
                    vec3_add_inplace(pm, pd->trans.x + pd->pivot.x, pd->trans.y + pd->pivot.y, pd->trans.z + pd->pivot.z);
                } else if ((pd->flags & 9) == 8) {
                    vec3_add_inplace(pm, pd->trans.x, pd->trans.y, pd->trans.z);
                } else if (pd->flags & 1) {
                    vec3_add_inplace(pm, pd->pivot.x, pd->pivot.y, pd->pivot.z);
                }
            }
            pose_to_mtx34_scaled(&pc->model->mat, &pc->phys, 0.2f);
            pose_to_mtx34_scaled(&g_PlayerOrientMtx, &pc->phys, 1.0f);
            hob_inst_release_slot(pc->model);
            if (!(pc->flags & 0x100)) {
                if (g_Viewports[pc->player_idx].view->mode != 3) {
                    Model_Draw(da->f0, pc->model, &pc->phys, 1.0f);
                    if (data->fire_obj != 0xFFFF) {
                        actor_send_msg(data->fire_obj, 0xE, arg2);
                    }
                    if (!(pc->flags & 0x80)) {
                        shadow_mesh_submit(da->f8, da->f0, &pc->phys, pc->shadow);
                    }
                }
                hud_target_reticle_update(0, da, &pc->phys);
            }
            return 1;
        }
        }
    }
    return 1;
}

void Atst_OnAiReset(AtstGameObj *arg0) {
    extern s32 Ai_SetMode();

    AtstVars *atst;
    AtstActor *actor;
    AtstActor *diffActor;

    atst = arg0->data;
    actor = atst->actor;
    atst->flash = 1.0f;
    atst->recoil = 0.0f;
    if (Ai_InitHealth(atst->ai, actor->health, actor) > 0) {
        atst->state = 0;
        atst->animReady = 0;
        diffActor = (AtstActor *)((u32)(g_Difficulty * 4) + (u32)actor);
        atst->trackingSpeed = diffActor->trackSpeed;
        ai_target_cone_init(atst->ai, diffActor->cone, diffActor->range, diffActor->playerCone, diffActor->playerRange);
        ai_set_weapon_slot(atst->ai, actor->gunPeriod, actor->gunPause, actor->gunShots, actor->gunVariance, &Atst_AimGun, 0, 10.0f, 15.0f, 0);
        Ai_SetMode(atst->ai, actor->side);
        return;
    }
    atst->state = 2;
}

static __inline__ void call_47084_c45c8(f32 d1, f32 z, f32 dt) {
    extern s32 g_PlayerOrientMtx;
    extern void Camera_UpdateCraft(s32, f32, f32, void *, f32, f32);

    Camera_UpdateCraft(0, d1, d1, &g_PlayerOrientMtx, z, dt);
}

void PlayerAtst_UpdateCamera(PlayerAtstCamVars *vars, f32 dt) {
    f32 zoom = 1.0f;

    if (dt > 0.0f) {
        if (vars->speed > 2.296875f) {
            zoom = vars->speed * 0.5f;
        }
    }
    zoom = 1.0f;
    call_47084_c45c8(0.046875f, zoom, dt);
}
