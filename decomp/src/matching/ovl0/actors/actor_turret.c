/* @rodata_base_mod8 4 */
/* Merged Pure-C TU: ovl0/actors/actor_turret (16 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x6C];
    u8 unk6C[0x24];
    f32 unk90;
    u8 pad94[0x10];
    s32 unkA4;
    u8 padA8[0x28];
    s32 unkD0;
    s32 unkD4;
    f32 unkD8;
    s32 unkDC;
    f32 unkE0;
    s32 unkE4;
    s32 unkE8;
    s32 unkEC;
    f32 unkF0;
    u8 padF4[0x14];
    s32 unk108;
    s32 unk10C;
    s32 unk110;
    f32 unk114;
} Param_800d15b0;
typedef struct {
    u8 pad0[0x34];
    Param_800d15b0 *param;
    s32 unk38;
    u8 pad3C[0x50];
    s32 unk8C[3];
    s32 unk98[3];
    u8 padA4[0xD];
    s8 unkB1;
    u8 unkB2;
    u8 padB3;
    s16 unkB4;
    s16 unkB6;
    u8 padB8[0xE];
    s8 unkC6;
    u8 padC7[0x35];
    u8 unkFC;
    s8 unkFD;
} Data_800d15b0;
typedef struct {
    u8 pad0[4];
    Data_800d15b0 *data;
} Obj_800d15b0;
typedef struct {
    u8 pad0[8];
    f32 unk8;
    f32 unkC;
    f32 unk10[3];
    s32 unk1C[3];
    u8 pad28[0x8B];
    s8 unkB3;
    u8 unkB4[1];
} State_800d15b0;
typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} Cfg_800d15b0;
typedef struct { u8 pad[0x24]; f32 f24; u8 pad2[8]; } ElemD1;
typedef struct {
    u8 pad0[0x10];
    s32 flash0;
} TrainAi_A;
typedef struct {
    u8 pad0[0x1A8];
    TrainAi_A *vars;
} TrainAiRec_A;
typedef struct {
    u8 pad0[0xF4];
    f32 aimTurn;
} TrainActor_A;
typedef struct {
    u8 pad0[0x24];
    u8 vel[0xC];
    s32 inst;
    TrainActor_A *actor;
    TrainAiRec_A *ai;
    u8 pad3C[0x76];
    u8 type;
} TrainVars_A;
typedef struct {
    u8 pad0[4];
    TrainVars_A *data;
} TrainWrap_A;
typedef struct {
    u8 data[0x30];
} Transform_800d1b04;
typedef struct {
    u8 pad0[0x14];
    s32 unk14;
} Extra_800d1b04;
typedef struct {
    u8 pad0[0x1A8];
    Extra_800d1b04 *unk1A8;
} Ai_800d1b04;
typedef struct {
    u8 pad0[0xF4];
    f32 unkF4;
} Sub_800d1b04;
typedef struct {
    u8 pad0[0x24];
    u8 unk24[0xC];
    s32 unk30;
    Sub_800d1b04 *unk34;
    Ai_800d1b04 *unk38;
    u8 pad3C[0x76];
    u8 unkB2;
} Obj_800d1b04;
typedef struct {
    u8 pad0[4];
    Obj_800d1b04 *unk4;
} Wrapper_800d1b04;
typedef struct {
    u8 pad0[0xC];
    u8 unkC[0x1C];
    f32 unk28;
    f32 unk2C;
} WpnCfg_800d1b04;
typedef struct {
    u8 data[0x30];
} Transform_800d1c8c;
typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    s8 unk14;
    u8 pad15[0xB];
} Msg10_800d1c8c;
typedef struct {
    u8 pad0[0xB4];
    u8 unkB4[4];
} Extra_800d1c8c;
typedef struct {
    u8 pad0[0x1A8];
    Extra_800d1c8c *unk1A8;
} Ai_800d1c8c;
typedef struct {
    u8 pad0[0x24];
    u8 unk24[0xC];
    s32 unk30;
    s32 unk34;
    Ai_800d1c8c *unk38;
    u8 pad3C[0x76];
    u8 unkB2;
    u8 padB3[3];
    s16 unkB6;
} Obj_800d1c8c;
typedef struct {
    u8 pad0[4];
    Obj_800d1c8c *unk4;
} Wrapper_800d1c8c;
typedef struct {
    u8 pad0[0x2C];
    f32 unk2C;
} WpnCfg_800d1c8c;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800d1e18;
typedef struct {
    Vec3_800d1e18 pos;
    Vec3_800d1e18 dir;
    Vec3_800d1e18 up;
    Vec3_800d1e18 vel;
} Body_800d1e18;
typedef struct {
    u8 pad0[0xF4];
    f32 unkF4;
} Sub_800d1e18;
typedef struct {
    u8 pad0[0x10];
    s32 unk10[2];
} AiSub_800d1e18;
typedef struct {
    u8 pad0[0x1A8];
    AiSub_800d1e18 *unk1A8;
} Ai_800d1e18;
typedef struct {
    Body_800d1e18 body;
    s32 unk30;
    Sub_800d1e18 *unk34;
    Ai_800d1e18 *unk38;
    u8 pad3C[0x76];
    u8 unkB2;
} ObjData_800d1e18;
typedef struct {
    u8 pad0[4];
    ObjData_800d1e18 *data;
} Obj_800d1e18;
typedef struct {
    Vec3_800d1e18 unk0[3];
    f32 unk24[3];
} Cfg_800d1e18;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800d2168;
typedef struct {
    u8 data[0x30];
} Transform_800d2168;
typedef struct {
    u8 pad0[0xB4];
    u8 unkB4[4];
} Extra_800d2168;
typedef struct {
    u8 pad0[0x1A8];
    Extra_800d2168 *unk1A8;
} Ai_800d2168;
typedef struct {
    u8 pad0[0xF4];
    f32 unkF4;
} Sub_800d2168;
typedef struct {
    u8 pad0[0xC];
    Vec3_800d2168 dir;
    u8 pad18[0xC];
    u8 unk24[0xC];
    s32 unk30;
    Sub_800d2168 *unk34;
    Ai_800d2168 *unk38;
    u8 pad3C[0x76];
    u8 unkB2;
    u8 padB3[3];
    s16 unkB6;
} Obj_800d2168;
typedef struct {
    u8 pad0[4];
    Obj_800d2168 *unk4;
} Wrapper_800d2168;
typedef struct {
    u8 pad0[0x2C];
    f32 unk2C;
} WpnCfg_800d2168;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800d2318;
typedef struct {
    Vec3_800d2318 pos;
    Vec3_800d2318 dir;
    Vec3_800d2318 up;
    Vec3_800d2318 vel;
} Transform_800d2318;
typedef struct {
    f32 m[12];
} Mat34_800d2318;
typedef struct {
    u8 pad0[0xD4];
    s32 unkD4;
    u8 padD8[4];
    s32 unkDC;
    f32 unkE0;
    u8 padE4[0x1C];
    f32 unk100;
    f32 unk104;
    u8 pad108[0x20];
    s32 unk128;
    s32 unk12C;
    s32 unk130;
} Param_800d2318;
typedef struct {
    u8 pad0[0xB3];
    u8 unkB3;
    u8 unkB4[1];
} AiSub_800d2318;
typedef struct {
    u8 pad0[0x1A8];
    AiSub_800d2318 *sub;
} Ai_800d2318;
typedef struct {
    Transform_800d2318 tf;
    u8 pad30[4];
    Param_800d2318 *param;
    Ai_800d2318 *ai;
    u8 pad3C[0x50];
    f32 unk8C[3];
    f32 unk98[3];
    u8 padA4[0xE];
    u8 unkB2;
    u8 padB3[0x14];
    u8 unkC7;
    u16 unkC8;
} Obj_800d2318;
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
    u8 pad0[0x8];
    f32 trackingSpeed;
    u8 padC[0x1C];
    u8 sfxHandle[0x88];
    u8 sfxActive;
} SfxData;
typedef struct {
    u8 pad0[0x1A8];
    SfxData *sfx;
} AiRec;
typedef struct {
    u8 pad0[0x24];
    Vec3 pos;
    u8 pad30[0x8];
    AiRec *ai;
    u8 pad3C[0x4C];
    f32 scale;
    f32 yaw[3];
    f32 pitch[3];
    u8 padA4[0xE];
    u8 kind;
} Obj;
typedef struct {
    u8 pad0[0x24];
    Vec3 aimOfs[3];
    u8 pad48[0x24];
    f32 pitchMax[3];
    f32 pitchMin[3];
    u8 pad84[0xC];
} TurretTable;
typedef struct {
    u8 pad0[0x8];
    f32 trackingSpeed;
    u8 padC[0x1C];
    u8 sndObj[0x88];
    u8 sndActive;
} TurretSnd;
typedef struct {
    u8 pad0[0x1A8];
    TurretSnd *snd;
} AiObj;
typedef struct {
    u8 pad0[0xF8];
    s32 rearRange;
    s32 rearCone;
} TrainActor_u8;
typedef struct {
    u8 pad0[0xC];
    Vec3 fwd;
    u8 pad18[0xC];
    Vec3 vel;
    u8 pad30[4];
    TrainActor_u8 *actor;
    AiObj *ai;
    u8 pad3C[0x4C];
    f32 scale;
    f32 yaw[3];
    f32 pitch[3];
    u8 padA4[0xE];
    u8 kind;
} Obj_u8;
typedef struct {
    u8 pad0[0x24];
    Vec3 aimOfs[3];
    f32 baseAngle[3];
    f32 yawMax[3];
    f32 yawMin[3];
    f32 pitchMax[3];
    f32 pitchMin[3];
    u8 pad84[0xC];
} TrainTurretTable;
typedef struct {
    u16 pad0;
    u16 idx;
} Ref_800d383c;
typedef struct {
    u16 type;
    u8 pad2[4];
    u16 unk6;
    u8 pad8[0xC0];
    s32 unkC8;
    s32 unkCC;
    u8 padD0[4];
    s32 unkD4;
    s32 unkD8;
    u8 padDC[0x40];
    s32 unk11C;
    s32 unk120;
    u8 pad124[0x10];
    s32 unk134;
    s32 unk138;
} Node_800d383c;
typedef struct {
    u8 pad0[0x34];
    Node_800d383c *unk34;
    u8 pad38[0x7A];
    u8 unkB2;
    u8 padB3[0x17];
    u16 unkCA[16];
    u8 unkEA[16];
    s16 unkFA;
    s8 unkFC;
    u8 unkFD;
} Obj_800d383c;
typedef struct {
    s32 unk0;
    Node_800d383c **nodes;
} Table_800d383c;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800d397c;
typedef struct {
    u8 pad0[0x1C];
    f32 mat[12];
} Part_800d397c;
typedef struct {
    u8 pad0[0x4C];
    s32 flags;
    Vec3_800d397c pivot;
    Vec3_800d397c scale;
    f32 rot[4];
    Vec3_800d397c trans;
} Anim_800d397c;
typedef struct {
    u8 pad0[0x1C];
    f32 recoil[3];
} AiSub_800d397c;
typedef struct {
    u8 pad0[0x1A8];
    AiSub_800d397c *sub;
} Ai_800d397c;
typedef struct {
    u8 pad0[0x30];
    u8 *model;
    u8 pad34[4];
    Ai_800d397c *ai;
    Part_800d397c *partA[3];
    Part_800d397c *partB[3];
    Part_800d397c *partC[3];
    Anim_800d397c *animA[3];
    Anim_800d397c *animB[3];
    Anim_800d397c *animC[3];
    u8 pad84[4];
    f32 unk88;
    f32 yaw[3];
    f32 pitch[3];
    u8 padA4[0xE];
    u8 unkB2;
} Obj_800d397c;
typedef struct {
    u8 pad0[0x84];
    f32 recoilScale[3];
} Cfg_800d397c;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800d3e1c;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat_800d3e1c;
typedef struct {
    Vec3_800d3e1c pos;
    Vec3_800d3e1c dir;
    Vec3_800d3e1c up;
    Vec3_800d3e1c vel;
    u8 pad30[0x88];
    f32 unkB8;
    f32 unkBC;
    u8 padC0[4];
    u8 unkC4;
} Obj_800d3e1c;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800d4098;
typedef struct {
    u8 pad0[0x10];
    Vec3_800d4098 unk10;
    u8 pad1C[0x1C];
    f32 unk38;
    s16 unk3C;
    s16 unk3E;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    u8 pad4C[8];
    f32 unk54;
    f32 unk58;
    u8 pad5C[8];
    s32 unk64;
    s32 unk68;
    s8 unk6C;
    s8 unk6D;
    u8 pad6E[2];
    s16 unk70;
    s16 unk72;
    u8 pad74[4];
    s32 unk78;
    u16 unk7C;
    u16 pad7E;
} Emitter_800d4098;
typedef struct {
    u8 pad0[0x198];
    u16 unk198;
} Ai_800d4098;
typedef struct {
    u8 pad0[0x38];
    Ai_800d4098 *unk38;
} Obj_800d4098;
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
    const char *base[3];
    const char *barrel[3];
    const char *muzzle[3];
    u8 rest[0x6C];
} TrainNodeNames;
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
            s32 rebelHitCount;
        } extra;
    } u;
    u8 padD4[0x48];
    s32 hitFlag;
    s32 hitCounter;
    s32 hitCount;
} TrainActor;
typedef struct {
    f32 rollPhase;
    f32 rollRate;
    u8 pad8[4];
    f32 moveSpeed;
    f32 flash[3];
    f32 recoil[3];
    u8 turnSound[0x44];
    u8 engineSound[0x44];
    u8 turnSoundOn;
    u8 engineSoundOn;
    u8 engineVolume;
} TrainAi;
typedef struct {
    u8 pad0[0x198];
    u16 myId;
    u8 pad19A[0xE];
    TrainAi *vars;
} AiRec_u13;
typedef struct {
    ObjBody body;
    ModelInst *inst;
    TrainActor *actor;
    AiRec_u13 *ai;
    void *base[3];
    void *barrel[3];
    void *muzzle[3];
    void *baseInfo[3];
    void *barrelInfo[3];
    void *muzzleInfo[3];
    f32 radius;
    f32 scale;
    u8 pad8C[0x18];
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
    u8 padB6[2];
    f32 fallSpeed;
    f32 spin;
    f32 explosionTimer;
    s8 spinAxis;
    u8 smokeStarted;
    u8 wreckWanted;
    u8 padC7;
    s16 hatchAnimId;
    u16 linkId[16];
    u8 carAlive[16];
    s16 numCars;
    u8 padFC;
    u8 linked;
} TrainVars;
typedef struct {
    u8 pad0[4];
    TrainVars *data;
    TrainVars *frame;
    ModelInst *inst;
    AiRec_u13 *ai;
    u8 pad14[2];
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
            u32 unk0;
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
extern Table_800d383c *g_TrigGrid;
extern s32 g_HeightCache;
extern s32 particle_colors;
extern s32 g_ParticleSprites;
extern u8 g_InFrontend;
extern f32 g_MissionTime;
extern u16 g_ObjListIds[];
extern s32 g_train_lod_dist;
extern TrainShadowInfo g_TrainShadow[];

extern s32 Ai_InitHealth(s32, void *, Param_800d15b0 *);
extern s32 ai_set_weapon_slot(s32, s32, s32, s32, f32, void *, s32, f32, f32, s32);
extern s32 ai_weapon_slot_init(void *, s32, s32, s32, f32, void *, f32, f32, s32);
extern s16 ai_get_target_id(void *);
extern void TexAnim_Play(u16, f32, u16);
extern s32 TexAnim_SetSpeed(u16, s32);
extern u8 ai_is_target_in_alt_cone(Ai_800d2318 *);
extern s32 ai_weapon_burst_update(Ai_800d2318 *, void *, f32, f32);
extern s32 ai_update_weapon(Ai_800d2318 *, f32, f32, s32);
extern void hal_MtxInverse(Mat34 *, Mat34 *);
extern f32 math_acos_via_asin_complement(f32);
extern void rot_matrix_angle_fill_b(Mat34 *, f32);
extern void hal_VecNormalize(Vec3 *);
extern f32 hal_VecNormalizeTo(Vec3 *, Vec3 *);
extern void _sndRemoveEmitter(void *);
extern void hal_MtxIdentity(f32 *);
extern s32 matrix_scale_mul(f32 *, f32, f32, f32);
extern s32 quat_to_matrix_convert_b(f32 *, f32 *);
extern void quat_from_cardinal_axis_angle(Quat_800d3e1c *, s32, f32);
extern void hal_QuatMul(Quat_800d3e1c *, Quat_800d3e1c *, Quat_800d3e1c *);
extern void basis_orthonormalize(Obj_800d3e1c *);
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
extern void *hob_inst_find_node_by_name(ModelInst *, const char *, void **);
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
extern void actor_ai_create(AiRec_u13 **, s32, GameObj *, void (*)(GameObj *, TrainAi *), void *);
extern void actor_ai_destroy(AiRec_u13 **);
extern void actor_ai_despawn_if_flagged(AiRec_u13 *);
extern void Speech_Stub(s32);
extern void Ai_ForwardHit(GameObj *, void *);
extern void ai_acquire_target(AiRec_u13 *, s32, s32, f32);
extern void Ai_OnDestroyed(AiRec_u13 *, s32, TrainActor *, s32, s32 *);
extern s32 ai_sub_hp(AiRec_u13 *, u16);
extern s32 ai_get_faction(AiRec_u13 *);
extern void ai_clear_target(AiRec_u13 *);
extern void actor_entry_mark_dead(GameObj *);
extern void Ai_CountMode1(GameObj *);
extern void ai_path_attach_ex(AiRec_u13 *, void *, f32, s32, f32, f32, s32);
extern void AiMove_Update(AiRec_u13 *, f32);
extern void ai_path_set_trail_params(AiRec_u13 *, f32, u8, u8, u8, s32);
extern void ai_path_update_flags(AiRec_u13 *, s32, s32);
extern void ai_path_set_speed(AiRec_u13 *, s32, s32, s32, s32);
extern f64 fabs(f64);
extern f32 fabsf(f32);
s32 Train_AimGun_A(TrainWrap_A *arg0, s32 arg1);
s32 Train_AimGun_B(Wrapper_800d1b04 *arg0, s32 arg1);
s32 Train_AimGun_C(Wrapper_800d1c8c *arg0);
s32 Train_AimGun_E(Wrapper_800d2168 *arg0);
void Train_AimGunCallback0(s32 arg0, s32 arg1);
void Train_AimGunCallback1(s32 arg0, s32 arg1);

void Train_OnAiReset(Obj_800d15b0 *arg0, State_800d15b0 *arg1) {
    extern void Ai_SetMode(s32, s32);
    extern s32 ai_target_cone_init(s32, s32, s32, s32, f32);
    extern Cfg_800d15b0 g_TrainGuns[];
    extern s32 g_TrainSpeechTimeB;
    extern s32 g_TrainSpeechTimeA;

    Data_800d15b0 *s1 = arg0->data;
    Param_800d15b0 *s2 = s1->param;
    s32 i;

    s1->unkB4 = 0;
    for (i = 0; i < 3; i++) {
        s1->unk8C[i] = 0;
        s1->unk98[i] = 0;
        arg1->unk10[i] = 1.0f;
        arg1->unk1C[i] = 0;
    }
    s1->unkB6 = 0;
    arg1->unkB3 = 0;
    arg1->unkC = s1->param->unk90;
    s1->unkC6 = 0;
    s1->unkB1 = 0;
    Ai_InitHealth(s1->unk38, s1->param->unk6C, s1->param);
    Ai_SetMode(s1->unk38, s1->param->unkA4);
    switch (s1->unkB2) {
    case 0:
        arg1->unk8 = ((Param_800d15b0 *)((u32)(g_Difficulty * 4) + (u32)s1->param))->unkD8;
        ai_target_cone_init(s1->unk38,
                           ((Param_800d15b0 *)((u32)(g_Difficulty * 4) + (u32)s1->param))->unkD0,
                           ((Param_800d15b0 *)((u32)(g_Difficulty * 4) + (u32)s1->param))->unkD4,
                           ((Param_800d15b0 *)((u32)(g_Difficulty * 4) + (u32)s1->param))->unkDC,
                           ((Param_800d15b0 *)((u32)(g_Difficulty * 4) + (u32)s1->param))->unkE0);
        ai_set_weapon_slot(s1->unk38, s2->unkE4, s2->unkE8, s2->unkEC, s2->unkF0, Train_AimGun_A, 0,
                           g_TrainGuns[s1->unkB2].unk24, 15.0f, 0);
        ai_set_weapon_slot(s1->unk38, s2->unkE4, s2->unkE8, s2->unkEC, s2->unkF0, Train_AimGun_B, 1,
                           g_TrainGuns[s1->unkB2].unk28, 15.0f, 0);
        ai_weapon_slot_init(arg1->unkB4, s2->unk108, s2->unk10C, s2->unk110, s2->unk114, Train_AimGun_C,
                           g_TrainGuns[s1->unkB2].unk2C, 50.0f, 0);
        s1->unkFC = 3;
        s1->unkFD = 0;
        g_TrainSpeechTimeA = 0;
        break;
    case 1:
        arg1->unk8 = ((Param_800d15b0 *)((u32)(g_Difficulty * 4) + (u32)s1->param))->unkD8;
        ai_target_cone_init(s1->unk38,
                           ((Param_800d15b0 *)((u32)(g_Difficulty * 4) + (u32)s1->param))->unkD0,
                           ((Param_800d15b0 *)((u32)(g_Difficulty * 4) + (u32)s1->param))->unkD4,
                           ((Param_800d15b0 *)((u32)(g_Difficulty * 4) + (u32)s1->param))->unkDC,
                           ((Param_800d15b0 *)((u32)(g_Difficulty * 4) + (u32)s1->param))->unkE0);
        ai_set_weapon_slot(s1->unk38, s2->unkE4, s2->unkE8, s2->unkEC, s2->unkF0, Train_AimGunCallback0, 0,
                           g_TrainGuns[s1->unkB2].unk24, 15.0f, 0);
        ai_set_weapon_slot(s1->unk38, s2->unkE4, s2->unkE8, s2->unkEC, s2->unkF0, Train_AimGunCallback1, 1,
                           g_TrainGuns[s1->unkB2].unk28, 15.0f, 0);
        ai_weapon_slot_init(arg1->unkB4, s2->unk108, s2->unk10C, s2->unk110, s2->unk114, Train_AimGun_E,
                           g_TrainGuns[s1->unkB2].unk2C, 50.0f, 0);
        break;
    case 3:
        s1->unkFC = 3;
        s1->unkFD = 0;
        g_TrainSpeechTimeB = 0;
        break;
    }
}

s32 Train_AimGun_A(TrainWrap_A *arg0, s32 arg1) {
    extern s32 hob_inst_get_hardpoint();
    extern s32 ai_turn_toward_lead_target(void *, void *, f32, f32);
    extern s32 ai_check_line_of_fire(void *, void *, s32, f32 *);
    extern void ai_set_weapon_sub_delay(void *, f32, s32);
    extern s32 ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
    extern ElemD1 g_TrainGuns[];

    u8 sp28[0x30];
    f32 sp58;
    f32 temp_f2;
    TrainVars_A *s0;
    TrainAi_A *s2;

    s0 = arg0->data;
    s2 = s0->ai->vars;
    hob_inst_get_hardpoint(s0->inst, "a", arg1, sp28, 0, 0);
    if (arg1 != 3) {
        ai_set_weapon_sub_delay(s0->ai, 1.0f / 30.0f, 0);
        if (arg1 == 0) {
            s2->flash0 = 0;
        }
    }
    temp_f2 = ((TrainActor_A *)((u32)(g_Difficulty * 4) + (u32)s0->actor))->aimTurn;
    if (temp_f2 != 0.0f) {
        ai_turn_toward_lead_target(s0->ai, sp28, g_TrainGuns[s0->type].f24, temp_f2);
    }
    if ((ai_check_line_of_fire(s0->ai, sp28, 0, &sp58) & 0xFF) == 1) {
        ai_fire_projectile(s0->ai, 2, sp28, &g_TrainGuns[s0->type], 0, g_TrainGuns[s0->type].f24, sp58);
        sndAddEmitter(0, s0, s0->vel, 15.0f, 0.31f, 0, 0x1C, 0x6E, 0x28);
    }
    return 0;
}

s32 Train_AimGun_B(Wrapper_800d1b04 *arg0, s32 arg1) {
    extern s32 hob_inst_get_hardpoint(s32, void *, s32, void *, s32, s32);
    extern s32 ai_turn_toward_lead_target(void *, void *, f32, f32);
    extern s32 ai_check_line_of_fire(void *, void *, s32, f32 *);
    extern f32 ai_set_weapon_sub_delay(void *, f32, s32);
    extern s32 ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
    extern WpnCfg_800d1b04 g_TrainGuns[];

    Obj_800d1b04 *s1 = arg0->unk4;
    Extra_800d1b04 *s2 = s1->unk38->unk1A8;
    Transform_800d1b04 sp28;
    f32 sp58;
    f32 f;

    hob_inst_get_hardpoint(s1->unk30, "b", arg1, &sp28, 0, 0);
    if (arg1 == 0) {
        ai_set_weapon_sub_delay(s1->unk38, 1.0f / 30.0f, 1);
        s2->unk14 = 0;
    }
    f = ((Sub_800d1b04 *)((u32)(g_Difficulty * 4) + (u32)s1->unk34))->unkF4;
    if (f != 0.0f) {
        ai_turn_toward_lead_target(s1->unk38, &sp28, g_TrainGuns[s1->unkB2].unk28, f);
    }
    if ((ai_check_line_of_fire(s1->unk38, &sp28, 1, &sp58) & 0xFF) == 1) {
        ai_fire_projectile(s1->unk38, 2, &sp28, g_TrainGuns[s1->unkB2].unkC, 0, g_TrainGuns[s1->unkB2].unk28, sp58);
        sndAddEmitter(0, s1, s1->unk24, 15.0f, 0.3f, 0, 12, 110, 40);
    }
    return 0;
}

s32 Train_AimGun_C(Wrapper_800d1c8c *arg0) {
    extern s32 actor_send_msg(u16, s32, void *);
    extern s32 hob_inst_get_hardpoint(s32, void *, s32, void *, s32, s32);
    extern u8 ai_check_line_of_fire(void *, void *, void *, f32 *);
    extern u16 ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
    extern WpnCfg_800d1c8c g_TrainGuns[];

    Obj_800d1c8c *s1 = arg0->unk4;
    Extra_800d1c8c *extra = s1->unk38->unk1A8;
    Transform_800d1c8c sp28;
    Msg10_800d1c8c sp58;
    f32 sp78;
    s32 res;

    hob_inst_get_hardpoint(s1->unk30, "c", s1->unkB6, &sp28, 0, 0);
    s1->unkB6 = (s1->unkB6 + 1) % 5;
    res = ai_check_line_of_fire(s1->unk38, &sp28, extra->unkB4, &sp78);
    if (res == 1) {
        u16 id;
        sp58.unk0 = 0;
        sp58.unk2 = ai_get_target_id(s1->unk38);
        sp58.unk14 = res;
        sp58.unk4 = 1.0f / 30.0f;
        sp58.unk8 = 5.0f;
        sp58.unkC = 6.0f;
        sp58.unk10 = 10.0f;
        id = ai_fire_projectile(s1->unk38, 11, &sp28, NULL, 0, g_TrainGuns[s1->unkB2].unk2C, sp78);
        if (id != 0xFFFF) {
            actor_send_msg(id, 10, &sp58);
        }
        sndAddEmitter(0, s1, s1->unk24, 15.0f, 0.3f, 0, 0x2F, 110, 40);
    }
    return 0;
}

s32 Train_AimGun_D(Obj_800d1e18 *arg0, s32 arg1, s32 arg2) {
    extern s32 hob_inst_get_hardpoint(s32, void *, s32, Body_800d1e18 *, Body_800d1e18 *, s32);
    extern void ai_turn_toward_lead_target(Ai_800d1e18 *, Body_800d1e18 *, f32, f32);
    extern u8 ai_check_line_of_fire(Ai_800d1e18 *, Body_800d1e18 *, s32, f32 *);
    extern u16 ai_fire_projectile(Ai_800d1e18 *, s32, Body_800d1e18 *, Vec3_800d1e18 *, s32, f32, f32);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern Cfg_800d1e18 g_TrainGuns[];

    Body_800d1e18 b0;
    Body_800d1e18 b1;
    Body_800d1e18 b2;
    Vec3_800d1e18 savedDir;
    f32 dist0;
    f32 dist1;
    ObjData_800d1e18 *s3 = arg0->data;
    AiSub_800d1e18 *s6 = s3->unk38->unk1A8;
    f32 lead;
    u8 canFire;

    hob_inst_get_hardpoint(s3->unk30, arg2 == 0 ? "a" : "b", 0, &b0, &b2, 0);
    hob_inst_get_hardpoint(s3->unk30, arg2 == 0 ? "a" : "b", 1, &b1, &b2, 1);
    lead = ((Sub_800d1e18 *)((u32)(g_Difficulty * 4) + (u32)s3->unk34))->unkF4;
    if (lead != 0.0f) {
        ai_turn_toward_lead_target(s3->unk38, &b0, g_TrainGuns[s3->unkB2].unk24[arg2], lead);
        ai_turn_toward_lead_target(s3->unk38, &b1, g_TrainGuns[s3->unkB2].unk24[arg2], lead);
    }
    canFire = 0;
    if (arg2 == 0) {
        if (ai_check_line_of_fire(s3->unk38, &b0, 0, &dist0) == 1) {
            canFire = ai_check_line_of_fire(s3->unk38, &b1, 0, &dist1) == 1;
        }
    } else {
        savedDir = s3->body.dir;
        s3->body.dir.x = -s3->body.dir.x;
        s3->body.dir.y = -s3->body.dir.y;
        s3->body.dir.z = -s3->body.dir.z;
        if (ai_check_line_of_fire(s3->unk38, &b0, 1, &dist0) == 1) {
            canFire = ai_check_line_of_fire(s3->unk38, &b1, 1, &dist1) == 1;
        }
        s3->body.dir = savedDir;
    }
    if (canFire == 1) {
        s6->unk10[arg2] = 0;
        ai_fire_projectile(s3->unk38, 2, &b0, &g_TrainGuns[s3->unkB2].unk0[arg2], 0,
                           g_TrainGuns[s3->unkB2].unk24[arg2], dist0);
        ai_fire_projectile(s3->unk38, 2, &b1, &g_TrainGuns[s3->unkB2].unk0[arg2], 0,
                           g_TrainGuns[s3->unkB2].unk24[arg2], dist1);
        sndAddEmitter(0, s3, &s3->body.vel, 15.0f, 0.3f, 0, 0xC, 0x6E, 0x28);
    }
    return 0;
}

s32 Train_AimGun_E(Wrapper_800d2168 *arg0) {
    extern s32 hob_inst_get_hardpoint(s32, void *, s32, void *, s32, s32);
    extern void ai_turn_toward_lead_target(void *, void *, f32, f32);
    extern u8 ai_check_line_of_fire(void *, void *, void *, f32 *);
    extern u16 ai_fire_projectile(void *, s32, void *, void *, s32, f32, f32);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
    extern WpnCfg_800d2168 g_TrainGuns[];

    Obj_800d2168 *s0 = arg0->unk4;
    Extra_800d2168 *extra = s0->unk38->unk1A8;
    Transform_800d2168 sp28;
    Vec3_800d2168 saved;
    f32 sp68;
    f32 f;
    u8 res;

    saved = s0->dir;
    s0->dir.x = -s0->dir.x;
    s0->dir.y = -s0->dir.y;
    s0->dir.z = -s0->dir.z;
    hob_inst_get_hardpoint(s0->unk30, "c", s0->unkB6, &sp28, 0, 0);
    f = ((Sub_800d2168 *)((u32)(g_Difficulty * 4) + (u32)s0->unk34))->unkF4;
    if (f != 0.0f) {
        ai_turn_toward_lead_target(s0->unk38, &sp28, g_TrainGuns[s0->unkB2].unk2C, f);
    }
    res = ai_check_line_of_fire(s0->unk38, &sp28, extra->unkB4, &sp68);
    s0->dir = saved;
    s0->unkB6 ^= 1;
    if (res == 1) {
        ai_fire_projectile(s0->unk38, 11, &sp28, NULL, 0, g_TrainGuns[s0->unkB2].unk2C, sp68);
        sndAddEmitter(0, s0, s0->unk24, 15.0f, 0.3f, 0, 0x2F, 110, 40);
    }
    return 0;
}

void Train_UpdateFollow(Obj_800d2318 *arg0, f32 arg1) {
    extern void hal_MtxTransformPoint(Mat34_800d2318 *, Vec3_800d2318 *, Vec3_800d2318 *);
    extern s32 rot_matrix_angle_neg_call(Mat34_800d2318 *, f32);
    extern s32 sincos_rotate_buffer_apply(Mat34_800d2318 *, f32);
    extern u8 ai_has_valid_target(Ai_800d2318 *);
    extern u8 Ai_TargetInCone(Ai_800d2318 *, f32, f32);
    extern s32 ai_target_cone_init(Ai_800d2318 *, f32, s32, s32, f32);

    Transform_800d2318 saved;
    Mat34_800d2318 mat;
    Vec3_800d2318 savedDir;
    AiSub_800d2318 *s5;
    s32 i;
    u8 res;

    switch (arg0->unkB2) {
    case 2:
    case 3:
    case 4:
        return;
    }
    s5 = arg0->ai->sub;
    for (i = 0; (arg0->unkB2 == 0) ? (i < 2) : (i < 3); i++) {
        if (ai_has_valid_target(arg0->ai) == 1) {
            res = 0;
            saved = arg0->tf;
            sincos_rotate_buffer_apply(&mat, arg0->unk98[i]);
            rot_matrix_angle_neg_call(&mat, arg0->unk8C[i]);
            hal_MtxTransformPoint(&mat, &saved.dir, &arg0->tf.dir);
            hal_MtxTransformPoint(&mat, &saved.up, &arg0->tf.up);
            switch (arg0->unkB2) {
            case 0:
                if (i == 0) {
                    res = ai_is_target_in_alt_cone(arg0->ai);
                } else if (i == 1) {
                    Param_800d2318 *p = (Param_800d2318 *)((u32)(g_Difficulty * 4) + (u32)arg0->param);
                    res = Ai_TargetInCone(arg0->ai, p->unk104, p->unk100);
                }
                break;
            case 1:
                if (i == 0) {
                    res = ai_is_target_in_alt_cone(arg0->ai);
                } else {
                    Param_800d2318 *p;
                    savedDir = arg0->tf.dir;
                    p = (Param_800d2318 *)((u32)(g_Difficulty * 4) + (u32)arg0->param);
                    arg0->tf.dir.x = -arg0->tf.dir.x;
                    arg0->tf.dir.y = -arg0->tf.dir.y;
                    arg0->tf.dir.z = -arg0->tf.dir.z;
                    res = Ai_TargetInCone(arg0->ai, p->unk104, p->unk100);
                    arg0->tf.dir = savedDir;
                }
                break;
            default:
                continue;
            }
            if (res == 1) {
                switch (i) {
                case 0:
                    ai_update_weapon(arg0->ai, arg1, 0.0f, 0);
                    break;
                case 1:
                    ai_update_weapon(arg0->ai, arg1, 0.0f, 1);
                    break;
                case 2:
                    ai_weapon_burst_update(arg0->ai, s5->unkB4, arg1, 0.0f);
                    break;
                }
            }
            arg0->tf = saved;
        }
    }
    if (arg0->unkB2 == 0) {
        Param_800d2318 *a0 = arg0->param;
        if (a0->unk128 != 0 && g_ScriptFlags[a0->unk128 - 1] == 0) {
            return;
        }
        if (a0->unk12C != 0 && g_GameCounters[a0->unk12C - 1] < a0->unk130) {
            return;
        }
        if (s5->unkB3 == 0) {
            Param_800d2318 *p;
            s5->unkB3 = 1;
            p = (Param_800d2318 *)((u32)(g_Difficulty * 4) + (u32)arg0->param);
            ai_target_cone_init(arg0->ai, 180.0f, p->unkD4, p->unkDC, p->unkE0);
            TexAnim_Play(arg0->unkC8, 5000.0f, 0);
            arg0->unkC7 = 0;
        }
        switch (arg0->unkC7) {
        case 3:
            TexAnim_SetSpeed(arg0->unkC8, 0);
            arg0->unkC7++;
            break;
        case 4:
            break;
        default:
            arg0->unkC7++;
            break;
        }
        ai_weapon_burst_update(arg0->ai, s5->unkB4, arg1, 0.0f);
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

void Train_UpdateMove_B(Obj *arg0, f32 arg1) {
    extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
    extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
    extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
    extern void rot_matrix_angle_neg_call(Mat34 *, f32);
    extern void sincos_rotate_buffer_apply(Mat34 *, f32);
    extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);
    extern void pose_to_mtx34_scaled(Mat34 *, Obj *, f32);
    extern void sndAddEmitterEx(void *, Obj *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
    extern u8 ai_has_valid_target(AiRec *);
    extern u8 ai_is_target_in_cone(AiRec *);
    extern Vec3 *ai_get_target_pose(AiRec *, Mat34 *);
    extern TurretTable g_TrainAim[];

    s32 i;
    SfxData *sfx;

    Mat34 m0;
    Mat34 m1;
    Vec3 dir;
    Vec3 cur;
    Mat34 tgtFrame;

    sfx = arg0->ai->sfx;
    for (i = 0; ; i++) {
        if (arg0->kind == 0) { if (i >= 2) break; } else { if (i >= 3) break; }

        pose_to_mtx34_scaled(&m0, arg0, 1.0f);
        hal_MtxInverse(&m1, &m0);
        if (ai_has_valid_target(arg0->ai) == 1 && ai_is_target_in_cone(arg0->ai) == 1) {
            f32 angle;

            hal_MtxTransformPoint(&m1, ai_get_target_pose(arg0->ai, &tgtFrame), &cur);
            cur.x = 0.0f;
            cur.y += g_TrainAim[arg0->kind].aimOfs[i].y * arg0->scale;
            cur.z += g_TrainAim[arg0->kind].aimOfs[i].z * arg0->scale;
            hal_VecNormalizeTo(&dir, &cur);
            sincos_rotate_buffer_apply(&m0, arg0->pitch[i]);
            rot_matrix_angle_neg_call(&m0, arg0->yaw[i]);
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
                arg0->yaw[i] = 0.0f;
                {
                    f32 val = SignedAnglePitch(&g_train_forward, &dir);
                    Obj *op = (Obj *)((u32)((u8 *)arg0 + i * 4) | ((((u32)((u8 *)arg0 + i * 4)) << 1) & 1U));
                    op->pitch[0] = val;
                    if (val > g_TrainAim[arg0->kind].pitchMax[i]) {
                        op->pitch[0] = g_TrainAim[arg0->kind].pitchMax[i];
                        startSfx = 0;
                    } else if (val < g_TrainAim[arg0->kind].pitchMin[i]) {
                        arg0->pitch[i] = g_TrainAim[arg0->kind].pitchMin[i];
                        startSfx = 0;
                    }
                }
                if (startSfx != 0) {
                    SfxData *s = arg0->ai->sfx;
                    if (s->sfxActive == 0) {
                        s->sfxActive = 1;
                        sndAddEmitterEx(s->sfxHandle, arg0, &arg0->pos, 8.0f, 0.1f, 7, 0x26, 1, 0x6E, 0x28);
                    }
                }
            } else {
                SfxData *s = arg0->ai->sfx;
                if (s->sfxActive == 1) {
                    s->sfxActive = 0;
                    _sndRemoveEmitter(s->sfxHandle);
                }
            }
        } else {
            Vec3 dir2;
            Vec3 cur2;
            Mat34 m2;
            f32 angle;

            sincos_rotate_buffer_apply(&m2, arg0->pitch[i]);
            rot_matrix_angle_neg_call(&m2, arg0->yaw[i]);
            hal_MtxTransformPoint(&m2, &g_train_forward, &cur2);
            angle = math_acos_via_asin_complement(three_component_dot_product(&g_train_forward, &cur2)) * 57.29578f;
            if (angle > 0.001f) {
                f32 maxTurn;
                Vec3 axis;
                Quat q;
                f32 yaw;

                if (angle > 10.0f) {
                    SfxData *s = arg0->ai->sfx;
                    if (s->sfxActive == 0) {
                        s->sfxActive = 1;
                        sndAddEmitterEx(s->sfxHandle, arg0, &arg0->pos, 8.0f, 0.1f, 7, 0x26, 1, 0x6E, 0x28);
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
                arg0->yaw[i] = yaw;
                arg0->pitch[i] = SignedAnglePitch(&g_train_forward, &axis);
            } else {
                SfxData *s = arg0->ai->sfx;
                if (s->sfxActive == 1) {
                    s->sfxActive = 0;
                    _sndRemoveEmitter(s->sfxHandle);
                }
            }
        }
    }
}

void Train_UpdateMove_A(Obj_u8 *arg0, f32 arg1) {
    extern void hal_MtxTransformPoint(Mat34 *, Vec3 *, Vec3 *);
    extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
    extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
    extern void rot_matrix_angle_neg_call(Mat34 *, f32);
    extern void sincos_rotate_buffer_apply(Mat34 *, f32);
    extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);
    extern void pose_to_mtx34_scaled(Mat34 *, Obj_u8 *, f32);
    extern void sndAddEmitterEx(void *, Obj_u8 *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
    extern u8 ai_has_valid_target(AiObj *);
    extern u8 ai_is_target_in_cone(AiObj *);
    extern u8 Ai_TargetInCone(AiObj *, s32, s32);
    extern Vec3 *ai_get_target_pose(AiObj *, Mat34 *);
    extern TrainTurretTable g_TrainAim[];

    TurretSnd *snd = arg0->ai->snd;
    s32 i;
    Mat34 m0;
    Mat34 m1;
    Vec3 dir;
    Vec3 cur;
    Mat34 tgtFrame;

    {
        s32 k = arg0->kind;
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
        if (arg0->kind != 1) {
            break;
        }
        switch (i) {
            case 0:
                hasTarget = 0;
                if (ai_has_valid_target(arg0->ai) == 1) {
                    hasTarget = (ai_is_target_in_cone(arg0->ai) == 1);
                }
                break;
            case 1:
            case 2:
                hasTarget = 0;
                dir = arg0->fwd;
                arg0->fwd.x = -arg0->fwd.x;
                arg0->fwd.y = -arg0->fwd.y;
                arg0->fwd.z = -arg0->fwd.z;
                if (ai_has_valid_target(arg0->ai) == 1) {
                    TrainActor_u8 *p = (TrainActor_u8 *)((u32)(g_Difficulty * 4) + (u32)arg0->actor);
                    hasTarget = (Ai_TargetInCone(arg0->ai, p->rearCone, p->rearRange) == 1);
                }
                arg0->fwd = dir;
                break;
            default:
                continue;
        }
        if (hasTarget == 1) {
            f32 angle;

            hal_MtxTransformPoint(&m1, ai_get_target_pose(arg0->ai, &tgtFrame), &cur);
            cur.x += g_TrainAim[arg0->kind].aimOfs[i].x * arg0->scale;
            cur.y += g_TrainAim[arg0->kind].aimOfs[i].y * arg0->scale;
            cur.z += g_TrainAim[arg0->kind].aimOfs[i].z * arg0->scale;
            hal_VecNormalizeTo(&dir, &cur);
            sincos_rotate_buffer_apply(&m0, arg0->pitch[i] + g_TrainAim[arg0->kind].baseAngle[i]);
            rot_matrix_angle_neg_call(&m0, arg0->yaw[i]);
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
                rot_matrix_angle_fill_b(&m0, -yaw + g_TrainAim[arg0->kind].baseAngle[i]);
                hal_MtxTransformPoint(&m0, &dir, &axis.v);
                axis.raw.xBits = 0;
                arg0->yaw[i] = yaw + g_TrainAim[arg0->kind].baseAngle[i];
                pitch = SignedAnglePitch(&g_train_forward, &axis.v);
                arg0->pitch[i] = pitch + g_TrainAim[arg0->kind].baseAngle[i];
                if (g_TrainAim[arg0->kind].baseAngle[i] == 0.0f) {
                    if (arg0->yaw[i] > g_TrainAim[arg0->kind].yawMax[i]) {
                        arg0->yaw[i] = g_TrainAim[arg0->kind].yawMax[i];
                        play = 0;
                    } else if (arg0->yaw[i] < g_TrainAim[arg0->kind].yawMin[i]) {
                        arg0->yaw[i] = g_TrainAim[arg0->kind].yawMin[i];
                        play = 0;
                    }
                    if (arg0->pitch[i] > g_TrainAim[arg0->kind].pitchMax[i]) {
                        arg0->pitch[i] = g_TrainAim[arg0->kind].pitchMax[i];
                        play = 0;
                    } else if (arg0->pitch[i] < g_TrainAim[arg0->kind].pitchMin[i]) {
                        arg0->pitch[i] = g_TrainAim[arg0->kind].pitchMin[i];
                        play = 0;
                    }
                } else {
                    if (arg0->yaw[i] > 180.0f) {
                        if (360.0f - arg0->yaw[i] > g_TrainAim[arg0->kind].yawMax[i]) {
                            arg0->yaw[i] = 360.0f - g_TrainAim[arg0->kind].yawMax[i];
                            play = 0;
                        }
                    } else {
                        if (arg0->yaw[i] > g_TrainAim[arg0->kind].yawMax[i]) {
                            arg0->yaw[i] = g_TrainAim[arg0->kind].yawMax[i];
                            play = 0;
                        }
                    }
                    if (arg0->pitch[i] > 180.0f) {
                        if (360.0f - arg0->pitch[i] > g_TrainAim[arg0->kind].pitchMax[i]) {
                            arg0->pitch[i] = 360.0f - g_TrainAim[arg0->kind].pitchMax[i];
                            play = 0;
                        }
                    } else {
                        if (-arg0->pitch[i] < g_TrainAim[arg0->kind].pitchMin[i]) {
                            arg0->pitch[i] = -g_TrainAim[arg0->kind].pitchMin[i];
                            play = 0;
                        }
                    }
                }
                if (play != 0) {
                    TurretSnd *s = arg0->ai->snd;
                    if (s->sndActive == 0) {
                        s->sndActive = 1;
                        sndAddEmitterEx(s->sndObj, arg0, &arg0->vel, 8.0f, 0.1f, 7, 0x26, 1, 0x6E, 0x28);
                    }
                }
            } else {
                TurretSnd *s = arg0->ai->snd;
                if (s->sndActive == 1) {
                    s->sndActive = 0;
                    _sndRemoveEmitter(s->sndObj);
                }
            }
        } else {
            Mat34 m2;
            Vec3 dir2;
            Vec3 cur2;
            f32 angle;

            sincos_rotate_buffer_apply(&m2, arg0->pitch[i]);
            rot_matrix_angle_neg_call(&m2, arg0->yaw[i]);
            hal_MtxTransformPoint(&m2, &g_train_forward, &cur2);
            angle = math_acos_via_asin_complement(three_component_dot_product(&g_train_forward, &cur2)) * 57.29578f;
            if (angle > 0.001f) {
                f32 maxTurn;
                Vec3 axis;
                Quat q;
                f32 yaw;

                if (angle > 10.0f) {
                    TurretSnd *s = arg0->ai->snd;
                    if (s->sndActive == 0) {
                        s->sndActive = 1;
                        sndAddEmitterEx(s->sndObj, arg0, &arg0->vel, 8.0f, 0.1f, 7, 0x26, 1, 0x6E, 0x28);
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
                arg0->yaw[i] = yaw;
                arg0->pitch[i] = SignedAnglePitch(&g_train_forward, &axis);
            } else {
                TurretSnd *s = arg0->ai->snd;
                if (s->sndActive == 1) {
                    s->sndActive = 0;
                    _sndRemoveEmitter(s->sndObj);
                }
            }
        }
    }
}

void Train_FindLinkedCars(Obj_800d383c *arg0) {
    if (arg0->unkFD == 0) {
        if (--arg0->unkFC <= 0) {
            Ref_800d383c *ref;
            s32 i;
            s32 hasNext;

            arg0->unkFD = 1;
            if (arg0->unkB2 == 0) {
                Node_800d383c *sub = arg0->unk34;
                if (sub->unk134 == 0) {
                    arg0->unkFA = 0;
                    return;
                }
                ref = (Ref_800d383c *)((u8 *)sub + (sub->unk138 + 0x134));
            } else {
                Node_800d383c *sub = arg0->unk34;
                if (sub->unkD4 == 0) {
                    arg0->unkFA = 0;
                    return;
                }
                ref = (Ref_800d383c *)((u8 *)sub + (sub->unkD8 + 0xD4));
            }

            for (i = 0, hasNext = 1; i < 16 && hasNext != 0; i++) {
                Node_800d383c *node = g_TrigGrid->nodes[ref->idx];
                arg0->unkCA[i] = node->unk6;
                arg0->unkEA[i] = 1;
                switch (node->type) {
                case 0x2F:
                    hasNext = node->unk134;
                    ref = (Ref_800d383c *)((u8 *)node + (node->unk138 + 0x134));
                    break;
                case 0x30:
                    hasNext = node->unk11C;
                    ref = (Ref_800d383c *)((u8 *)node + (node->unk120 + 0x11C));
                    break;
                case 0x34:
                    hasNext = node->unkD4;
                    ref = (Ref_800d383c *)((u8 *)node + (node->unkD8 + 0xD4));
                    break;
                case 0x31:
                case 0x35:
                    hasNext = node->unkC8;
                    ref = (Ref_800d383c *)((u8 *)node + (node->unkCC + 0xC8));
                    break;
                }
            }
            arg0->unkFA = i;
        }
    }
}

static inline void pre_xform_800d397c(f32 *m, Anim_800d397c *a) {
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

static inline void post_xform_800d397c(f32 *m, Anim_800d397c *a) {
    extern s32 vec3_add_inplace(f32 *, f32, f32, f32);

    if ((a->flags & 9) == 9) {
        vec3_add_inplace(m, a->trans.x + a->pivot.x, a->trans.y + a->pivot.y, a->trans.z + a->pivot.z);
    } else if ((a->flags & 9) == 8) {
        vec3_add_inplace(m, a->trans.x, a->trans.y, a->trans.z);
    } else if ((a->flags & 1) != 0) {
        vec3_add_inplace(m, a->pivot.x, a->pivot.y, a->pivot.z);
    }
}

void actor_turret_update_state(Obj_800d397c *arg0, f32 arg1) {
    extern s32 vec3_add_inplace(f32 *, f32, f32, f32);
    extern s32 sincos_rotate_buffer_scaled(f32 *, f32);
    extern s32 rot_matrix_angle_neg_call(f32 *, f32);
    extern void pose_to_mtx34_scaled(void *, void *, f32);
    extern s32 ai_get_hp(Ai_800d397c *);
    extern Cfg_800d397c g_TrainAim[];

    AiSub_800d397c *sub = arg0->ai->sub;
    s32 i;

    if (ai_get_hp(arg0->ai) > 0) {
        for (i = 0; i < 3; i++) {
            if (arg0->partA[i] != NULL) {
                f32 *m = arg0->partA[i]->mat;
                Anim_800d397c *a = arg0->animA[i];
                pre_xform_800d397c(m, a);
                rot_matrix_angle_neg_call(m, arg0->yaw[i]);
                post_xform_800d397c(m, a);
            }
            if (arg0->partB[i] != NULL) {
                f32 *m = arg0->partB[i]->mat;
                Anim_800d397c *a = arg0->animB[i];
                pre_xform_800d397c(m, a);
                if (arg0->partC[i] == NULL) {
                    vec3_add_inplace(m, 0.0f, 0.0f, -sub->recoil[i] * g_TrainAim[arg0->unkB2].recoilScale[i]);
                }
                sincos_rotate_buffer_scaled(m, arg0->pitch[i]);
                post_xform_800d397c(m, a);
            }
            if (arg0->partC[i] != NULL) {
                f32 *m = arg0->partC[i]->mat;
                Anim_800d397c *a = arg0->animC[i];
                pre_xform_800d397c(m, a);
                vec3_add_inplace(m, 0.0f, 0.0f, -sub->recoil[i] * g_TrainAim[arg0->unkB2].recoilScale[i]);
                post_xform_800d397c(m, a);
            }
        }
    }
    pose_to_mtx34_scaled(arg0->model + 0x28, arg0, arg0->unk88);
}

s32 Train_UpdateSlope(Obj_800d3e1c *arg0, f32 arg1) {
    extern void hal_VecCross(Vec3_800d3e1c *, Vec3_800d3e1c *, Vec3_800d3e1c *);
    extern void quat_rotate_vector(Quat_800d3e1c *, Vec3_800d3e1c *, Vec3_800d3e1c *);
    extern void quat_from_unit_axis_angle(Quat_800d3e1c *, Vec3_800d3e1c *, f32);
    extern f32 vec3_length(Vec3_800d3e1c *);
    extern f32 three_component_dot_product(Vec3_800d3e1c *, Vec3_800d3e1c *);

    Vec3_800d3e1c down = { 0.0f, 1.0f, 0.0f };
    Quat_800d3e1c q1;
    Vec3_800d3e1c v;
    Quat_800d3e1c q2;
    Quat_800d3e1c q3;
    f32 angle;

    angle = math_acos_via_asin_complement(three_component_dot_product(&down, &arg0->dir)) * 57.29578f;
    if (fabs((f64)angle) > 1.0) {
        hal_VecCross(&v, &arg0->dir, &down);
        if (vec3_length(&v) > 0.00001f) {
            if (angle < 0.0f) {
                quat_from_unit_axis_angle(&q1, &v, angle < -5.0f ? -5.0f : angle);
            } else if (angle > 0.0f) {
                quat_from_unit_axis_angle(&q1, &v, angle > 5.0f ? 5.0f : angle);
            }
            quat_from_cardinal_axis_angle(&q2, arg0->unkC4, arg0->unkBC);
            arg0->unkBC += arg1 * 10.0f;
            hal_QuatMul(&q2, &q1, &q3);
            quat_rotate_vector(&q3, &arg0->dir, &v);
            arg0->dir = v;
            quat_rotate_vector(&q3, &arg0->up, &v);
            arg0->up = v;
            basis_orthonormalize(arg0);
        }
    }
    arg0->unkB8 += arg1 * 0.6f;
    arg0->vel.y += arg0->unkB8;
    arg0->pos.x += arg0->vel.x * arg1;
    arg0->pos.y += arg0->vel.y * arg1;
    arg0->pos.z += arg0->vel.z * arg1;
    angle = World_GetHeight(arg0->pos.x, arg0->pos.z, &g_HeightCache, 0);
    if (angle <= arg0->pos.y) {
        arg0->pos.y = angle;
        return 1;
    }
    return 0;
}
static const char s_r_tr_dst[] = "r_tr_dst";
static const char s_tr_destro[] = "tr_destro";


void Train_SpawnEffects(Obj_800d4098 *arg0) {
    Emitter_800d4098 em;
    Vec3_800d4098 pos;
    f32 one = 1.0f;
    f32 z = 0.0f;
    u16 id;

    particle_emitter_cfg_init(&em, arg0, 0);
    em.unk6C = 2;
    em.unk6D = 16;
    em.unk70 = 128;
    em.unk72 = 1024;
    em.unk64 = g_ParticleSprites + 0x18;
    em.unk10.y = -3.0f;
    em.unk3C = 0;
    em.unk3E = 0;
    em.unk68 = particle_colors;
    em.unk7C |= 2;
    em.unk58 = one;
    em.unk10.z = z;
    em.unk10.x = z;
    em.unk40 = 4.0f;
    em.unk38 = 0.1f;
    em.unk54 = 0.8f;
    em.unk48 = one;
    em.unk78 |= 0x09000000;

    id = particle_emitter_create(&em);
    pos.x = z;
    pos.z = z;
    pos.y = -0.1f;
    Particle_AttachEmitter(id, arg0->unk38->unk198, &pos, 0.3f);

    id = particle_emitter_create(&em);
    pos.x = z;
    pos.y = -0.1f;
    pos.z = -0.6f;
    Particle_AttachEmitter(id, arg0->unk38->unk198, &pos, 0.3f);

    id = particle_emitter_create(&em);
    pos.x = z;
    pos.y = -0.1f;
    pos.z = 0.6f;
    Particle_AttachEmitter(id, arg0->unk38->unk198, &pos, 0.3f);
}

static inline void Train_StartLoopSfx_45(TrainVars *train) {
    extern void sndAddEmitterEx(void *, TrainVars *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);

    TrainAi *p = train->ai->vars;
    switch (train->type) {
        case 0:
        case 3:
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
    extern s32 ai_get_hp(AiRec_u13 *);

    if ((train->type == 0 || train->type == 3) && train->linked == 1) {
        s32 i;
        for (i = train->numCars - 1; i >= 0; i--) {
            if (train->carAlive[i] == 1) {
                AiRec_u13 *ai = Obj_Get(train->linkId[i])->ai;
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
    extern s32 ai_get_hp(AiRec_u13 *);
    extern void Ai_SetMode(AiRec_u13 *, s32);
    extern TrainNodeNames g_TrainAim[];
    extern f32 g_TrainSpeechTimeB;
    extern f32 g_TrainSpeechTimeA;

    TrainVars *train = obj->data;

    switch (msg) {
        case 1: {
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
                case 0x2F:
                    train->type = 0;
                    modelName = "tr_engine";
                    break;
                case 0x30:
                    train->type = 1;
                    modelName = "tr_defense";
                    break;
                case 0x31:
                    train->type = 2;
                    modelName = "tr_container";
                    break;
                case 0x34:
                    train->type = 3;
                    modelName = "r_tr_engine";
                    break;
                case 0x35:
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
        case 2: {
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
        case 3: {
            f32 dt = *(f32 *)data;
            f32 step = dt * 4.0f;
            TrainAi *t = train->ai->vars;
            s32 i;
            for (i = 0; i < 3; i++) {
                if (t->flash[i] < 1.0f) {
                    t->flash[i] += step;
                    if (t->flash[i] > 1.0f) {
                        t->flash[i] = 1.0f;
                        t->recoil[i] = 0.0f;
                    } else if (t->flash[i] < 0.2f) {
                        t->recoil[i] = t->flash[i] * 5.0f;
                    } else {
                        t->recoil[i] = 1.0f - (t->flash[i] - 0.2f) * 1.25f;
                    }
                }
            }
            switch (train->state) {
                case 0:
                    train->state = 1;
                case 1:
                    L3d_CheckZone(train, dt, train->actor->zones);
                    AiMove_Update(train->ai, dt);
                    Train_UpdateWheelRoll(train, dt);
                    actor_turret_update_state(train, dt);
                    switch (train->type) {
                        case 3:
                            Train_FindLinkedCars(train);
                            Train_ChainExplosion(train);
                            break;
                        case 0:
                            Train_FindLinkedCars(train);
                            Train_ChainExplosion(train);
                        case 1:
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
                case 2:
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
                case 4: {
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
                case 3:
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
        case 4: {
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
        case 5: {
            HitMsg *hit = (HitMsg *)data;
            if (hit->sourceId != 0xFFFF) {
                s32 id = -1;
                f32 *clock = NULL;
                switch (train->type) {
                    case 0:
                    case 1:
                    case 2:
                        if (hit->type != 0xC && (Player_GetObjId(0) & 0xFFFF) == hit->shooterId) {
                            id = 0x15D;
                            clock = &g_TrainSpeechTimeA;
                        }
                        break;
                    case 3:
                    case 4:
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
                case 0xC:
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
                case 0xB:
                    if (hit->shooterId == obj->id) {
                        break;
                    }
                default:
                    if (ai_get_hp(train->ai) > 0) {
                        weapon_hit_fx_spawn(hit);
                        sndAddEmitter(0, train, &train->body.vel, 24.0f, 0.4f, 0, 0x29, 0x6E, 0x50);
                        if (train->type == 0) {
                            if (train->actor->hitFlag != 0 && g_ScriptFlags[train->actor->hitFlag - 1] == 0) {
                                goto hit_done;
                            }
                            if (train->actor->hitCounter != 0 && g_GameCounters[train->actor->hitCounter - 1] < train->actor->hitCount) {
                                goto hit_done;
                            }
                        }
                        if (train->type == 3) {
                            if (train->actor->u.extra.targetMode1 != 0 && g_ScriptFlags[train->actor->u.extra.targetMode1 - 1] == 0) {
                                goto hit_done;
                            }
                            if (train->actor->u.extra.targetMode2 != 0 && g_GameCounters[train->actor->u.extra.targetMode2 - 1] < train->actor->u.extra.rebelHitCount) {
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
        case 9: {
            NoteMsg *note = (NoteMsg *)data;
            switch (note->kind) {
                case 1:
                    ai_path_set_trail_params(train->ai, note->u.wait.waitTime, note->u.wait.flag, note->u.wait.flagValue, note->u.wait.counter, note->u.wait.count);
                    break;
                case 2:
                case 3:
                case 4:
                case 6:
                case 7:
                case 9:
                    break;
                case 10:
                    train->wreckWanted = 1;
                    break;
                case 5: {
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
                case 8:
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
        case 7:
            Ai_ForwardHit(obj, data);
            break;
        default:
            break;
    }
    return 1;
}

void Train_AimGunCallback0(s32 arg0, s32 arg1) {
    Train_AimGun_D(arg0, arg1, 0);
}

void Train_AimGunCallback1(s32 arg0, s32 arg1) {
    Train_AimGun_D(arg0, arg1, 1);
}
