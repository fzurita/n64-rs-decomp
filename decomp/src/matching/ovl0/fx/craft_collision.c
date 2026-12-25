/* Merged Pure-C TU: ovl0/fx/craft_collision (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x6C];
    u8 unk6C[0x24];
    f32 unk90;
    u8 pad94[0x14];
    s32 unkA8;
    u8 padAC[0xC];
    s32 unkB8;
    s32 unkBC;
    f32 unkC0;
    s32 unkC4;
    f32 unkC8;
    s32 unkCC;
    s32 unkD0;
    s32 unkD4;
    f32 unkD8;
} Sub_800d5ed0;
typedef struct {
    u8 pad0[0x34];
    Sub_800d5ed0 *unk34;
    s32 unk38;
    u8 pad3C[0x38];
    s32 unk74[2];
    s32 unk7C[2];
    u8 pad84[0x15];
    u8 unk99;
    s8 unk9A;
    s8 unk9B;
    f32 unk9C;
    f32 unkA0;
    f32 unkA4[2];
    s32 unkAC[2];
} Obj_800d5ed0;
typedef struct {
    u8 pad0[4];
    Obj_800d5ed0 *unk4;
} Wrapper_800d5ed0;
typedef struct {
    u8 unk0[0x18];
    f32 unk18;
    f32 unk1C;
} WpnCfg_800d5ed0;
typedef struct { u8 pad[0x18]; f32 speed; u8 pad1C[4]; } WepSpec20;
typedef struct {
    u8 data[0x30];
} Transform_800d62c4;
typedef struct {
    u8 pad0[0xDC];
    f32 unkDC;
} Sub_800d62c4;
typedef struct {
    u8 pad0[0x24];
    u8 unk24[0xC];
    s32 unk30;
    Sub_800d62c4 *unk34;
    s32 unk38;
    u8 pad3C[0x5D];
    u8 unk99;
    u8 pad9A[0xE];
    f32 unkA8;
} Obj_800d62c4;
typedef struct {
    u8 pad0[4];
    Obj_800d62c4 *unk4;
} Wrapper_800d62c4;
typedef struct {
    u8 pad0[0xC];
    u8 unkC[0x10];
    f32 unk1C;
} WpnCfg_800d62c4;
typedef struct {
    u8 data[0x30];
} Transform_800d6404;
typedef struct {
    u8 pad0[0xDC];
    f32 unkDC;
} Sub_800d6404;
typedef struct {
    u8 pad0[0x24];
    u8 unk24[0xC];
    s32 unk30;
    Sub_800d6404 *unk34;
    s32 unk38;
    u8 pad3C[0x5D];
    u8 unk99;
    u8 pad9A[0xA];
    f32 unkA4;
    f32 unkA8;
} Obj_800d6404;
typedef struct {
    u8 pad0[4];
    Obj_800d6404 *unk4;
} Wrapper_800d6404;
typedef struct {
    u8 unk0[0xC];
    u8 unkC[0xC];
    f32 unk18;
    f32 unk1C;
} WpnCfg_800d6404;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800d6600;
typedef struct {
    Vec3_800d6600 pos;
    Vec3_800d6600 dir;
    Vec3_800d6600 up;
    Vec3_800d6600 right;
} Transform_800d6600;
typedef struct {
    f32 m[12];
} Mat34_800d6600;
typedef struct {
    Transform_800d6600 tf;
    u8 pad30[8];
    s32 unk38;
    u8 pad3C[0x38];
    f32 unk74[2];
    f32 unk7C[2];
    u8 pad84[0x15];
    u8 unk99;
} Obj_800d6600;
typedef struct {
    u8 pad0[0x30];
    f32 unk30[2];
    u8 pad38[0x28];
} Cfg_800d6600;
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
    u8 pad0[0xC];
    Vec3 fwd;
    u8 pad18[0x20];
    s32 ai;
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
    u8 pad0[0x18];
    s32 leadMode[2];
} TrainLeadTable;
typedef struct {
    u8 pad0[0x18];
    Vec3 aimOfs[2];
    f32 baseAngle[2];
    f32 yawMax[2];
    f32 yawMin[2];
    f32 pitchMax[2];
    f32 pitchMin[2];
    u8 pad58[0x8];
} TrainTurretTable;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800d70fc;
typedef struct {
    u8 pad0[0x1C];
    f32 mat[12];
} Part_800d70fc;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3_800d70fc pivot;
    Vec3_800d70fc scale;
    f32 rot[4];
    Vec3_800d70fc trans;
} Anim_800d70fc;
typedef struct {
    u8 pad0[0x30];
    u8 *model;
    u8 pad34[4];
    s32 ai;
    Part_800d70fc *partA[2];
    Part_800d70fc *partB[2];
    Part_800d70fc *partC[2];
    Anim_800d70fc *animA[2];
    Anim_800d70fc *animB[2];
    Anim_800d70fc *animC[2];
    u8 pad6C[4];
    f32 unk70;
    f32 yaw[2];
    f32 pitch[2];
    u8 pad84[0x15];
    u8 unk99;
    u8 pad9A[0x12];
    f32 recoil[2];
} Obj_800d70fc;
typedef struct {
    u8 pad0[0x58];
    f32 recoilScale[2];
} Cfg_800d70fc;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800d7588;
typedef struct {
    Vec3_800d7588 pos;
    Vec3_800d7588 dir;
    Vec3_800d7588 up;
    Vec3_800d7588 vel;
    s32 inst;
    u8 pad34[0x38];
    f32 radius;
    f32 scale;
    u8 pad74[0x25];
    u8 kind;
} Obj_800d7588;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
} ObjBody;
typedef struct {
    u8 pad0[0x20];
    void *lod2;
    u8 pad24[0x10];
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
    void *swivel[2];
    void *barrel[2];
    void *slide[2];
    u8 pad18[0x48];
} AttackCraftNodeNames;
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
    s32 pathStart;
    s32 pathA0;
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
    ModelInst *inst;
    CraftActor *actor;
    s32 ai;
    void *swivel[2];
    void *barrel[2];
    void *slide[2];
    void *swivelInfo[2];
    void *barrelInfo[2];
    void *slideInfo[2];
    f32 radius;
    f32 scale;
    u8 pad74[0x10];
    f32 hoverPhase;
    f32 hoverRate;
    Shadow *shadow;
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
    AttackCraftVars *data;
    AttackCraftVars *frame;
    ModelInst *inst;
    u8 pad10[6];
    u16 id;
} GameObj;
typedef struct {
    void *view;
    u8 pad4[4];
    void *drawList;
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

extern s32 Ai_InitHealth(s32, void *, void *);
extern void Ai_SetMode(s32, s32);
extern s32 ai_target_cone_init(s32, s32, s32, s32, f32);
extern f32 ai_set_weapon_slot(s32, s32, s32, s32, f32, void *, s32, f32, f32, s32);
extern u8 ai_has_valid_target(s32);
extern u8 ai_is_target_in_alt_cone(s32);
extern s32 ai_update_weapon(s32, f32, f32, s32);
extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
extern void hal_MtxInverse(Mat34 *, Mat34 *);
extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_fill_b(Mat34 *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
extern f32 vec3_length(Vec3 *);
extern void hal_VecNormalize(Vec3 *);
extern f32 hal_VecNormalizeTo(Vec3 *, Vec3 *);
extern f32 three_component_dot_product(Vec3 *, Vec3 *);
extern u8 ai_is_target_in_cone(s32);
extern Vec3 *ai_get_target_pose(s32, Mat34 *);
extern void ai_predict_target_pos(Obj *, Vec3 *, s32, Vec3 *);
extern void hal_MtxIdentity(f32 *);
extern s32 matrix_scale_mul(f32 *, f32, f32, f32);
extern s32 quat_to_matrix_convert_b(f32 *, f32 *);
extern s32 ai_get_hp(s32);
extern double fabs(double);
extern s32 Rand_Next(void);
extern s32 Shockwave_Spawn(Obj_800d7588 *);
extern s32 ion_spark_spawn(Vec3_800d7588 *, f32);
extern void coll_model_world_center_get(s32, Vec3_800d7588 *);
extern s32 random_cone_dir(Vec3_800d7588 *, Vec3_800d7588 *, f32, s32, s32, s32);
extern s32 vec3_scale_random_range(Vec3_800d7588 *, f32, f32);
extern s32 Sfx_SpawnDebris(Vec3_800d7588 *, Vec3_800d7588 *, f32, f32, f32);
extern void shockwave_spawn(s32, Vec3_800d7588 *, s32, void *, f32, f32, f32, f32);
extern s32 water_splash_spawn(Obj_800d7588 *, f32, f32, f32, f32, f32);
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
extern void *hob_inst_find_node_by_name(ModelInst *, void *, void **);
extern void pose_set_euler(AttackCraftVars *, f32, f32, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern Shadow *shadow_mesh_alloc(f32, f32, u16);
extern void shadow_mesh_submit(void *, void *, AttackCraftVars *, Shadow *);
extern void Sfx_AttachCraftGlows(void *, ModelInst *);
extern void model_flares_submit(void *, ModelInst *, void *);
extern void Sfx_FreeGlows(void *, ModelInst *);
extern void Sfx_AnimateGlows(void *, ModelInst *, f32);
extern void weapon_hit_fx_spawn(void *);
extern void craft_wake_spawn(u16, void *, f32, f32, f32, f32, f32, Vec3 *, f32);
extern void sndAddEmitterEx(void *, AttackCraftVars *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
extern void _sndRemoveEmitter(void *);
extern void sndUpdateEmitter(void *, AttackCraftVars *, Vec3 *, u8);
extern void L3d_CheckZone(AttackCraftVars *, f32, u8 *);
extern void actor_ai_create(s32 *, s32, GameObj *, void (*)(GameObj *), s32);
extern void actor_ai_destroy(s32 *);
extern void actor_ai_despawn_if_flagged(s32);
extern void Speech_Stub(s32);
extern void Ai_ForwardHit(GameObj *, void *);
extern s32 ai_acquire_target(s32, s32, s32, f32);
extern void Ai_OnDestroyed(s32, s32, CraftActor *, s32, s32 *);
extern s32 ai_sub_hp(s32, u16);
extern s32 ai_get_faction(s32);
extern void ai_clear_target(s32);
extern void actor_entry_mark_dead(GameObj *);
extern void Ai_CountMode1(GameObj *);
extern void ai_path_attach_ex(s32, void *, f32, s32, f32, f32, s32);
extern void ai_path_set_hover_height(s32, s32);
extern void AiMove_Update(s32, f32);
extern void ai_path_set_trail_params(s32, f32, u8, u8, u8, s32);
extern void ai_path_update_flags(s32, s32, s32);
extern void ai_path_set_speed(s32, f32, f32, f32, u8);
s32 AttackCraft_AimGun_A(Wrapper_800d6404 *arg0);
s32 AttackCraft_AimGun_B(Wrapper_800d62c4 *arg0);
s32 AttackCraft_AimGun_C(Wrapper_800d6404 *arg0);

void AttackCraft_OnAiReset(Wrapper_800d5ed0 *arg0) {
    extern WpnCfg_800d5ed0 g_AttackCraftGuns[];

    Obj_800d5ed0 *s1 = arg0->unk4;
    Sub_800d5ed0 *s2 = s1->unk34;
    s32 i;
    s32 off;
    Sub_800d5ed0 *p;

    s1->unk9A = 0;
    for (i = 0; i < 2; i++) {
        s1->unk74[i] = 0;
        s1->unk7C[i] = 0;
        s1->unkA4[i] = 1.0f;
        s1->unkAC[i] = 0;
    }
    s1->unk9B = 0;
    s1->unkA0 = s1->unk34->unk90;
    Ai_InitHealth(s1->unk38, s1->unk34->unk6C, s1->unk34);
    Ai_SetMode(s1->unk38, s1->unk34->unkA8);
    off = g_Difficulty * 4;
    s1->unk9C = ((Sub_800d5ed0 *)((u32)off + (u32)s1->unk34))->unkC0;
    p = (Sub_800d5ed0 *)((u32)off + (u32)s1->unk34);
    ai_target_cone_init(s1->unk38, p->unkB8, p->unkBC, p->unkC4, p->unkC8);
    switch (s1->unk99) {
    case 0:
        ai_set_weapon_slot(s1->unk38, s2->unkCC, s2->unkD0, s2->unkD4, s2->unkD8, (void *)&AttackCraft_AimGun_A, 0, g_AttackCraftGuns[s1->unk99].unk18, 15.0f, 0);
        ai_set_weapon_slot(s1->unk38, s2->unkCC, s2->unkD0, s2->unkD4, s2->unkD8, (void *)&AttackCraft_AimGun_B, 1, g_AttackCraftGuns[s1->unk99].unk1C, 15.0f, 0);
        break;
    case 1:
        ai_set_weapon_slot(s1->unk38, s2->unkCC, s2->unkD0, s2->unkD4, s2->unkD8, (void *)&AttackCraft_AimGun_C, 0, g_AttackCraftGuns[s1->unk99].unk18, 15.0f, 0);
        break;
    }
}

s32 AttackCraft_AimGun_A(Wrapper_800d6404 *arg0) {
    extern void hob_inst_get_hardpoint(s32, const char *, s32, void *, void *, s32);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
    extern void ai_turn_toward_lead_target(s32, void *, f32, f32);
    extern u8 ai_check_line_of_fire(s32, void *, s32, f32 *);
    extern u16 ai_fire_projectile(s32, s32, void *, void *, u8, f32, f32);
    extern WepSpec20 g_AttackCraftGuns[];

    Transform_800d6404 sp28;
    Transform_800d6404 sp58;
    Transform_800d6404 sp88;
    f32 spB8;
    f32 spBC;
    f32 aim;
    Obj_800d6404 *s2 = arg0->unk4;
    hob_inst_get_hardpoint(s2->unk30, "b_c", 0, &sp28, &sp88, 0);
    hob_inst_get_hardpoint(s2->unk30, "b_c", 1, &sp58, &sp88, 1);
    aim = ((Sub_800d6404 *)((u32)(g_Difficulty * 4) + (u32)s2->unk34))->unkDC;
    if (aim != 0.0f) {
        ai_turn_toward_lead_target(s2->unk38, &sp28, g_AttackCraftGuns[s2->unk99].speed, aim);
        ai_turn_toward_lead_target(s2->unk38, &sp58, g_AttackCraftGuns[s2->unk99].speed, aim);
    }
    if (ai_check_line_of_fire(s2->unk38, &sp28, 0, &spB8) == 1 &&
        ai_check_line_of_fire(s2->unk38, &sp58, 0, &spBC) == 1) {
        s2->unkA4 = 0.0f;
        ai_fire_projectile(s2->unk38, 2, &sp28, &g_AttackCraftGuns[s2->unk99], 1, g_AttackCraftGuns[s2->unk99].speed, spB8);
        ai_fire_projectile(s2->unk38, 2, &sp58, &g_AttackCraftGuns[s2->unk99], 0, g_AttackCraftGuns[s2->unk99].speed, spBC);
        sndAddEmitter(0, s2, s2->unk24, 14.0f, 0.1f, 0, 0x1C, 0x78, 0x28);
    }
    return 0;
}

s32 AttackCraft_AimGun_B(Wrapper_800d62c4 *arg0) {
    extern s32 hob_inst_get_hardpoint(s32, void *, s32, void *, s32, s32);
    extern s32 ai_turn_toward_lead_target(s32, void *, f32, f32);
    extern s32 ai_check_line_of_fire(s32, void *, s32, f32 *);
    extern s32 ai_fire_projectile(s32, s32, void *, void *, s32, f32, f32);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
    extern WpnCfg_800d62c4 g_AttackCraftGuns[];

    Obj_800d62c4 *s0 = arg0->unk4;
    Transform_800d62c4 sp28;
    f32 sp58;
    f32 f;
    u8 res;

    hob_inst_get_hardpoint(s0->unk30, "a", 0, &sp28, 0, 0);
    f = ((Sub_800d62c4 *)((u32)(g_Difficulty * 4) + (u32)s0->unk34))->unkDC;
    if (f != 0.0f) {
        ai_turn_toward_lead_target(s0->unk38, &sp28, g_AttackCraftGuns[s0->unk99].unk1C, f);
    }
    res = ai_check_line_of_fire(s0->unk38, &sp28, 1, &sp58);
    if (res == 1) {
        s0->unkA8 = 0.0f;
        ai_fire_projectile(s0->unk38, 2, &sp28, g_AttackCraftGuns[s0->unk99].unkC, res, g_AttackCraftGuns[s0->unk99].unk1C, sp58);
        sndAddEmitter(0, s0, s0->unk24, 14.0f, 0.1f, 0, 0x1C, 0x78, 0x28);
    }
    return 0;
}

s32 AttackCraft_AimGun_C(Wrapper_800d6404 *arg0) {
    extern s32 hob_inst_get_hardpoint(s32, void *, s32, void *, s32, s32);
    extern s32 ai_turn_toward_lead_target(s32, void *, f32, f32);
    extern u8 ai_check_line_of_fire(s32, void *, s32, f32 *);
    extern s32 ai_fire_projectile(s32, s32, void *, void *, s32, f32, f32);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
    extern WpnCfg_800d6404 g_AttackCraftGuns[];

    Obj_800d6404 *s1 = arg0->unk4;
    Transform_800d6404 sp28;
    Transform_800d6404 sp58;
    f32 sp88;
    f32 sp8C;
    f32 f;
    s32 res1;
    s32 res2;

    hob_inst_get_hardpoint(s1->unk30, "a", 0, &sp28, 0, 0);
    hob_inst_get_hardpoint(s1->unk30, "b", 0, &sp58, 0, 0);
    f = ((Sub_800d6404 *)((u32)(g_Difficulty * 4) + (u32)s1->unk34))->unkDC;
    if (f != 0.0f) {
        ai_turn_toward_lead_target(s1->unk38, &sp28, g_AttackCraftGuns[s1->unk99].unk18, f);
        ai_turn_toward_lead_target(s1->unk38, &sp58, g_AttackCraftGuns[s1->unk99].unk1C, f);
    }
    res1 = ai_check_line_of_fire(s1->unk38, &sp28, 0, &sp88);
    if (res1 == 1) {
        res2 = ai_check_line_of_fire(s1->unk38, &sp58, 0, &sp8C);
        if (res2 == 1) {
            s1->unkA4 = 0.0f;
            s1->unkA8 = 0.0f;
            ai_fire_projectile(s1->unk38, 2, &sp28, g_AttackCraftGuns[s1->unk99].unk0, res2, g_AttackCraftGuns[s1->unk99].unk18, sp88);
            ai_fire_projectile(s1->unk38, 2, &sp58, g_AttackCraftGuns[s1->unk99].unkC, 0, g_AttackCraftGuns[s1->unk99].unk1C, sp8C);
            sndAddEmitter(0, s1, s1->unk24, 14.0f, 0.1f, 0, 0x1C, 110, 40);
        }
    }
    return 0;
}

void AttackCraft_UpdateFollowLeader(Obj_800d6600 *arg0, f32 arg1) {
    extern void hal_MtxTransformPoint(void *, void *, void *);
    extern s32 rot_matrix_angle_neg_call(void *, f32);
    extern s32 sincos_rotate_buffer_apply(void *, f32);
    extern Cfg_800d6600 g_AttackCraftAim[];

    Transform_800d6600 saved;
    Mat34_800d6600 mat;
    s32 i;
    u8 res;

    for (i = 0; i < 2; i++) {
        if (ai_has_valid_target(arg0->unk38) == 1) {
            saved = arg0->tf;
            sincos_rotate_buffer_apply(&mat, arg0->unk7C[i] + g_AttackCraftAim[arg0->unk99].unk30[i]);
            rot_matrix_angle_neg_call(&mat, arg0->unk74[i]);
            hal_MtxTransformPoint(&mat, &saved.dir, &arg0->tf.dir);
            hal_MtxTransformPoint(&mat, &saved.up, &arg0->tf.up);
            switch (arg0->unk99) {
            case 0:
            case 1:
                res = ai_is_target_in_alt_cone(arg0->unk38);
                break;
            default:
                arg0->tf = saved;
                continue;
            }
            if (res == 1) {
                switch (i) {
                case 0:
                    ai_update_weapon(arg0->unk38, arg1, 0.0f, 0);
                    break;
                case 1:
                    ai_update_weapon(arg0->unk38, arg1, 0.0f, 1);
                    break;
                }
            }
            arg0->tf = saved;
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

void AttackCraft_UpdateMove(Obj *arg0, f32 arg1) {
    extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
    extern void rot_matrix_angle_neg_call(Mat34 *, f32);
    extern void sincos_rotate_buffer_apply(Mat34 *, f32);
    extern void pose_to_mtx34_scaled(Mat34 *, Obj *, f32);
    extern TrainLeadTable g_AttackCraftGuns[];
    extern TrainTurretTable g_AttackCraftAim[];

    s32 i;
    Mat34 m0;
    Mat34 m1;
    Vec3 dir;
    Vec3 cur;
    Vec3 leadPos;
    Mat34 tgtFrame;

    for (i = 0; i < 2; i++) {
        u8 hasTarget;

        pose_to_mtx34_scaled(&m0, arg0, 1.0f);
        hal_MtxInverse(&m1, &m0);
        if (arg0->kind != 0) {
            hasTarget = 0;
            if (ai_has_valid_target(arg0->ai) == 1) {
                hasTarget = (ai_is_target_in_cone(arg0->ai) == 1);
            }
        } else {
            switch (i) {
                case 0:
                    hasTarget = 0;
                    if (ai_has_valid_target(arg0->ai) == 1) {
                        hasTarget = (ai_is_target_in_cone(arg0->ai) == 1);
                    }
                    break;
                case 1:
                    hasTarget = 0;
                    dir = arg0->fwd;
                    arg0->fwd.x = -arg0->fwd.x;
                    arg0->fwd.y = -arg0->fwd.y;
                    arg0->fwd.z = -arg0->fwd.z;
                    if (ai_has_valid_target(arg0->ai) == 1) {
                        hasTarget = (ai_is_target_in_cone(arg0->ai) == 1);
                    }
                    arg0->fwd = dir;
                    break;
                default:
                    continue;
            }
        }
        if (hasTarget == 1) {
            f32 angle;

            ai_predict_target_pos(arg0, ai_get_target_pose(arg0->ai, &tgtFrame), g_AttackCraftGuns[arg0->kind].leadMode[i], &leadPos);
            hal_MtxTransformPoint(&m1, &leadPos, &cur);
            cur.x += g_AttackCraftAim[arg0->kind].aimOfs[i].x * arg0->scale;
            cur.y += g_AttackCraftAim[arg0->kind].aimOfs[i].y * arg0->scale;
            cur.z += g_AttackCraftAim[arg0->kind].aimOfs[i].z * arg0->scale;
            hal_VecNormalizeTo(&dir, &cur);
            sincos_rotate_buffer_apply(&m0, arg0->pitch[i] + g_AttackCraftAim[arg0->kind].baseAngle[i]);
            rot_matrix_angle_neg_call(&m0, arg0->yaw[i]);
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

                maxTurn = arg0->trackingSpeed * (arg1 * 30.0f);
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
                rot_matrix_angle_fill_b(&m0, -yaw + g_AttackCraftAim[arg0->kind].baseAngle[i]);
                hal_MtxTransformPoint(&m0, &dir, &axis.v);
                axis.raw.ix = 0;
                arg0->yaw[i] = yaw + g_AttackCraftAim[arg0->kind].baseAngle[i];
                pitch = SignedAnglePitch(&g_attackcraft_forward, &axis.v);
                arg0->pitch[i] = pitch + g_AttackCraftAim[arg0->kind].baseAngle[i];
                if (g_AttackCraftAim[arg0->kind].baseAngle[i] == 0.0f) {
                    if (arg0->yaw[i] > g_AttackCraftAim[arg0->kind].yawMax[i]) {
                        arg0->yaw[i] = g_AttackCraftAim[arg0->kind].yawMax[i];
                    } else if (arg0->yaw[i] < g_AttackCraftAim[arg0->kind].yawMin[i]) {
                        arg0->yaw[i] = g_AttackCraftAim[arg0->kind].yawMin[i];
                    }
                    if (arg0->pitch[i] > g_AttackCraftAim[arg0->kind].pitchMax[i]) {
                        arg0->pitch[i] = g_AttackCraftAim[arg0->kind].pitchMax[i];
                    } else if (arg0->pitch[i] < g_AttackCraftAim[arg0->kind].pitchMin[i]) {
                        arg0->pitch[i] = g_AttackCraftAim[arg0->kind].pitchMin[i];
                    }
                } else {
                    if (arg0->yaw[i] > 180.0f) {
                        if (360.0f - arg0->yaw[i] > g_AttackCraftAim[arg0->kind].yawMax[i]) {
                            arg0->yaw[i] = 360.0f - g_AttackCraftAim[arg0->kind].yawMax[i];
                        }
                    } else {
                        if (arg0->yaw[i] > g_AttackCraftAim[arg0->kind].yawMax[i]) {
                            arg0->yaw[i] = g_AttackCraftAim[arg0->kind].yawMax[i];
                        }
                    }
                    if (arg0->pitch[i] > 180.0f) {
                        if (360.0f - arg0->pitch[i] > g_AttackCraftAim[arg0->kind].pitchMax[i]) {
                            arg0->pitch[i] = 360.0f - g_AttackCraftAim[arg0->kind].pitchMax[i];
                        }
                    } else {
                        if (-arg0->pitch[i] < g_AttackCraftAim[arg0->kind].pitchMin[i]) {
                            arg0->pitch[i] = -g_AttackCraftAim[arg0->kind].pitchMin[i];
                        }
                    }
                }
            }
        } else {
            Mat34 m2;
            Vec3 dir2;
            Vec3 cur2;
            f32 angle;

            sincos_rotate_buffer_apply(&m2, arg0->pitch[i]);
            rot_matrix_angle_neg_call(&m2, arg0->yaw[i]);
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

                maxTurn = arg0->trackingSpeed * (arg1 * 30.0f);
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
                arg0->yaw[i] = yaw;
                arg0->pitch[i] = SignedAnglePitch(&g_attackcraft_forward, &axis.v);
            }
        }
    }
}

static inline void pre_xform_800d70fc(f32 *m, Anim_800d70fc *a) {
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

static inline void post_xform_800d70fc(f32 *m, Anim_800d70fc *a) {
    extern s32 vec3_add_inplace(f32 *, f32, f32, f32);

    if ((a->flags & 9) == 9) {
        vec3_add_inplace(m, a->trans.x + a->pivot.x, a->trans.y + a->pivot.y, a->trans.z + a->pivot.z);
    } else if ((a->flags & 9) == 8) {
        vec3_add_inplace(m, a->trans.x, a->trans.y, a->trans.z);
    } else if ((a->flags & 1) != 0) {
        vec3_add_inplace(m, a->pivot.x, a->pivot.y, a->pivot.z);
    }
}

void AttackCraft_UpdateDrawFrames(Obj_800d70fc *arg0, f32 arg1) {
    extern s32 vec3_add_inplace(f32 *, f32, f32, f32);
    extern s32 sincos_rotate_buffer_scaled(f32 *, f32);
    extern s32 rot_matrix_angle_neg_call(f32 *, f32);
    extern void pose_to_mtx34_scaled(void *, void *, f32);
    extern Cfg_800d70fc g_AttackCraftAim[];

    s32 i;

    pose_to_mtx34_scaled(arg0->model + 0x28, arg0, arg0->unk70);
    if (ai_get_hp(arg0->ai) > 0) {
        for (i = 0; i < 2; i++) {
            if (arg0->partA[i] != NULL) {
                f32 *m = arg0->partA[i]->mat;
                Anim_800d70fc *a = arg0->animA[i];
                pre_xform_800d70fc(m, a);
                rot_matrix_angle_neg_call(m, arg0->yaw[i]);
                post_xform_800d70fc(m, a);
            }
            if (arg0->partB[i] != NULL) {
                f32 *m = arg0->partB[i]->mat;
                Anim_800d70fc *a = arg0->animB[i];
                pre_xform_800d70fc(m, a);
                if (arg0->partC[i] == NULL) {
                    vec3_add_inplace(m, 0.0f, 0.0f, -arg0->recoil[i] * g_AttackCraftAim[arg0->unk99].recoilScale[i]);
                }
                sincos_rotate_buffer_scaled(m, arg0->pitch[i]);
                post_xform_800d70fc(m, a);
            }
            if (arg0->partC[i] != NULL) {
                f32 *m = arg0->partC[i]->mat;
                Anim_800d70fc *a = arg0->animC[i];
                pre_xform_800d70fc(m, a);
                vec3_add_inplace(m, 0.0f, 0.0f, -arg0->recoil[i] * g_AttackCraftAim[arg0->unk99].recoilScale[i]);
                post_xform_800d70fc(m, a);
            }
        }
    }
}

void AttackCraft_SpawnEffects(Obj_800d7588 *arg0) {
    extern s32 sndAddEmitter(s32, Obj_800d7588 *, Vec3_800d7588 *, f32, f32, s32, s32, s32, s32);

    Vec3_800d7588 p;
    Vec3_800d7588 v;
    Vec3_800d7588 center;
    u8 color[4] = { 206, 254, 251, 255 };
    s32 i;
    s32 count;
    f32 s;

    switch (arg0->kind) {
    case 0:
        coll_model_world_center_get(arg0->inst, &center);
        s = arg0->scale * 13.333f;
        ion_spark_spawn(&center, arg0->radius * 2.5f);
        Shockwave_Spawn(arg0);
        switch (arg0->kind) {
        case 0:
            sndAddEmitter(0, arg0, &arg0->vel, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
            break;
        case 1:
            sndAddEmitter(0, arg0, &arg0->vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
            break;
        }
        count = ((s16)Rand_Next()) % 3 + 4;
        for (i = 0; i < count; i++) {
            f32 a;
            f32 c;
            f32 d;
            random_cone_dir(&p, &v, arg0->radius * 0.5f, 60, 0, 0);
            p.x += center.x;
            p.y += center.y;
            p.z += center.z;
            vec3_scale_random_range(&v, 2.0f, 3.0f);
            a = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f) + 12.0;
            c = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f) + 1.0;
            d = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f) + 0.20000000298023224;
            Sfx_SpawnDebris(&p, &v, a, c, d);
        }
        water_splash_spawn(arg0, s * 1.5f, s * 2.5f, s * 3.0f, s * 6.0f, 1.0f);
        break;
    case 1:
        coll_model_world_center_get(arg0->inst, &center);
        s = arg0->scale * 40.0f;
        ion_spark_spawn(&center, arg0->radius * 2.5f);
        Shockwave_Spawn(arg0);
        switch (arg0->kind) {
        case 0:
            sndAddEmitter(0, arg0, &arg0->vel, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
            break;
        case 1:
            sndAddEmitter(0, arg0, &arg0->vel, 24.0f, 0.7f, 0, 0x20, 0x7D, 0x50);
            break;
        }
        shockwave_spawn(0x8002, &center, 0, NULL, s * 0.75f, s * 1.2f, 1.0f, 0.6f);
        shockwave_spawn(0x8001, &center, 0, &color, s * 0.5f, s * 0.7f, 1.0f, 0.4f);
        count = ((s16)Rand_Next()) % 5 + 10;
        for (i = 0; i < count; i++) {
            f32 a;
            f32 c;
            f32 d;
            random_cone_dir(&p, &v, arg0->radius * 0.5f, 60, 0, 0);
            p.x += center.x;
            p.y += center.y;
            p.z += center.z;
            vec3_scale_random_range(&v, 2.0f, 3.0f);
            a = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f) + 12.0;
            c = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.03125f) + 2.5;
            d = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f) + 0.20000000298023224;
            Sfx_SpawnDebris(&p, &v, a, c, d);
        }
        water_splash_spawn(arg0, s * 4.0f, s * 6.0f, s * 5.0f, s * 10.0f, 2.0f);
        break;
    }
}

static inline void AttackCraft_UpdateSpin(AttackCraftVars *acraft, f32 dt) {
    extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
    extern void pose_to_mtx34_scaled(Mat34 *, AttackCraftVars *, f32);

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
    ofs.y = __sinf(acraft->hoverPhase * 3.1415927f) * acraft->actor->hoverHeight * 0.25f;
    hal_MtxTransformPoint(&m, &ofs, &out);
    acraft->pos.x += out.x;
    acraft->pos.y += out.y;
    acraft->pos.z += out.z;
}

s32 AttackCraft_Handler(GameObj *obj, u16 msg, void *data) {
    extern void vec3_add_inplace(Mat34 *, f32, f32, f32);
    extern void sincos_rotate_buffer_scaled(Mat34 *, f32);
    extern void rot_matrix_angle_neg_call(Mat34 *, f32);
    extern void hob_inst_get_hardpoint(ModelInst *, const char *, s32, ObjBody *, Mat34 *, s32);
    extern void sndAddEmitter(s32, AttackCraftVars *, Vec3 *, f32, f32, s32, s32, s32, s32);
    extern AttackCraftNodeNames g_AttackCraftAim[];

    AttackCraftVars *acraft = obj->data;

    switch (msg) {
        case 1: {
            CraftActor *a = (CraftActor *)data;
            const char *modelName = NULL;
            f32 inv;
            s32 i;
            u8 *pathName;
            AttackCraftShadowInfo *si;

            acraft = (AttackCraftVars *)heap_alloc(0x138, 0);
            obj->data = acraft;
            acraft->actor = a;
            switch (a->baseType) {
                case 0x3E:
                    acraft->kind = 0;
                    modelName = "assault_boat";
                    break;
                case 0x40:
                    acraft->kind = 1;
                    modelName = "waveskimmer";
                    break;
                default:
                    break;
            }
            acraft->inst = hob_inst_create(modelName);
            acraft->inst->lodDist = acraft->inst->def->lod2 == NULL ? &g_attackcraft_lod_dist_1 : &g_attackcraft_lod_dist_2;
            acraft->pos.x = a->pos.x;
            acraft->pos.y = a->pos.y;
            acraft->pos.z = a->pos.z;
            pose_set_euler(acraft, a->euler.x, a->euler.y, a->euler.z);
            acraft->vel.x = acraft->vel.y = acraft->vel.z = 0.0f;
            inv = 1.0f / acraft->inst->def->radius;
            acraft->scale = inv * a->scale.x;
            hal_MtxSetScale(&acraft->inst->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
            sincos_rotate_buffer_scaled(&acraft->inst->local, a->euler.x);
            rot_matrix_angle_neg_call(&acraft->inst->local, a->euler.y);
            rot_matrix_angle_fill(&acraft->inst->local, a->euler.z);
            vec3_add_inplace(&acraft->inst->local, acraft->pos.x, acraft->pos.y, acraft->pos.z);
            acraft->radius = acraft->inst->def->sphereScale * acraft->scale;
            obj->frame = acraft;
            obj->inst = acraft->inst;
            acraft->farTicks = 0;
            acraft->hoverPhase = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 64.064064f;
            acraft->hoverRate = 1.0f;
            acraft->wakeTimer = 0.0f;
            for (i = 0; i < 2; i++) {
                if (g_AttackCraftAim[acraft->kind].swivel[i] != NULL) {
                    acraft->swivel[i] = hob_inst_find_node_by_name(acraft->inst, g_AttackCraftAim[acraft->kind].swivel[i], &acraft->swivelInfo[i]);
                } else {
                    acraft->swivel[i] = NULL;
                }
                if (g_AttackCraftAim[acraft->kind].barrel[i] != NULL) {
                    acraft->barrel[i] = hob_inst_find_node_by_name(acraft->inst, g_AttackCraftAim[acraft->kind].barrel[i], &acraft->barrelInfo[i]);
                } else {
                    acraft->barrel[i] = NULL;
                }
                if (g_AttackCraftAim[acraft->kind].slide[i] != NULL) {
                    acraft->slide[i] = hob_inst_find_node_by_name(acraft->inst, g_AttackCraftAim[acraft->kind].slide[i], &acraft->slideInfo[i]);
                } else {
                    acraft->slide[i] = NULL;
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
            pathName = (u8 *)(a->pathNameOfs + (u32)a);
            if (*pathName != '-') {
                ai_path_attach_ex(acraft->ai, Actor_Find(pathName), acraft->moveSpeed, acraft->actor->pathStart, acraft->actor->liftDist, acraft->actor->liftRoll, 0);
                ai_path_update_flags(acraft->ai, 0x14, 0);
                ai_path_set_hover_height(acraft->ai, acraft->actor->pathA0);
                switch (acraft->kind) {
                    case 0:
                        acraft->engineOn = 1;
                        acraft->engineVolume = 0x78;
                        sndAddEmitterEx(acraft->engine, acraft, &acraft->vel, 8.0f, 0.6f, 0xF, 0x4B, 1, 0x78, 0);
                        break;
                    case 1:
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
                acraft->shadow = shadow_mesh_alloc(si[acraft->kind].halfWidth * acraft->scale, si[acraft->kind].halfLength * acraft->scale, si[acraft->kind].type);
                acraft->shadow->fadeHeight = si[acraft->kind].fadeHeight;
                acraft->shadow->offsFwd = si[acraft->kind].offsFwd * acraft->scale;
                acraft->shadow->heightShift = si[acraft->kind].heightShift;
                acraft->shadow->maxAlpha = si[acraft->kind].maxAlpha;
            } else {
                acraft->shadow = NULL;
            }
            Sfx_AttachCraftGlows(&acraft->glowsType, acraft->inst);
            break;
        }
        case 2: {
            if (acraft->engineOn == 1) {
                acraft->engineOn = 0;
                _sndRemoveEmitter(acraft->engine);
            }
            if (acraft->shadow != NULL) {
                heap_free(acraft->shadow);
            }
            Ai_OnDestroyed(acraft->ai, ai_get_hp(acraft->ai) <= 0, acraft->actor, 0, &acraft->actor->ev70);
            actor_ai_destroy(&acraft->ai);
            Sfx_FreeGlows(&acraft->glowsType, acraft->inst);
            hob_inst_destroy(acraft->inst);
            break;
        }
        case 3: {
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
                case 0:
                    acraft->state = 1;
                case 1: {
                    Vec3 vel;

                    L3d_CheckZone(acraft, dt, acraft->actor->zones);
                    AiMove_Update(acraft->ai, dt);
                    AttackCraft_UpdateSpin(acraft, dt);
                    AttackCraft_UpdateDrawFrames(acraft, dt);
                    switch (acraft->kind) {
                        case 0:
                            ai_acquire_target(acraft->ai, acraft->actor->targetMode1, acraft->actor->targetMode2, dt);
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
                        case 1: {
                            ai_acquire_target(acraft->ai, acraft->actor->targetMode1, acraft->actor->targetMode2, dt);
                            AttackCraft_UpdateMove(acraft, dt);
                            AttackCraft_UpdateFollowLeader(acraft, dt);
                            acraft->wakeTimer -= dt;
                            if (acraft->wakeTimer <= 0.0f) {
                                ObjBody f0;
                                ObjBody f1;
                                Mat34 m;

                                acraft->wakeTimer = 0.1f;
                                hob_inst_get_hardpoint(acraft->inst, "wk1", 0, &f0, &m, 0);
                                hob_inst_get_hardpoint(acraft->inst, "wk1", 1, &f1, &m, 1);
                                f0.vel = acraft->vel;
                                f1.vel = acraft->vel;
                                f0.pos.y -= 0.1f;
                                f1.pos.y -= 0.1f;
                                vel.x = (acraft->scale / 0.0375f) * -1.52f;
                                vel.y = -0.1f;
                                vel.z = (acraft->scale / 0.0375f) * -0.8f;
                                craft_wake_spawn(obj->id, &f0, (acraft->scale / 0.0375f) * 0.35f, 12.0f, 50.0f, 1.0f, 0.6f, &vel, (acraft->scale / 0.0375f) * 0.8f);
                                vel.x = (acraft->scale / 0.0375f) * 1.52f;
                                vel.y = -0.1f;
                                vel.z = (acraft->scale / 0.0375f) * -0.8f;
                                craft_wake_spawn(obj->id, &f1, (acraft->scale / 0.0375f) * 0.35f, 12.0f, 50.0f, 1.0f, 0.6f, &vel, (acraft->scale / 0.0375f) * 0.8f);
                            }
                            break;
                        }
                        default:
                            break;
                    }
                    break;
                }
                case 2:
                    AttackCraft_SpawnEffects(acraft);
                    actor_destroy(obj->id);
                    return 1;
                default:
                    break;
            }
            if (acraft->actor->removeWhenFar == 0 || level_obj_in_despawn_range(acraft) != 0) {
                acraft->farTicks = 0;
            } else {
                acraft->farTicks++;
                if (acraft->farTicks > 0x14) {
                    actor_destroy(obj->id);
                    return 1;
                }
            }
            actor_ai_despawn_if_flagged(acraft->ai);
            if (acraft->glowsType != 0xFF) {
                Sfx_AnimateGlows(&acraft->glowsType, acraft->inst, *(f32 *)data);
            }
            break;
        }
        case 4: {
            DrawMsgArgs *args = (DrawMsgArgs *)data;
            if (acraft->engineOn != 0) {
                sndUpdateEmitter(acraft->engine, acraft, &acraft->vel, acraft->engineVolume);
            }
            if (Model_Draw(args->view, acraft->inst, acraft, acraft->radius) != 0 && acraft->glowsType != 0xFF) {
                model_flares_submit(&acraft->glowsType, acraft->inst, data);
            }
            if (acraft->shadow != NULL) {
                shadow_mesh_submit(args->drawList, args->view, acraft, acraft->shadow);
            }
            break;
        }
        case 5: {
            HitMsg *hit = (HitMsg *)data;
            if (ai_get_hp(acraft->ai) > 0) {
                weapon_hit_fx_spawn(data);
                switch (acraft->kind) {
                    case 0:
                        sndAddEmitter(0, acraft, &acraft->vel, 20.0f, 0.5f, 0, 0x29, 0x7D, 0x50);
                        break;
                    case 1:
                        sndAddEmitter(0, acraft, &acraft->vel, 24.0f, 0.4f, 0, 0x29, 0x7D, 0x50);
                        break;
                    default:
                        break;
                }
                if (ai_get_faction(acraft->ai) == 1 && g_InFrontend == 0) {
                    Speech_Stub(0x1F4);
                }
                if (ai_sub_hp(acraft->ai, hit->damage) <= 0) {
                    acraft->state = 2;
                    actor_list_remove(acraft->objNode, obj);
                    if (acraft->radarNode != 0xFFFF) {
                        actor_list_remove(acraft->radarNode, obj);
                    }
                    Actor_ApplyFlags(acraft->actor->ev78, acraft->actor->ev7C, acraft->actor->ev70, acraft->actor->ev74, acraft->actor->ev80, acraft->actor->ev84);
                    Ai_CountMode1(obj);
                    ai_clear_target(acraft->ai);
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
        case 9: {
            NoteMsg *note = (NoteMsg *)data;
            switch (note->kind) {
                case 1:
                    ai_path_set_trail_params(acraft->ai, note->a0.f, note->a2.b.b9, note->a2.b.bA, note->a2.b.b8, note->a1.i);
                    break;
                case 2:
                case 3:
                case 4:
                case 6:
                case 7:
                    break;
                case 5:
                    ai_path_set_speed(acraft->ai, note->a1.f, note->a2.f, note->a3, note->b10);
                    break;
                case 8:
                    if (ai_get_hp(acraft->ai) > 0) {
                        actor_list_remove(acraft->targetNode, obj);
                        acraft->targetNode = actor_list_add(g_ObjListIds[note->a0.i == 1 ? 0x17 : 0x16], obj);
                        actor_list_remove(acraft->sideNode, obj);
                        acraft->sideNode = actor_list_add(g_ObjListIds[note->a0.i == 1 ? 7 : 9], obj);
                        if (acraft->radarNode != 0xFFFF) {
                            actor_list_remove(acraft->radarNode, obj);
                            if (acraft->actor->inRadarList != 0) {
                                acraft->radarNode = actor_list_add(g_ObjListIds[note->a0.i == 1 ? 0xD : 0xC], obj);
                            }
                        }
                        Ai_SetMode(acraft->ai, note->a0.i);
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
