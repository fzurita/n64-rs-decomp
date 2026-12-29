/* Merged Pure-C TU: ovl0/actors/actor_droid_fighter (10 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum AtatState {
    ATAT_NEW      = 0,
    ATAT_WALKING  = 1,
    ATAT_FALLING  = 2,
    ATAT_DOWN     = 3,
    ATAT_HEADLESS = 4,
    ATAT_BLOWN_UP = 5
} AtatState;

typedef enum AtatFxKind {
    ATAT_FX_BODY = 0,
    ATAT_FX_HEAD = 1
} AtatFxKind;

typedef enum AtatFallStep {
    ATAT_FALL_KNEE_DROP_1 = 0,
    ATAT_FALL_KNEE_DROP_2 = 1,
    ATAT_FALL_BODY_IMPACT = 2,
    ATAT_FALL_HEAD_SETTLE = 3
} AtatFallStep;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    Vec3f pos;
    f32 rest[9];
} ObjFrame;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(void) model;
} GameObj;
typedef struct {
    f32 m[12];
} Mat3x4;
typedef struct {
    s16 kind;
    s16 targetId;
    u8 pad4[8];
    f32 maxSpeed;
    f32 turnRate;
    u8 pad14[0xC];
} Msg58;
typedef struct {
    u8 pad0[0x24];
    f32 vel[3];
    s32 model;
    s32 pad34;
    F5_PTR_CELL(void) ai;
} AiObj;
typedef struct {
    s32 pad0;
    F5_PTR_CELL(AiObj) obj;
} AiWrap;
typedef struct {
    f32 q[4];
} Quat;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    u8 pad30[8];
    F5_PTR_CELL(void) ai;
    u8 pad3C[0x18];
    f32 scale;
    f32 yaw;
    f32 pitch;
    u8 pad60[0x33];
    u8 snd_active;
    s32 snd_handle;
    u8 pad98[0xF8 - 0x98];
    f32 turn_rate;
} AtAtTurret;
typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(void) child;
} ModelInstChild;
typedef struct {
    u8 pad0[0x198];
    u16 myId;
} AiRecId;
typedef struct {
    u8 pad0[0x24]; u8 vel[0xC]; F5_PTR_CELL(ModelInstChild) inst; F5_PTR_CELL(void) l3dParam; F5_PTR_CELL(void) ai; u8 pad3C[0x18]; f32 scale;
    u8 pad58[0x15]; s8 fallStep; u8 foot; u8 clip; F5_PTR_CELL(void) animData[2]; s32 animObj; s32 animHandle;
    f32 phase; f32 clipLength; f32 stride; u8 pad8C[4]; s8 nextClip; u8 pad91[0x56]; s8 soundIndex; u8 padE8[8]; f32 soundPhase; f32 nextSound;
} AtatAnimVars;
typedef struct {
    Vec3f pos;
    f32 m[9];
} HardpointFrame;
typedef struct {
    s32 a;
    s32 b;
} Iter;
typedef struct {
    u8 pad0[0x18];
    s8 kind;
    u8 pad19[0x07];
} Msg68;
typedef struct {
    u8 pad0[0x30];
    s32 model;
    u8 pad34[0x54 - 0x34];
    f32 scale;
    u8 pad58[0x6E - 0x58];
    u8 foot;
} AtatStompVars;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f right;
} AtatBodyFrame;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;
typedef struct {
    u8 pad0[0x4C];
    u32 flags;
} ObjCfg;
typedef struct {
    Vec3f pos;
    u8 padC[0x18];
    Vec3f vel;
    s32 model;
    F5_PTR_CELL(ObjCfg) cfg;
    u8 pad38[0x50 - 0x38];
    f32 radius;
    f32 scale;
} BigObj;
typedef struct {
    f32 radius;
    Vec3f pos;
    f32 velX;
    f32 velY;
    f32 velZ;
    f32 speedVar;
    f32 dirX;
    f32 dirY;
    f32 dirZ;
    f32 sideX;
    f32 sideY;
    f32 sideZ;
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    f32 rateVar;
    f32 rateDecay;
    f32 life;
    f32 lifeVar;
    f32 drag;
    f32 gravityScale;
    f32 bounceScale;
    u8 pad60[4];
    F5_PTR_CELL(void) frames;
    F5_PTR_CELL(void) colors;
    u8 numFrames;
    u8 numColors;
    u8 pad6E[2];
    u16 sizeStart;
    u16 sizeEnd;
    u16 maxParticles;
    u8 pad76[2];
    u32 meshFlags;
    u16 flags;
    u16 pad7E;
} FxDesc;
typedef struct { u8 pad_0[0x30]; s32 inst; u8 pad_1[0x4]; F5_PTR_CELL(AiRecId) ai; } AtatFallFxVars;
typedef struct {
    f32 m[3][4];
} AtatMtx34;
typedef struct {
    Vec3f pos;
    f32 orient[6];
    Vec3f vel;
} ObjBody;
typedef struct {
    u8 pad00[0x14];
    u16 flags;
    u16 id;
    u8 pad18[0x04];
} ObjBase;
typedef struct {
    u8 pad00[0x04];
    F5_PTR_CELL(void) data;
    F5_PTR_CELL(void) frame;
    F5_PTR_CELL(void) model;
    u8 pad10[0x04];
    u16 flags;
    u16 id;
} Obj;
typedef struct {
    u8 pad00[0x02];
    u8 kind;
} SpawnType;
typedef struct {
    F5_PTR_CELL(char) pathName;
    F5_PTR_CELL(SpawnType) type;
    F5_PTR_CELL(Vec3f) pos;
    F5_PTR_CELL(void) actor;
} SpawnMsg;
typedef struct {
    u8 pad00[0x10];
    Vec3f pos;       /* 0x10 */
    Vec3f euler;     /* 0x1C */
    Vec3f scale;     /* 0x28 */
    u8 zones[0x18];  /* 0x34 */
    s32 saved;       /* 0x4C */
    u8 pad50[0x1C];
    s32 health[3];   /* 0x6C */
    s32 evArg2;      /* 0x78 */
    s32 evArg3;      /* 0x7C */
    s32 evArg4;      /* 0x80 */
    s32 evArg5;      /* 0x84 */
    s32 removeFar;   /* 0x88 */
    s32 pathOffset;  /* 0x8C */
    f32 splineSpeed; /* 0x90 */
    f32 liftDist;    /* 0x94 */
    f32 liftRoll;    /* 0x98 */
    f32 pathStart;   /* 0x9C */
    s32 side;        /* 0xA0 */
    s32 inRadar;     /* 0xA4 */
    s32 targetMode1; /* 0xA8 */
    s32 targetMode2; /* 0xAC */
    f32 cone[1];     /* 0xB0 */
    f32 range[1];    /* 0xB4 */
    f32 trackSpeed[1]; /* 0xB8 */
    f32 playerCone[1]; /* 0xBC */
    f32 playerRange[1]; /* 0xC0 */
    f32 gunPeriod;   /* 0xC4 */
    f32 gunPause;    /* 0xC8 */
    f32 gunShots;    /* 0xCC */
    f32 gunVariance; /* 0xD0 */
    s32 padD4;       /* 0xD4 */
    f32 weaponRateScale; /* 0xD8 */
    f32 downHealth;  /* 0xDC */
} AtatActor;
typedef struct {
    u8 pad00[0x34];
    f32 radius;      /* 0x34 */
    u8 pad38[0x0C];
    f32 sphereScale; /* 0x44 */
} ModelDef;
typedef struct {
    u8 pad00[0x1C];
    AtatMtx34 local;    /* 0x1C */
} ModelNode;
typedef struct {
    u8 pad00[0x4C];
    s32 flags;       /* 0x4C */
    Vec3f pivot;     /* 0x50 */
    Vec3f scale;     /* 0x5C */
    f32 rot[4];      /* 0x68 */
    Vec3f trans;     /* 0x78 */
} ModelNodeInfo;
typedef struct {
    F5_PTR_CELL(ModelDef) def;   /* 0x00 */
    F5_PTR_CELL(f32) lodDist;    /* 0x04 */
    u16 flags;       /* 0x08 */
    u8 pad0A[0x0E];
    F5_PTR_CELL(void) child;       /* 0x18 */
    u8 pad1C[0x0C];
    AtatMtx34 local;    /* 0x28 */
} ModelInst;
typedef struct {
    u8 pad00[0x04];
    f32 offsFwd;     /* 0x04 */
    u8 pad08[0x08];
    f32 heightShift; /* 0x10 */
    f32 fadeHeight;  /* 0x14 */
    f32 maxAlpha;    /* 0x18 */
} Shadow;
typedef struct {
    ObjBody body;            /* 0x00..0x2F */
    F5_PTR_CELL(ModelInst) inst;         /* 0x30 */
    F5_PTR_CELL(AtatActor) l3dParam;     /* 0x34 */
    F5_PTR_CELL(void) ai;                /* 0x38 */
    F5_PTR_CELL(ModelNode) tnodeNeck;    /* 0x3C */
    F5_PTR_CELL(ModelNode) tnodeHead;    /* 0x40 */
    F5_PTR_CELL(ModelNodeInfo) neckInfo; /* 0x44 */
    F5_PTR_CELL(ModelNodeInfo) headInfo; /* 0x48 */
    F5_PTR_CELL(Shadow) shadow;          /* 0x4C */
    f32 radius;              /* 0x50 */
    f32 scale;               /* 0x54 */
    f32 yaw;                 /* 0x58 */
    f32 pitch;               /* 0x5C */
    u16 objNode;             /* 0x60 */
    u16 targetNode;          /* 0x62 */
    u16 pad64;               /* 0x64 */
    u16 sideNode;            /* 0x66 */
    u16 radarNode;           /* 0x68 */
    u16 walkerNode;          /* 0x6A */
    u8 scriptKill;           /* 0x6C */
    s8 fallStep;             /* 0x6D */
    s8 foot;                 /* 0x6E */
    u8 clip;                 /* 0x6F */
    F5_PTR_CELL(void) animData[2];         /* 0x70 */
    s32 animObj;             /* 0x78 */
    s32 animHandle;          /* 0x7C */
    f32 phase;               /* 0x80 */
    f32 clipLength;          /* 0x84 */
    f32 stride;              /* 0x88 */
    u8 pad8C[0x04];
    u8 nextClip;             /* 0x90 */
    u8 killed;               /* 0x91 */
    u8 destroyed;            /* 0x92 */
    u8 turnSoundOn;          /* 0x93 */
    u8 turnSound[0x44];      /* 0x94 */
    s32 turnFlags;               /* 0xD8 */
    f32 savedSpeed;          /* 0xDC */
    u16 bodyTarget;          /* 0xE0 */
    u16 headTarget;          /* 0xE2 */
    s16 farTicks;            /* 0xE4 */
    u8 state;                /* 0xE6 */
    s8 soundIndex;           /* 0xE7 */
    u16 killReceiver;        /* 0xE8 */
    u16 padEA;               /* 0xEA */
    F5_PTR_CELL(void) killArg;           /* 0xEC */
    f32 soundPhase;          /* 0xF0 */
    f32 nextSound;           /* 0xF4 */
    f32 blowTimer;           /* 0xF8 */
    f32 lodTimer;            /* 0xFC */
} Atat;
typedef struct {
    F5_PTR_CELL(void) view;
    F5_PTR_CELL(void) pad04;
    F5_PTR_CELL(void) shadowList;
} DrawMsgArgs;
typedef struct {
    u8 pad00[0x24];
    F5_PTR_CELL(const char) part;
} WorldHit;
typedef struct {
    u16 sourceId;
    u8 pad02[0x04];
    u16 damage;
    F5_PTR_CELL(WorldHit) pos;
} ObjHitMsg;
typedef struct {
    union {
        struct {
            u16 id;
            u16 pad02;
            F5_PTR_CELL(void) arg;
        } kill;
        s32 side;
    } u;
    u8 pad08[0x10];
    u8 kind;
    u8 pad19[0x07];
} ActorNote;
typedef struct {
    u8 pad00[0x18];
    s32 life;
    u8 pad1C[0x14];
} SfxDetachParams;
typedef struct {
    u8 pad00[0x28];
    AtatMtx34 view;
} ActiveCam;

extern F5_PTR_CELL(char) g_atat_tow_corner_locators[];
extern s32 g_Difficulty;
extern s32 g_atat_shot_spread;
extern Vec3f g_atat_forward;
extern u16 g_ObjListTroopers;
extern u8 g_ExpansionPakPresent;
extern s32 g_CurrentLevelId;
extern F5_PTR_CELL(u8) g_ParticleSprites;
extern u8 g_dust_ramp_secondary[];
extern u8 g_dust_ramp_primary[];
extern u16 g_ObjListIds[];
extern F5_PTR_CELL(ActiveCam) g_ViewCamera;
extern f32 g_atat_lod_dist;
extern f32 g_atat_lod_dist_single;
extern u8 g_atat_walk_sfx_kinds[];
extern f32 g_atat_walk_sfx_times[];
extern u8 g_HeightCache[];
extern u16 g_ObjListTowable[];
extern s32 g_LoopEvents;

extern u16 Player_GetObjId(s32);
extern Vec3f *Obj_GetFrame(u16);
extern f32 vec3_length(Vec3f *);
extern GameObj *Obj_Get(u16);
extern s32 Ai_InitHealth(void *, void *, void *);
extern void Ai_SetMode(void *, s32);
extern void ai_target_cone_init(void *, f32, f32, f32, f32);
extern void ai_set_weapon_slot(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern s32 ai_set_weapon_rate_scale(void *, f32);
extern u8 ai_check_line_of_fire(void *, Mat3x4 *, void *, f32 *);
extern s16 ai_get_target_id(void *);
extern void ai_set_weapon_sub_delay(void *, f32, s32);
extern u16 ai_fire_projectile(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void hal_MtxTransformPoint(Mat3x4 *, Vec3f *, Vec3f *);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern void hal_MtxInverse(Mat3x4 *, Mat3x4 *);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern void sincos_rotate_buffer_apply(Mat3x4 *, f32);
extern void quat_from_unit_axis_angle(Quat *, Vec3f *, f32);
extern f32 hal_VecNormalize(Vec3f *);
extern f32 hal_VecNormalizeTo(void *, void *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void sndAddEmitterEx(s32 *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32, s32);
extern u8 ai_has_valid_target(void *);
extern u8 ai_is_target_in_cone(void *);
extern void * ai_get_target_pose(void *, void *);
extern void ai_predict_target_pos(AtAtTurret *, Vec3f *, f32, Vec3f *);
extern void Ai_SaveState(void *, void *);
extern f64 fabs(f64);
extern void Shockwave_Spawn(BigObj *);
extern void ion_spark_spawn(Vec3f *, f32);
extern void shadow_spawn_static_decal(AtatBodyFrame *, f32, f32, s32);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void Sfx_SpawnDebris(Vec3f *, Vec3f *, f32, f32, f32);
extern void shockwave_spawn(s32, Vec3f *, void *, void *, f32, f32, f32, f32);
extern u16 dust_cloud_emitter_spawn(AtatBodyFrame *, u16, f32, f32, f32, f32);
extern u16 glow_pulse_spawn_simple(Vec3f *, u16, f32, f32, f32);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern u16 particle_emitter_create(void *);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern void spark_arc_spawn_between(u16, void *, void *, void *, f32);
extern float fabsf(float);
extern void heap_free(void *);
extern s32 string_compare_strlen_bound(const char *, const char *);
extern void c_memcpy(void *, const void *, s32);
extern void hal_MtxMul(AtatMtx34 *, AtatMtx34 *, AtatMtx34 *);
extern void hal_MtxIdentity(AtatMtx34 *);
extern void vec3_add_inplace(AtatMtx34 *, f32, f32, f32);
extern void matrix_scale_mul(AtatMtx34 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(AtatMtx34 *, f32);
extern void rot_matrix_angle_fill(AtatMtx34 *, f32);
extern void hal_MtxSetScale(AtatMtx34 *, f32, f32, f32);
extern void quat_to_matrix_convert_b(AtatMtx34 *, f32 *);
extern u16 actor_list_add(u16, Obj *);
extern void actor_list_remove(u16, Obj *);
extern void actor_destroy(u16);
extern u16 Attach_CreateAtLocator(u16, const char *, Vec3f *);
extern void *Actor_Find(const char *);
extern s32 level_obj_in_despawn_range(Atat *);
extern ModelInst *hob_inst_create(const char *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern F5_RET_ABI(u8, s32) Model_IsVisible(void *, ModelInst *, ObjBody *, f32);
extern ModelNode *hob_inst_find_node_by_name(ModelInst *, const char *, void *);
extern void hob_inst_release_slot(ModelInst *);
extern void pose_set_euler(ObjBody *, f32, f32, f32);
extern void Actor_ApplyFlags(s32, s32, s32, s32, s32, s32);
extern s32 World_LineOfSight(void *, void *, void *, void *);
extern Shadow *shadow_mesh_alloc(f32, f32, s32);
extern void shadow_mesh_submit(void *, void *, ObjBody *, Shadow *);
extern void weapon_hit_fx_spawn(void *);
extern void SfxObj_InitDetachParams(SfxDetachParams *);
extern u16 SfxObj_Detach(void *, void *, void *);
extern void asys_SetTime(s32, f32);
extern void asys_Apply(s32);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern s32 L3d_CheckZone(void *, f32, void *);
extern s32 actor_ai_create(void *, s32, void *, void *, void *);
extern s32 actor_ai_destroy(void *);
extern void actor_ai_despawn_if_flagged(void *);
extern s32 Ai_ForwardHit(void *, void *);
extern s32 ai_acquire_target(void *, s32, s32, f32);
extern u8 ai_is_target_in_alt_cone(void *);
extern s32 Ai_OnDestroyed(void *, u8, void *, u8, void *);
extern s32 ai_get_hp(void *);
extern s32 ai_sub_hp(void *, s32);
extern void ai_clear_target(void *);
extern void actor_entry_mark_dead(Obj *);
extern void ai_update_weapon(void *, f32, f32, s32);
extern void Ai_CountMode1(Obj *);
extern s32 ai_path_attach_ex(void *, void *, f32, f32, f32, f32, f32);
extern void AiMove_Update(void *, f32);
extern void ai_path_update_flags(void *, s32, s32);
extern void ai_path_set_speed(void *, f32, f32, f32, u8);
extern f32 ai_path_get_speed(void *);
extern void * AnimSystem_Load(void *);
extern u16 actor_list_iter_begin(u16, void *);
extern u16 List_Next(void *);
extern s16 Rand_Next(void);
extern s32 _sndRemoveEmitter(void *);
extern s32 actor_send_msg(u16, u32, void *);
extern u32 asys_Create(void *, void *);
extern void asys_Free(s32);
extern s32 asys_EnableTrack(s32, s32);
extern void asys_DisableTrack(s32);
extern void asys_SetLength(s32, f32);
extern s32 hob_inst_get_hardpoint(void *, const void *, s32, void *, void *, s32);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void rot_matrix_angle_fill_b(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
s32 Atat_AimGun(AiWrap *wrap, s32 barrel);

u16 TowCable_FindNearestLeg(f32 max_dist, f32 *out_dist, ObjFrame *out_frames, s32 *out_corner) {
    u8 iter[8];
    ObjFrame frame;
    Vec3f diff;
    u16 best_id;
    GameObj *best_obj = NULL;
    Vec3f *player_pos;
    u16 id;

    player_pos = Obj_GetFrame(Player_GetObjId(0));
    best_id = 0xFFFF;
    *out_dist = 1000000.0f;

    id = actor_list_iter_begin(g_ObjListTowable[0], iter);
    while (id != 0xFFFF) {
        Vec3f *pos = Obj_GetFrame(id);
        diff.x = player_pos->x - pos->x;
        diff.y = player_pos->y - pos->y;
        diff.z = player_pos->z - pos->z;
        if (!(vec3_length(&diff) > max_dist)) {
            GameObj *obj = Obj_Get(id);
            s32 idx = 0;
            while (F5_PTR_GET(g_atat_tow_corner_locators[idx], char) != NULL) {
                f32 d;
                hob_inst_get_hardpoint(F5_PTR_GET(obj->model, void), F5_PTR_GET(g_atat_tow_corner_locators[idx], char), 0, &frame, NULL, 0);
                diff.x = player_pos->x - frame.pos.x;
                diff.y = player_pos->y - frame.pos.y;
                diff.z = player_pos->z - frame.pos.z;
                d = vec3_length(&diff);
                if (!(d > *out_dist)) {
                    best_id = id;
                    *out_dist = d;
                    *out_frames = frame;
                    *out_corner = idx;
                    best_obj = obj;
                }
                idx++;
            }
        }
        id = List_Next(iter);
    }

    if (best_id != 0xFFFF) {
        s32 idx = *out_corner;
        s32 base = (idx < 4) ? 0 : 4;
        s32 i;
        for (i = 1; i < 4; i++) {
            idx++;
            if ((idx & 3) == 0) {
                idx = base;
            }
            hob_inst_get_hardpoint(F5_PTR_GET(best_obj->model, void), F5_PTR_GET(g_atat_tow_corner_locators[idx], char), 0, &out_frames[i], NULL, 0);
        }
    }
    return best_id;
}

void Atat_OnAiReset(Obj *obj) {
    Atat *atat = (Atat *)F5_PTR_GET(obj->data, void);
    AtatActor *actor = F5_PTR_GET(atat->l3dParam, AtatActor);
    s32 health = Ai_InitHealth(F5_PTR_GET(atat->ai, void), actor->health, actor);
    Ai_SetMode(F5_PTR_GET(atat->ai, void), F5_PTR_GET(atat->l3dParam, AtatActor)->side);
    if (health > 0) {
        AtatActor *p = F5_PTR_GET(atat->l3dParam, AtatActor);
        if (p->saved >= 0) {
            atat->state = 0;
            atat->blowTimer = *(g_Difficulty + F5_PTR_GET(atat->l3dParam, AtatActor)->trackSpeed) * 3.0f;
            ai_target_cone_init(F5_PTR_GET(atat->ai, void),
                *(g_Difficulty + p->cone),
                *(g_Difficulty + p->range),
                *(g_Difficulty + p->playerCone),
                *(g_Difficulty + p->playerRange));
            ai_set_weapon_slot(F5_PTR_GET(atat->ai, void),
                p->gunPeriod, p->gunPause, p->gunShots,
                p->gunVariance, (void *)&Atat_AimGun, 0, 10.0f, 15.0f, 0.0f);
            ai_set_weapon_rate_scale(F5_PTR_GET(atat->ai, void), p->weaponRateScale);
        } else {
            atat->state = 3;
        }
    } else {
        atat->state = 4;
    }
}

s32 Atat_AimGun(AiWrap *wrap, s32 barrel) {
    Mat3x4 mat;
    Msg58 msg;
    AiObj *obj = F5_PTR_GET(wrap->obj, AiObj);

    if (barrel == 0) {
        hob_inst_get_hardpoint(F5_PTR(void, obj->model), "a", 0, &mat, 0, 0);
        ai_set_weapon_sub_delay(F5_PTR_GET(obj->ai, void), 1.0f / 15.0f, 0);
    } else {
        hob_inst_get_hardpoint(F5_PTR(void, obj->model), "b", 0, &mat, 0, 0);
    }
    if (ai_check_line_of_fire(F5_PTR_GET(obj->ai, void), &mat, NULL, NULL) == 1) {
        msg.kind = 0;
        msg.targetId = ai_get_target_id(F5_PTR_GET(obj->ai, void));
        msg.maxSpeed = 5.0f;
        msg.turnRate = 10.0f;
        actor_send_msg(ai_fire_projectile(F5_PTR_GET(obj->ai, void), 5, &mat, &g_atat_shot_spread, 1, 10.0f, -1.0f), 10, &msg);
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

void Atat_UpdateMove(AtAtTurret *turret, f32 dt) {
    Mat3x4 mat;
    Mat3x4 inv;
    Vec3f dir;
    Vec3f cur;
    Vec3f lead;
    Mat3x4 dummy_m;

    if (ai_has_valid_target(F5_PTR_GET(turret->ai, void)) == 1 && ai_is_target_in_cone(F5_PTR_GET(turret->ai, void)) == 1) {
        Vec3f *target;
        f32 ang;
        f32 max_ang;
        f32 yaw;
        f32 pitch;

        target = ai_get_target_pose(F5_PTR_GET(turret->ai, void), &dummy_m);
        ai_predict_target_pos(turret, target, 10.0f, &lead);
        pose_to_mtx34_scaled(&mat, turret, 1.0f);
        hal_MtxInverse(&inv, &mat);
        hal_MtxTransformPoint(&inv, &lead, &cur);
        cur.x += turret->scale * -0.851765f;
        cur.y += turret->scale * 55.2586f;
        cur.z += turret->scale * -33.5938f;
        hal_VecNormalizeTo(&dir, &cur);
        sincos_rotate_buffer_apply(&mat, turret->pitch);
        rot_matrix_angle_neg_call(&mat, turret->yaw);
        hal_MtxTransformPoint(&mat, &g_atat_forward, &cur);
        ang = math_acos_via_asin_complement(three_component_dot_product(&cur, &dir)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3f axis;
            Quat q;
            if (ang > 5.0f) {
                if (turret->snd_active == 0) {
                    turret->snd_active = 1;
                    sndAddEmitterEx(&turret->snd_handle, &turret->pos, &turret->vel, 9.0f, 0.1f, 7, 0x48, 1, 0x6E, 0x28);
                }
            } else if (turret->snd_active == 1) {
                turret->snd_active = 0;
                _sndRemoveEmitter(&turret->snd_handle);
            }
            max_ang = turret->turn_rate * dt;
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
            yaw = signed_angle(&g_atat_forward, &axis);
            rot_matrix_angle_fill_b(&mat, -yaw);
            hal_MtxTransformPoint(&mat, &dir, &axis);
            axis.x = 0.0f;
            turret->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_atat_forward, &axis) / (vec3_length(&g_atat_forward) * vec3_length(&axis))) * 57.29578f;
            if (!(axis.y <= 0.0f)) {
                pitch = -pitch;
            }
            turret->pitch = pitch;
            if (turret->yaw > 22.0f) {
                turret->yaw = 22.0f;
            } else if (turret->yaw < -22.0f) {
                turret->yaw = -22.0f;
            }
            if (turret->pitch > 30.0f) {
                turret->pitch = 30.0f;
            } else if (turret->pitch < -30.0f) {
                turret->pitch = -30.0f;
            }
        } else {
            if (turret->snd_active == 1) {
                turret->snd_active = 0;
                _sndRemoveEmitter(&turret->snd_handle);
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
        hal_MtxTransformPoint(&m2, &g_atat_forward, &cur2);
        ang = math_acos_via_asin_complement(three_component_dot_product(&g_atat_forward, &cur2)) * 57.29578f;
        if (ang > 0.001f) {
            Vec3f axis2;
            Quat q2;
            if (ang > 5.0f) {
                if (turret->snd_active == 0) {
                    turret->snd_active = 1;
                    sndAddEmitterEx(&turret->snd_handle, &turret->pos, &turret->vel, 9.0f, 0.1f, 7, 0x48, 1, 0x6E, 0x28);
                }
            } else if (turret->snd_active == 1) {
                turret->snd_active = 0;
                _sndRemoveEmitter(&turret->snd_handle);
            }
            max_ang = turret->turn_rate * dt;
            if (ang > max_ang) {
                ang = max_ang;
            }
            hal_VecCross(&axis2, &cur2, &g_atat_forward);
            hal_VecNormalize(&axis2);
            quat_from_unit_axis_angle(&q2, &axis2, ang);
            quat_rotate_vector(&q2, &cur2, &dir2);
            axis2.x = dir2.x;
            axis2.y = 0.0f;
            axis2.z = dir2.z;
            yaw = signed_angle(&g_atat_forward, &axis2);
            rot_matrix_angle_fill_b(&m2, -yaw);
            hal_MtxTransformPoint(&m2, &dir2, &axis2);
            axis2.x = 0.0f;
            turret->yaw = yaw;
            pitch = math_acos_via_asin_complement(three_component_dot_product(&g_atat_forward, &axis2) / (vec3_length(&g_atat_forward) * vec3_length(&axis2))) * 57.29578f;
            if (!(axis2.y <= 0.0f)) {
                pitch = -pitch;
            }
            turret->pitch = pitch;
        } else {
            if (turret->snd_active == 1) {
                turret->snd_active = 0;
                _sndRemoveEmitter(&turret->snd_handle);
            }
        }
    }
}

void Atat_SwitchAnim(AtatAnimVars *atat) {
    f32 strideSpeed;
    f32 nextPhase;
    f32 rate;
    s32 animObj;

    asys_DisableTrack(atat->animHandle);
    asys_Free(atat->animObj);
    atat->clip = 1;
    strideSpeed = atat->clipLength * atat->stride;
    atat->stride = 0.101220004f / atat->scale;
    atat->clipLength = 1.0f / strideSpeed;
    sndAddEmitter(0, atat, atat->vel, 24.0f, 0.8f, 0, 0x5F, 0x7F, 0x7F);
    atat->fallStep = 0;
    Ai_SaveState(F5_PTR_GET(atat->ai, void), F5_PTR_GET(atat->l3dParam, void));
    atat->clipLength = 1.0f / (atat->clipLength * atat->stride);
    animObj = asys_Create(F5_PTR_GET(F5_PTR_GET(atat->inst, ModelInstChild)->child, void), F5_PTR_GET(atat->animData[atat->clip], void));
    atat->animObj = animObj;
    atat->animHandle = asys_EnableTrack(animObj, 0);
    rate = atat->clipLength;
    asys_SetLength(atat->animObj, rate);
    if (atat->clip == 0) {
        rate = atat->clipLength;
        nextPhase = atat->soundPhase + (10.0f / rate);
        atat->soundPhase = nextPhase;
        if (nextPhase > 1.0f) {
            atat->soundIndex = 0;
            atat->soundPhase = atat->phase;
            atat->nextSound = g_atat_walk_sfx_times[0];
        }
    }
    atat->nextClip = 0;
}

static const char s_ro_sb[] = "sb";
static const char s_ro_sh[] = "sh";

void Atat_StompNearby(AtatStompVars *atat) {
    HardpointFrame mat;
    Iter iter;
    Vec3f diff;
    s8 name[4];
    Msg68 msg;
    u16 id;
    Vec3f *pos;
    f32 r;

    name[0] = 's';
    name[1] = 'f';
    name[2] = atat->foot + '1';
    name[3] = '\0';
    hob_inst_get_hardpoint(F5_PTR(void, atat->model), name, 0, &mat, 0, 0);
    for (id = actor_list_iter_begin(g_ObjListTroopers, &iter); id != 0xFFFF; id = List_Next(&iter)) {
        pos = Obj_GetFrame(id);
        diff.y = pos->y - mat.pos.y;
        if (diff.y < 0.05f) {
            diff.x = pos->x - mat.pos.x;
            diff.z = pos->z - mat.pos.z;
            r = (atat->scale / 0.042175f) * 0.3239f;
            if (diff.x * diff.x + diff.z * diff.z <= r * r) {
                msg.kind = 9;
                actor_send_msg(id, 9, &msg);
            }
        }
    }
    atat->foot = (atat->foot + 1) & 3;
}

void Atat_SpawnEffects_A(BigObj *atat, s32 fxKind) {
    Vec3f p;
    Vec3f v;
    Vec3f center;
    Color4 color = { 0x9C, 0x52, 0x10, 0xFF };
    AtatBodyFrame mat;
    f32 sz;
    s32 i;
    s32 count;

    switch (fxKind) {
    case ATAT_FX_BODY:
        hob_inst_get_hardpoint(F5_PTR(void, atat->model), s_ro_sb, 0, &mat, 0, 0);
        center = mat.pos;
        sz = atat->scale * 23.71073f;
        glow_pulse_spawn_simple(&center, 0xFFFF, sz * 10.0f, sz * 30.0f, 0.5f);
        ion_spark_spawn(&center, atat->radius * 4.0f);
        Shockwave_Spawn(atat);
        sndAddEmitter(NULL, atat, &atat->vel, 24.0f, 0.6f, 0, 0x20, 0x7D, 0x50);
        if (g_ExpansionPakPresent != 0) {
            count = 0x50;
        do_fx:
            shockwave_spawn(0x8002, &center, NULL, NULL, sz * 2.2f, sz * 3.5f, 1.0f, 1.0f);
            shockwave_spawn(0x8003, &center, NULL, NULL, sz * 2.0f, sz * 3.3f, 1.0f, 0.9f);
            shockwave_spawn(1, &center, NULL, &color, sz, sz * 4.9f, 1.5f, 2.0f);
        } else {
            switch (g_CurrentLevelId) {
            case LEVEL_CORELLIA:
            case LEVEL_CONSTRUCTION_YARDS:
            case LEVEL_KESSEL_2:
            case LEVEL_SULLUST:
                count = 15;
                break;
            default:
                count = 0x28;
                goto do_fx;
            }
        }
        for (i = 0; i < count; i++) {
            f32 a;
            f32 b;
            f32 c;
            random_cone_dir(&p, &v, atat->radius * 0.5f, 0xA0, 0, 0);
            p.x += center.x;
            p.y += center.y;
            p.z += center.z;
            vec3_scale_random_range(&v, 1.5f, 3.0f);
            a = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 8.0f)) + 15.0);
            b = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 25.6f)) + 2.0);
            c = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 213.33333f)) + (f64)0.3f);
            Sfx_SpawnDebris(&p, &v, a, b, c);
        }
        shadow_spawn_static_decal(&mat, atat->scale * 38.4f, atat->scale * 64.0f, 0xC);
        hob_inst_get_hardpoint(F5_PTR(void, atat->model), s_ro_sh, 0, &mat, 0, 0);
        shadow_spawn_static_decal(&mat, atat->scale * 30.0f, atat->scale * 35.0f, 0xC);
        break;
    case ATAT_FX_HEAD:
        hob_inst_get_hardpoint(F5_PTR(void, atat->model), s_ro_sh, 0, &mat, 0, 0);
        center = mat.pos;
        sz = atat->scale * 23.71073f;
        sndAddEmitter(NULL, atat, &atat->vel, 24.0f, 0.6f, 0, 0x20, 0x7D, 0x50);
        center.y -= 0.5f;
        ion_spark_spawn(&center, sz * 3.0f);
        shockwave_spawn(2, &center, NULL, NULL, sz * 0.4f, sz * 0.7f, 1.0f, 1.0f);
        dust_cloud_emitter_spawn(&mat, 0xFFFF, 2.0f, sz, 0.8f, 0.6f);
        for (i = 0; i < 12; i++) {
            f32 a;
            f32 b;
            f32 c;
            random_cone_dir(&p, &v, atat->radius * 0.125f, 0xA0, 0, 0);
            p.x += center.x;
            p.y += center.y;
            p.z += center.z;
            vec3_scale_random_range(&v, 1.5f, 3.0f);
            a = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
            b = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 42.666668f)) + 1.0);
            c = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + (f64)0.3f);
            Sfx_SpawnDebris(&p, &v, a, b, c);
        }
        Shockwave_Spawn(atat);
        shadow_spawn_static_decal(&mat, atat->scale * 30.0f, atat->scale * 35.0f, 0xC);
        F5_PTR_GET(atat->cfg, ObjCfg)->flags |= 0x40000000;
        break;
    }
}

void Atpt_SpawnEffects(Vec3f *pos) {
    FxDesc fx;
    f32 s = 1.5f;
    f32 s2 = 2.25f;

    fx.radius = 5.0f;
    fx.pos = *pos;
    fx.velX = 0.0f;
    fx.velY = -2.0f;
    fx.velZ = 0.0f;
    fx.speedVar = 0.0f;
    fx.dirX = 0.0f;
    fx.dirY = 0.0f;
    fx.dirZ = 1.0f;
    fx.sideX = 1.0f;
    fx.sideY = 0.0f;
    fx.sideZ = 0.0f;
    fx.spawnRadius = 0.1f;
    fx.spreadDir = 0;
    fx.spreadSide = 0;
    fx.rate = 16.0f;
    fx.rateVar = 0.0f;
    fx.rateDecay = 0.0f;
    fx.life = s;
    fx.lifeVar = 0.0f;
    fx.drag = 0.8f;
    fx.gravityScale = 1.0f;
    fx.bounceScale = 0.0f;
    F5_PTR_SET(fx.frames, void, F5_PTR_GET(g_ParticleSprites, u8) + 0x1C);
    fx.numFrames = 1;
    F5_PTR_SET(fx.colors, void, (World_GetSurfaceType(pos->x, pos->z, g_HeightCache) == 0) ? g_dust_ramp_primary : g_dust_ramp_secondary);
    fx.numColors = 0x10;
    fx.sizeStart = (u32)(s * 256.0f);
    fx.sizeEnd = (u32)(s2 * 256.0f);
    fx.maxParticles = 8;
    fx.meshFlags = 0x09000000U;
    fx.flags = 1;
    particle_emitter_create(&fx);
}

void Atat_SpawnEffects_B(AtatFallFxVars *atat) {
    f32 origin[3];
    f32 edgeX[3];
    f32 edgeZ[3];
    f32 fxPos[3];
    f32 bodyPos[3];
    f32 unused[8];
    f32 posX;
    f32 posX2;
    f32 posZ;
    f32 posZ2;
    f32 stepF;
    s32 i;
    hob_inst_get_hardpoint(F5_PTR(void, atat->inst), s_ro_sb, 0, bodyPos, 0, 0);
    spark_arc_spawn_between(F5_PTR_GET(atat->ai, AiRecId)->myId, origin, edgeX, edgeZ, 0.7f);
    i = 0;
    origin[0] = (bodyPos[0] - (edgeX[0] * 0.5f)) - (edgeZ[0] * 0.5f);
    origin[1] = (bodyPos[1] - (edgeX[1] * 0.5f)) - (edgeZ[1] * 0.5f);
    origin[2] = (bodyPos[2] - (edgeX[2] * 0.5f)) - (edgeZ[2] * 0.5f);
    do {
        stepF = (f32) i;
        posX = origin[0] + (edgeZ[0] * 0.5f * stepF);
        posZ = origin[2] + (edgeZ[2] * 0.5f * stepF);
        fxPos[0] = posX;
        fxPos[2] = posZ;
        fxPos[1] = World_GetHeight(posX, posZ, g_HeightCache, 0);
        Atpt_SpawnEffects((Vec3f *)fxPos);
        posX2 = origin[0] + edgeX[0] + (edgeZ[0] * 0.5f * stepF);
        i += 1;
        posZ2 = origin[2] + edgeX[2] + (edgeZ[2] * 0.5f * stepF);
        fxPos[0] = posX2;
        fxPos[2] = posZ2;
        fxPos[1] = World_GetHeight(posX2, posZ2, g_HeightCache, 0);
        Atpt_SpawnEffects((Vec3f *)fxPos);
    } while (i < 3);
}

s32 Atat_Handler(Obj *obj, u16 msg, void *data) {
    Atat *atat;
    union {
        struct {
            Vec3f off;
            u32 pad0C;
            SfxDetachParams detach;
        } c1;
        struct {
            ActorNote note;
            u8 pad20[0x20];
            ObjBody saved;
        } c3;
        struct {
            AtatMtx34 rot;
            AtatMtx34 node;
            Vec3f target;
            u32 pad6C;
            Vec3f from;
            u32 pad7C;
            Vec3f delta;
            u32 pad8C;
            ObjBody at;
        } c4;
        struct {
            u8 pad00[0x90];
            SfxDetachParams detach;
        } c5;
    } stk;

    atat = (Atat *)F5_PTR_GET(obj->data, void);
    switch (msg) {
    case MSG_CREATE:
    case MSG_CREATE_ALT: {
        AtatActor *a;
        void *savedData;
        const u8 *pathName;
        s32 health;
        f32 inv;

        a = (AtatActor *)data;
        savedData = data;
        obj->flags |= 0x100;
        if (!(obj->flags & 0x20)) {
            F5_PTR_SET(atat->l3dParam, AtatActor, a);
            atat->body.pos.x = a->pos.x;
            atat->body.pos.y = a->pos.y;
            atat->body.pos.z = a->pos.z;
            pathName = F5_PTR(const u8, (u32)a->pathOffset + F5_PTR_ADDR(a));
        } else {
            a = (AtatActor *)F5_PTR_GET(((SpawnMsg *)data)->actor, void);
            F5_PTR_SET(atat->l3dParam, AtatActor, a);
            if (F5_PTR_GET(((SpawnMsg *)data)->type, SpawnType)->kind == 3) {
                atat->body.pos = *F5_PTR_GET(((SpawnMsg *)data)->pos, Vec3f);
                pathName = (const u8 *)F5_PTR_GET(((SpawnMsg *)data)->pathName, char);
            } else {
                pathName = (const u8 *)"-";
                atat->body.pos.x = 0.0f;
                atat->body.pos.y = 0.0f;
                atat->body.pos.z = 0.0f;
            }
        }
        health = ((AtatActor *)((g_Difficulty * 4) + (u8 *)F5_PTR_GET(atat->l3dParam, AtatActor)))->health[0];
        F5_PTR_SET(atat->inst, ModelInst, hob_inst_create("atat"));
        F5_PTR_SET(F5_PTR_GET(atat->inst, ModelInst)->lodDist, f32, &g_atat_lod_dist);
        pose_set_euler(&atat->body, a->euler.x, a->euler.y, a->euler.z);
        atat->body.vel.x = atat->body.vel.y = atat->body.vel.z = 0.0f;
        inv = 1.0f / F5_PTR_GET(F5_PTR_GET(atat->inst, ModelInst)->def, ModelDef)->radius;
        atat->scale = inv * a->scale.x;
        hal_MtxSetScale(&F5_PTR_GET(atat->inst, ModelInst)->local, inv * a->scale.x, inv * a->scale.y, inv * a->scale.z);
        sincos_rotate_buffer_scaled(&F5_PTR_GET(atat->inst, ModelInst)->local, a->euler.x);
        rot_matrix_angle_neg_call(&F5_PTR_GET(atat->inst, ModelInst)->local, a->euler.y);
        rot_matrix_angle_fill(&F5_PTR_GET(atat->inst, ModelInst)->local, a->euler.z);
        vec3_add_inplace(&F5_PTR_GET(atat->inst, ModelInst)->local, atat->body.pos.x, atat->body.pos.y, atat->body.pos.z);
        F5_PTR_SET(obj->frame, void, &atat->body);
        F5_PTR_SET(obj->model, void, F5_PTR_GET(atat->inst, ModelInst));
        if (health > 0) {
            atat->objNode = actor_list_add(g_ObjListIds[14], obj);
            F5_PTR_SET(atat->tnodeNeck, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(atat->inst, ModelInst), "joint_4", &atat->neckInfo));
            F5_PTR_SET(atat->tnodeHead, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(atat->inst, ModelInst), "head", &atat->headInfo));
            atat->sideNode = actor_list_add(g_ObjListIds[a->side == 1 ? 7 : 9], obj);
            if (a->inRadar != 0) {
                atat->radarNode = actor_list_add(g_ObjListIds[a->side == 1 ? 13 : 12], obj);
            } else {
                atat->radarNode = 0xFFFF;
            }
            if (!(F5_PTR_GET(atat->l3dParam, AtatActor)->saved & 0x40000000)) {
                stk.c1.off.z = 0.0f;
                stk.c1.off.x = 0.0f;
                stk.c1.off.y = atat->scale * -20.0f;
                atat->bodyTarget = Attach_CreateAtLocator(obj->id, s_ro_sb, &stk.c1.off);
                stk.c1.off.y = atat->scale * -5.0f;
                atat->headTarget = Attach_CreateAtLocator(obj->id, s_ro_sh, &stk.c1.off);
            } else {
                atat->bodyTarget = 0xFFFF;
                atat->headTarget = 0xFFFF;
            }
            if (!(F5_PTR_GET(atat->l3dParam, AtatActor)->saved & 0xC0000000)) {
                atat->targetNode = actor_list_add(g_ObjListIds[a->side == 1 ? 23 : 22], obj);
            } else {
                atat->targetNode = 0xFFFF;
            }
        } else {
            atat->objNode = actor_list_add(g_ObjListIds[14], obj);
            actor_list_add(g_ObjListIds[10], obj);
            F5_PTR_SET(atat->tnodeNeck, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(atat->inst, ModelInst), "joint_4", &atat->neckInfo));
            F5_PTR_SET(atat->tnodeHead, ModelNode, hob_inst_find_node_by_name(F5_PTR_GET(atat->inst, ModelInst), "head", &atat->headInfo));
            atat->bodyTarget = 0xFFFF;
            atat->headTarget = 0xFFFF;
        }
        atat->radius = F5_PTR_GET(F5_PTR_GET(atat->inst, ModelInst)->def, ModelDef)->sphereScale * atat->scale;
        atat->yaw = 0.0f;
        atat->pitch = 0.0f;
        atat->killed = 0;
        atat->scriptKill = 0;
        atat->destroyed = 0;
        atat->foot = 0;
        atat->farTicks = 0;
        atat->turnSoundOn = 0;
        F5_PTR_SET(atat->shadow, Shadow, shadow_mesh_alloc(atat->scale * 12.0f, atat->scale * 32.0f, 0xB));
        F5_PTR_GET(atat->shadow, Shadow)->fadeHeight = 7.0f;
        F5_PTR_GET(atat->shadow, Shadow)->offsFwd = atat->scale * 0.0f;
        F5_PTR_GET(atat->shadow, Shadow)->heightShift = 0.0f;
        F5_PTR_GET(atat->shadow, Shadow)->maxAlpha = 0.6f;
        actor_ai_create(&atat->ai, 0, obj, Atat_OnAiReset, msg != 1 ? savedData : NULL);
        atat->lodTimer = 0.0f;
        if (health > 0) {
            atat->turnFlags = 0;
            if (F5_PTR_GET(atat->l3dParam, AtatActor)->saved >= 0 && pathName[0] != '-') {
                void *spline = Actor_Find((const char *)pathName);
                AtatActor *act = F5_PTR_GET(atat->l3dParam, AtatActor);
                ai_path_attach_ex(F5_PTR_GET(atat->ai, void), spline, act->splineSpeed, act->pathStart, act->liftDist, F5_PTR_GET(atat->l3dParam, AtatActor)->liftRoll, 0.0f);
                ai_path_update_flags(F5_PTR_GET(atat->ai, void), 0x24, 0);
            }
        }
        atat->nextClip = 0;
        F5_PTR_SET(atat->animData[0], void, AnimSystem_Load("imp_stuff/atat_walk"));
        F5_PTR_SET(atat->animData[1], void, AnimSystem_Load("imp_stuff/atat_die"));
        if (health > 0 && F5_PTR_GET(atat->l3dParam, AtatActor)->saved >= 0) {
            atat->clip = 0;
            atat->soundPhase = 0.0f;
            atat->stride = 0.0379575f / atat->scale;
            atat->nextSound = g_atat_walk_sfx_times[0];
            atat->soundIndex = 0;
            atat->phase = fabsf(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f);
            atat->walkerNode = actor_list_add(g_ObjListTowable[0], obj);
        } else {
            atat->clip = 1;
            atat->stride = 0.101220004f / atat->scale;
            atat->soundPhase = 2.0f;
            atat->nextSound = g_atat_walk_sfx_times[0];
            atat->soundIndex = 0;
            atat->phase = 1.0f;
            F5_PTR_GET(atat->inst, ModelInst)->flags |= 0x40;
            atat->killed = 1;
            atat->walkerNode = 0xFFFF;
            ai_clear_target(F5_PTR_GET(atat->ai, void));
            actor_entry_mark_dead(obj);
        }
        atat->animObj = asys_Create(F5_PTR_GET(F5_PTR_GET(atat->inst, ModelInst)->child, void), F5_PTR_GET(atat->animData[atat->clip], void));
        atat->animHandle = asys_EnableTrack(atat->animObj, 0);
        atat->clipLength = 1.0f / (F5_PTR_GET(atat->l3dParam, AtatActor)->splineSpeed * atat->stride);
        if (atat->state != 4 && !(F5_PTR_GET(atat->l3dParam, AtatActor)->saved & 0x40000000)) {
            asys_SetLength(atat->animObj, atat->clipLength);
            asys_SetTime(atat->animObj, atat->phase);
        } else {
            asys_SetLength(atat->animObj, 1.0f);
            asys_SetTime(atat->animObj, 1.0f);
            SfxObj_InitDetachParams(&stk.c1.detach);
            stk.c1.detach.life = 0;
            SfxObj_Detach(&stk.c1.detach, obj, "joint_4");
        }
        return 1;
    }
    case MSG_DESTROY:
        if (F5_PTR_GET(atat->animData[0], void) != NULL) {
            F5_PTR_SET(atat->animData[0], void, NULL);
            asys_DisableTrack(atat->animHandle);
            asys_Free(atat->animObj);
        }
        if (atat->turnSoundOn == 1) {
            atat->turnSoundOn = 0;
            _sndRemoveEmitter(atat->turnSound);
        }
        heap_free(F5_PTR_GET(atat->shadow, Shadow));
        if (atat->bodyTarget != 0xFFFF) {
            actor_destroy(atat->bodyTarget);
            atat->bodyTarget = 0xFFFF;
        }
        if (atat->headTarget != 0xFFFF) {
            actor_destroy(atat->headTarget);
            atat->headTarget = 0xFFFF;
        }
        Ai_OnDestroyed(F5_PTR_GET(atat->ai, void), atat->destroyed, F5_PTR_GET(atat->l3dParam, AtatActor), 0, &F5_PTR_GET(atat->l3dParam, AtatActor)->health[1]);
        actor_ai_destroy(&atat->ai);
        hob_inst_destroy(F5_PTR_GET(atat->inst, ModelInst));
        return 1;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        switch (atat->state) {
        case ATAT_NEW:
            atat->state = 1;
            /* fallthrough */
        case ATAT_WALKING: {
            s32 followOk;
            if (atat->clip == 0) {
                L3d_CheckZone(atat, dt, F5_PTR_GET(atat->l3dParam, AtatActor)->zones);
                AiMove_Update(F5_PTR_GET(atat->ai, void), dt);
                atat->phase += dt / atat->clipLength;
                if (atat->scriptKill == 1) {
                    atat->phase = 1.0f;
                }
                if (atat->phase >= 1.0f) {
                    atat->phase -= 1.0f;
                    if (atat->killed == 1) {
                        if (atat->scriptKill != 0) {
                            stk.c3.note.kind = 0xE;
                            stk.c3.note.u.kill.id = obj->id;
                            F5_PTR_SET(stk.c3.note.u.kill.arg, void, F5_PTR_GET(atat->killArg, void));
                            actor_send_msg(atat->killReceiver, 9, &stk.c3.note);
                        }
                        atat->nextClip = 1;
                        atat->state = 2;
                        F5_PTR_GET(atat->inst, ModelInst)->flags |= 0x40;
                    }
                    if (atat->nextClip != 0) {
                        Atat_SwitchAnim(atat);
                    }
                }
                if (atat->clip == 0) {
                    const f32 *times = g_atat_walk_sfx_times;
                    const u8 *kinds = g_atat_walk_sfx_kinds;
                    atat->soundPhase += dt / atat->clipLength;
                    if (atat->soundPhase > 1.0f) {
                        atat->soundIndex = 0;
                        atat->soundPhase = atat->phase;
                        atat->nextSound = g_atat_walk_sfx_times[0];
                    } else if (atat->nextSound <= atat->soundPhase) {
                        if (kinds[atat->soundIndex++] == 0) {
                            sndAddEmitter(0, atat, &atat->body.vel, 24.0f, 0.5f, 0, 7, 0x7F, 0x5A);
                        } else {
                            sndAddEmitter(0, atat, &atat->body.vel, 15.0f, 0.6f, 0, 8, 0x78, 0x28);
                        }
                        atat->nextSound = times[atat->soundIndex];
                    }
                }
            }
            followOk = 0;
            asys_SetTime(atat->animObj, atat->phase * atat->clipLength);
            ai_acquire_target(F5_PTR_GET(atat->ai, void), F5_PTR_GET(atat->l3dParam, AtatActor)->targetMode1, F5_PTR_GET(atat->l3dParam, AtatActor)->targetMode2, dt);
            Atat_UpdateMove(atat, dt);
            if (ai_has_valid_target(F5_PTR_GET(atat->ai, void)) == 1) {
                stk.c3.saved = atat->body;
                hob_inst_get_hardpoint(F5_PTR_GET(atat->inst, ModelInst), "a", 0, &atat->body, 0, 0);
                if (ai_is_target_in_alt_cone(F5_PTR_GET(atat->ai, void)) == 1) {
                    followOk = 1;
                }
                atat->body = stk.c3.saved;
            }
            if (followOk == 1) {
                ai_update_weapon(F5_PTR_GET(atat->ai, void), dt, 0.0f, 0);
            }
            Atat_StompNearby(atat);
            break;
        }
        case ATAT_FALLING:
            atat->phase += dt / atat->clipLength;
            switch (atat->fallStep) {
            case ATAT_FALL_KNEE_DROP_1:
                if (atat->phase > 0.42f) {
                    atat->fallStep++;
                    sndAddEmitter(0, atat, &atat->body.vel, 24.0f, 0.8f, 0, 0x60, 0x7F, 0x7F);
                }
                break;
            case ATAT_FALL_KNEE_DROP_2:
                if (atat->phase > 0.68f) {
                    atat->fallStep++;
                    sndAddEmitter(0, atat, &atat->body.vel, 24.0f, 0.8f, 0, 0x60, 0x7F, 0x7F);
                }
                break;
            case ATAT_FALL_BODY_IMPACT:
                if (atat->phase > 0.75f) {
                    atat->fallStep++;
                    Atat_SpawnEffects_B(atat);
                }
                /* fallthrough */
            case ATAT_FALL_HEAD_SETTLE:
                if (atat->phase > 0.92f) {
                    atat->fallStep++;
                    sndAddEmitter(0, atat, &atat->body.vel, 24.0f, 0.6f, 0, 0x76, 0x7D, 0x7D);
                }
                break;
            }
            if (atat->phase > 1.0f) {
                s32 health;
                f32 fraction;
                if (atat->scriptKill != 0) {
                    g_LoopEvents |= 0x80;
                }
                atat->phase = 1.0f;
                atat->state = 3;
                health = ai_get_hp(F5_PTR_GET(atat->ai, void));
                fraction = F5_PTR_GET(atat->l3dParam, AtatActor)->downHealth;
                if (fraction > 0.0f && fraction < 1.0f) {
                    ai_sub_hp(F5_PTR_GET(atat->ai, void), (s32)((f32)health * fraction));
                } else if (F5_PTR_GET(atat->l3dParam, AtatActor)->downHealth == 0.0f) {
                    ai_sub_hp(F5_PTR_GET(atat->ai, void), health + 10);
                    Atat_SpawnEffects_A(atat, 0);
                    atat->state = 5;
                    g_LoopEvents &= ~0x80;
                    atat->blowTimer = 1.0f;
                    atat->destroyed = 1;
                    return 1;
                } else if (health > (s32)F5_PTR_GET(atat->l3dParam, AtatActor)->downHealth) {
                    ai_sub_hp(F5_PTR_GET(atat->ai, void), health - (s32)F5_PTR_GET(atat->l3dParam, AtatActor)->downHealth);
                }
                Actor_ApplyFlags(F5_PTR_GET(atat->l3dParam, AtatActor)->evArg2, F5_PTR_GET(atat->l3dParam, AtatActor)->evArg3, F5_PTR_GET(atat->l3dParam, AtatActor)->health[1], F5_PTR_GET(atat->l3dParam, AtatActor)->health[2], F5_PTR_GET(atat->l3dParam, AtatActor)->evArg4, F5_PTR_GET(atat->l3dParam, AtatActor)->evArg5);
                Ai_CountMode1(obj);
                actor_list_remove(atat->targetNode, obj);
            }
            asys_SetTime(atat->animObj, atat->phase * atat->clipLength);
            ai_acquire_target(F5_PTR_GET(atat->ai, void), 6, 6, dt);
            Atat_UpdateMove(atat, dt);
            break;
        case ATAT_DOWN:
            asys_SetLength(atat->animObj, 1.0f);
            asys_SetTime(atat->animObj, 1.0f);
            if (ai_get_hp(F5_PTR_GET(atat->ai, void)) <= 0) {
                Atat_SpawnEffects_A(atat, 0);
                actor_destroy(obj->id);
                return 1;
            }
            break;
        case ATAT_BLOWN_UP:
            atat->blowTimer -= dt;
            if (atat->blowTimer <= 0.0f) {
                g_LoopEvents |= 0x80;
                atat->destroyed = 1;
                actor_destroy(obj->id);
            }
            return 1;
        case ATAT_HEADLESS:
        default:
            break;
        }
        if (atat->lodTimer != 0.0f) {
            atat->lodTimer -= dt;
            if (atat->lodTimer <= 0.0f) {
                atat->lodTimer = 0.0f;
                F5_PTR_SET(F5_PTR_GET(atat->inst, ModelInst)->lodDist, f32, &g_atat_lod_dist);
            }
        }
        if (F5_PTR_GET(atat->l3dParam, AtatActor)->removeFar == 0 || level_obj_in_despawn_range(atat) != 0) {
            atat->farTicks = 0;
        } else {
            atat->farTicks++;
            if (atat->farTicks > 20) {
                actor_destroy(obj->id);
                return 1;
            }
        }
        actor_ai_despawn_if_flagged(F5_PTR_GET(atat->ai, void));
        return 1;
    }
    case MSG_DRAW: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        if (atat->state == 5) {
            return 1;
        }
        if (Model_IsVisible(F5_PTR_GET(args->view, void), F5_PTR_GET(atat->inst, ModelInst), &atat->body, atat->radius) != 0) {
            if (atat->state != 4) {
                AtatMtx34 *m;
                ModelNodeInfo *info;

                stk.c4.target.x = atat->body.pos.x;
                stk.c4.target.y = atat->body.pos.y - atat->scale * 80.0f;
                stk.c4.target.z = atat->body.pos.z;
                m = &F5_PTR_GET(g_ViewCamera, ActiveCam)->view;
                stk.c4.from.x = m->m[2][1];
                stk.c4.from.y = m->m[2][2];
                stk.c4.from.z = m->m[2][3];
                stk.c4.delta.x = stk.c4.target.x - stk.c4.from.x;
                stk.c4.delta.y = stk.c4.target.y - stk.c4.from.y;
                stk.c4.delta.z = stk.c4.target.z - stk.c4.from.z;
                if (World_LineOfSight(&stk.c4.from, &stk.c4.delta, g_HeightCache, 0) == 0) {
                    asys_Apply(atat->animObj);
                }
                m = &F5_PTR_GET(atat->tnodeNeck, ModelNode)->local;
                info = F5_PTR_GET(atat->neckInfo, ModelNodeInfo);
                vec3_add_inplace(m, -info->pivot.x, -info->pivot.y, -info->pivot.z);
                sincos_rotate_buffer_scaled(m, atat->pitch * 0.5f);
                vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
                rot_matrix_angle_fill_b(&stk.c4.rot, atat->yaw * 0.25f);
                c_memcpy(&stk.c4.node, m, 0x30);
                hal_MtxMul(&stk.c4.node, &stk.c4.rot, m);

                m = &F5_PTR_GET(atat->tnodeHead, ModelNode)->local;
                info = F5_PTR_GET(atat->headInfo, ModelNodeInfo);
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
                sincos_rotate_buffer_scaled(m, atat->pitch * 0.5f);
                rot_matrix_angle_neg_call(m, atat->yaw);
                if ((info->flags & 9) == 9) {
                    vec3_add_inplace(m, info->trans.x + info->pivot.x, info->trans.y + info->pivot.y, info->trans.z + info->pivot.z);
                } else if ((info->flags & 9) == 8) {
                    vec3_add_inplace(m, info->trans.x, info->trans.y, info->trans.z);
                } else if (info->flags & 1) {
                    vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
                }
            }
            pose_to_mtx34_scaled(&F5_PTR_GET(atat->inst, ModelInst)->local, &atat->body, atat->scale);
            Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(atat->inst, ModelInst), &atat->body, atat->radius);
        } else {
            hob_inst_release_slot(F5_PTR_GET(atat->inst, ModelInst));
            pose_to_mtx34_scaled(&F5_PTR_GET(atat->inst, ModelInst)->local, &atat->body, atat->scale);
        }
        if (atat->turnSoundOn != 0) {
            sndUpdateEmitter(atat->turnSound, atat, &atat->body.vel, 0x64);
        }
        if (F5_PTR_GET(atat->shadow, Shadow) != NULL) {
            hob_inst_get_hardpoint(F5_PTR_GET(atat->inst, ModelInst), s_ro_sb, 0, &stk.c4.at, 0, 0);
            shadow_mesh_submit(F5_PTR_GET(args->shadowList, void), F5_PTR_GET(args->view, void), &stk.c4.at, F5_PTR_GET(atat->shadow, Shadow));
            return 1;
        }
        break;
    }
    case MSG_HIT: {
        ObjHitMsg *hit = (ObjHitMsg *)data;
        weapon_hit_fx_spawn(data);
        sndAddEmitter(0, atat, &atat->body.vel, 20.0f, 0.5f, 0, 0x29, 0x78, 0x50);
        if (ai_get_hp(F5_PTR_GET(atat->ai, void)) > 0) {
            u8 headHit = 0;
            f32 factor;
            s32 early;

            if (F5_PTR_GET(hit->pos, WorldHit) != NULL && F5_PTR_GET(F5_PTR_GET(hit->pos, WorldHit)->part, const char) != NULL) {
                if (string_compare_strlen_bound(F5_PTR_GET(F5_PTR_GET(hit->pos, WorldHit)->part, const char), "body") == 0) {
                    factor = atat->state < 2 ? 0.1f : 0.2f;
                } else if (string_compare_strlen_bound(F5_PTR_GET(F5_PTR_GET(hit->pos, WorldHit)->part, const char), "head") == 0) {
                    factor = 0.6f;
                    headHit = 1;
                } else if (string_compare_strlen_bound(F5_PTR_GET(F5_PTR_GET(hit->pos, WorldHit)->part, const char), "neck") == 0) {
                    factor = 1.0f;
                    headHit = 1;
                } else {
                    factor = atat->state < 2 ? 0.1f : 0.2f;
                }
            } else {
                factor = atat->state < 2 ? 0.1f : 0.2f;
            }
            early = 0;
            switch (atat->state) {
            case ATAT_NEW:
            case ATAT_WALKING:
                early = 1;
                /* fallthrough */
            case ATAT_FALLING:
            case ATAT_DOWN:
                hit->damage = (u16)((f32)hit->damage * factor);
                break;
            }
            if (ai_sub_hp(F5_PTR_GET(atat->ai, void), hit->damage) <= 0) {
                if (early == 1 || !headHit) {
                    if (atat->killed == 0) {
                        Actor_ApplyFlags(F5_PTR_GET(atat->l3dParam, AtatActor)->evArg2, F5_PTR_GET(atat->l3dParam, AtatActor)->evArg3, F5_PTR_GET(atat->l3dParam, AtatActor)->health[1], F5_PTR_GET(atat->l3dParam, AtatActor)->health[2], F5_PTR_GET(atat->l3dParam, AtatActor)->evArg4, F5_PTR_GET(atat->l3dParam, AtatActor)->evArg5);
                    }
                    Atat_SpawnEffects_A(atat, 0);
                    atat->destroyed = 1;
                    actor_destroy(obj->id);
                } else {
                    if (atat->turnSoundOn == 1) {
                        atat->turnSoundOn = 0;
                        _sndRemoveEmitter(atat->turnSound);
                    }
                    Atat_SpawnEffects_A(atat, 1);
                    SfxObj_InitDetachParams(&stk.c5.detach);
                    stk.c5.detach.life = 0;
                    SfxObj_Detach(&stk.c5.detach, obj, "joint_4");
                    atat->state = 4;
                    F5_PTR_GET(atat->inst, ModelInst)->flags &= ~0x40;
                    if (atat->headTarget != 0xFFFF) {
                        actor_destroy(atat->headTarget);
                        atat->headTarget = 0xFFFF;
                    }
                    ai_sub_hp(F5_PTR_GET(atat->ai, void), ai_sub_hp(F5_PTR_GET(atat->ai, void), 0) - 500);
                }
                ai_clear_target(F5_PTR_GET(atat->ai, void));
                actor_entry_mark_dead(obj);
            }
        }
        if (hit->sourceId != 0xFFFF) {
            actor_destroy(hit->sourceId);
        }
        return 1;
    }
    case MSG_NOTE: {
        ActorNote *note = (ActorNote *)data;
        switch (note->kind) {
        case NOTE_HALT:
            atat->savedSpeed = ai_path_get_speed(F5_PTR_GET(atat->ai, void));
            ai_path_set_speed(F5_PTR_GET(atat->ai, void), 0.0f, 0.0f, 0.0f, 0);
            F5_PTR_SET(F5_PTR_GET(atat->inst, ModelInst)->lodDist, f32, &g_atat_lod_dist_single);
            atat->lodTimer = 0.0f;
            break;
        case NOTE_GO_ON:
            ai_path_set_speed(F5_PTR_GET(atat->ai, void), atat->savedSpeed, 0.0f, 0.0f, 0);
            atat->lodTimer = 3.0f;
            break;
        case NOTE_KILL:
            atat->killed = 1;
            F5_PTR_GET(atat->l3dParam, AtatActor)->saved |= 0x80000000;
            F5_PTR_SET(atat->killArg, void, F5_PTR_GET(note->u.kill.arg, void));
            atat->killReceiver = note->u.kill.id;
            atat->scriptKill = 1;
            atat->lodTimer = 3.0f;
            if (atat->walkerNode != 0xFFFF) {
                actor_list_remove(atat->walkerNode, obj);
                atat->walkerNode = 0xFFFF;
            }
            ai_clear_target(F5_PTR_GET(atat->ai, void));
            actor_entry_mark_dead(obj);
            return 1;
        case NOTE_SIDE:
            if (ai_get_hp(F5_PTR_GET(atat->ai, void)) > 0) {
                actor_list_remove(atat->targetNode, obj);
                atat->targetNode = actor_list_add(g_ObjListIds[note->u.side == 1 ? 23 : 22], obj);
                actor_list_remove(atat->sideNode, obj);
                atat->sideNode = actor_list_add(g_ObjListIds[note->u.side == 1 ? 7 : 9], obj);
                if (atat->radarNode != 0xFFFF) {
                    actor_list_remove(atat->radarNode, obj);
                    if (F5_PTR_GET(atat->l3dParam, AtatActor)->inRadar != 0) {
                        atat->radarNode = actor_list_add(g_ObjListIds[note->u.side == 1 ? 13 : 12], obj);
                    }
                }
                Ai_SetMode(F5_PTR_GET(atat->ai, void), note->u.side);
            }
            return 1;
        default:
            return 1;
        }
        break;
    }
    case MSG_FORWARD_HIT:
        Ai_ForwardHit(obj, data);
        break;
    }
    return 1;
}
