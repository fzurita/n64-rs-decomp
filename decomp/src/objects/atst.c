/* Merged Pure-C TU: ovl0/hud/hud_radar_arrow (13 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"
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
    f32 q[4];
} Quat;
typedef struct {
    u8 pad0[0x198];
    u16 obj_id;
} ObjAI;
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
    union {
        f32 f;
        s32 raw;
    } heightShift;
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
    f32 pathStart;
    s32 side;
    s32 in_radar;
    s32 wreck;
    s32 targetMode1;
    s32 targetMode2;
    f32 cone;
    f32 range;
    f32 trackSpeed;
    f32 playerCone;
    f32 playerRange;
    f32 gunPeriod;
    f32 gunPause;
    f32 gunShots;
    f32 gunVariance;
    f32 aimTurn[1];
} AtstActor;
typedef struct {
    u8 pad0[2];
    u8 noHealth;
} AppearObj;
typedef struct {
    F5_PTR_CELL(u8) name;
    F5_PTR_CELL(AppearObj) appearObj;
    F5_PTR_CELL(Vec3f) appearPos;
    F5_PTR_CELL(AtstActor) cloneParam;
} SpawnAltParams;
typedef struct {
    union {
        s32 i;
        f32 f;
    } u;
    s32 waitCount;
    u8 waitCounter;
    u8 waitFlag;
    u8 waitFlagValue;
    u8 padB[0x18 - 0xB];
    u8 kind;
} NoteMsg;
typedef struct {
    u8 pad0[0x28];
    Mat3x4 view;
} ViewportCam;
typedef struct {
    ObjFrame body;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(AtstActor) actor;
    F5_PTR_CELL(ObjAI) ai;
    F5_PTR_CELL(ModelNode) tnode_Body;
    F5_PTR_CELL(ModelNode) tnode_Guns;
    F5_PTR_CELL(NodeInfo) headInfo;
    F5_PTR_CELL(NodeInfo) gunsInfo;
    F5_PTR_CELL(ShadowObj) shadow;
    f32 radius;
    f32 scale;
    f32 yaw;
    f32 pitch;
    f32 trackingSpeed;
    union {
        f32 f;
        s32 raw;
    } flash;
    f32 recoil;
    f32 gunHeight;
    u16 objNode;
    u16 targetNode;
    u16 pad74;
    u16 sideNode;
    u16 radarNode;
    u16 center;
    s8 animReady;
    s16 clip;
    F5_PTR_CELL(void) animData[3];
    s32 animObj;
    s32 animTrack;
    union {
        f32 f;
        s32 raw;
    } phase;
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
    u8 turnSound[0x44];
    u8 turnSoundOn;
    u8 farTicks;
    u8 state;
    u8 soundIndex;
} AtstVars;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    f32 coneDeg;
    f32 maxRange;
    s32 minRange;
    F5_PTR_CELL(u8) types;
    u16 self_id;
    s8 skipFlag100;
    u16 hit_id;
    u8 pad2E[0x70 - 0x2E];
} SearchQuery;
typedef struct {
    s32 a;
    s32 b;
} Iter;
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
    ObjFrame phys;
    F5_PTR_CELL(ModelInst) model;
    F5_PTR_CELL(ModelNode) part1;
    F5_PTR_CELL(ModelNode) part2;
    F5_PTR_CELL(NodeInfo) part1_def;
    F5_PTR_CELL(NodeInfo) part2_def;
    f32 scale;
    f32 yaw;
    f32 pitch;
    union {
        f32 f;
        s32 raw;
    } recoil_t;
    f32 recoil_z;
    f32 fire_cd;
    u8 fire_side;
    union {
        f32 f;
        s32 raw;
    } speed;
    f32 aim_cd;
    f32 target_yaw;
    f32 target_pitch;
    u8 pad70[2];
    u16 obj_id;
    F5_PTR_CELL(void) anims[3];
    s32 anim_inst;
    s32 anim_track;
    f32 anim_t;
    f32 anim_rate;
    f32 inv_scale;
    u8 pad94[0xB];
    s8 anim_ready;
    s16 anim_idx;
    u8 blk_fwd;
    u8 blk_back;
    F5_PTR_CELL(void) saved_cam;
    u16 saved_btn;
    u8 step_a;
    u8 step_b;
    u16 fire_obj;
    u8 auto_step;
    u8 saved_flag;
    s32 hp;
} PlayerAtstVars;
typedef struct {
    s32 ownerInfo;
    s32 nodeName;
    Vec3f vel;
    f32 gravity;
    f32 life;
    f32 bounce;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 spin;
} FireFxInit;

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
extern F5_PTR_CELL(ViewportCam) g_ViewCamera;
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
extern PlayerView g_Viewports[];
extern u8 g_ExpansionPakPresent[1];
extern s32 g_atst_lod_dist_hires;
extern GameInfo g_GameInfo;
extern PadState g_PadStates[];
extern CraftVars g_PlayerCraftVars[];
extern Mat3x4 g_PlayerOrientMtx;

extern void Ai_SetMode(void *, s32);
extern void *AnimSystem_Load(const char *);
extern void Camera_UpdateCraft(s32, f32, f32, void *, f32, f32);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void *Obj_Get(u16);
extern s16 Rand_Next(void);
extern void Shockwave_Spawn(void *);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern u16 actor_list_add(u16, void *);
extern s32 asys_Create(void *, void *);
extern void coll_model_world_center_get(void *, void *);
extern u16 dust_cloud_emitter_spawn(Vec3f *, u16, f32, f32, f32, f32);
extern void *hob_inst_create(const char *);
extern void hob_inst_destroy(void *);
extern void *hob_inst_find_node_by_name(void *, const char *, void *);
extern s32 hob_inst_get_hardpoint(void *, void *, s32, void *, void *, s32);
extern void hob_inst_release_slot(void *);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, void *, void *);
extern s32 sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);

extern void ai_turn_toward_lead_target(void *, Mat3x4 *, f32, f32);
extern u8 ai_check_line_of_fire(void *, Mat3x4 *, void *, f32 *);
extern void ai_set_weapon_sub_delay(void *, f32, s32);
extern void ai_apply_aim_spread(void *, Mat3x4 *, s32);
extern u16 ai_fire_projectile(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void hal_MtxTransformPoint(Mat3x4 *, Vec3f *, Vec3f *);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void hal_MtxInverse(Mat3x4 *, Mat3x4 *);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void sincos_rotate_buffer_apply(void *, f32);
extern void rot_matrix_angle_fill_b(Mat3x4 *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 vec3_length(Vec3f *);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 hal_VecNormalizeTo(void *, void *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void sndAddEmitterEx(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern s32 _sndRemoveEmitter(void *);
extern u8 ai_has_valid_target(void *);
extern u8 ai_is_target_in_cone(void *);
extern void * ai_get_target_pose(void *, void *);
extern f64 fabs(f64);
extern void ion_spark_spawn(Vec3f *, f32);
extern void shadow_spawn_static_decal(AtstVars *, f32, f32, s32);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void Sfx_SpawnDebris(Vec3f *, Vec3f *, f32, f32, f32);
extern void shockwave_spawn(s32, Vec3f *, void *, void *, f32, f32, f32, f32);
extern void asys_Free(s32);
extern void asys_DisableTrack(s32);
extern void Ai_SaveState(ObjAI *, AtstActor *);
extern s32 asys_EnableTrack(s32, s32);
extern void asys_SetLength(s32, f32);
extern float fabsf(float);
extern void heap_free(void *);
extern void hal_MtxMul(void *, void *, void *);
extern void hal_MtxIdentity(void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void rot_matrix_angle_fill(void *, f32);
extern void hal_MtxSetScale(void *, f32, f32, f32);
extern void quat_to_matrix_convert_b(void *, f32 *);
extern void c_memcpy(void *, void *, s32);
extern void actor_list_remove(u16, GameObj *);
extern void actor_destroy(u16);
extern u16 Attach_CreateOffset(u16, Vec3f *);
extern void *Actor_Find(u8 *);
extern s32 level_obj_in_despawn_range(AtstVars *);
extern F5_RET_ABI(u8, s32) Model_IsVisible(void *, ModelInst *, AtstVars *, f32);
extern void pose_set_euler(AtstVars *, f32, f32, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern s32 World_LineOfSight(void *, void *, void *, void *);
extern void weapon_hit_fx_spawn(void *);
extern void spark_arc_actor_spawn(Vec3f *, u16, f32, s32);
extern void asys_SetTime(s32, f32);
extern void asys_Apply(s32);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern s32 L3d_CheckZone(void *, f32, void *);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(void *);
extern void Speech_Stub(s32);
extern s32 Ai_ForwardHit(void *, void *);
extern u8 ai_acquire_target(void *, s32, s32, f32);
extern u8 ai_is_target_in_alt_cone(void *);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern s32 ai_get_hp(void *);
extern s32 ai_sub_hp(void *, s32);
extern F5_RET_ABI(s16, s32) ai_get_faction(void *);
extern void ai_clear_target(void *);
extern void actor_entry_mark_dead(GameObj *);
extern void ai_update_weapon(void *, f32, f32, s32);
extern void Ai_CountMode1(GameObj *);
extern s32 ai_path_attach_ex(void *, void *, f32, f32, f32, f32, f32);
extern void AiMove_Update(void *, f32);
extern s32 ai_path_set_trail_params(void *, f32, u8, u8, u8, s32);
extern void ai_path_update_flags(void *, s32, s32);
extern void Craft_InitSpeed(void *);
extern u8 hud_target_craft_state(s32);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern F5_RET_ABI(u16, s32) weapon_fire_projectile(s32, u16, ObjFrame *, Vec3f *, u16, f32, f32);
extern s32 spatial_cone_query_entities(SearchQuery *);
extern f32 pose_angle_and_axis_to_point(ObjFrame *, ObjFrame *, Vec3f *);
extern void ai_predict_target_pos(ObjFrame *, ObjFrame *, f32, Vec3f *);
extern u16 List_Next(Iter *);
extern u16 actor_list_iter_begin(u16, Iter *);
extern s32 coll_ray_vs_model(void *, Vec3f *, Vec3f *, WorldHit *);
extern void pose_orthonormalize_clamp(PlayerAtstVars *);
extern void *heap_alloc(s32, s32);
extern s32 actor_send_msg(u16, u32, void *);
extern u16 Sfx_SpawnSmokePuff(void *, f32, f32);
extern void fx_random_dir_toward_camera(void *, void *, f32, s32, s32, u8);
extern void fx_predict_position(void *, void *, void *, f32);
extern u16 SfxObj_Detach(FireFxInit *, GameObj *, const char *);
extern void Craft_PlaceAtStart(void *, ObjFrame *);
extern void actor_entry_clear_dead(GameObj *);
extern void hud_target_reticle_update(s32, void *, ObjFrame *);
extern void hud_target_emitter_cleanup(void);
extern void hud_target_entry_reset(void);
extern s32 Ai_InitHealth(void *, void *, void *);
extern void ai_target_cone_init(void *, f32, f32, f32, f32);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
void Atst_OnAiReset(GameObj *gameObj);

void Atst_AdvanceAnim(AtstVars *atst, f32 dt, u8 silent) {
    u8 *kinds;
    f32 *times;
    f32 soundPhase;
    u8 idx;

    switch (atst->clip) {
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
    soundPhase = atst->soundPhase + (dt / atst->clipLength);
    atst->soundPhase = soundPhase;
    if (soundPhase > 1.0f) {
        atst->soundIndex = 0;
        atst->soundPhase = atst->phase.f;
        atst->nextSound = times[0];
    }
    if (!silent && atst->soundPhase >= atst->nextSound) {
        idx = atst->soundIndex;
        atst->soundIndex = idx + 1;
        if (kinds[idx] == 0) {
            sndAddEmitter(0, &atst->body.pos, &atst->body.vel, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
        } else {
            sndAddEmitter(0, &atst->body.pos, &atst->body.vel, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
        }
        atst->nextSound = times[atst->soundIndex];
    }
}

s32 Atst_AimGun(GameObj *wrap, s32 gunSide) {
    Mat3x4 mat;
    f32 spd;
    AtstVars *obj = F5_PTR_GET(wrap->data, AtstVars);
    f32 val;

    if (gunSide == 0) {
        hob_inst_get_hardpoint(F5_PTR_GET(obj->inst, void), "a", 0, &mat, 0, 0);
        ai_set_weapon_sub_delay(F5_PTR_GET(obj->ai, void), 1.0f / 15.0f, 0);
        obj->gunHeight = mat.m[1] - obj->body.pos.y;
        obj->flash.raw = 0;
    } else {
        hob_inst_get_hardpoint(F5_PTR_GET(obj->inst, void), "b", 0, &mat, 0, 0);
    }
    val = *(&F5_PTR_GET(obj->actor, AtstActor)->aimTurn[g_Difficulty]);
    if (val != 0.0f) {
        ai_turn_toward_lead_target(F5_PTR_GET(obj->ai, void), &mat, 10.0f, val);
    }
    ai_apply_aim_spread(F5_PTR_GET(obj->ai, void), &mat, 0);
    if (ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat, 0, &spd) == 1) {
        ai_fire_projectile(F5_PTR_GET(obj->ai, void), 3, &mat, &g_atst_shot_spread, 1, 10.0f, spd);
        sndAddEmitter(NULL, obj, &obj->body.vel, 20.0f, 0.4f, 0, 12, 120, 40);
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

void Atst_UpdateMove(AtstVars *turret, f32 dt) {
    Mat3x4 mat;
    Mat3x4 inv;
    Vec3f dir;
    Vec3f cur;
    Mat3x4 dummy_m;

    if (ai_has_valid_target(F5_PTR_GET(turret->ai, void)) == 1 && ai_is_target_in_cone(F5_PTR_GET(turret->ai, void)) == 1) {
        Vec3f *target;
        f32 ang;
        f32 max_ang;
        f32 yaw;
        f32 pitch;

        target = ai_get_target_pose(F5_PTR_GET(turret->ai, void), &dummy_m);
        pose_to_mtx34_scaled(&mat, turret, 1.0f);
        hal_MtxInverse(&inv, &mat);
        hal_MtxTransformPoint(&inv, target, &cur);
        cur.y -= turret->gunHeight;
        hal_VecNormalizeTo(&dir, &cur);
        sincos_rotate_buffer_apply(&mat, turret->pitch);
        rot_matrix_angle_neg_call(&mat, turret->yaw);
        hal_MtxTransformPoint(&mat, &g_atst_forward, &cur);
        ang = math_acos_via_asin_complement(three_component_dot_product(&cur, &dir)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3f axis;
            Quat q;
            if (ang > 5.0f && turret->turnSoundOn == 0) {
                turret->turnSoundOn = 1;
                sndAddEmitterEx(turret->turnSound, &turret->body.pos, &turret->body.vel, 8.0f, 0.5f, 7, 0x48, 1, 0x6E, 0x28);
            }
            max_ang = turret->trackingSpeed * (dt * 30.0f);
            if (ang > max_ang) {
                ang = max_ang;
            }
            hal_VecCross(&axis, &cur, &dir);
            hal_VecNormalize(&axis);
            quat_from_unit_axis_angle(&q, &axis, ang);
            quat_rotate_vector(&q, &cur, &dir);
            axis.x = dir.x;
            axis.y = 0.0f;
            axis.z = dir.z;
            yaw = signed_angle(&g_atst_forward, &axis);
            rot_matrix_angle_fill_b(&mat, -yaw);
            hal_MtxTransformPoint(&mat, &dir, &axis);
            axis.x = 0.0f;
            turret->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_atst_forward, &axis) / (vec3_length(&g_atst_forward) * vec3_length(&axis))) * 57.29578f;
            if (!(axis.y <= 0.0f)) {
                pitch = -pitch;
            }
            turret->pitch = pitch;
            if (turret->yaw > 360.0f) {
                turret->yaw = 360.0f;
            } else if (turret->yaw < -360.0f) {
                turret->yaw = -360.0f;
            }
            if (turret->pitch > 20.0f) {
                turret->pitch = 20.0f;
            } else if (turret->pitch < -20.0f) {
                turret->pitch = -20.0f;
            }
        } else {
            if (turret->turnSoundOn == 1) {
                turret->turnSoundOn = 0;
                _sndRemoveEmitter(turret->turnSound);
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

        sincos_rotate_buffer_apply(&m2, turret->pitch);
        rot_matrix_angle_neg_call(&m2, turret->yaw);
        hal_MtxTransformPoint(&m2, &g_atst_forward, &cur2);
        ang = math_acos_via_asin_complement(three_component_dot_product(&g_atst_forward, &cur2)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3f axis2;
            Quat q2;
            if (ang > 5.0f && turret->turnSoundOn == 0) {
                turret->turnSoundOn = 1;
                sndAddEmitterEx(turret->turnSound, &turret->body.pos, &turret->body.vel, 8.0f, 0.5f, 7, 0x48, 1, 0x6E, 0x28);
            }
            max_ang = turret->trackingSpeed * (dt * 30.0f);
            if (ang > max_ang) {
                ang = max_ang;
            }
            hal_VecCross(&axis2, &cur2, &g_atst_forward);
            hal_VecNormalize(&axis2);
            quat_from_unit_axis_angle(&q2, &axis2, ang);
            quat_rotate_vector(&q2, &cur2, &dir2);
            axis2.x = dir2.x;
            axis2.y = 0.0f;
            axis2.z = dir2.z;
            yaw = signed_angle(&g_atst_forward, &axis2);
            rot_matrix_angle_fill_b(&m2, -yaw);
            hal_MtxTransformPoint(&m2, &dir2, &axis2);
            axis2.x = 0.0f;
            turret->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_atst_forward, &axis2) / (vec3_length(&g_atst_forward) * vec3_length(&axis2))) * 57.29578f;
            if (!(axis2.y <= 0.0f)) {
                pitch = -pitch;
            }
            turret->pitch = pitch;
        } else {
            if (turret->turnSoundOn == 1) {
                turret->turnSoundOn = 0;
                _sndRemoveEmitter(turret->turnSound);
            }
        }
    }
}

void Atst_SwapModel(AtstVars *obj) {
    Vec3f p;
    Vec3f v;
    Vec3f center;
    Color4 color = { 0x9C, 0x52, 0x10, 0xFF };
    f32 sz;
    s32 i;
    s32 count;

    if (F5_PTR_GET(obj->animData[0], void) != NULL) {
        F5_PTR_SET(obj->animData[0], void, NULL);
        asys_DisableTrack(obj->animTrack);
        asys_Free(obj->animObj);
    }
    center = obj->body.pos;
    if (F5_PTR_GET(obj->actor, AtstActor)->wreck == 0) {
        coll_model_world_center_get(F5_PTR_GET(obj->inst, ModelInst), &center);
    }
    sz = obj->scale * 2.0f;
    ion_spark_spawn(&center, obj->radius * 4.0f);
    Shockwave_Spawn(obj);
    sndAddEmitter(NULL, obj, &obj->body.vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
    if (g_ExpansionPakPresent[0] != 0) {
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
        random_cone_dir(&p, &v, obj->radius * 0.5f, 0x3C, 0, 0);
        p.x += center.x;
        p.y += center.y;
        p.z += center.z;
        vec3_scale_random_range(&v, 3.0f, 4.0f);
        a = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
        b = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 128.0f)) + (f64)1.8f);
        c = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + (f64)0.2f);
        Sfx_SpawnDebris(&p, &v, a, b, c);
    }
    switch (F5_PTR_GET(obj->actor, AtstActor)->wreck) {
    case ATST_WRECK_MODEL:
        hob_inst_destroy(F5_PTR_GET(obj->inst, ModelInst));
        F5_PTR_SET(obj->inst, ModelInst, hob_inst_create("atstdest"));
        pose_to_mtx34_scaled(F5_PTR_GET(obj->inst, ModelInst)->local, obj, obj->scale);
        F5_PTR_SET(((GameObj *)Obj_Get(F5_PTR_GET(obj->ai, ObjAI)->obj_id))->inst, void, F5_PTR_GET(obj->inst, ModelInst));
        obj->state = 2;
        Ai_SaveState(F5_PTR_GET(obj->ai, ObjAI), F5_PTR_GET(obj->actor, AtstActor));
        break;
    case ATST_WRECK_DECAL:
        shadow_spawn_static_decal(obj, obj->scale * 1.75f, obj->scale * 2.25f, 0xC);
    default:
        obj->state = 3;
        break;
    }
}

void Atst_SwitchAnim(AtstVars *atst) {
    f32 prod;
    asys_DisableTrack(atst->animTrack);
    asys_Free(atst->animObj);
    switch (atst->request) {
    case WALKER_REQ_STOP:
        atst->clipLength = 1.0f / (atst->clipLength * atst->stride);
        atst->stride = 0.35576922f / atst->scale;
        atst->clip = 2;
        break;
    case WALKER_REQ_START:
        atst->clipLength = 1.0f / (atst->clipLength * atst->stride);
        atst->stride = 1.6818181f / atst->scale;
        atst->phase.raw = 0;
        atst->clip = 1;
        break;
    case WALKER_REQ_WALK:
        atst->clipLength = 1.0f / (atst->clipLength * atst->stride);
        atst->stride = 0.5f / atst->scale;
        atst->clip = 0;
        break;
    default:
        return;
    }
    atst->clipLength = 1.0f / (atst->clipLength * atst->stride);
    atst->animObj = asys_Create(F5_PTR_GET(F5_PTR_GET(atst->inst, ModelInst)->rootNode, void), F5_PTR_GET(atst->animData[atst->clip], void));
    atst->animTrack = asys_EnableTrack(atst->animObj, 0);
    asys_SetLength(atst->animObj, atst->clipLength);
    Atst_AdvanceAnim(atst, 10.0f, 1);
    atst->request = 0;
}

static __inline__ void update_timers(AtstVars *atst, f32 step) {
    if (atst->flash.f < 1.0f) {
        atst->flash.f += step;
        if (atst->flash.f > 1.0f) {
            atst->flash.f = 1.0f;
            atst->recoil = 0.0f;
        } else if (atst->flash.f < 0.2f) {
            atst->recoil = atst->flash.f * 5.0f;
        } else {
            atst->recoil = 1.0f - (atst->flash.f - 0.2f) * 1.25f;
        }
    }
}

static __inline__ s32 update_follow(AtstVars *atst) {
    s32 ret = 0;
    if (ai_has_valid_target(F5_PTR_GET(atst->ai, void)) == 1) {
        ObjFrame saved;
        Mat3x4 m;
        saved = atst->body;
        sincos_rotate_buffer_apply(&m, atst->pitch);
        rot_matrix_angle_neg_call(&m, atst->yaw);
        hal_MtxTransformPoint(&m, &saved.fwd, &atst->body.fwd);
        hal_MtxTransformPoint(&m, &saved.up, &atst->body.up);
        if (ai_is_target_in_alt_cone(F5_PTR_GET(atst->ai, void)) == 1) {
            ret = 1;
        }
        atst->body = saved;
    }
    return ret;
}

static __inline__ void node_mtx_begin(f32 *m, NodeInfo *info) {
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

static __inline__ void node_mtx_end(f32 *m, NodeInfo *info) {
    if ((info->flags & 9) == 9) {
        vec3_add_inplace(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
    } else if ((info->flags & 9) == 8) {
        vec3_add_inplace(m, info->trans.x, info->trans.y, info->trans.z);
    } else if (info->flags & 1) {
        vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
    }
}

s32 Atst_Handler(GameObj *gameObj, u16 msg, void *param) {
    AtstVars *atst = F5_PTR_GET(gameObj->data, AtstVars);

    switch (msg) {
    case MSG_CREATE:
    case MSG_CREATE_ALT: {
        AtstActor *a = (AtstActor *)param;
        SpawnAltParams *alt = (SpawnAltParams *)param;
        u8 *pathName;
        s32 health;
        f32 inv;

        gameObj->flags |= 0x100;
        if ((gameObj->flags & 0x20) == 0) {
            F5_PTR_SET(atst->actor, AtstActor, a);
            atst->body.pos.x = a->pos.x;
            atst->body.pos.y = a->pos.y;
            atst->body.pos.z = a->pos.z;
            pathName = F5_PTR(u8, (u32)a->path_off + F5_PTR_ADDR(a));
        } else {
            a = F5_PTR_GET(alt->cloneParam, AtstActor);
            F5_PTR_SET(atst->actor, AtstActor, a);
            if (F5_PTR_GET(alt->appearObj, AppearObj)->noHealth == 3) {
                atst->body.pos = *F5_PTR_GET(alt->appearPos, Vec3f);
                pathName = F5_PTR_GET(alt->name, u8);
            } else {
                atst->body.pos.x = 0.0f;
                atst->body.pos.y = 0.0f;
                atst->body.pos.z = 0.0f;
                pathName = (u8 *)"-";
            }
        }
        health = *(&F5_PTR_GET(atst->actor, AtstActor)->health[g_Difficulty]);
        F5_PTR_SET(atst->inst, ModelInst, hob_inst_create((health > 0) ? "atst" : "atstdest"));
        F5_PTR_SET(F5_PTR_GET(atst->inst, ModelInst)->lodDist, void, (g_ExpansionPakPresent[0] != 0) ? (void *)&g_atst_lod_dist_hires : (void *)&g_atst_lod_dist_lores);
        pose_set_euler(atst, a->rot.x, a->rot.y, a->rot.z);
        atst->body.vel.x = atst->body.vel.y = atst->body.vel.z = 0.0f;
        inv = 1.0f / F5_PTR_GET(F5_PTR_GET(atst->inst, ModelInst)->def, ModelDef)->boundingRadius;
        atst->scale = inv * a->scale.x;
        atst->gunHeight = (atst->scale / 0.25f) * -0.520477f;
        hal_MtxSetScale(F5_PTR_GET(atst->inst, ModelInst)->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        sincos_rotate_buffer_scaled(F5_PTR_GET(atst->inst, ModelInst)->local, a->rot.x);
        rot_matrix_angle_neg_call(F5_PTR_GET(atst->inst, ModelInst)->local, a->rot.y);
        rot_matrix_angle_fill(F5_PTR_GET(atst->inst, ModelInst)->local, a->rot.z);
        vec3_add_inplace(F5_PTR_GET(atst->inst, ModelInst)->local, atst->body.pos.x, atst->body.pos.y, atst->body.pos.z);
        F5_PTR_SET(gameObj->frame, void, atst);
        F5_PTR_SET(gameObj->inst, void, F5_PTR_GET(atst->inst, ModelInst));
        if (health > 0) {
            Vec3f off;
            atst->objNode = actor_list_add(g_ObjListIds[0x1C / 2], gameObj);
            atst->targetNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x2E / 2) : (0x2C / 2)], gameObj);
            F5_PTR_SET(atst->tnode_Body, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(atst->inst, ModelInst), "atst_hed", &atst->headInfo));
            F5_PTR_SET(atst->tnode_Guns, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(atst->inst, ModelInst), "atst_chn", &atst->gunsInfo));
            atst->sideNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0xE / 2) : (0x12 / 2)], gameObj);
            if (a->in_radar != 0) {
                atst->radarNode = actor_list_add(g_ObjListIds[(a->side == 1) ? (0x1A / 2) : (0x18 / 2)], gameObj);
            } else {
                atst->radarNode = 0xFFFF;
            }
            off.x = 0.0f * atst->scale;
            off.y = -1.8f * atst->scale;
            off.z = 0.0f * atst->scale;
            atst->center = Attach_CreateOffset(gameObj->id, &off);
        } else {
            actor_list_add(g_ObjListIds[0x14 / 2], gameObj);
            atst->objNode = actor_list_add(g_ObjListIds[0x1C / 2], gameObj);
            atst->center = 0xFFFF;
        }
        atst->radius = F5_PTR_GET(F5_PTR_GET(atst->inst, ModelInst)->def, ModelDef)->boundRadius * atst->scale;
        atst->yaw = 0.0f;
        atst->pitch = 0.0f;
        atst->farTicks = 0;
        atst->turnSoundOn = 0;
        F5_PTR_SET(atst->shadow, ShadowObj, shadow_mesh_alloc(atst->scale * 0.7f, atst->scale * 0.9f, 0xA));
        F5_PTR_GET(atst->shadow, ShadowObj)->fadeHeight = 1.0f;
        F5_PTR_GET(atst->shadow, ShadowObj)->offsFwd = atst->scale * -0.65f;
        F5_PTR_GET(atst->shadow, ShadowObj)->heightShift.f = 0.0f;
        F5_PTR_GET(atst->shadow, ShadowObj)->maxAlpha = 0.6f;
        actor_ai_create(&atst->ai, 0, gameObj, Atst_OnAiReset, (msg != 1) ? (void *)alt : NULL);
        if (health > 0) {
            if (*pathName != '-') {
                ai_path_attach_ex(F5_PTR_GET(atst->ai, void), Actor_Find(pathName), F5_PTR_GET(atst->actor, AtstActor)->splineSpeed, F5_PTR_GET(atst->actor, AtstActor)->pathStart,
                                   F5_PTR_GET(atst->actor, AtstActor)->liftDist, F5_PTR_GET(atst->actor, AtstActor)->liftRoll, 0.0f);
                ai_path_update_flags(F5_PTR_GET(atst->ai, void), 7, 0);
            }
            atst->clip = 0;
            atst->stride = 0.5f / atst->scale;
            atst->soundPhase = 0.0f;
            atst->nextSound = g_atst_walk_sfx_times[0];
            atst->soundIndex = 0;
            atst->request = 0;
            F5_PTR_SET(atst->animData[0], void, AnimSystem_Load("imp_stuff/atst_walk"));
            F5_PTR_SET(atst->animData[1], void, AnimSystem_Load("imp_stuff/atst_start"));
            F5_PTR_SET(atst->animData[2], void, AnimSystem_Load("imp_stuff/atst_stop"));
            atst->animObj = asys_Create(F5_PTR_GET(F5_PTR_GET(atst->inst, ModelInst)->rootNode, void), F5_PTR_GET(atst->animData[atst->clip], void));
            atst->animTrack = asys_EnableTrack(atst->animObj, 0);
            atst->phase.f = fabsf(((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.0f);
            atst->clipLength = 1.0f / (F5_PTR_GET(atst->actor, AtstActor)->splineSpeed * atst->stride);
            asys_SetLength(atst->animObj, atst->clipLength);
            asys_SetTime(atst->animObj, 0.0f);
        } else {
            F5_PTR_SET(atst->animData[2], void, NULL);
            F5_PTR_SET(atst->animData[1], void, NULL);
            F5_PTR_SET(atst->animData[0], void, NULL);
        }
        break;
    }
    case MSG_DESTROY:
        if (F5_PTR_GET(atst->animData[0], void) != NULL) {
            F5_PTR_SET(atst->animData[0], void, NULL);
            asys_DisableTrack(atst->animTrack);
            asys_Free(atst->animObj);
        }
        if (atst->turnSoundOn == 1) {
            atst->turnSoundOn = 0;
            _sndRemoveEmitter(atst->turnSound);
        }
        if (F5_PTR_GET(atst->shadow, ShadowObj) != NULL) {
            heap_free(F5_PTR_GET(atst->shadow, ShadowObj));
        }
        if (atst->center != 0xFFFF) {
            actor_destroy(atst->center);
            atst->center = 0xFFFF;
        }
        if ((gameObj->flags & 0x20) == 0) {
            Ai_OnDestroyed(F5_PTR_GET(atst->ai, void), F5_PTR_GET(atst->actor, AtstActor)->wreck != 0, F5_PTR_GET(atst->actor, AtstActor), 0, F5_PTR_GET(atst->actor, AtstActor)->destroyed);
        } else {
            Ai_OnDestroyed(F5_PTR_GET(atst->ai, void), ai_get_hp(F5_PTR_GET(atst->ai, void)) <= 0, F5_PTR_GET(atst->actor, AtstActor), 0, F5_PTR_GET(atst->actor, AtstActor)->destroyed);
        }
        actor_ai_destroy(&atst->ai);
        hob_inst_destroy(F5_PTR_GET(atst->inst, ModelInst));
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)param;
        update_timers(atst, dt * 4.0f);
        switch (atst->state) {
        case ATST_NEW:
            atst->state = 1;
        case ATST_WALKING:
            switch (atst->clip) {
            case ANIM_TYPE_WALK:
                L3d_CheckZone(atst, dt, F5_PTR_GET(atst->actor, AtstActor)->zones);
                AiMove_Update(F5_PTR_GET(atst->ai, void), dt);
                atst->phase.f += dt / atst->clipLength;
                if (atst->phase.f > 1.0f) {
                    atst->phase.f -= 1.0f;
                    if (atst->request != 0) {
                        Atst_SwitchAnim(atst);
                    }
                }
                Atst_AdvanceAnim(atst, dt, 0);
                break;
            case ANIM_TYPE_START:
                L3d_CheckZone(atst, dt, F5_PTR_GET(atst->actor, AtstActor)->zones);
                AiMove_Update(F5_PTR_GET(atst->ai, void), dt);
                atst->phase.f += dt / atst->clipLength;
                if (atst->phase.f > 1.0f) {
                    atst->phase.f -= 1.0f;
                    atst->request = 3;
                    Atst_SwitchAnim(atst);
                }
                Atst_AdvanceAnim(atst, dt, 0);
                break;
            case ANIM_TYPE_STOP:
                if (atst->phase.f < 1.0f) {
                    atst->phase.f += dt / atst->clipLength;
                    if (atst->phase.f >= 1.0f) {
                        atst->phase.f = 1.0f;
                        ai_path_set_trail_params(F5_PTR_GET(atst->ai, void), atst->waitTime, atst->waitFlag, atst->waitFlagValue,
                                           atst->waitCounter, atst->waitCount);
                    } else if (atst->phase.f < 0.25f) {
                        L3d_CheckZone(atst, dt, F5_PTR_GET(atst->actor, AtstActor)->zones);
                        AiMove_Update(F5_PTR_GET(atst->ai, void), dt);
                        Atst_AdvanceAnim(atst, dt, 0);
                    }
                } else {
                    AiMove_Update(F5_PTR_GET(atst->ai, void), dt);
                    if (atst->request != 0) {
                        Atst_SwitchAnim(atst);
                    }
                }
                break;
            default:
                break;
            }
            asys_SetTime(atst->animObj, atst->phase.f * atst->clipLength);
            if (ai_acquire_target(F5_PTR_GET(atst->ai, void), F5_PTR_GET(atst->actor, AtstActor)->targetMode1, F5_PTR_GET(atst->actor, AtstActor)->targetMode2, dt) != 0) {
                atst->state = 1;
            }
            Atst_UpdateMove(atst, dt);
            if (update_follow(atst) == 1) {
                ai_update_weapon(F5_PTR_GET(atst->ai, void), dt, 0.0f, 0);
            }
            break;
        case ATST_GONE:
            actor_destroy(gameObj->id);
            return 1;
        case ATST_WRECK:
        default:
            break;
        }
        if (F5_PTR_GET(atst->actor, AtstActor)->removeWhenFar == 0 || level_obj_in_despawn_range(atst) != 0) {
            atst->farTicks = 0;
        } else {
            atst->farTicks++;
            if (atst->farTicks > 0x14) {
                actor_destroy(gameObj->id);
                return 1;
            }
        }
        actor_ai_despawn_if_flagged(F5_PTR_GET(atst->ai, void));
        break;
    }
    case MSG_DRAW: {
        DrawMsgArgs *args = (DrawMsgArgs *)param;
        if (Model_IsVisible(F5_PTR_GET(args->view, void), F5_PTR_GET(atst->inst, ModelInst), atst, atst->radius) != 0) {
            if (atst->state != 2) {
                Mat3x4 rot;
                Mat3x4 node;
                Vec3f target;
                Vec3f from;
                Vec3f delta;
                f32 *m;
                NodeInfo *info;

                target.x = atst->body.pos.x - (atst->body.fwd.x * atst->scale * 0.3f);
                target.y = atst->body.pos.y - (atst->scale * 2.6f);
                target.z = atst->body.pos.z - (atst->body.fwd.z * atst->scale * 0.3f);
                m = F5_PTR_GET(g_ViewCamera, ViewportCam)->view.m;
                from.x = m[9];
                from.y = m[10];
                from.z = m[11];
                delta.x = target.x - from.x;
                delta.y = target.y - from.y;
                delta.z = target.z - from.z;
                if (World_LineOfSight(&from, &delta, &g_HeightCache, 0) == 0) {
                    asys_Apply(atst->animObj);
                }
                m = F5_PTR_GET(atst->tnode_Body, ModelNode)->local;
                sincos_rotate_buffer_apply(&rot, -atst->pitch);
                rot_matrix_angle_neg_call(&rot, atst->yaw);
                c_memcpy(&node, m, 0x30);
                hal_MtxMul(&node, &rot, m);

                m = F5_PTR_GET(atst->tnode_Guns, ModelNode)->local;
                info = F5_PTR_GET(atst->gunsInfo, NodeInfo);
                node_mtx_begin(m, info);
                vec3_add_inplace(m, 0.0f, 0.0f, atst->recoil * 8.0f);
                node_mtx_end(m, info);
            }
            if (atst->turnSoundOn != 0) {
                sndUpdateEmitter(atst->turnSound, &atst->body.pos, &atst->body.vel, 0x64);
            }
            pose_to_mtx34_scaled(F5_PTR_GET(atst->inst, ModelInst)->local, atst, atst->scale);
            Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(atst->inst, ModelInst), atst, atst->radius);
        } else {
            if (atst->turnSoundOn != 0) {
                sndUpdateEmitter(atst->turnSound, &atst->body.pos, &atst->body.vel, 0x64);
            }
            hob_inst_release_slot(F5_PTR_GET(atst->inst, ModelInst));
            pose_to_mtx34_scaled(F5_PTR_GET(atst->inst, ModelInst)->local, atst, atst->scale);
        }
        if (F5_PTR_GET(atst->shadow, ShadowObj) != NULL) {
            shadow_mesh_submit(F5_PTR_GET(args->drawList[1], void), F5_PTR_GET(args->view, void), atst, F5_PTR_GET(atst->shadow, ShadowObj));
        }
        break;
    }
    case MSG_HIT: {
        HitMsg *hit = (HitMsg *)param;
        if (atst->state == 2) {
            if (F5_PTR_GET(hit->pos, Vec3f) != NULL) {
                f32 size = 0.15f;
                if (hit->type != 0xC) {
                    ion_spark_spawn(F5_PTR_GET(hit->pos, Vec3f), size);
                } else {
                    spark_arc_actor_spawn(F5_PTR_GET(hit->pos, Vec3f), 0xFFFF, size, 0);
                }
            }
        } else {
            weapon_hit_fx_spawn(hit);
        }
        if (ai_get_hp(F5_PTR_GET(atst->ai, void)) > 0) {
            sndAddEmitter(0, &atst->body.pos, &atst->body.vel, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
            if (ai_get_faction(F5_PTR_GET(atst->ai, void)) == 1 && g_InFrontend == 0) {
                Speech_Stub(0x1F4);
            }
            if (ai_sub_hp(F5_PTR_GET(atst->ai, void), hit->damage) <= 0) {
                Atst_SwapModel(atst);
                if (F5_PTR_GET(atst->shadow, ShadowObj) != NULL) {
                    heap_free(F5_PTR_GET(atst->shadow, ShadowObj));
                }
                F5_PTR_SET(atst->shadow, ShadowObj, NULL);
                actor_list_remove(atst->targetNode, gameObj);
                actor_list_remove(atst->sideNode, gameObj);
                if (atst->radarNode != 0xFFFF) {
                    actor_list_remove(atst->radarNode, gameObj);
                }
                actor_list_add(g_ObjListMisc, gameObj);
                Actor_ApplyFlags(F5_PTR_GET(atst->actor, AtstActor)->destroyed[2], F5_PTR_GET(atst->actor, AtstActor)->destroyed[3], F5_PTR_GET(atst->actor, AtstActor)->destroyed[0],
                              F5_PTR_GET(atst->actor, AtstActor)->destroyed[1], F5_PTR_GET(atst->actor, AtstActor)->destroyed[4], F5_PTR_GET(atst->actor, AtstActor)->destroyed[5]);
                Ai_CountMode1(gameObj);
                ai_clear_target(F5_PTR_GET(atst->ai, void));
                actor_entry_mark_dead(gameObj);
                if (atst->center != 0xFFFF) {
                    actor_destroy(atst->center);
                    atst->center = 0xFFFF;
                }
                if (atst->turnSoundOn == 1) {
                    atst->turnSoundOn = 0;
                    _sndRemoveEmitter(atst->turnSound);
                }
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        break;
    }
    case MSG_NOTE: {
        NoteMsg *ev = (NoteMsg *)param;
        switch (ev->kind) {
        case NOTE_PATH_WAIT:
            atst->waitFlag = ev->waitFlag;
            atst->waitFlagValue = ev->waitFlagValue;
            atst->waitCounter = ev->waitCounter;
            atst->waitCount = ev->waitCount;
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
            if (ai_get_hp(F5_PTR_GET(atst->ai, void)) > 0) {
                actor_list_remove(atst->targetNode, gameObj);
                atst->targetNode = actor_list_add(g_ObjListIds[(ev->u.i == 1) ? (0x2E / 2) : (0x2C / 2)], gameObj);
                actor_list_remove(atst->sideNode, gameObj);
                atst->sideNode = actor_list_add(g_ObjListIds[(ev->u.i == 1) ? (0xE / 2) : (0x12 / 2)], gameObj);
                if (atst->radarNode != 0xFFFF) {
                    actor_list_remove(atst->radarNode, gameObj);
                    if (F5_PTR_GET(atst->actor, AtstActor)->in_radar != 0) {
                        atst->radarNode = actor_list_add(g_ObjListIds[(ev->u.i == 1) ? (0x1A / 2) : (0x18 / 2)], gameObj);
                    }
                }
                Ai_SetMode(F5_PTR_GET(atst->ai, void), ev->u.i);
            }
            break;
        default:
            break;
        }
        break;
    }
    case MSG_FORWARD_HIT:
        Ai_ForwardHit(gameObj, param);
        break;
    default:
        break;
    }
    return 1;
}

void PlayerAtst_Reset(void *vars, s16 statusFlags) {
    CraftVars *cv = &g_PlayerCraftVars[0];
    cv->statusFlags = statusFlags;
    cv->craftType = 0;
    Craft_InitSpeed(cv);
    cv->health = 150.0f;
    cv->maxHealth = 150.0f;
    cv->rollImpulse = 0.0f;
    cv->pitchImpulse = 0.0f;
    cv->yawImpulse = 0.0f;
    cv->yawRate = 0.0f;
    cv->pitchRate = 0.0f;
    cv->rollRate = 0.0f;
    cv->speed = 2.625f;
    cv->targetSpeed = 2.625f;
    cv->accelStep = 0.11875f;
    cv->decelStep = 0.11875f;
    cv->turnScale = 1.4f;
    cv->bankTurnGain = 1.8f;
    cv->altCeiling = 15.0f;
    cv->hoverHeight = 10.0f;
    cv->hoverSlope = 1.0f;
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
    cv->secRefireTimer = 0.0f;
    cv->refireDelay = 0.0f;
    cv->refireDelayMulti = 0.0f;
    cv->secRefireDelay = 0.0f;
    cv->groundType = 4;
    g_GameInfo.cheatFlags &= ~0x01000000;
    cv->secondaryType = hud_target_craft_state(0);
}

s32 PlayerAtst_Fire(PlayerAtstVars *gun, s32 gunSide) {
    ObjFrame mat;
    Vec3f params = { 1.0f, 1.0f, 1.5f };
    SearchQuery query;
    u8 types[2];
    ObjFrame target_mat;
    Vec3f aim;
    Quat q;

    types[0] = 0xE;
    types[1] = 0xFF;
    if (gunSide == 0) {
        hob_inst_get_hardpoint(F5_PTR_GET(gun->model, void), "a", 0, &mat, 0, 0);
    } else {
        hob_inst_get_hardpoint(F5_PTR_GET(gun->model, void), "b", 0, &mat, 0, 0);
    }
    gun->recoil_t.raw = 0;
    mat.pos.x -= mat.fwd.x * 0.2f;
    mat.pos.y -= mat.fwd.y * 0.2f;
    mat.pos.z -= mat.fwd.z * 0.2f;
    query.pos = mat.pos;
    query.fwd = mat.fwd;
    query.coneDeg = 6.0f;
    query.maxRange = 15.0f;
    query.minRange = 0;
    F5_PTR_SET(query.types, u8, types);
    query.self_id = gun->obj_id;
    query.skipFlag100 = 0;
    if (spatial_cone_query_entities(&query) == 0) {
        weapon_fire_projectile(3, gun->obj_id, &mat, &params, 1, 10.0f, 1.0f);
    } else {
        GameObj *obj = Obj_Get(query.hit_id);
        f32 max_ang = 3.5f;
        f32 ang;
        if (F5_PTR_GET(obj->inst, void) == 0) {
            target_mat = *F5_PTR_GET(obj->frame, ObjFrame);
        } else {
            target_mat = *F5_PTR_GET(obj->frame, ObjFrame);
            coll_model_world_center_get(F5_PTR_GET(obj->inst, void), &target_mat);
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
        weapon_fire_projectile(3, gun->obj_id, &mat, &params, 1, 10.0f, 1.0f);
    }
    sndAddEmitter(NULL, gun, &gun->phys.vel, 20.0f, 0.4f, 0, 0xC, 0x78, 0x28);
    return 0;
}

u8 PlayerAtst_IsBlocked(PlayerAtstVars *vehicle, f32 dt) {
    WorldHit hit;
    Vec3f p;
    Vec3f d;
    Iter iter;
    u16 id;
    void *inst;

    if (vehicle->speed.f >= 0.0f) {
        p.x = vehicle->phys.pos.x + vehicle->phys.fwd.x;
        p.z = vehicle->phys.pos.z + vehicle->phys.fwd.z;
    } else {
        f32 nx = -vehicle->phys.fwd.x;
        p.x = vehicle->phys.pos.x + nx;
        { f32 nz = -vehicle->phys.fwd.z; p.z = vehicle->phys.pos.z + nz; }
    }
    if (World_GetHeight(p.x, p.z, &g_HeightCache, NULL) < 0.8f) {
        return 1;
    }
    p = vehicle->phys.pos;
    p.y -= 0.12f;
    d.x = vehicle->phys.fwd.x * 0.2f;
    d.y = vehicle->phys.fwd.y * 0.2f;
    d.z = vehicle->phys.fwd.z * 0.2f;
    if (vehicle->speed.f < 0.0f) {
        d.x = -d.x;
        d.y = -d.y;
        d.z = -d.z;
    }
    for (id = actor_list_iter_begin(g_ObjListSolid, &iter); id != 0xFFFF; id = List_Next(&iter)) {
        if (id != vehicle->obj_id) {
            inst = F5_PTR_GET(((GameObj *)Obj_Get(id))->inst, void);
            if (inst != NULL && coll_ray_vs_model(inst, &p, &d, &hit) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

void PlayerAtst_Control(PlayerAtstVars *atst, f32 dt) {
    s32 fire_pad = 0;

    u16 held = g_PadStates[0].buttons;
    if (!(held & g_CtrlBindings[0].btn_aim)) {
        f32 sy = g_CtrlAxes[0].y;
        f32 sx = g_CtrlAxes[0].x;
        if (atst->aim_cd == 0.0f) {
            if (((u32)atst << 1) & 1U) {
                atst->speed.f = sx - dt;
            }
            {
                f64 lim;
                do { lim = (f64)0.1f; } while (0);
                if (fabs((f64)sy) < lim) {
                    sy = 0.0f;
                }
            }
            atst->speed.f = sy * ((held & g_CtrlBindings[0].btn_run) ? 5.0f : 3.0f);
        } else {
            atst->aim_cd -= dt;
            if (atst->aim_cd < 0.0f) {
                atst->aim_cd = 0.0f;
            }
        }
        if (atst->blk_fwd != 0 && atst->speed.f > 0.0f) {
            atst->speed.raw = 0;
        } else if (atst->blk_back != 0 && atst->speed.f < 0.0f) {
            atst->speed.raw = 0;
        } else if (atst->speed.f > 0.0f && atst->blk_back != 0) {
            atst->blk_back = 0;
        } else if (atst->speed.f < 0.0f && atst->blk_fwd != 0) {
            atst->blk_fwd = 0;
        }
        if (PlayerAtst_IsBlocked(atst, dt)) {
            if (atst->speed.f > 0.0f) {
                atst->blk_fwd = 1;
            } else if (atst->speed.f < 0.0f) {
                atst->blk_back = 1;
            }
            atst->speed.f = 0.0f;
        }
        if (fabs((f64)atst->speed.f) > 0.05000000074505805) {
            Quat q;
            quat_from_unit_axis_angle(&q, &atst->phys.up, g_CtrlAxes[0].x * sy);
            quat_rotate_vector(&q, &atst->phys.fwd, &atst->phys.fwd);
            quat_rotate_vector(&q, &atst->phys.up, &atst->phys.up);
            pose_orthonormalize_clamp(atst);
        }
        if (g_Pad1Connected != 1) {
            atst->target_yaw = 0.0f;
            atst->target_pitch = 0.0f;
        } else {
            atst->target_yaw = g_CtrlAxes[1].x * 80.0f;
            atst->target_pitch = g_CtrlAxes[1].y * -30.0f;
            fire_pad = 1;
        }
    } else {
        if (atst->blk_fwd != 0 && atst->speed.f > 0.0f) {
            atst->speed.raw = 0;
        } else if (atst->blk_back != 0 && atst->speed.f < 0.0f) {
            atst->speed.raw = 0;
        } else if (atst->speed.f > 0.0f && atst->blk_back != 0) {
            atst->blk_back = 0;
        } else if (atst->speed.f < 0.0f && atst->blk_fwd != 0) {
            atst->blk_fwd = 0;
        }
        if (PlayerAtst_IsBlocked(atst, dt)) {
            if (atst->speed.f > 0.0f) {
                atst->blk_fwd = 1;
            } else if (atst->speed.f < 0.0f) {
                atst->blk_back = 1;
            }
            atst->speed.f = 0.0f;
        }
        if (atst->auto_step != 0) {
            atst->speed.f = 0.0f;
        }
        atst->target_yaw = g_CtrlAxes[fire_pad].x * 80.0f;
        atst->target_pitch = g_CtrlAxes[fire_pad].y * -30.0f;
        atst->aim_cd = 0.06f;
    }

    if (atst->speed.f == 0.0f) {
        atst->auto_step = 0;
        atst->aim_cd = 0.0f;
        if (atst->anim_t > 0.83f || atst->anim_t < 0.36f) {
            if (atst->anim_t > 0.13f && atst->anim_t < 0.36f) {
                atst->speed.f = -2.0f;
                atst->auto_step = 1;
            } else if (atst->anim_t > 0.83f) {
                atst->speed.f = 2.0f;
                atst->auto_step = 1;
            }
        } else {
            if (atst->anim_t <= 0.83f && atst->anim_t > 0.6f) {
                atst->speed.f = -2.0f;
                atst->auto_step = 1;
            } else if (atst->anim_t < 0.53f) {
                atst->speed.f = 2.0f;
                atst->auto_step = 1;
            }
        }
    }

    if (atst->speed.f > 0.5f) {
        if (atst->anim_t >= 0.0176f && atst->anim_t < 0.16f && atst->step_b == 0) {
            atst->step_b = 1;
            sndAddEmitter(0, &atst->phys.pos, &atst->phys.vel, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
            atst->step_a = 0;
        } else if (atst->anim_t >= 0.16f && atst->anim_t < 0.545f && atst->step_a == 0) {
            atst->step_a = 1;
            sndAddEmitter(0, &atst->phys.pos, &atst->phys.vel, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
            atst->step_b = 0;
        } else if (atst->anim_t >= 0.545f && atst->anim_t < 0.625f && atst->step_b == 0) {
            atst->step_b = 1;
            sndAddEmitter(0, &atst->phys.pos, &atst->phys.vel, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
            atst->step_a = 0;
        } else if (atst->anim_t >= 0.625f && atst->anim_t < 1.0f && atst->step_a == 0) {
            atst->step_a = 1;
            sndAddEmitter(0, &atst->phys.pos, &atst->phys.vel, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
            atst->step_b = 0;
        }
    } else if (atst->speed.f < -0.5f) {
        if (atst->anim_t < 1.0f && atst->anim_t > 0.625f && atst->step_a == 0) {
            atst->step_a = 1;
            sndAddEmitter(0, &atst->phys.pos, &atst->phys.vel, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
            atst->step_b = 0;
        } else if (atst->anim_t < 0.59f && atst->anim_t > 0.545f && atst->step_b == 0) {
            atst->step_b = 1;
            sndAddEmitter(0, &atst->phys.pos, &atst->phys.vel, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
            atst->step_a = 0;
        } else if (atst->anim_t < 0.53f && atst->anim_t > 0.16f && atst->step_a == 0) {
            atst->step_a = 1;
            sndAddEmitter(0, &atst->phys.pos, &atst->phys.vel, 16.0f, 0.5f, 0, 5, 0x78, 0x32);
            atst->step_b = 0;
        } else if (atst->anim_t < 0.12f && atst->anim_t > 0.0176f && atst->step_b == 0) {
            atst->step_b = 1;
            sndAddEmitter(0, &atst->phys.pos, &atst->phys.vel, 18.0f, 0.6f, 0, 4, 0x78, 0x32);
            atst->step_a = 0;
        }
    }

    if (atst->yaw != atst->target_yaw) {
        atst->yaw += (atst->target_yaw - atst->yaw) * dt * 3.0f;
    }
    if (atst->pitch != atst->target_pitch) {
        atst->pitch += (atst->target_pitch - atst->pitch) * dt * 3.0f;
    }

    if (atst->speed.f > 0.0f) {
        atst->anim_rate = 1.0f / (atst->speed.f * atst->inv_scale);
        asys_SetLength(atst->anim_inst, atst->anim_rate);
        atst->anim_t += dt / atst->anim_rate;
        if (atst->anim_t > 1.0f) {
            atst->anim_t -= 1.0f;
        }
        asys_SetTime(atst->anim_inst, atst->anim_t * atst->anim_rate);
    } else if (atst->speed.f < 0.0f) {
        atst->anim_rate = -1.0f / (atst->speed.f * atst->inv_scale);
        asys_SetLength(atst->anim_inst, atst->anim_rate);
        atst->anim_t -= dt / atst->anim_rate;
        if (atst->anim_t < 0.0f) {
            atst->anim_t += 1.0f;
        }
        asys_SetTime(atst->anim_inst, atst->anim_t * atst->anim_rate);
    }

    atst->phys.vel.x = atst->phys.fwd.x * atst->speed.f * 0.1f;
    atst->phys.vel.y = atst->phys.fwd.y * atst->speed.f * 0.1f;
    atst->phys.vel.z = atst->phys.fwd.z * atst->speed.f * 0.1f;
    atst->phys.pos.x += atst->phys.vel.x * dt;
    atst->phys.pos.z += atst->phys.vel.z * dt;
    atst->phys.pos.y = World_GetHeight(atst->phys.pos.x, atst->phys.pos.z, &g_HeightCache, 0);

    if (atst->fire_cd != 0.0f) {
        atst->fire_cd -= dt;
        if (atst->fire_cd < 0.0f) {
            atst->fire_cd = 0.0f;
        }
    }
    if (atst->fire_cd == 0.0f && ((g_PadStates[fire_pad].buttons & g_CtrlBindings[fire_pad].btn_fire) || atst->fire_side == 1)) {
        PlayerAtst_Fire(atst, atst->fire_side);
        atst->fire_side ^= 1;
        atst->fire_cd = (atst->fire_side != 0) ? 0.1f : 0.4f;
    }

    if (atst->recoil_t.f < 1.0f) {
        atst->recoil_t.f += dt * 5.0f;
        if (atst->recoil_t.f > 1.0f) {
            atst->recoil_t.f = 1.0f;
            atst->recoil_z = 0.0f;
            return;
        }
        if (atst->recoil_t.f < 0.2f) {
            atst->recoil_z = atst->recoil_t.f * 5.0f;
        } else {
            atst->recoil_z = 1.0f - (atst->recoil_t.f - 0.2f) * 1.25f;
        }
    }
}

static __inline__ void player_atst_update_camera_dt(s32 a, f32 s, f32 d, f32 *p) {
    f32 dt = *p;
    if (((u32)p << 1) & 1U) { dt = 0.0f; }
    Camera_UpdateCraft(a, s, s, &g_PlayerOrientMtx, d, dt);
}

s32 PlayerAtst_Handler(GameObj *obj, u16 msg, void *param) {
    PlayerAtstVars *data = F5_PTR_GET(obj->data, PlayerAtstVars);
    Vec3f hit_pos;
    union { FireFxInit fx; Mat3x4 rot; } u;
    Vec3f center;
    Mat3x4 nodeMtx;

    if (msg != 2 && (g_LoopFlags & 4)) {
        return 1;
    }
    {
        CraftVars *pc = &g_PlayerCraftVars[0];
        switch (msg) {
        case MSG_CREATE: {
            ShadowObj *sh;
            f32 rate;
            F5_PTR_SET(data->saved_cam, void, heap_alloc(0x168, 0));
            c_memcpy(F5_PTR_GET(data->saved_cam, void), g_craft_cam_table_xwing, 0x168);
            c_memcpy(g_craft_cam_table_xwing, g_player_atst_cam_cfg, 0x168);
            data->saved_btn = g_CtrlBindings[0].btn;
            pc = &g_PlayerCraftVars[0];
            g_CtrlBindings[0].btn = 0;
            data->saved_flag = ((g_GameInfo.cheatFlags & 0x80) != 0);
            g_GameInfo.cheatFlags &= ~0x80;
            F5_PTR_SET(g_PlayerCraftVars[0].inst, ModelInst, hob_inst_create("atst"));
            F5_PTR_SET(data->model, ModelInst, F5_PTR_GET(g_PlayerCraftVars[0].inst, ModelInst));
            F5_PTR_SET(F5_PTR_GET(g_PlayerCraftVars[0].inst, ModelInst)->lodDist, void, &g_atst_lod_dist_hires);
            pc->objId = obj->id;
            F5_PTR_SET(obj->inst, void, F5_PTR_GET(g_PlayerCraftVars[0].inst, ModelInst));
            F5_PTR_SET(obj->frame, void, &pc->pos);
            ((u16 *)pc)[-1] = obj->id;
            pc->player = 0;
            Craft_PlaceAtStart(&pc->inst, NULL);
            PlayerAtst_Reset(data, 1);
            actor_list_add(g_ObjListIds[1], obj);
            actor_list_add(g_ObjListIds[0x1C / 2], obj);
            data->scale = (1.0f / F5_PTR_GET(F5_PTR_GET(data->model, ModelInst)->def, ModelDef)->boundingRadius) * 0.2f;
            sh = shadow_mesh_alloc(0.18f, 0.18f, 0xA);
            sh->fadeHeight = 1.0f;
            sh->heightShift.raw = 0;
            sh->offsFwd = -0.08f;
            sh->maxAlpha = 0.5f;
            F5_PTR_SET(pc->shadow, void, sh);
            F5_PTR_SET(data->part1, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(data->model, ModelInst), "atst_hed", &data->part1_def));
            F5_PTR_SET(data->part2, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(data->model, ModelInst), "atst_chn", &data->part2_def));
            data->yaw = 0.0f;
            data->pitch = 0.0f;
            data->speed.f = 0.1f;
            data->obj_id = obj->id;
            data->step_a = 1;
            data->inv_scale = 0.5f / data->scale;
            data->hp = 0x28;
            data->recoil_t.f = 1.0f;
            data->recoil_z = 0.0f;
            data->fire_cd = 0.0f;
            data->fire_side = 0;
            data->target_yaw = 0.0f;
            data->target_pitch = 0.0f;
            data->aim_cd = 0.0f;
            data->blk_back = 0;
            data->blk_fwd = 0;
            data->step_b = 0;
            data->fire_obj = 0xFFFF;
            data->auto_step = 0;
            data->anim_ready = 0;
            data->anim_idx = 0;
            F5_PTR_SET(data->anims[0], void, AnimSystem_Load("imp_stuff/atst_walk"));
            F5_PTR_SET(data->anims[1], void, 0);
            F5_PTR_SET(data->anims[2], void, 0);
            data->anim_inst = asys_Create(F5_PTR_GET(F5_PTR_GET(data->model, ModelInst)->rootNode, void), F5_PTR_GET(data->anims[data->anim_idx], void));
            data->anim_track = asys_EnableTrack(data->anim_inst, 0);
            rate = 1.0f / (data->speed.f * data->inv_scale);
            data->anim_t = 0.0f;
            data->anim_rate = rate;
            asys_SetLength(data->anim_inst, rate);
            asys_SetTime(data->anim_inst, 0.0f);
            actor_entry_clear_dead(obj);
            obj->flags |= 0xC0;
            data->phys = *(ObjFrame *)&pc->pos;
            return 1;
        }
        case MSG_RESET:
            Craft_PlaceAtStart(&pc->inst, (ObjFrame *)&pc->pos);
            PlayerAtst_Reset(data, 0x40);
            hud_target_entry_reset();
            return 1;
        case MSG_DESTROY:
            c_memcpy(g_craft_cam_table_xwing, F5_PTR_GET(data->saved_cam, void), 0x168);
            heap_free(F5_PTR_GET(data->saved_cam, void));
            g_CtrlBindingsAtstSavedBtn = data->saved_btn;
            if (data->saved_flag != 0) {
                g_GameInfo.cheatFlags |= 0x80;
            }
            heap_free(F5_PTR_GET(pc->shadow, ShadowObj));
            hob_inst_destroy(F5_PTR_GET(pc->inst, ModelInst));
            hud_target_emitter_cleanup();
            return 1;
        case MSG_UPDATE: {
            f32 *pdt = (f32 *)param;
            g_PadStates[0].buttons &= 0xF0FF;
            g_GameInfo.cheatFlags &= ~0x80;
            if (data->hp > 0) {
                PlayerAtst_Control(data, *(f32 *)param);
            }
            *(ObjFrame *)&pc->pos = data->phys;
            player_atst_update_camera_dt(0, 0.046875f, 1.0f, pdt);
            return 1;
        }
        case MSG_HIT: {
            HitMsg *hit = (HitMsg *)param;
            if (F5_PTR_GET(hit->pos, void) != NULL) {
                fx_predict_position(F5_PTR_GET(hit->pos, void), 0, &hit_pos, -0.1f);
                Sfx_SpawnSmokePuff(&hit_pos, 0.05f, 0.2f);
                ion_spark_spawn(&hit_pos, 0.2f);
            }
            if (data->hp > 0) {
                data->hp -= hit->damage;
                if (data->hp <= 0) {
                    coll_model_world_center_get(F5_PTR_GET(data->model, ModelInst), &center);
                    center.y -= 0.12f;
                    Shockwave_Spawn(data);
                    dust_cloud_emitter_spawn(&center, 0xFFFF, 1.2f, 0.5f, 0.6f, 10.0f);
                    ion_spark_spawn(&center, 3.0f);
                    sndAddEmitter(0, &data->phys.pos, &data->phys.vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
                    fx_random_dir_toward_camera(0, &u.fx.vel, 0.0f, 5, -0xF, 1);
                    u.fx.spin = 180.0f;
                    u.fx.offsetY = -0.05f;
                    u.fx.bounce = 0.5f;
                    u.fx.offsetX = 0.0f;
                    u.fx.offsetZ = 0.0f;
                    u.fx.vel.x *= -2.0f;
                    u.fx.vel.y *= -2.0f;
                    u.fx.vel.z *= -2.0f;
                    u.fx.gravity = 4.0f;
                    u.fx.life = -3.0f;
                    data->fire_obj = SfxObj_Detach(&u.fx, obj, "atst_hed");
                    g_LoopEvents |= 2;
                }
            }
            if (hit->sourceId != 0xFFFF) {
                actor_destroy(hit->sourceId);
            }
            return 1;
        }
        case MSG_PIECE_LANDED:
            *(u16 *)param = 0xFFFF;
            return 1;
        case MSG_DRAW: {
            DrawMsgArgs *da = (DrawMsgArgs *)param;
            if (data->hp > 0) {
                NodeInfo *pd;
                f32 *pm;

                asys_Apply(data->anim_inst);
                pm = F5_PTR_GET(data->part1, ModelNode)->local;
                sincos_rotate_buffer_apply(&u.rot, -data->pitch);
                rot_matrix_angle_neg_call(&u.rot, data->yaw);
                c_memcpy(&nodeMtx, pm, 0x30);
                hal_MtxMul(&nodeMtx, &u.rot, pm);

                pd = F5_PTR_GET(data->part2_def, NodeInfo);
                pm = F5_PTR_GET(data->part2, ModelNode)->local;
                hal_MtxIdentity(pm);
                if (pd->flags & 1) {
                    vec3_add_inplace(pm, -pd->pivot.x, -pd->pivot.y, -pd->pivot.z);
                }
                if (pd->flags & 2) {
                    matrix_scale_mul(pm, pd->scale.x, pd->scale.y, pd->scale.z);
                }
                if (pd->flags & 4) {
                    quat_to_matrix_convert_b(pm, pd->quat);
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
            pose_to_mtx34_scaled(F5_PTR_GET(pc->inst, ModelInst)->local, &pc->pos, 0.2f);
            pose_to_mtx34_scaled(&g_PlayerOrientMtx, &pc->pos, 1.0f);
            hob_inst_release_slot(F5_PTR_GET(pc->inst, ModelInst));
            if (!(pc->statusFlags & 0x100)) {
                if (F5_PTR_GET(g_Viewports[pc->player].cam, CamMode)->mode != 3) {
                    Model_Draw(F5_PTR_GET(da->view, void), F5_PTR_GET(pc->inst, ModelInst), &pc->pos, 1.0f);
                    if (data->fire_obj != 0xFFFF) {
                        actor_send_msg(data->fire_obj, 0xE, param);
                    }
                    if (!(pc->statusFlags & 0x80)) {
                        shadow_mesh_submit(F5_PTR_GET(da->drawList[1], void), F5_PTR_GET(da->view, void), &pc->pos, F5_PTR_GET(pc->shadow, ShadowObj));
                    }
                }
                hud_target_reticle_update(0, da, (ObjFrame *)&pc->pos);
            }
            return 1;
        }
        }
    }
    return 1;
}

void Atst_OnAiReset(GameObj *gameObj) {
    AtstVars *atst;
    AtstActor *actor;
    AtstActor *diffActor;

    atst = F5_PTR_GET(gameObj->data, AtstVars);
    actor = F5_PTR_GET(atst->actor, AtstActor);
    atst->flash.f = 1.0f;
    atst->recoil = 0.0f;
    if (Ai_InitHealth(F5_PTR_GET(atst->ai, void), actor->health, actor) > 0) {
        atst->state = 0;
        atst->animReady = 0;
        diffActor = F5_PTR(AtstActor, (u32)(g_Difficulty * 4) + F5_PTR_ADDR(actor));
        atst->trackingSpeed = diffActor->trackSpeed;
        ai_target_cone_init(F5_PTR_GET(atst->ai, void), diffActor->cone, diffActor->range, diffActor->playerCone, diffActor->playerRange);
        ai_set_weapon_slot(F5_PTR_GET(atst->ai, void), actor->gunPeriod, actor->gunPause, actor->gunShots, actor->gunVariance, &Atst_AimGun, 0, 10.0f, 15.0f, 0.0f);
        Ai_SetMode(F5_PTR_GET(atst->ai, void), actor->side);
        return;
    }
    atst->state = 2;
}

static __inline__ void player_atst_update_camera_zoom(f32 d1, f32 z, f32 dt) {
    Camera_UpdateCraft(0, d1, d1, &g_PlayerOrientMtx, z, dt);
}

void PlayerAtst_UpdateCamera(PlayerAtstVars *vars, f32 dt) {
    f32 zoom = 1.0f;

    if (dt > 0.0f) {
        if (vars->speed.f > 2.296875f) {
            zoom = vars->speed.f * 0.5f;
        }
    }
    zoom = 1.0f;
    player_atst_update_camera_zoom(0.046875f, zoom, dt);
}
