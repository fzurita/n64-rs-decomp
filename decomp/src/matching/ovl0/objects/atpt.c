/* Merged Pure-C TU: ovl0/objects/genericvehicle_2 (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x6C];
    u8 unk6C[0x34];
    s32 unkA0;
    u8 padA4[0x10];
    s32 unkB4;
    s32 unkB8;
    f32 unkBC;
    s32 unkC0;
    f32 unkC4;
    s32 unkC8;
    s32 unkCC;
    s32 unkD0;
    f32 unkD4;
} Sub_800db580;
typedef struct {
    u8 pad0[0x34];
    Sub_800db580 *unk34;
    s32 unk38;
    u8 pad3C[0x1C];
    f32 unk58;
    f32 unk5C;
    s32 unk60;
    u8 pad64[8];
    s16 unk6C;
    s16 unk6E;
} Obj_800db580;
typedef struct {
    u8 pad0[4];
    Obj_800db580 *unk4;
} Wrapper_800db580;
typedef struct {
    u8 pad0[0x24];
    u8 unk24[0x4C];
    f32 unk70;
    f32 unk74;
    s16 unk78;
    u8 pad7A[0xA];
    s16 unk84;
    u8 pad86[0x16];
    f32 unk9C;
    f32 unkA0;
} Obj_800db694;
typedef struct {
    u8 data[0x30];
} Transform_800db814;
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[8];
    f32 unkC;
    f32 unk10;
    u8 pad14[0xC];
} Msg10_800db814;
typedef struct {
    u8 pad0[0xD8];
    f32 unkD8;
} Sub_800db814;
typedef struct {
    u8 pad0[0x24];
    u8 unk24[0xC];
    s32 unk30;
    Sub_800db814 *unk34;
    s32 unk38;
    u8 pad3C[0x20];
    f32 unk5C;
} Obj_800db814;
typedef struct {
    u8 pad0[4];
    Obj_800db814 *unk4;
} Wrapper_800db814;
typedef struct {
    f32 x, y, z;
} Vec3_800db964;
typedef struct {
    f32 x, y, z, w;
} Quat_800db964;
typedef struct {
    f32 m[12];
} Mat_800db964;
typedef struct {
    u8 pad0[0x38];
    s32 f_0x38;
    u8 pad3C[0x18];
    f32 f_0x54;
    f32 f_0x58;
    u8 pad5C[0x08];
    f32 yaw;
    f32 pitch;
} Obj_800db964;
typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Model_800dbf10;
typedef struct {
    u8 pad0[0x30];
    Model_800dbf10 *unk30;
    u8 pad34[0x20];
    f32 unk54;
    u8 pad58[0x2C];
    s16 unk84;
    u8 pad86[2];
    s32 unk88[3];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    f32 unkA0;
    f32 unkA4;
    u8 padA8[0xB];
    u8 unkB3;
} Obj_800dbf10;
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
    u8 pad0[0x1C];
    Mat34 local;
} ModelNode;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3 pivot;
    Vec3 scale;
    u8 rot[0x10];
    Vec3 trans;
} ModelNodeInfo;
typedef struct {
    ModelDef *def;
    void *lodDist;
    u8 pad8[0x10];
    void *child;
    u8 pad1C[0xC];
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
    u8 pad0[0x10];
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
    f32 splineSpeed;
    f32 liftDist;
    f32 liftRoll;
    s32 pathStart;
    s32 side;
    u8 padA4[4];
    s32 inRadarList;
    s32 targetMode1;
    s32 targetMode2;
} AtptActor;
typedef struct {
    u8 *name;
    u8 *appearObj;
    Vec3 *appearPos;
    AtptActor *cloneParam;
} SpawnAltParams;
typedef struct {
    ObjBody body;
    ModelInst *inst;
    AtptActor *actor;
    s32 ai;
    ModelNode *gunsNode;
    ModelNode *barrelsNode;
    ModelNodeInfo *gunsInfo;
    ModelNodeInfo *barrelsInfo;
    Shadow *shadow;
    f32 radius;
    f32 scale;
    u8 pad58[4];
    f32 recoilTimer;
    f32 recoil;
    f32 yaw;
    f32 pitch;
    s16 state;
    u8 pad6E[2];
    f32 soundPhase;
    f32 nextSound;
    s16 soundIndex;
    u16 objNode;
    u16 targetNode;
    u8 pad7E[2];
    u16 sideNode;
    u16 radarNode;
    s16 clip;
    u8 pad86[2];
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
    s32 farTicks;
} AtptVars;
typedef struct {
    u8 pad0[4];
    AtptVars *data;
    AtptVars *frame;
    ModelInst *inst;
    u8 pad10[4];
    u16 flags;
    u16 id;
} GameObj;
typedef struct {
    void *view;
    u8 pad4[4];
    void *drawList;
} DrawMsgArgs;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    u8 pad4[2];
    u16 damage;
} HitMsg;
typedef struct {
    union {
        s32 i;
        f32 f;
    } arg0;
    s32 waitCount;
    u8 waitCounter;
    u8 waitFlag;
    u8 waitFlagValue;
    u8 padB;
    u8 padC[0xC];
    u8 kind;
} NoteMsg;
typedef struct {
    u8 pad0[0x28];
    Mat34 view;
} CameraCtx;

extern s32 g_Difficulty;
extern f32 g_atpt_walk_sfx_times[];
extern u8 g_atpt_walk_sfx_kinds[];
extern f32 g_atpt_start_sfx_times[];
extern u8 g_atpt_start_sfx_kinds[];
extern f32 g_atpt_stop_sfx_times[];
extern u8 g_atpt_stop_sfx_kinds[];
extern s32 g_atpt_shot_spread;
extern Vec3_800db964 g_atpt_forward;
extern u8 g_ExpansionPakPresent[];
extern s32 g_CurrentLevelId;
extern f32 g_MissionTime;
extern u8 g_HeightCache;
extern CameraCtx *g_ViewCamera;
extern u16 g_ObjListIds[];
extern s32 g_atpt_lod_dist_hires;
extern s32 g_atpt_lod_dist_lores;
extern f32 g_AtptSpeechTime;

extern s32 Ai_InitHealth(s32, void *, void *);
extern void Ai_SetMode(s32, s32);
extern s32 ai_target_cone_init(s32, s32, s32, s32, f32);
extern s32 ai_set_weapon_slot(s32, s32, s32, s32, f32, void *, s32, f32, f32, s32);
extern s32 actor_send_msg(u16, s32, void *);
extern s32 hob_inst_get_hardpoint(s32, void *, s32, void *, s32, s32);
extern s32 ai_check_line_of_fire(s32, void *, s32, void *);
extern s16 ai_get_target_id(s32);
extern f32 ai_set_weapon_sub_delay(s32, f32, s32);
extern u16 ai_fire_projectile(s32, s32, void *, void *, s32, f32, f32);
extern void hal_VecCross(Vec3_800db964 *, Vec3_800db964 *, Vec3_800db964 *);
extern void hal_MtxInverse(Mat_800db964 *, Mat_800db964 *);
extern void quat_rotate_vector(Quat_800db964 *, Vec3_800db964 *, Vec3_800db964 *);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_fill_b(Mat_800db964 *, f32);
extern void quat_from_unit_axis_angle(Quat_800db964 *, Vec3_800db964 *, f32);
extern f32 vec3_length(Vec3_800db964 *);
extern void hal_VecNormalize(Vec3_800db964 *);
extern void hal_VecNormalizeTo(Vec3_800db964 *, Vec3_800db964 *);
extern f32 three_component_dot_product(Vec3_800db964 *, Vec3_800db964 *);
extern u8 ai_has_valid_target(s32);
extern u8 ai_is_target_in_cone(s32);
extern void *ai_get_target_pose(s32, void *);
extern void ai_predict_target_pos(Obj_800db964 *, void *, f32, Vec3_800db964 *);
extern s32 asys_EnableTrack(s32, s32);
extern void heap_free(void *);
extern s32 Rand_Next(void);
extern void hal_MtxIdentity(Mat34 *);
extern void vec3_add_inplace(Mat34 *, f32, f32, f32);
extern void matrix_scale_mul(Mat34 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(Mat34 *, f32);
extern void rot_matrix_angle_fill(Mat34 *, f32);
extern void hal_MtxSetScale(Mat34 *, f32, f32, f32);
extern void quat_to_matrix_convert_b(Mat34 *, void *);
extern u16 actor_list_add(u16, GameObj *);
extern void actor_list_remove(u16, GameObj *);
extern void actor_destroy(u16);
extern void *Actor_Find(const u8 *);
extern s32 level_obj_in_despawn_range(AtptVars *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern void Model_Draw(void *, ModelInst *, AtptVars *, f32);
extern s32 Model_IsVisible(void *, ModelInst *, AtptVars *, f32);
extern ModelNode *hob_inst_find_node_by_name(ModelInst *, const char *, ModelNodeInfo **);
extern void hob_inst_release_slot(ModelInst *);
extern void pose_set_euler(AtptVars *, f32, f32, f32);
extern void Shockwave_Spawn(AtptVars *);
extern void ion_spark_spawn(Vec3 *, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern void Speech_Queue(s32, s32, s32, f32);
extern s32 World_LineOfSight(Vec3 *, Vec3 *, void *, s32);
extern void coll_model_world_center_get(ModelInst *, Vec3 *);
extern Shadow *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, AtptVars *, Shadow *);
extern void shadow_spawn_static_decal(AtptVars *, f32, f32, s32);
extern u16 Player_GetObjId(s32);
extern void random_cone_dir(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3 *, f32, f32);
extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);
extern void shockwave_spawn(s32, Vec3 *, s32, u8 *, f32, f32, f32, f32);
extern void dust_cloud_emitter_spawn(AtptVars *, s32, f32, f32, f32, f32);
extern void weapon_hit_fx_spawn(void *);
extern void asys_SetTime(s32, f32);
extern void asys_Apply(s32);
extern void L3d_CheckZone(AtptVars *, f32, u8 *);
extern void actor_ai_create(s32 *, s32, GameObj *, void (*)(GameObj *), void *);
extern void actor_ai_destroy(s32 *);
extern void actor_ai_despawn_if_flagged(s32);
extern void Ai_ForwardHit(GameObj *, void *);
extern u8 ai_acquire_target(s32, s32, s32, f32);
extern u8 ai_is_target_in_alt_cone(s32);
extern void Ai_OnDestroyed(s32, s32, AtptActor *, s32, s32 *);
extern s32 ai_get_hp(s32);
extern s32 ai_sub_hp(s32, u16);
extern s32 ai_get_faction(s32);
extern void ai_clear_target(s32);
extern void actor_entry_mark_dead(GameObj *);
extern void ai_update_weapon(s32, f32, s32, f32);
extern void Ai_CountMode1(GameObj *);
extern void ai_path_attach_ex(s32, void *, f32, s32, f32, f32, s32);
extern void AiMove_Update(s32, f32);
extern void ai_path_set_trail_params(s32, f32, u8, u8, u8, s32);
extern void ai_path_update_flags(s32, s32, s32);
extern void *AnimSystem_Load(const char *);
extern f64 fabs(f64);
extern f32 fabsf(f32);
s32 Atpt_AimGun(Wrapper_800db814 *arg0, s32 arg1);

void Atpt_OnAiReset(Wrapper_800db580 *arg0) {
    Obj_800db580 *s1 = arg0->unk4;

    if (Ai_InitHealth(s1->unk38, s1->unk34->unk6C, s1->unk34) > 0) {
        s32 off;
        Sub_800db580 *sub;
        Sub_800db580 *p;
        void *tmp;

        s1->unk6C = 0;
        s1->unk60 = 0;
        s1->unk6E = 0;
        s1->unk5C = 1.0f;
        off = g_Difficulty * 4;
        s1->unk58 = ((Sub_800db580 *)((u32)off + (u32)s1->unk34))->unkBC * 10.0f;
        tmp = s1->unk34;
        p = (Sub_800db580 *)((u32)off + (u32)tmp);
        sub = (Sub_800db580 *)tmp;
        ai_target_cone_init(s1->unk38, p->unkB4, p->unkB8, p->unkC0, p->unkC4);
        tmp = (void *)&Atpt_AimGun;
        ai_set_weapon_slot(s1->unk38, sub->unkC8, sub->unkCC, sub->unkD0, sub->unkD4, tmp, 0, 10.0f, 15.0f, 0);
        Ai_SetMode(s1->unk38, s1->unk34->unkA0);
    } else {
        s1->unk6C = 3;
    }
}

void Atpt_AdvanceAnim(Obj_800db694 *arg0, f32 arg1, u8 arg2) {
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);

    f32 *times;
    u8 *kinds;

    switch (arg0->unk84) {
    case 0:
        times = g_atpt_walk_sfx_times;
        kinds = g_atpt_walk_sfx_kinds;
        break;
    case 1:
        times = g_atpt_start_sfx_times;
        kinds = g_atpt_start_sfx_kinds;
        break;
    case 2:
        times = g_atpt_stop_sfx_times;
        kinds = g_atpt_stop_sfx_kinds;
        break;
    default:
        return;
    }

    arg0->unk70 += arg1 / arg0->unkA0;
    if (arg0->unk70 > 1.0f) {
        arg0->unk78 = 0;
        arg0->unk70 = arg0->unk9C;
        arg0->unk74 = times[0];
        return;
    }
    if (!arg2 && arg0->unk74 <= arg0->unk70) {
        s16 idx = arg0->unk78;
        arg0->unk78 = idx + 1;
        if (kinds[idx] == 0) {
            sndAddEmitter(0, arg0, arg0->unk24, 12.0f, 0.3f, 0, 0x61, 120, 40);
        } else {
            sndAddEmitter(0, arg0, arg0->unk24, 12.0f, 0.3f, 0, 0x62, 120, 40);
        }
        arg0->unk74 = times[arg0->unk78];
    }
}

s32 Atpt_AimGun(Wrapper_800db814 *arg0, s32 arg1) {
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);

    Obj_800db814 *s1 = arg0->unk4;
    Transform_800db814 sp28;
    Msg10_800db814 sp58;
    u8 res;

    hob_inst_get_hardpoint(s1->unk30, "a_b", arg1, &sp28, 0, 0);
    if (arg1 == 0) {
        ai_set_weapon_sub_delay(s1->unk38, 1.0f / 15.0f, 0);
        s1->unk5C = 0.0f;
    }
    res = ai_check_line_of_fire(s1->unk38, &sp28, 0, NULL);
    if (res == 1) {
        sp58.unk0 = 0;
        sp58.unk2 = ai_get_target_id(s1->unk38);
        sp58.unkC = 5.0f;
        sp58.unk10 = ((Sub_800db814 *)((u32)(g_Difficulty * 4) + (u32)s1->unk34))->unkD8;
        actor_send_msg(ai_fire_projectile(s1->unk38, 4, &sp28, &g_atpt_shot_spread, res, 10.0f, -1.0f), 10, &sp58);
        sndAddEmitter(0, s1, s1->unk24, 20.0f, 0.4f, 0, 12, 120, 40);
    }
    return 0;
}

void Atpt_UpdateMove(Obj_800db964 *arg0, f32 arg1) {
    extern void hal_MtxTransformPoint(Mat_800db964 *, Vec3_800db964 *, Vec3_800db964 *);
    extern void rot_matrix_angle_neg_call(Mat_800db964 *, f32);
    extern void sincos_rotate_buffer_apply(Mat_800db964 *, f32);
    extern void pose_to_mtx34_scaled(Mat_800db964 *, Obj_800db964 *, f32);

    if (ai_has_valid_target(arg0->f_0x38) == 1 && ai_is_target_in_cone(arg0->f_0x38) == 1) {
        Mat_800db964 mat;
        Mat_800db964 inv;
        Vec3_800db964 target;
        Vec3_800db964 cur;
        Vec3_800db964 aim;
        u8 tmp[0x30];
        f32 ang;

        ai_predict_target_pos(arg0, ai_get_target_pose(arg0->f_0x38, tmp), 10.0f, &aim);
        pose_to_mtx34_scaled(&mat, arg0, 1.0f);
        hal_MtxInverse(&inv, &mat);
        hal_MtxTransformPoint(&inv, &aim, &cur);
        cur.x += arg0->f_0x54 * -0.033912f;
        cur.y += arg0->f_0x54 * 13.6147f;
        cur.z += arg0->f_0x54 * -6.70809f;
        hal_VecNormalizeTo(&target, &cur);
        sincos_rotate_buffer_apply(&mat, arg0->pitch);
        rot_matrix_angle_neg_call(&mat, arg0->yaw);
        hal_MtxTransformPoint(&mat, &g_atpt_forward, &cur);
        ang = math_acos_via_asin_complement(three_component_dot_product(&cur, &target)) * 57.29578f;
        if (ang > 0.001f) {
            struct { Vec3_800db964 s; f32 pad; } axis_w;
            Quat_800db964 q;
            Vec3_800db964 cross;
            struct { Vec3_800db964 s; f32 pad; } a_w;
            struct { Vec3_800db964 s; f32 pad; } b_w;
            f32 yaw;
            f32 pitch;

            if (arg0->f_0x58 * arg1 < ang) {
                ang = arg0->f_0x58 * arg1;
            }
            hal_VecCross(&axis_w.s, &cur, &target);
            hal_VecNormalize(&axis_w.s);
            quat_from_unit_axis_angle(&q, &axis_w.s, ang);
            quat_rotate_vector(&q, &cur, &target);
            axis_w.s.x = target.x;
            axis_w.s.y = 0.0f;
            axis_w.s.z = target.z;
            yaw = math_acos_via_asin_complement(three_component_dot_product(&g_atpt_forward, &axis_w.s) / (vec3_length(&g_atpt_forward) * vec3_length(&axis_w.s))) * 57.29578f;
            a_w.s = g_atpt_forward;
            a_w.s.y = 0.0f;
            b_w.s = axis_w.s;
            b_w.s.y = 0.0f;
            hal_VecCross(&cross, &a_w.s, &b_w.s);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            rot_matrix_angle_fill_b(&mat, -yaw);
            hal_MtxTransformPoint(&mat, &target, &axis_w.s);
            axis_w.s.x = 0.0f;
            arg0->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_atpt_forward, &axis_w.s) / (vec3_length(&g_atpt_forward) * vec3_length(&axis_w.s))) * 57.29578f;
            if (!(axis_w.s.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch;
            if (arg0->yaw > 25.0f) {
                arg0->yaw = 25.0f;
            } else if (arg0->yaw < -25.0f) {
                arg0->yaw = -25.0f;
            }
            if (arg0->pitch > 25.0f) {
                arg0->pitch = 25.0f;
            } else if (arg0->pitch < -25.0f) {
                arg0->pitch = -25.0f;
            }
        }
    } else {
        Mat_800db964 mat;
        Vec3_800db964 target;
        Vec3_800db964 cur;
        f32 ang;

        sincos_rotate_buffer_apply(&mat, arg0->pitch);
        rot_matrix_angle_neg_call(&mat, arg0->yaw);
        hal_MtxTransformPoint(&mat, &g_atpt_forward, &cur);
        ang = math_acos_via_asin_complement(three_component_dot_product(&g_atpt_forward, &cur)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3_800db964 axis;
            Quat_800db964 q;
            Vec3_800db964 cross;
            Vec3_800db964 a;
            Vec3_800db964 b;
            f32 yaw;
            f32 pitch;

            if (arg0->f_0x58 * (arg1 * 30.0f) < ang) {
                ang = arg0->f_0x58 * (arg1 * 30.0f);
            }
            hal_VecCross(&axis, &cur, &g_atpt_forward);
            hal_VecNormalize(&axis);
            quat_from_unit_axis_angle(&q, &axis, ang);
            quat_rotate_vector(&q, &cur, &target);
            axis.x = target.x;
            axis.y = 0.0f;
            axis.z = target.z;
            yaw = math_acos_via_asin_complement(three_component_dot_product(&g_atpt_forward, &axis) / (vec3_length(&g_atpt_forward) * vec3_length(&axis))) * 57.29578f;
            a = g_atpt_forward;
            a.y = 0.0f;
            b = axis;
            b.y = 0.0f;
            hal_VecCross(&cross, &a, &b);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            rot_matrix_angle_fill_b(&mat, -yaw);
            hal_MtxTransformPoint(&mat, &target, &axis);
            axis.x = 0.0f;
            arg0->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_atpt_forward, &axis) / (vec3_length(&g_atpt_forward) * vec3_length(&axis))) * 57.29578f;
            if (!(axis.y <= 0.0f)) {
                pitch = -pitch;
            }
            arg0->pitch = pitch;
        }
    }
}

void Atpt_SwitchAnim(Obj_800dbf10 *arg0) {
    extern s32 asys_Create(s32, s32);
    extern s32 asys_Free(s32);
    extern s32 asys_DisableTrack(s32);
    extern s32 asys_SetLength(s32, f32);

    asys_DisableTrack(arg0->unk98);
    asys_Free(arg0->unk94);
    switch (arg0->unkB3) {
    case 1:
        arg0->unk84 = 2;
        arg0->unkA0 = 1.0f / (arg0->unkA0 * arg0->unkA4);
        arg0->unkA4 = 0.14400001f / arg0->unk54;
        break;
    case 2:
        arg0->unk9C = 0;
        arg0->unk84 = 1;
        arg0->unkA0 = 1.0f / (arg0->unkA0 * arg0->unkA4);
        arg0->unkA4 = 0.074999996f / arg0->unk54;
        break;
    case 3:
        arg0->unk84 = 0;
        arg0->unkA0 = 1.0f / (arg0->unkA0 * arg0->unkA4);
        arg0->unkA4 = 0.06f / arg0->unk54;
        break;
    default:
        return;
    }
    arg0->unkA0 = 1.0f / (arg0->unkA0 * arg0->unkA4);
    arg0->unk94 = asys_Create(arg0->unk30->unk18, arg0->unk88[arg0->unk84]);
    arg0->unk98 = asys_EnableTrack(arg0->unk94, 0);
    asys_SetLength(arg0->unk94, arg0->unkA0);
    Atpt_AdvanceAnim(arg0, 10.0f, 1);
    arg0->unkB3 = 0;
}

static inline s32 Atpt_UpdateFollowLeader(AtptVars *atpt) {
    extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
    extern void rot_matrix_angle_neg_call(Mat34 *, f32);
    extern void sincos_rotate_buffer_apply(Mat34 *, f32);

    s32 ret = 0;
    if (ai_has_valid_target(atpt->ai) == 1) {
        ObjBody saved;
        Mat34 m;

        saved = atpt->body;
        sincos_rotate_buffer_apply(&m, atpt->pitch);
        rot_matrix_angle_neg_call(&m, atpt->yaw);
        hal_MtxTransformPoint(&m, &saved.fwd, &atpt->body.fwd);
        hal_MtxTransformPoint(&m, &saved.up, &atpt->body.up);
        if (ai_is_target_in_alt_cone(atpt->ai) == 1) {
            ret = 1;
        }
        atpt->body = saved;
    }
    return ret;
}

s32 Atpt_Handler(GameObj *obj, u16 msg, void *data) {
    extern void rot_matrix_angle_neg_call(Mat34 *, f32);
    extern void pose_to_mtx34_scaled(Mat34 *, AtptVars *, f32);
    extern s32 asys_Create(void *, void *);
    extern void asys_Free(s32);
    extern void asys_DisableTrack(s32);
    extern void asys_SetLength(s32, f32);
    extern void sndAddEmitter(s32, AtptVars *, Vec3 *, f32, f32, s32, s32, s32, s32);

    AtptVars *atpt = obj->data;

    switch (msg) {
        case 1:
        case 8: {
            AtptActor *a = (AtptActor *)data;
            SpawnAltParams *alt = (SpawnAltParams *)data;
            const u8 *pathName;
            f32 inv;

            if ((obj->flags & 0x20) == 0) {
                atpt->actor = a;
                atpt->body.pos.x = a->pos.x;
                atpt->body.pos.y = a->pos.y;
                atpt->body.pos.z = a->pos.z;
                pathName = (u8 *)(a->pathNameOfs + (u32)a);
            } else {
                a = alt->cloneParam;
                atpt->actor = a;
                if (alt->appearObj[2] == 3) {
                    atpt->body.pos = *alt->appearPos;
                    pathName = alt->name;
                } else {
                    atpt->body.pos.x = 0.0f;
                    atpt->body.pos.y = 0.0f;
                    atpt->body.pos.z = 0.0f;
                    pathName = (const u8 *)"-";
                }
            }
            atpt->inst = hob_inst_create("atpt_imp");
            atpt->inst->lodDist = (g_ExpansionPakPresent[0] != 0) ? &g_atpt_lod_dist_hires : &g_atpt_lod_dist_lores;
            pose_set_euler(atpt, a->euler.x, a->euler.y, a->euler.z);
            atpt->body.vel.x = atpt->body.vel.y = atpt->body.vel.z = 0.0f;
            inv = 1.0f / atpt->inst->def->radius;
            atpt->scale = inv * a->scale.x;
            hal_MtxSetScale(&atpt->inst->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
            sincos_rotate_buffer_scaled(&atpt->inst->local, a->euler.x);
            rot_matrix_angle_neg_call(&atpt->inst->local, a->euler.y);
            rot_matrix_angle_fill(&atpt->inst->local, a->euler.z);
            vec3_add_inplace(&atpt->inst->local, atpt->body.pos.x, atpt->body.pos.y, atpt->body.pos.z);
            obj->frame = atpt;
            obj->inst = atpt->inst;
            atpt->objNode = actor_list_add(g_ObjListIds[0xE], obj);
            atpt->targetNode = actor_list_add(g_ObjListIds[a->side == 1 ? 0x17 : 0x16], obj);
            atpt->gunsNode = hob_inst_find_node_by_name(atpt->inst, "rohr_tra", &atpt->gunsInfo);
            atpt->barrelsNode = hob_inst_find_node_by_name(atpt->inst, "barrel_t", &atpt->barrelsInfo);
            atpt->sideNode = actor_list_add(g_ObjListIds[a->side == 1 ? 7 : 9], obj);
            if (a->inRadarList != 0) {
                atpt->radarNode = actor_list_add(g_ObjListIds[a->side == 1 ? 0xD : 0xC], obj);
            } else {
                atpt->radarNode = 0xFFFF;
            }
            atpt->radius = atpt->inst->def->sphereScale * atpt->scale;
            atpt->yaw = 0.0f;
            atpt->pitch = 0.0f;
            atpt->farTicks = 0;
            atpt->shadow = shadow_mesh_alloc(atpt->scale * 6.0f, atpt->scale * 10.0f, 0xA);
            atpt->shadow->fadeHeight = 1.0f;
            atpt->shadow->offsFwd = atpt->scale * 0.0f;
            atpt->shadow->heightShift = 0.0f;
            atpt->shadow->maxAlpha = 0.6f;
            actor_ai_create(&atpt->ai, 0, obj, Atpt_OnAiReset, msg != 1 ? (void *)alt : NULL);
            if (*pathName != '-') {
                ai_path_attach_ex(atpt->ai, Actor_Find(pathName), atpt->actor->splineSpeed, atpt->actor->pathStart, atpt->actor->liftDist, atpt->actor->liftRoll, 0);
                ai_path_update_flags(atpt->ai, 0x17, 0);
            }
            atpt->clip = 0;
            atpt->soundPhase = 0.0f;
            atpt->stride = 0.06f / atpt->scale;
            atpt->nextSound = g_atpt_walk_sfx_times[0];
            atpt->soundIndex = 0;
            atpt->request = 0;
            atpt->animData[0] = AnimSystem_Load("reb_stuff/atpt_walk");
            atpt->animData[1] = AnimSystem_Load("reb_stuff/atpt_start");
            atpt->animData[2] = AnimSystem_Load("reb_stuff/atpt_stop");
            atpt->animObj = asys_Create(atpt->inst->child, atpt->animData[atpt->clip]);
            atpt->animTrack = asys_EnableTrack(atpt->animObj, 0);
            atpt->phase = fabsf(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f);
            atpt->clipLength = 1.0f / (atpt->actor->splineSpeed * atpt->stride);
            asys_SetLength(atpt->animObj, atpt->clipLength);
            asys_SetTime(atpt->animObj, 0.0f);
            break;
        }
        case 2: {
            if (atpt->animData[0] != NULL) {
                atpt->animData[0] = NULL;
                asys_DisableTrack(atpt->animTrack);
                asys_Free(atpt->animObj);
            }
            heap_free(atpt->shadow);
            Ai_OnDestroyed(atpt->ai, ai_get_hp(atpt->ai) <= 0, atpt->actor, 0, &atpt->actor->ev70);
            actor_ai_destroy(&atpt->ai);
            hob_inst_destroy(atpt->inst);
            break;
        }
        case 3: {
            f32 dt = *(f32 *)data;
            f32 step = dt * 4.0f;
            if (atpt->recoilTimer < 1.0f) {
                atpt->recoilTimer += step;
                if (atpt->recoilTimer > 1.0f) {
                    atpt->recoilTimer = 1.0f;
                    atpt->recoil = 0.0f;
                } else if (atpt->recoilTimer < 0.2f) {
                    atpt->recoil = atpt->recoilTimer * 5.0f;
                } else {
                    atpt->recoil = 1.0f - (atpt->recoilTimer - 0.2f) * 1.25f;
                }
            }
            switch (atpt->state) {
                case 0:
                    atpt->state = 1;
                case 1: {
                    switch (atpt->clip) {
                        case 0:
                            L3d_CheckZone(atpt, dt, atpt->actor->zones);
                            AiMove_Update(atpt->ai, dt);
                            atpt->phase += dt / atpt->clipLength;
                            if (atpt->phase >= 1.0f) {
                                atpt->phase -= 1.0f;
                                if (atpt->request != 0) {
                                    Atpt_SwitchAnim(atpt);
                                }
                            }
                            Atpt_AdvanceAnim(atpt, dt, 0);
                            break;
                        case 1:
                            L3d_CheckZone(atpt, dt, atpt->actor->zones);
                            AiMove_Update(atpt->ai, dt);
                            atpt->phase += dt / atpt->clipLength;
                            if (atpt->phase >= 1.0f) {
                                atpt->phase -= 1.0f;
                                atpt->request = 3;
                                Atpt_SwitchAnim(atpt);
                            }
                            Atpt_AdvanceAnim(atpt, dt, 0);
                            break;
                        case 2:
                            if (atpt->phase < 1.0f) {
                                atpt->phase += dt / atpt->clipLength;
                                if (atpt->phase >= 1.0f) {
                                    atpt->phase = 1.0f;
                                    ai_path_set_trail_params(atpt->ai, atpt->waitTime, atpt->waitFlag, atpt->waitFlagValue, atpt->waitCounter, atpt->waitCount);
                                } else {
                                    L3d_CheckZone(atpt, dt, atpt->actor->zones);
                                    AiMove_Update(atpt->ai, dt);
                                    Atpt_AdvanceAnim(atpt, dt, 0);
                                }
                            } else {
                                AiMove_Update(atpt->ai, dt);
                                if (atpt->request != 0) {
                                    Atpt_SwitchAnim(atpt);
                                }
                            }
                            break;
                        default:
                            break;
                    }
                    asys_SetTime(atpt->animObj, atpt->phase * atpt->clipLength);
                    if (ai_acquire_target(atpt->ai, atpt->actor->targetMode1, atpt->actor->targetMode2, dt) != 0) {
                        atpt->state = 1;
                    }
                    Atpt_UpdateMove(atpt, dt);
                    if (Atpt_UpdateFollowLeader(atpt) == 1) {
                        ai_update_weapon(atpt->ai, dt, 0, 0.0f);
                    }
                    break;
                }
                case 2: {
                    Vec3 p;
                    Vec3 v;
                    Vec3 center;
                    u8 color[4] = {0x9C, 0x52, 0x10, 0xFF};
                    f32 size = atpt->scale * 13.333f;
                    s16 r;
                    s32 count;
                    s32 i;

                    coll_model_world_center_get(atpt->inst, &center);
                    ion_spark_spawn(&center, atpt->radius * 3.0f);
                    Shockwave_Spawn(atpt);
                    sndAddEmitter(0, atpt, &atpt->body.vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
                    if (g_ExpansionPakPresent[0] != 0) {
                    do_flash:
                        shockwave_spawn(0x8002, &center, 0, NULL, size * 0.75f, size * 1.2f, 1.0f, 0.6f);
                        shockwave_spawn(0x8003, &center, 0, color, size * 0.6f, size, 1.0f, 0.6f);
                    } else {
                        switch (g_CurrentLevelId) {
                            case 3:
                            case 6:
                            case 9:
                            case 0xD:
                                break;
                            default:
                                goto do_flash;
                        }
                    }
                    dust_cloud_emitter_spawn(atpt, 0xFFFF, 1.6f, size * 1.6f, 1.4f, 1.0f);
                    r = Rand_Next();
                    count = (s16)(r % 3) + 4;
                    for (i = 0; i < count; i++) {
                        f32 spin;
                        f32 life;
                        f32 sc;

                        random_cone_dir(&p, &v, atpt->radius * 0.5f, 0x3C, 0, 0);
                        p.x += center.x;
                        p.y += center.y;
                        p.z += center.z;
                        vec3_scale_random_range(&v, 3.0f, 4.0f);
                        spin = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                        life = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.0078125f)) + 1.399999976158142);
                        sc = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + 0.20000000298023224);
                        Sfx_SpawnDebris(&p, &v, spin, life, sc);
                    }
                    shadow_spawn_static_decal(atpt, atpt->scale * 14.400001f, atpt->scale * 20.0f, 0xC);
                    atpt->state = 3;
                    actor_destroy(obj->id);
                    return 1;
                }
                default:
                    break;
            }
            if (atpt->actor->removeWhenFar == 0 || level_obj_in_despawn_range(atpt) != 0) {
                atpt->farTicks = 0;
            } else {
                atpt->farTicks++;
                if (atpt->farTicks > 0x14) {
                    actor_destroy(obj->id);
                    return 1;
                }
            }
            actor_ai_despawn_if_flagged(atpt->ai);
            break;
        }
        case 4: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            if (Model_IsVisible(args->view, atpt->inst, atpt, atpt->radius) != 0) {
                if (atpt->state != 3) {
                    Vec3 pt;
                    Vec3 from;
                    Vec3 delta;
                    ModelNodeInfo *info;
                    Mat34 *m;

                    pt.x = atpt->body.pos.x - (atpt->body.fwd.x * atpt->scale * 0.3f);
                    pt.y = atpt->body.pos.y - (atpt->scale * 20.0f);
                    pt.z = atpt->body.pos.z - (atpt->body.fwd.z * atpt->scale * 0.3f);
                    m = &g_ViewCamera->view;
                    from.x = m->m[9];
                    from.y = m->m[10];
                    from.z = m->m[11];
                    delta.x = pt.x - from.x;
                    delta.y = pt.y - from.y;
                    delta.z = pt.z - from.z;
                    if (World_LineOfSight(&from, &delta, &g_HeightCache, 0) == 0) {
                        asys_Apply(atpt->animObj);
                    }
                    info = atpt->gunsInfo;
                    m = &atpt->gunsNode->local;
                    vec3_add_inplace(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
                    sincos_rotate_buffer_scaled(m, atpt->pitch);
                    rot_matrix_angle_neg_call(m, atpt->yaw);
                    vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
                    info = atpt->barrelsInfo;
                    m = &atpt->barrelsNode->local;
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
                    vec3_add_inplace(m, 0.0f, 0.0f, atpt->recoil * -2.0f);
                    if ((info->flags & 9) == 9) {
                        vec3_add_inplace(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
                    } else if ((info->flags & 9) == 8) {
                        vec3_add_inplace(m, info->trans.x, info->trans.y, info->trans.z);
                    } else if (info->flags & 1) {
                        vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
                    }
                }
                pose_to_mtx34_scaled(&atpt->inst->local, atpt, atpt->scale);
                Model_Draw(args->view, atpt->inst, atpt, atpt->radius);
            } else {
                hob_inst_release_slot(atpt->inst);
                pose_to_mtx34_scaled(&atpt->inst->local, atpt, atpt->scale);
            }
            if (atpt->shadow != NULL) {
                shadow_mesh_submit(args->drawList, args->view, atpt, atpt->shadow);
            }
            break;
        }
        case 5: {
            HitMsg *hit = (HitMsg *)data;
            if (ai_get_hp(atpt->ai) > 0) {
                weapon_hit_fx_spawn(data);
                sndAddEmitter(0, atpt, &atpt->body.vel, 24.0f, 0.5f, 0, 0x29, 0x7D, 0x50);
                if (ai_sub_hp(atpt->ai, hit->damage) <= 0) {
                    atpt->state = 2;
                    actor_list_remove(atpt->objNode, obj);
                    actor_list_remove(atpt->targetNode, obj);
                    actor_list_remove(atpt->sideNode, obj);
                    if (atpt->radarNode != 0xFFFF) {
                        actor_list_remove(atpt->radarNode, obj);
                    }
                    actor_list_add(g_ObjListIds[0xA], obj);
                    Actor_ApplyFlags(atpt->actor->ev78, atpt->actor->ev7C, atpt->actor->ev70, atpt->actor->ev74, atpt->actor->ev80, atpt->actor->ev84);
                    Ai_CountMode1(obj);
                    ai_clear_target(atpt->ai);
                    actor_entry_mark_dead(obj);
                } else if (hit->shooterId != 0xFFFF && ai_get_faction(atpt->ai) == 0 && hit->shooterId == (Player_GetObjId(0) & 0xFFFF) && g_AtptSpeechTime < g_MissionTime) {
                    g_AtptSpeechTime = g_MissionTime + 20.0f;
                    if (g_CurrentLevelId == 0xB) {
                        Speech_Queue((Rand_Next() & 1) ? 0x1F0 : 0x217, 0x73, 0, 0.0f);
                    } else {
                        Speech_Queue(0x217, 0x73, 0, 0.0f);
                    }
                }
            }
            if (hit->sourceId != 0xFFFF) {
                actor_destroy(hit->sourceId);
            }
            break;
        }
        case 9: {
            NoteMsg *ev = (NoteMsg *)data;
            switch (ev->kind) {
                case 1:
                    atpt->waitFlag = ev->waitFlag;
                    atpt->waitFlagValue = ev->waitFlagValue;
                    atpt->waitCounter = ev->waitCounter;
                    atpt->waitCount = ev->waitCount;
                    atpt->waitTime = ev->arg0.f;
                    atpt->request = 1;
                    break;
                case 2:
                    atpt->clipLength = 1.0f / (ev->arg0.f * atpt->stride);
                    asys_SetLength(atpt->animObj, atpt->clipLength);
                    break;
                case 3:
                    atpt->request = 2;
                    break;
                case 8:
                    if (ai_get_hp(atpt->ai) > 0) {
                        actor_list_remove(atpt->targetNode, obj);
                        atpt->targetNode = actor_list_add(g_ObjListIds[ev->arg0.i == 1 ? 0x17 : 0x16], obj);
                        actor_list_remove(atpt->sideNode, obj);
                        atpt->sideNode = actor_list_add(g_ObjListIds[ev->arg0.i == 1 ? 7 : 9], obj);
                        if (atpt->radarNode != 0xFFFF) {
                            actor_list_remove(atpt->radarNode, obj);
                            if (atpt->actor->inRadarList != 0) {
                                atpt->radarNode = actor_list_add(g_ObjListIds[ev->arg0.i == 1 ? 0xD : 0xC], obj);
                            }
                        }
                        Ai_SetMode(atpt->ai, ev->arg0.i);
                    }
                    break;
                default:
                    break;
            }
            break;
        }
        case 7:
            Ai_ForwardHit(obj, data);
            break;
        default:
            break;
    }
    return 1;
}

void Atpt_ResetLevel(void) {
    g_AtptSpeechTime = 0.0f;
}
