/* Merged Pure-C TU: ovl0/craft/cockpit (28 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"

typedef enum SurfaceType {
    SURFACE_GROUND = 0,
    SURFACE_WATER  = 1
} SurfaceType;

typedef enum CraftCollisionResult {
    CRAFT_COLL_GLANCE = 1,
    CRAFT_COLL_CRASH  = 2
} CraftCollisionResult;

typedef struct {
    u16 duration;
    u16 stepCount;
    F5_PTR_CELL(u16) onPulse;
    F5_PTR_CELL(u16) offPulse;
} RumbleParams;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
} Quat;
typedef struct {
    f32 m[12];
} Matrix3x4;
typedef struct {
    f32 m[16];
} Matrix4x4;
typedef struct {
    u8 pad0[0x28];
    Matrix3x4 local;
} CraftModel;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjBody;
typedef struct {
    f32 row0[3];
    f32 row1[3];
    f32 row2[3];
    Vec3f pos;
    Vec3f euler;
    u8 pad3C[0x1D0 - 0x3C];
    u16 prevStatusFlags;
    u8 pad1D2[0x2A0 - 0x1D2];
} OrientSlot;
typedef struct {
    u8 pad0[0xB8];
    s32 player;
    u8 padBC[0x104];
    s32 ffHandle;
    s32 ffPrio;
} CraftRumbleInit;
typedef struct {
    u8 pad0[4];
    Vec3f pos;
    Vec3f fwd;
    u8 pad1C[0x9C];
    s32 player;
    u8 padBC[0x1C];
    f32 yawRate;
    u8 padDC[0xA4];
    u16 statusFlags;
} CraftSteerState;
typedef struct {
    u32 pad0;
    Vec3f pos;
    u8 pad10[0xB8 - 0x10];
    s32 player;
    u8 padBC[0x198 - 0xBC];
    Vec3f impulse;
    u8 pad1A4[0x1C0 - 0x1A4];
    s32 rumble_handle;
    s32 rumble_prio;
} CraftKnockbackSlot;
typedef struct {
    u8 data[0xC];
} RumbleRec;
typedef struct {
    u8 pad0[4];
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad10[0x18];
    f32 vel_x;
    u8 pad2C[0xB8 - 0x2C];
    s32 craft_idx;
    u8 padBC[0x208 - 0xBC];
    u8 scrapeEmitter[0x44];
    u8 scrapeActive;
} CraftScrapeState;
typedef struct {
    u8 pad0[0xC];
    Vec3f normal;
    u8 pad18[0x10];
} WorldHit;
typedef struct {
    u8 pad0[0x184];
    u16 statusFlags;
    u8 pad186[0x16];
    Vec3f knockback;
    u8 pad1A8[0xAC];
    Matrix3x4 orient;
    Vec3f angles;
    u8 pad290[0x10];
} PlayerCraft;
typedef struct {
    u8 pad0[0x184];
    u16 flags;
    u8 pad186[0xF2];
    Vec3f orient_t;
    u8 pad284[0x1C];
} PlayerCraftOrient;
typedef struct {
    u16 flags;
    u16 camType;
    u16 mode;
    u8 pad6[0x10 - 6];
    Vec3f pos;
    u8 pad1C[0xC0 - 0x1C];
    F5_PTR_CELL(void) targetCam;
    u8 padC4[0xD8 - 0xC4];
    f32 rollOffset;
    u8 padDC[0x3E0 - 0xDC];
} CamState;
typedef struct {
    u32 id;
    F5_PTR_CELL(CamState) cam;
    u8 pad8[0x144 - 8];
} Viewport;
typedef struct {
    u8 pad0[4];
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    u8 pad28[0x8C];
    u16 craftType;
    u16 objId;
    s32 player;
    u8 padBC[0x20];
    f32 pitchRate;
    u8 padE0[8];
    f32 speed;
    u8 padEC[0x14];
    f32 altitude;
    u8 pad104[4];
    f32 hoverHeight;
    u8 pad10C[0x98];
    Vec3f groundNormal[2];
    u8 groundNormalValid;
    u8 pad1BD[0x4B];
    u8 emitter[0x44];
    u8 scrapeActive;
} CraftAltVars;
typedef struct {
    u16 type;
    u8 pad2[0x0E];
    Vec3f pos;
    u8 pad1C[0x60 - 0x1C];
    s32 flagIdx;
    s32 counterIdx;
    s32 counterMin;
} CheckpointNode;
typedef struct {
    u32 count;
    F5_PTR_CELL(F5Ptr32) items;
} NodeList;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    Vec3f rot;
    u8 pad28[0x84 - 0x28];
    f32 min_y;
    f32 max_y;
    f32 margin;
} SpawnNode;
typedef struct {
    u8 pad0[4];
    Vec3f pos;
    u8 pad10[0xB6 - 0x10];
    u16 obj_id;
    s32 player;
    u8 padBC[0xCC - 0xBC];
    f32 eulerX;
} CraftStartObj;
typedef struct {
    u8 pad0[0x20];
    f32 min_x;
    f32 max_x;
    f32 pad28;
    f32 min_z;
    f32 max_z;
} WorldBounds;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x28 - 0xC];
} GroundInfo;
typedef struct {
    s32 model;
    Vec3f pos;
    u8 pad10[0x2C - 0x10];
    s32 vel_y;
    u8 pad30[0xB6 - 0x30];
    u16 obj_id;
    s32 player;
    u8 padBC[4];
    s32 healthZero;
    u8 padC4[0x140 - 0xC4];
    s32 roll_rate;
    u8 pad144[0x180 - 0x144];
    u16 status_flags;
    u16 pad182;
    f32 timer;
    u8 pad188[0x1C0 - 0x188];
    s32 pad_rec;
    s32 pad_rec_prio;
    u8 pad1C8[4];
    u16 attached_list;
    u8 pad1CE[0x208 - 0x1CE];
    s32 snd_handle;
    u8 pad20C[0x24C - 0x20C];
    u8 snd_active;
    u8 pad24D[0x29C - 0x24D];
} CraftExplodeSlot;
typedef struct {
    u32 pad0;
    CraftExplodeSlot craft;
} PlayerExplodeEntry;
typedef struct {
    s32 model;
    Vec3f pos;
    u8 pad10[0xB6 - 0x10];
    u16 obj_id;
    s32 player;
    u8 padBC[4];
    s32 healthZero;
    u8 padC4[0x140 - 0xC4];
    f32 spinRollRate;
    u8 pad144[0x180 - 0x144];
    u16 status_flags;
    u8 pad182[0x18C - 0x182];
    f32 deathTimer;
    u8 pad190[0x1C0 - 0x190];
    s32 pad_rec;
    s32 pad_rec_prio;
    u8 pad1C8[4];
    u16 attached_list;
    u8 pad1CE[0x208 - 0x1CE];
    s32 snd_handle;
    u8 pad20C[0x24C - 0x20C];
    u8 snd_active;
    u8 pad24D[3];
    f32 orient[12];
    u8 pad280[0x29C - 0x280];
} CraftDieSlot;
typedef struct {
    u32 pad0;
    CraftDieSlot craft;
} PlayerDieEntry;
typedef struct {
    F5_PTR_CELL(CraftModel) model;
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad34[0xB4 - 0x34];
    u16 craft_type;
    u16 obj_id;
    s32 player;
    u8 padBC[0xCC - 0xBC];
    Vec3f eul;
    u8 padD8[0xE8 - 0xD8];
    f32 speed;
    u8 padEC[0x140 - 0xEC];
    f32 roll_rate;
    u8 pad144[0x18C - 0x144];
    f32 timer;
} CraftDebrisObj;
typedef struct {
    Vec3f euler;
    u8 padC[0x2A0 - 0xC];
} Vec3fSlot;
typedef struct {
    F5_PTR_CELL(CraftModel) model;
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    u8 pad34[0xB4 - 0x34];
    u16 craft_type;
    u16 obj_id;
    s32 player;
    u8 padBC[4];
    f32 health;
    u8 padC4[0xCC - 0xC4];
    Vec3f angles;
    u8 padD8[0xE8 - 0xD8];
    f32 speed;
    u8 padEC[0x180 - 0xEC];
    u16 status_flags;
    u16 pad182;
    f32 timer;
} CraftCrashedObj;
typedef struct {
    u8 pad0[0xB4];
    u16 craft_id;
    u8 padB6[0xA];
    f32 hp;
    f32 max_hp;
    f32 shield_t;
} CraftDamageVars;
typedef struct {
    F5_PTR_CELL(CraftModel) model;
    ObjBody body;
    u8 zones[0x80];
    u16 craftType;
    u8 padB6[2];
    s32 player;
    u8 padBC[3];
    u8 padPort;
    f32 health;
    f32 maxHealth;
    f32 crashGrace;
    Vec3f angles;
    f32 yawRate;
    f32 pitchRate;
    f32 rollRate;
    u8 padE4[4];
    f32 speed;
    u8 padEC[0xC];
    f32 turnScale;
    f32 bankTurnGain;
    u8 pad100[0x10];
    f32 rollGain;
    f32 pitchGain;
    f32 yawGain;
    u8 pad11C[4];
    f32 bankLimit;
    f32 pitchLimit;
    f32 deadzoneX;
    f32 deadzoneY;
    f32 pitchRecoverRate;
    f32 levelRate;
    f32 rollImpulseScale;
    f32 rollImpulse;
    f32 rollImpulseDecay;
    u8 pad144[4];
    f32 pitchImpulseScale;
    f32 pitchImpulse;
    f32 pitchImpulseDecay;
    u8 pad154[0x2C];
    s16 invulnDone;
    u8 pad182[2];
    f32 invulnTimer;
    u8 pad188[0x38];
    s32 ffHandle;
    s32 ffPrio;
    u8 pad1C8[4];
    u16 attachedList;
    u8 pad1CE[0x208 - 0x1CE];
    u8 scrapeEmitter[0x44];
    u8 scrapeActive;
} CraftVars;
typedef struct {
    u8 level;
    u8 pad1[0xB];
    s32 playerCtrlFlags[1];
    s32 flags;
} GameInfo;
typedef struct {
    u16 btnMask0;
    u16 btnMask1;
    u16 btnMask2;
    u16 lookMask;
    u8 pad8[0x16];
    u16 btnMask15;
    u16 viewMask;
    u16 pad22;
} CtrlBindings;
typedef struct {
    u8 pad0[0xC];
} ForceEffect;
typedef struct {
    u8 pad_0[0x4];
    Vec3f pos;
    u8 pad_10[0x18];
    s32 velXBits;
    s32 velYBits;
    s32 velZBits;
    u8 pad_1[0x80];
    u16 craftType;
    u8 pad_2[0x2];
    s32 player;
    u8 pad_3[0xC];
    f32 crashGrace;
    u8 pad_4[0x90];
    s32 boostTimer;
    u8 pad_5[0xC];
    f32 damageScale;
    u8 pad_6[0xC];
    s32 boostState;
    u8 pad_7[0x4];
    f32 invulnTimer;
    s32 crashState;
    s32 deathTimerBits;
    u8 pad_8[0x8];
    s32 impulseXBits;
    s32 impulseYBits;
    s32 impulseZBits;
    u8 pad_9[0x18];
    s8 groundNormalValid;
    u8 pad_A[0xB];
    s32 weaponMode;
    u16 attachedList;
    u8 pad_B[0x208 - 0x1CE];
    u8 scrapeEmitter[0x44];
    u8 scrapeActive;
} CraftInitVars;
typedef struct {
    u8 pad[0xC];
    s32 playerCtrlFlags[4];
} GameInfoCtrl;
typedef struct {
    u8 pad[0x18];
    s8 eventId;
    u8 pad2[7];
} Msg20;
typedef struct {
    u8 pad_0[0x4];
    u16 shotType;
    u16 damage;
    F5_PTR_CELL(Vec3f) hitPos;
} CraftHitMsg;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} PadRecEntry;
typedef struct {
    u8 pad0[0xB8];
    s32 player;
    u8 padBC[0x1C0 - 0xBC];
    s32 rec_handle;
    s32 rec_prio;
} CraftRec;
typedef struct {
    u8 pad0[0xB4];
    u16 type;
    u8 padB6[0x0A];
    f32 cur;
    f32 max;
} CraftShield;

extern u16 g_craft_rumble_duration[];
extern u16 g_craft_rumble_step_count[];
extern u16 g_craft_rumble_on_pulse[];
extern u16 g_craft_rumble_off_pulse[];
extern u16 g_CraftRumbleOnTable[13][20];
extern u16 g_CraftRumbleOffTable[13][20];
extern f32 g_LevelMinX;
extern f32 g_LevelMaxX;
extern f32 g_LevelMinZ;
extern f32 g_LevelMaxZ;
extern Vec3f g_LevelCentre;
extern s32 g_HitLines[];
extern s32 g_HitLines15[];
extern f32 g_WarningTimer;
extern s32 g_LastPilotLine;
extern u8 g_RegenEnabled;
extern s32 g_LoopMode;
extern F5_PTR_CELL(CamState) g_ViewCamera;
extern f32 g_CraftMinY;
extern f32 g_CraftMaxY;
extern f32 g_CtrlAxesPlayer0Y;
extern f32 g_GroundPitchBlend;
extern f32 g_GroundRollBlend;
extern s32 g_CurrentLevelId;
extern F5_PTR_CELL(NodeList) g_TrigGrid;
extern s32 g_GameCounters[];
extern u8 g_ScriptFlags[];
extern WorldBounds world_hmap;
extern s32 g_LoopFlags;
extern CamState g_TrackCameraDeath[];
extern Vec3fSlot g_PlayerEulerAngles[];
extern s32 g_LoopEvents;
extern u8 g_CurPlayer;
extern u8 g_PlayerDying;
extern s32 g_Difficulty;
extern u8 g_AutoPitchActive;
extern u16 g_PadStates[][3];
extern u16 g_CtrlKeyLatch_ovl0[];
extern s32 g_SavedCheatFlags;
extern u8 g_MissionOver;
extern u16 g_ObjListWingmen;

extern void pad_controllers_reset_all(void);
extern s32 pad_record_flags_clear_by_channel(s32);
extern f32 math_scalar_util(f32);
extern f32 fabsf(f32);
extern f32 vec3_length(Vec3f *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern s32 sndUpdateEmitter(void *, void *, void *, u8);
extern f32 World_GetHeightEx(f32, f32, void *, WorldHit *);
extern void craft_wake_spawn_alt(u16, Vec3f *, f32, f32, f32, f32, f32, Vec3f *, f32);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern f32 math_acos_via_asin_complement(f32);
extern f32 __sinf(f32);
extern f32 __cosf(f32);
extern f64 fabs(f64);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void rot_matrix_angle_fill(void *, f32);
extern void *Obj_Get(u16);
extern SpawnNode *Actor_Find(void *);
extern void matrix_scatter_copy_orthonormalize(Vec3f *, OrientSlot *);
extern void actor_entry_clear_dead(void *);
extern void Camera_StartExplodeView(CraftExplodeSlot *);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern void Sfx_SpawnDebris(Vec3f *, Vec3f *, f32, f32, f32);
extern void shockwave_spawn(s32, Vec3f *, void *, void *, f32, f32, f32, f32);
extern u16 glow_pulse_spawn_simple(Vec3f *, u16, f32, f32, f32);
extern void water_splash_spawn(Vec3f *, f32, f32, f32, f32, f32);
extern void Speeder_NotifyCableCut(void);
extern void actor_entry_mark_dead(void *);
extern void hud_target_visibility(void);
extern u16 actor_list_add(u16, void *);
extern void Camera_StartDeathView(CraftDieSlot *);
extern u16 debris_trail_emitter_create(u16, Vec3f *, f32, f32, f32);
extern void Vec_Scale(Vec3f *, f32, Vec3f *);
extern void craft_contrail_disable(s32);
extern f32 float_fmod_wrap(f32, f32);
extern s32 L3d_CheckZone(void *, f32, void *);
extern void Camera_Setup(s32, s32, s32);
extern s32 actor_send_msg(u16, s32, Msg20 *);
extern F5_RET_ABI(u16, s32) Sfx_SpawnSmokePuff(Vec3f *, f32, f32);
extern void spark_arc_actor_spawn(Vec3f *, u16, f32, u8);
extern void fx_predict_position(void *, void *, void *, f32);
extern void Cockpit_HitShake(void *, Vec3f *, f32);
extern void SongMgr_Stub2(s32, s32);

extern OrientSlot g_PlayerOrientMtx[];
extern void Vec_SafeNormalize(Vec3f *);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern Viewport g_Viewports[];
extern void hal_MtxSetScale(Matrix3x4 *, f32, f32, f32);
extern RumbleParams g_CraftFFParams[13];
extern f32 g_CtrlAxes[][2];
extern CtrlBindings g_CtrlBindings[];
extern GameInfo g_GameInfo;
extern u32 g_GameInfoFlags[];
extern s32 g_HeightCache;
extern u8 g_PilotLineSaid[14];
extern s32 g_PilotLines[14];
extern PlayerCraft g_Players[];

extern u8 Craft_Collide(void *, f32, f32 *, f32 *, f32 *, u8 *);
extern void List_Free(u16);
extern s16 Rand_Next(void);
extern u16 Ref_GetId(u16);
extern void Speech_Queue(s32, u8, f32, u16);
extern void Vec_AddScaled(void *, void *, f32, Vec3f *);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern s32 _sndRemoveEmitter(void *);
extern void actor_destroy(u16);
extern s32 actor_list_alloc_node(void *);
extern void basis_orthonormalize(void *);
extern u8 get_pad_record_active_flag(u8);
extern void hal_MtxMul(void *, void *, void *);
extern f32 hal_VecNormalize(Vec3f *);
extern void ion_spark_spawn(Vec3f *, f32);
extern void mtx33_from_euler_deg(void *, f32, f32, f32);
extern void mtx43_decompose_pos_euler(void *, Vec3f *, void *);
extern s32 pad_press_record_author(u8, void *);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void shadow_spawn_static_decal(void *, f32, f32, s32);
extern s32 sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 sync_acquire_release_cycle(s32);
extern f32 three_component_dot_product(void *, void *);

void craft_rumble_effects_init(CraftRumbleInit *craft) {
    s32 i;
    s32 j;
    f32 onPulse;
    f32 offPulse;

    pad_controllers_reset_all();
    pad_record_flags_clear_by_channel(F5_U32_B3(&craft->player));
    craft->ffPrio = 0;
    craft->ffHandle = -1;

    for (i = 0; i < 13; i++) {
        g_CraftFFParams[i].duration = g_craft_rumble_duration[craft->player];
        g_CraftFFParams[i].stepCount = g_craft_rumble_step_count[craft->player];
        F5_PTR_SET(g_CraftFFParams[i].onPulse, u16, g_CraftRumbleOnTable[i]);
        F5_PTR_SET(g_CraftFFParams[i].offPulse, u16, g_CraftRumbleOffTable[i]);
        onPulse = g_craft_rumble_on_pulse[i];
        offPulse = g_craft_rumble_off_pulse[i];
        for (j = 0; j < g_craft_rumble_step_count[craft->player]; j++) {
            g_CraftRumbleOnTable[i][j] = (u16)(u32)onPulse;
            g_CraftRumbleOffTable[i][j] = (u16)(u32)offPulse;
            onPulse *= 1.1f;
            offPulse *= 0.9f;
        }
    }
}

void Craft_SteerInBounds(CraftSteerState *craft, f32 dt) {
    Vec3f v1;
    Vec3f v2;
    Vec3f *pos;
    OrientSlot *slot;
    f32 dist;
    f32 dot;
    f32 ang;
    f32 cross;

    pos = &craft->pos;
    dist = 0.0f;
    if (pos->x < g_LevelMinX) {
        dist = g_LevelMinX - pos->x;
    }
    if (pos->x > g_LevelMaxX) {
        dist = pos->x - g_LevelMaxX;
    }
    if (pos->z < g_LevelMinZ) {
        dist = g_LevelMinZ - pos->z;
    }
    if (pos->z > g_LevelMaxZ) {
        dist = pos->z - g_LevelMaxZ;
    }

    slot = &g_PlayerOrientMtx[craft->player];
    v1.x = slot->row0[0];
    v1.y = slot->row1[0];
    v1.z = slot->row2[0];

    v2.x = 0.0f;
    v2.z = 0.0f;
    v2.y = -1.0f;

    dot = three_component_dot_product(&v1, &v2);
    {
        f32 deg = math_scalar_util(dot) * 57.295780181884766f;
        do {
            do {
                ang = fabsf(deg);
            } while (0);
        } while (0);
    }

    if (dist > 0.0f) {
        craft->statusFlags |= 2;
        v1.x = g_LevelCentre.x - pos->x;
        v1.y = g_LevelCentre.y - pos->y;
        v1.z = g_LevelCentre.z - pos->z;
        v1.y = 0.0f;
        Vec_SafeNormalize(&v1);
        v2 = craft->fwd;
        v2.y = 0.0f;
        Vec_SafeNormalize(&v2);
        dot = three_component_dot_product(&v2, &v1);
        cross = v1.x * v2.z - v1.z * v2.x;
        if (dot < 0.9961946f && ang < 10.0f) {
            f32 diff = 90.0f - math_scalar_util(dot) * 57.295780181884766f;
            if (cross < 0.0f) {
                craft->yawRate = diff * dt;
            } else {
                craft->yawRate = -(diff * dt);
            }
        }
    } else {
        craft->statusFlags &= ~2;
    }
}

void Craft_ResetGlobals(void) {
    s32 i;

    for (i = 0; i < 14; i++) {
        g_PilotLineSaid[i] = 0;
    }
    g_PilotLines[0] = (g_GameInfo.level != 0xF) ? 0x104 : 0x28C;
    g_PilotLines[1] = (g_GameInfo.level != 0xF) ? 0x272 : 0x28C;
    g_PilotLines[2] = (g_GameInfo.level != 0xF) ? 0x134 : 0x28C;
    g_PilotLines[3] = (g_GameInfo.level != 0xF) ? 0x122 : 0x206;
    g_PilotLines[4] = (g_GameInfo.level != 0xF) ? 0x123 : 0x207;
    g_PilotLines[5] = (g_GameInfo.level != 0xF) ? 0x124 : 0x208;
    g_PilotLines[6] = (g_GameInfo.level != 0xF) ? 0x12B : 0x20F;
    g_PilotLines[7] = (g_GameInfo.level != 0xF) ? 0x12E : 0x212;
    g_PilotLines[8] = (g_GameInfo.level != 0xF) ? 0x12F : 0x213;
    g_PilotLines[9] = (g_GameInfo.level != 0xF) ? 0x12D : 0x211;
    g_PilotLines[10] = (g_GameInfo.level != 0xF) ? 0x130 : 0x214;
    g_PilotLines[11] = (g_GameInfo.level != 0xF) ? 0x131 : 0x28C;
    g_PilotLines[12] = (g_GameInfo.level != 0xF) ? 0x132 : 0x28C;
    g_PilotLines[13] = (g_GameInfo.level != 0xF) ? 0x133 : 0x28C;
}

void CraftFx_DamageSpeech(CraftDamageVars *craft) {
    f32 rand0;
    f32 rand1;
    f32 lineFloat;
    s32 line;

    line = g_LastPilotLine;
    if (!(g_WarningTimer > 0.0f) && !(((f32) (Rand_Next() & 0x3F) * 0.015625f) >= 0.5f)) {
        while (line == g_LastPilotLine) {
            if (g_GameInfo.level != 0xF) {
                line = g_HitLines[(s32) ((f32) (Rand_Next() & 0x3F) / 10.666667f)];
            } else {
                line = g_HitLines15[(s32) ((f32) (Rand_Next() & 0x3F) / 10.666667f)];
            }
        }
        switch (craft->craft_id) {
        case CRAFT_XWING:
        case CRAFT_YWING:
        case CRAFT_NABOO:
            if (g_RegenEnabled == 1) {
                if ((((f32) (Rand_Next() & 0x3F) * 0.015625f) < 0.2f) && (g_LastPilotLine != 0x112) && ((craft->hp / craft->max_hp) > 0.25f)) {
                    line = 0x112;
                    g_LastPilotLine = 0x112;
                    break;
                }
                if (((f32) (Rand_Next() & 0x3F) * 0.015625f) < 0.1f) {
                    do {
                        rand0 = (f32) (Rand_Next() & 0x3F) * 0.03125f;
                        line = (s32)((g_GameInfo.level != 0xF) ? (rand0 + 265.0f) : (rand0 + 652.0f));
                    } while (line == g_LastPilotLine);
                    if ((line != g_LastPilotLine) && (line != 0x28C)) {
                        Speech_Queue(line, 0x73, 0.0f, 0);
                        g_LastPilotLine = line;
                        g_WarningTimer = 5.0f;
                    }
                    g_LastPilotLine = line;
                    rand1 = (f32) (Rand_Next() & 0x3F) * 0.03125f;
                    if (g_GameInfo.level != 0xF) {
                        lineFloat = rand1 + 620.0f;
                    } else {
                        lineFloat = rand1 + 652.0f;
                    }
                    line = (s32) lineFloat;
                    break;
                } else if (((f32) (Rand_Next() & 0x3F) * 0.015625f) < 0.1f) {
                    line = 0x28C;
                    if (g_GameInfo.level != 0xF) {
                        line = 0x102;
                    }
                    g_LastPilotLine = line;
                    break;
                }
                break;
            }
        default:
            g_LastPilotLine = line;
            break;
        }
        Speech_Queue(line, 0x73, 0.0f, 1);
        g_WarningTimer = 5.0f;
    }
}

#define PLAY_RUMBLE(s, prio_val) \
    do { \
        s32 prio = (prio_val); \
        if ((g_GameInfoFlags[0] & 0x60) == 0 && g_LoopMode == 0) { \
            if ((s)->rumble_prio <= prio || get_pad_record_active_flag((u8)(s)->player) == 0) { \
                if ((s)->rumble_handle != -1) { \
                    sync_acquire_release_cycle((s)->rumble_handle); \
                } \
                (s)->rumble_handle = pad_press_record_author((u8)(s)->player, &g_CraftFFParams[prio]); \
                if ((s)->rumble_handle != -1) { \
                    (s)->rumble_prio = prio; \
                } \
            } \
        } \
    } while (0)
void Craft_ApplyKnockback(CraftKnockbackSlot *craft, f32 dt) {
    f32 len;

    craft->pos.x += craft->impulse.x * dt;
    craft->pos.y += craft->impulse.y * dt;
    craft->pos.z += craft->impulse.z * dt;

    if (craft->impulse.x != 0.0f || craft->impulse.y != 0.0f || craft->impulse.z != 0.0f) {
        len = vec3_length(&craft->impulse);
        if (len < 10.0f) {
            PLAY_RUMBLE(craft, 3);
        } else if (len < 20.0f) {
            PLAY_RUMBLE(craft, 2);
        } else {
            PLAY_RUMBLE(craft, 1);
        }
    }
    craft->impulse.x = craft->impulse.y = craft->impulse.z = 0.0f;
}

void Craft_PlayScrapeSound(CraftScrapeState *craft) {
    s32 surf;

    if (craft->scrapeActive != 0) {
        return;
    }
    if (g_LoopMode != 0) {
        return;
    }
    if ((g_Players[craft->craft_idx].statusFlags & 1) == 0) {
        return;
    }
    craft->scrapeActive = 1;
    surf = World_GetSurfaceType(craft->pos_x, craft->pos_z, &g_HeightCache);
    switch (surf) {
        case SURFACE_GROUND:
        default:
            sndAddEmitter(craft->scrapeEmitter, &craft->pos_x, &craft->vel_x, 18.0f, 0.6f, 15, 125, 125, 80);
            break;
        case SURFACE_WATER:
            sndAddEmitter(craft->scrapeEmitter, &craft->pos_x, &craft->vel_x, 18.0f, 0.6f, 15, 126, 125, 80);
            break;
    }
}

void Craft_LimitAltitude(CraftAltVars *cv, f32 dt, f32 *pitch, f32 *yaw, f32 *roll, u8 *autoPitch, u8 *autoLevel) {
    WorldHit ground[2];
    f32 gp[2];
    f32 gr[2];
    Vec3f oldFwd;
    Vec3f probePos;
    Vec3f axis;
    Quat q;
    Vec3f zero;
    f32 sfxSize;
    f32 sfxScale;
    f32 scrapeHeight;
    f32 clearance;
    f32 groundAhead;
    f32 ceiling;
    f32 floorAlt;
    f32 t;

    mem_fill_byte_fast(&zero, 0, sizeof(Vec3f));
    if (cv->scrapeActive != 0) {
        if (g_LoopMode == 0 && (g_Players[cv->player].statusFlags & 1)) {
            sndUpdateEmitter(&cv->emitter, &cv->pos, &cv->fwd, 0x7D);
        }
    }

    clearance = World_GetHeight(cv->pos.x, cv->pos.z, &g_HeightCache, 0) - cv->pos.y;
    sfxSize = 0.4f;
    sfxScale = 0.7f;
    scrapeHeight = 0.2f;

    switch (cv->craftType) {
    case CRAFT_XWING:
    case CRAFT_YWING:
        break;
    case CRAFT_AWING:
        sfxSize = 0.2f;
        break;
    case CRAFT_VWING:
        scrapeHeight = 0.3f;
        break;
    case CRAFT_SPEEDER:
        scrapeHeight = 0.25f;
        sfxSize = -0.2f;
        sfxScale = 0.2f;
        if (clearance < scrapeHeight) {
            if (F5_PTR_GET(g_ViewCamera, CamState)->mode != 3) {
                craft_wake_spawn_alt(cv->objId, &cv->pos, sfxSize, 4.0f, -85.0f, 0.05f, 0.2f, &zero, sfxScale);
            }
            Craft_PlayScrapeSound(cv);
        } else {
            if (cv->scrapeActive != 0) {
                cv->scrapeActive = 0;
                _sndRemoveEmitter(&cv->emitter);
            }
        }
        scrapeHeight = -10.0f;
        break;
    case CRAFT_FALCON:
        scrapeHeight = 0.4f;
        sfxSize = 1.0f;
        sfxScale = 1.8f;
        break;
    case CRAFT_TIE:
        sfxSize = 0.2f;
        sfxScale = 0.5f;
        break;
    case CRAFT_T16:
        sfxSize = 0.5f;
        scrapeHeight = 0.4f;
        sfxScale = 1.0f;
        break;
    case CRAFT_NABOO:
        sfxSize = 0.2f;
        sfxScale = 0.2f;
        break;
    }

    if (clearance < scrapeHeight) {
        if (F5_PTR_GET(g_ViewCamera, CamState)->mode != 3) {
            craft_wake_spawn_alt(cv->objId, &cv->pos, sfxSize, 10.0f, 60.0f, 0.2f, 0.5f, &zero, sfxScale);
        }
        Craft_PlayScrapeSound(cv);
    } else {
        if (cv->scrapeActive != 0) {
            cv->scrapeActive = 0;
            _sndRemoveEmitter(&cv->emitter);
        }
    }

    {
        s32 ct = cv->craftType;
        if (ct < 5) {
            if (ct >= 3) {
            t = cv->speed * dt;
            probePos.x = cv->pos.x + cv->fwd.x * t;
            probePos.y = cv->pos.y + cv->fwd.y * t;
            probePos.z = cv->pos.z + cv->fwd.z * t;
            groundAhead = -World_GetHeightEx(probePos.x, probePos.z, &g_HeightCache, &ground[0]);
            ceiling = cv->hoverHeight + groundAhead;
            floorAlt = -g_CraftMaxY;
            if (ceiling > -g_CraftMinY) {
                ceiling = -g_CraftMinY;
            }
            cv->altitude = -cv->pos.y;
            t = cv->speed * dt * 10.0f;
            probePos.x = cv->pos.x + cv->fwd.x * t;
            probePos.y = cv->pos.y + cv->fwd.y * t;
            probePos.z = cv->pos.z + cv->fwd.z * t;
            World_GetHeightEx(probePos.x, probePos.z, &g_HeightCache, &ground[1]);
        } else {
            goto flying_alt;
        }
    } else {
flying_alt:
        cv->altitude = -cv->pos.y;
        floorAlt = -g_CraftMaxY;
        ceiling = -g_CraftMinY;
    }
    }

    if (cv->altitude >= ceiling - 2.5f) {
        if (cv->altitude < ceiling) {
            t = 1.0f - (cv->altitude - (ceiling - 2.5f)) / 2.5f;
        } else {
            t = 0.0f;
        }
        if (cv->fwd.y < 0.0f && cv->speed > 0.0f) {
            oldFwd = cv->fwd;
            cv->fwd.y *= t;
            hal_VecNormalize(&cv->fwd);
            hal_VecCross(&axis, &oldFwd, &cv->fwd);
            drive_trig_pair_step(&q, &axis, math_acos_via_asin_complement(three_component_dot_product(&oldFwd, &cv->fwd)) * 57.2957763671875f);
            quat_rotate_vector(&q, &oldFwd, &cv->fwd);
            oldFwd = cv->up;
            quat_rotate_vector(&q, &oldFwd, &cv->up);
            *pitch *= t;
            if (cv->pitchRate < 0.0f) {
                cv->pitchRate *= t;
            }
        }
        if (t == 0.0f) {
            cv->pos.y += (cv->altitude - ceiling) * 0.5f;
        }
    } else if (cv->craftType == 3 || cv->craftType == 4) {
        f32 above = -groundAhead - cv->pos.y;
        f32 far;
        f32 near;
        if (cv->craftType == 4) {
            far = 0.5f;
            near = 0.25f;
        } else {
            far = 0.7f;
            near = 0.35f;
        }
        if (above <= far) {
            if (above > near) {
                t = (far - above) / (far - near);
            } else {
                t = 1.0f;
            }
            if (cv->groundNormalValid != 0) {
                u32 i;
                for (i = 0; i < 2; i++) {
                    if (cv->groundNormal[i].x < ground[i].normal.x) {
                        cv->groundNormal[i].x += dt * 0.5f;
                        if (cv->groundNormal[i].x > ground[i].normal.x) {
                            cv->groundNormal[i].x = ground[i].normal.x;
                        }
                    } else if (cv->groundNormal[i].x > ground[i].normal.x) {
                        cv->groundNormal[i].x -= dt * 0.5f;
                        if (cv->groundNormal[i].x < ground[i].normal.x) {
                            cv->groundNormal[i].x = ground[i].normal.x;
                        }
                    }
                    if (cv->groundNormal[i].y < ground[i].normal.y) {
                        cv->groundNormal[i].y += dt * 0.5f;
                        if (cv->groundNormal[i].y > ground[i].normal.y) {
                            cv->groundNormal[i].y = ground[i].normal.y;
                        }
                    } else if (cv->groundNormal[i].y > ground[i].normal.y) {
                        cv->groundNormal[i].y -= dt * 0.5f;
                        if (cv->groundNormal[i].y < ground[i].normal.y) {
                            cv->groundNormal[i].y = ground[i].normal.y;
                        }
                    }
                    if (cv->groundNormal[i].z < ground[i].normal.z) {
                        cv->groundNormal[i].z += dt * 0.5f;
                        if (cv->groundNormal[i].z > ground[i].normal.z) {
                            cv->groundNormal[i].z = ground[i].normal.z;
                        }
                    } else if (cv->groundNormal[i].z > ground[i].normal.z) {
                        cv->groundNormal[i].z -= dt * 0.5f;
                        if (cv->groundNormal[i].z < ground[i].normal.z) {
                            cv->groundNormal[i].z = ground[i].normal.z;
                        }
                    }
                    hal_VecNormalize(&cv->groundNormal[i]);
                }
            } else {
                cv->groundNormal[0] = ground[0].normal;
                cv->groundNormal[1] = ground[1].normal;
                cv->groundNormalValid = 1;
            }
            {
                f32 fwdZ;
                oldFwd.x = __sinf(*yaw * -0.01745329238474369f);
                oldFwd.y = 0.0f;
                oldFwd.z = __cosf(*yaw * -0.01745329238474369f);
                gp[0] = -math_scalar_util(three_component_dot_product(&cv->groundNormal[0], &oldFwd)) * 57.2957763671875f;
                gp[1] = -math_scalar_util(three_component_dot_product(&cv->groundNormal[1], &oldFwd)) * 57.2957763671875f;
                fwdZ = oldFwd.z;
                oldFwd.z = -oldFwd.x;
                oldFwd.x = fwdZ;
                gr[0] = -math_scalar_util(three_component_dot_product(&cv->groundNormal[0], &oldFwd)) * 57.2957763671875f;
                gr[1] = -math_scalar_util(three_component_dot_product(&cv->groundNormal[1], &oldFwd)) * 57.2957763671875f;
                gp[0] = gp[0] * 0.6f + gp[1] * 0.4f;
                gr[0] = -(gr[0] * 0.6f + gr[1] * 0.4f);
            }
            if (cv->pitchRate > 0.0f) {
                cv->pitchRate = 0.0f;
            }
            if (g_CtrlAxesPlayer0Y < -0.2f) {
                g_GroundPitchBlend = 0.0f;
            } else {
                if (g_GroundPitchBlend != t) {
                    if (g_GroundPitchBlend < t) {
                        g_GroundPitchBlend += dt * 1.25f;
                        if (g_GroundPitchBlend > t) {
                            g_GroundPitchBlend = t;
                        }
                    } else {
                        g_GroundPitchBlend -= dt * 1.25f;
                        if (g_GroundPitchBlend < t) {
                            g_GroundPitchBlend = t;
                        }
                    }
                }
                *autoPitch = 0;
                *pitch = (1.0f - g_GroundPitchBlend) * *pitch + gp[0] * g_GroundPitchBlend;
            }
            if (fabs((f64)g_CtrlAxes[0][0]) > (f64)0.2f) {
                g_GroundRollBlend = 0.0f;
            } else {
                if (g_GroundRollBlend != t) {
                    if (g_GroundRollBlend < t) {
                        g_GroundRollBlend += dt;
                        if (g_GroundRollBlend > t) {
                            g_GroundRollBlend = t;
                        }
                    } else {
                        g_GroundRollBlend -= dt;
                        if (g_GroundRollBlend < t) {
                            g_GroundRollBlend = t;
                        }
                    }
                }
                *autoLevel = 0;
                *roll = (1.0f - g_GroundRollBlend) * *roll + gr[0] * g_GroundRollBlend;
            }
            if (t == 1.0f) {
                cv->pos.y -= (near - above) * 0.5f;
            }
        }
    } else if (g_CurrentLevelId != 10) {
        if (cv->altitude < floorAlt - 2.5f) {
            if (cv->altitude < floorAlt) {
                t = 1.0f - (floorAlt - cv->altitude) / 2.5f;
            } else {
                t = 0.0f;
            }
            if (cv->fwd.y > 0.0f && cv->speed > 0.0f) {
                oldFwd = cv->fwd;
                cv->fwd.y *= t;
                hal_VecNormalize(&cv->fwd);
                hal_VecCross(&axis, &oldFwd, &cv->fwd);
                drive_trig_pair_step(&q, &axis, math_acos_via_asin_complement(three_component_dot_product(&oldFwd, &cv->fwd)) * 57.2957763671875f);
                quat_rotate_vector(&q, &oldFwd, &cv->fwd);
                oldFwd = cv->up;
                quat_rotate_vector(&q, &oldFwd, &cv->up);
                *pitch *= t;
                if (cv->pitchRate > 0.0f) {
                    cv->pitchRate *= t;
                }
            }
            if (t == 0.0f) {
                cv->pos.y -= (cv->altitude - floorAlt) * 0.5f;
            }
        }
    } else {
        if (cv->altitude < floorAlt + 2.5f) {
            if (cv->altitude > floorAlt) {
                t = (cv->altitude - floorAlt) / 2.5f;
            } else {
                t = 0.0f;
            }
            if (cv->fwd.y > 0.0f && cv->speed > 0.0f) {
                oldFwd = cv->fwd;
                cv->fwd.y *= t;
                hal_VecNormalize(&cv->fwd);
                hal_VecCross(&axis, &oldFwd, &cv->fwd);
                drive_trig_pair_step(&q, &axis, math_acos_via_asin_complement(three_component_dot_product(&oldFwd, &cv->fwd)) * 57.2957763671875f);
                quat_rotate_vector(&q, &oldFwd, &cv->fwd);
                oldFwd = cv->up;
                quat_rotate_vector(&q, &oldFwd, &cv->up);
                *pitch *= t;
                if (cv->pitchRate > 0.0f) {
                    cv->pitchRate *= t;
                }
            }
            if (t == 0.0f) {
                cv->pos.y -= (floorAlt - cv->altitude) * 0.5f;
            }
        }
    }

    g_Players[cv->player].orient.m[9] = cv->pos.x;
    g_Players[cv->player].orient.m[10] = cv->pos.y;
    g_Players[cv->player].orient.m[11] = cv->pos.z;
}

CheckpointNode *Craft_FindCheckpoint(Vec3f *pos) {
    Vec3f diff;
    f32 best_dist = 10000000.0f;
    CheckpointNode *best = NULL;
    u32 i;
    CheckpointNode *node;
    f32 d;

    for (i = 0; i < F5_PTR_GET(g_TrigGrid, NodeList)->count; i++) {
        node = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(g_TrigGrid, NodeList)->items, F5Ptr32), i, CheckpointNode);
        if (node->type == 2) {
            if ((node->flagIdx == 0 || g_ScriptFlags[node->flagIdx - 1] != 0) &&
                (node->counterIdx == 0 || g_GameCounters[node->counterIdx - 1] >= node->counterMin)) {
                diff.x = pos->x - node->pos.x;
                diff.y = pos->y - node->pos.y;
                diff.z = pos->z - node->pos.z;
                d = vec3_length(&diff);
                if (d < best_dist) {
                    best_dist = d;
                    best = node;
                }
            }
        }
    }
    return best;
}

void Craft_PlaceAtStart(CraftStartObj *craft, Vec3f *checkpointPos) {
    Vec3f rot;
    SpawnNode *node;

    if (checkpointPos == NULL || (node = Craft_FindCheckpoint(checkpointPos)) == NULL) {
        SpawnNode *node2 = Actor_Find("player_StartPosition");
        if (node2 != NULL) {
            craft->pos.x = node2->pos.x;
            craft->pos.y = node2->pos.y;
            craft->pos.z = node2->pos.z;
            rot = node2->rot;
            g_LevelMinX = world_hmap.min_x + node2->margin;
            g_LevelMaxX = world_hmap.max_x - node2->margin;
            g_LevelMinZ = world_hmap.min_z + node2->margin;
            g_LevelMaxZ = world_hmap.max_z - node2->margin;
            if (node2->min_y < node2->max_y) {
                g_CraftMinY = node2->min_y;
                g_CraftMaxY = node2->max_y;
            } else {
                g_CraftMinY = -15.0f;
                g_CraftMaxY = 15.0f;
            }
        } else {
            craft->pos.x = world_hmap.min_x + (world_hmap.max_x - world_hmap.min_x) * 0.5f;
            craft->pos.z = world_hmap.min_z + (world_hmap.max_z - world_hmap.min_z) * 0.5f;
            craft->pos.y = World_GetHeight(craft->pos.x, craft->pos.z, &g_HeightCache, 0) - 10.0f;
            rot.x = 0.0f;
            rot.y = 0.0f;
            rot.z = 1.0f;
            g_LevelMinX = world_hmap.min_x + 15.0f;
            g_LevelMaxX = world_hmap.max_x - 15.0f;
            g_LevelMinZ = world_hmap.min_z + 15.0f;
            g_LevelMaxZ = world_hmap.max_z - 15.0f;
            g_CraftMinY = -15.0f;
            g_CraftMaxY = 15.0f;
        }
    } else {
        craft->pos.x = node->pos.x;
        craft->pos.y = node->pos.y;
        craft->pos.z = node->pos.z;
        rot = node->rot;
    }
    mtx33_from_euler_deg(&g_PlayerOrientMtx[craft->player], 0.0f, 0.0f, 0.0f);
    sincos_rotate_buffer_scaled(&g_PlayerOrientMtx[craft->player], rot.x);
    rot_matrix_angle_neg_call(&g_PlayerOrientMtx[craft->player], rot.y);
    rot_matrix_angle_fill(&g_PlayerOrientMtx[craft->player], rot.z);
    g_PlayerOrientMtx[craft->player].pos.x = craft->pos.x;
    g_PlayerOrientMtx[craft->player].pos.y = craft->pos.y;
    g_PlayerOrientMtx[craft->player].pos.z = craft->pos.z;
    matrix_scatter_copy_orthonormalize(&craft->pos, &g_PlayerOrientMtx[craft->player]);
    mtx43_decompose_pos_euler(&g_PlayerOrientMtx[craft->player], &rot, &craft->eulerX);
    actor_entry_clear_dead(Obj_Get(craft->obj_id));
}

static __inline__ void play_force(CraftExplodeSlot *craft, s32 eff) {
    if ((g_GameInfoFlags[0] & 0x60) == 0 && g_LoopMode == 0 &&
        (craft->pad_rec_prio <= eff || !get_pad_record_active_flag(craft->player))) {
        if (craft->pad_rec != -1) {
            sync_acquire_release_cycle(craft->pad_rec);
        }
        craft->pad_rec = pad_press_record_author(craft->player, &g_CraftFFParams[eff]);
        if (craft->pad_rec != -1) {
            craft->pad_rec_prio = eff;
        }
    }
}

void Craft_Explode(CraftExplodeSlot *craft, u8 hitGround) {
    Vec3f diff;
    Vec3f v;
    Vec3f p;
    Color4 color = { 0x9C, 0x52, 0x10, 0xFF };
    GroundInfo ground;
    u16 flags = g_Players[craft->player].statusFlags;

    if ((flags & 0x10) != 0) {
        return;
    }
    if ((flags & 0x20) == 0) {
        CamState *cam;
        f32 dist;
        s32 i;
        s32 count;

        hud_target_visibility();
        Speeder_NotifyCableCut();
        if (craft->attached_list != 0xFFFF) {
            u16 id;
            while ((id = Ref_GetId(craft->attached_list)) != 0xFFFF) {
                actor_destroy(id);
            }
            List_Free(craft->attached_list);
            craft->attached_list = 0xFFFF;
        }
        if (craft->snd_active != 0) {
            craft->snd_active = 0;
            _sndRemoveEmitter(&craft->snd_handle);
        }
        craft->attached_list = actor_list_alloc_node(0);
        World_GetHeight(craft->pos.x, craft->pos.z, &g_HeightCache, &ground);
        if (ground.y <= craft->pos.y) {
            craft->pos.y = ground.y - 0.125f;
        }
        craft->vel_y = 0;
        g_LoopFlags |= 0x100;
        craft->status_flags = (craft->status_flags & 0xFFF6) | 0x190;
        craft->timer = 0.5f;
        actor_entry_mark_dead(Obj_Get(craft->obj_id));
        craft->roll_rate = 0;
        cam = F5_PTR_GET(g_Viewports[craft->player].cam, CamState);
        diff.x = craft->pos.x - cam->pos.x;
        diff.y = craft->pos.y - cam->pos.y;
        diff.z = craft->pos.z - cam->pos.z;
        dist = vec3_length(&diff);
        if (F5_PTR_GET(g_Viewports[craft->player].cam, CamState)->mode == 3 ||
            ((cam->flags & 0x10) == 0 && cam->mode == 2 && dist < 0.75f)) {
            Camera_StartExplodeView(craft);
        } else if (cam != &g_TrackCameraDeath[craft->player]) {
            if ((cam->flags & 0x10) == 0) {
                Camera_StartExplodeView(craft);
            } else if (cam->camType != 4 || F5_PTR_GET(cam->targetCam, void) != &g_TrackCameraDeath[craft->player]) {
                Camera_StartExplodeView(craft);
            }
        }
        craft->healthZero = 0;
        play_force(craft, 0xC);
        World_GetHeight(craft->pos.x, craft->pos.z, &g_HeightCache, &ground);
        if (ground.y <= craft->pos.y) {
            craft->pos.y = ground.y - 0.125f;
        }
        if (craft->snd_active != 0) {
            craft->snd_active = 0;
            _sndRemoveEmitter(&craft->snd_handle);
        }
        if (hitGround == 1 && World_GetSurfaceType(craft->pos.x, craft->pos.z, &g_HeightCache) == 1) {
            water_splash_spawn(&craft->pos, 0.2f, 2.0f, 2.0f, 4.0f, 1.0f);
        } else {
            glow_pulse_spawn_simple(&craft->pos, craft->obj_id, 1.875f, 5.625f, 0.2f);
            shockwave_spawn(0x8002, &craft->pos, NULL, NULL, 0.1875f, 1.875f, 1.0f, 0.6f);
            shockwave_spawn(0x8001, &craft->pos, NULL, &color, 0.1875f, 1.875f, 1.0f, 0.4f);
            count = ((s16)Rand_Next() % 3) + 2;
            for (i = 0; i < count; i++) {
                f32 r = fabsf(((f32)(Rand_Next() & 0x7F) - 64.0f) / 21.333334f + 1.0f);
                ion_spark_spawn(&craft->pos, r);
            }
        }
        count = ((s16)Rand_Next() % 5) + 10;
        for (i = 0; i < count; i++) {
            f32 a;
            f32 b;
            f32 c;
            random_cone_dir(&p, &v, 2.0f, 0x3C, 0, 0);
            vec3_scale_random_range(&v, 3.0f, 4.0f);
            a = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
            b = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 128.0f)) + 0.5);
            c = (f32)(fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f)) + (f64)0.2f);
            Sfx_SpawnDebris(&craft->pos, &v, a, b, c);
        }
    }
}

void Craft_Die(CraftDieSlot *craft) {
    Vec3f horiz;
    Vec3f fwd;
    u16 flags = g_Players[craft->player].statusFlags;

    if ((flags & 8) != 0) {
        return;
    }
    if ((flags & 0x10) != 0) {
        return;
    }
    if ((flags & 0x20) == 0) {
        OrientSlot *ob = (OrientSlot *)&g_Players[0].orient;
        u16 fire_id;
        horiz.x = ob[craft->player].row0[2];
        horiz.y = ob[craft->player].row1[2];
        horiz.z = ob[craft->player].row2[2];
        horiz.y = 0.0f;
        Vec_SafeNormalize(&horiz);
        fwd.x = ob[craft->player].row0[2];
        fwd.y = ob[craft->player].row1[2];
        fwd.z = ob[craft->player].row2[2];
        if (90.0f - math_scalar_util(three_component_dot_product(&horiz, &fwd)) * 57.29578f > 60.0f &&
            g_Players[craft->player].orient.m[5] < 0.0f) {
            s32 r;
            Craft_Explode((CraftExplodeSlot *)craft, 0);
            r = Rand_Next() & 3;
            if (r >= 3) {
                r = 2;
            }
            Speech_Queue(g_GameInfo.level != 0xF ? r + 0x116 : r + 0x1FE, 0x73, 0.0f, 0x30);
            return;
        }
        hud_target_visibility();
        Speeder_NotifyCableCut();
        g_LoopFlags |= 0x100;
        craft->status_flags = (craft->status_flags & ~1) | 8;
        if ((f32)(Rand_Next() & 0x3F) / 64.0f < 0.5f) {
            craft->spinRollRate = -60.0f;
        } else {
            craft->spinRollRate = 60.0f;
        }
        craft->healthZero = 0;
        {
            s32 r = Rand_Next() & 3;
            if (r >= 3) {
                r = 2;
            }
            Speech_Queue(g_GameInfo.level != 0xF ? r + 0x116 : r + 0x1FE, 0x73, 0.0f, 0x30);
        }
        craft->deathTimer = 6.0f;
        Camera_StartDeathView(craft);
        fire_id = debris_trail_emitter_create(craft->obj_id, &craft->pos, 1.0f, 20.0f, 3.0f);
        if (fire_id != 0xFFFF) {
            actor_list_add(craft->attached_list, Obj_Get(fire_id));
        }
        actor_entry_mark_dead(Obj_Get(craft->obj_id));
        {
            s32 eff = 0xB;
            if ((g_GameInfoFlags[0] & 0x60) == 0 && g_LoopMode == 0 &&
                (craft->pad_rec_prio <= eff || !get_pad_record_active_flag(craft->player))) {
                if (craft->pad_rec != -1) {
                    sync_acquire_release_cycle(craft->pad_rec);
                }
                craft->pad_rec = pad_press_record_author(craft->player, &g_CraftFFParams[eff]);
                if (craft->pad_rec != -1) {
                    craft->pad_rec_prio = eff;
                }
            }
        }
        if (craft->snd_active != 0) {
            craft->snd_active = 0;
            _sndRemoveEmitter(&craft->snd_handle);
        }
    }
}

static __inline__ void set_sc(Matrix3x4 *m, f32 s) {

    hal_MtxSetScale(m, s, s, s);
}

void Sfx_DebrisHandler(CraftDebrisObj *craft, f32 dt) {
    Quat q;
    Vec3f tmp_eul;
    Matrix3x4 scale;
    u8 hit_ground;
    OrientSlot *orient = &g_PlayerOrientMtx[craft->player];
    OrientSlot *o2;

    if (craft->fwd.y < 0.0f) {
        craft->fwd.y += dt * 0.5f;
    } else {
        craft->fwd.y += dt * 0.25f;
    }
    if (craft->fwd.y > 0.5f) {
        craft->fwd.y = 0.5f;
    }
    Vec_SafeNormalize(&craft->fwd);
    drive_trig_pair_step(&q, &craft->fwd, craft->roll_rate * dt);
    quat_rotate_vector(&q, &craft->up, &craft->up);
    Vec_SafeNormalize(&craft->up);
    basis_orthonormalize(&craft->pos);
    pose_to_mtx34_scaled(orient, &craft->pos, 1.0f);
    craft->vel.x = craft->speed * craft->fwd.x;
    craft->vel.y = craft->speed * craft->fwd.y;
    craft->vel.z = craft->speed * craft->fwd.z;
    craft->speed *= 1.01f;
    Vec_AddScaled(&craft->pos, &craft->pos, dt, &craft->vel);
    orient->pos.x = craft->pos.x;
    orient->pos.y = craft->pos.y;
    orient->pos.z = craft->pos.z;
    mtx43_decompose_pos_euler(orient, &tmp_eul, &craft->eul);
    matrix_scatter_copy_orthonormalize(&craft->pos, orient);
    if (craft->timer > 0.0f) {
        craft->timer -= dt;
        if (craft->timer < 0.0f) {
            craft->timer = 0.0f;
            Craft_Explode((CraftExplodeSlot *)craft, 0);
        }
    }
    Craft_ApplyKnockback((CraftKnockbackSlot *)craft, dt);
    switch (Craft_Collide(craft, dt, &craft->eul.x, &craft->eul.y, &craft->eul.z, &hit_ground)) {
    case CRAFT_COLL_GLANCE:
        if (hit_ground == 0) {
            sndAddEmitter(NULL, &craft->pos, &craft->vel, 20.0f, 0.2f, 0, 0x3D, 0x7A, 0x28);
        } else {
            sndAddEmitter(NULL, &craft->pos, &craft->vel, 24.0f, 0.2f, 0, 0xB, 0x73, 0x28);
            if (World_GetSurfaceType(craft->pos.x, craft->pos.z, &g_HeightCache) != 1) {
                craft->fwd.y = 0.0f;
                hal_VecNormalize(&craft->fwd);
                craft->up.x = 0.0f;
                craft->up.y = 1.0f;
                craft->up.z = 0.0f;
                basis_orthonormalize(&craft->pos);
                pose_to_mtx34_scaled(&g_PlayerOrientMtx[craft->player], &craft->pos, 1.0f);
                shadow_spawn_static_decal(&craft->pos, 0.375f, 0.46875f, 0xC);
            }
        }
        Craft_Explode((CraftExplodeSlot *)craft, hit_ground);
        break;
    case CRAFT_COLL_CRASH:
        if (hit_ground == 0) {
            sndAddEmitter(NULL, &craft->pos, &craft->vel, 20.0f, 0.2f, 0, 0x3D, 0x7A, 0x28);
        } else {
            sndAddEmitter(NULL, &craft->pos, &craft->vel, 24.0f, 0.2f, 0, 0xB, 0x73, 0x28);
            if (World_GetSurfaceType(craft->pos.x, craft->pos.z, &g_HeightCache) != 1) {
                craft->fwd.y = 0.0f;
                hal_VecNormalize(&craft->fwd);
                craft->up.x = 0.0f;
                craft->up.y = 1.0f;
                craft->up.z = 0.0f;
                basis_orthonormalize(&craft->pos);
                pose_to_mtx34_scaled(&g_PlayerOrientMtx[craft->player], &craft->pos, 1.0f);
                shadow_spawn_static_decal(&craft->pos, 0.375f, 0.46875f, 0xC);
            }
        }
        Craft_Explode((CraftExplodeSlot *)craft, hit_ground);
        basis_orthonormalize(&craft->pos);
        break;
    default:
        if (craft->roll_rate > 0.0f) {
            craft->roll_rate += 2.0f;
            if (craft->roll_rate > 180.0f) {
                craft->roll_rate = 180.0f;
            }
        } else {
            craft->roll_rate -= 2.0f;
            if (craft->roll_rate < -180.0f) {
                craft->roll_rate = -180.0f;
            }
        }
        break;
    }
    basis_orthonormalize(&craft->pos);
    pose_to_mtx34_scaled(orient, &craft->pos, 1.0f);
    o2 = &g_PlayerOrientMtx[craft->player];
    o2->pos.x = craft->pos.x;
    o2->pos.y = craft->pos.y;
    o2->pos.z = craft->pos.z;
    if (craft->craft_type == 5) {
        set_sc(&scale, 0.021875f);
    } else {
        set_sc(&scale, 0.0125f);
    }
    hal_MtxMul(o2, &scale, &F5_PTR_GET(craft->model, CraftModel)->local);
    g_PlayerEulerAngles[craft->player].euler = craft->eul;
}

void Craft_UpdateCrashed(CraftCrashedObj *craft, f32 dt) {
    Quat q;
    GroundInfo ground;
    Matrix3x4 scale;
    OrientSlot *orient = &g_PlayerOrientMtx[craft->player];

    craft->timer -= dt;
    if (craft->timer <= 0.0f) {
        craft->status_flags |= 0x100;
        if (((&g_PlayerOrientMtx[craft->player])[-1].prevStatusFlags & 0x20) == 0) {
            craft->status_flags = (craft->status_flags & 0xFFE6) | 0x20;
            craft->health = 0.0f;
            craft->timer = 20.0f;
            basis_orthonormalize(&craft->pos);
            World_GetHeight(craft->pos.x, craft->pos.z, &g_HeightCache, &ground);
            if (ground.y <= craft->pos.y) {
                craft->pos.y = ground.y - 0.125f;
            }
            if (g_LoopMode == 0) {
                g_CurPlayer = craft->player;
                g_LoopEvents |= 2;
            }
        }
    } else {
        OrientSlot *o2;
        CamState *cam;
        if (craft->vel.x > 0.0f || craft->vel.z > 0.0f) {
            craft->pos.x += craft->vel.x * dt;
            craft->pos.z += craft->vel.z * dt;
            Vec_Scale(&craft->vel, 0.75f, &craft->vel);
            if (vec3_length(&craft->vel) < 0.025f) {
                craft->vel.x = 0.0f;
                craft->vel.y = 0.0f;
                craft->vel.z = 0.0f;
                craft->speed = 0.0f;
            }
        }
        World_GetHeight(craft->pos.x, craft->pos.z, &g_HeightCache, &ground);
        if (ground.y <= craft->pos.y) {
            craft->pos.y = ground.y - 0.125f;
        }
        Vec_SafeNormalize(&craft->fwd);
        drive_trig_pair_step(&q, &craft->fwd, 0.0f);
        quat_rotate_vector(&q, &craft->up, &craft->up);
        Vec_SafeNormalize(&craft->up);
        basis_orthonormalize(&craft->pos);
        pose_to_mtx34_scaled(orient, &craft->pos, 1.0f);
        o2 = &g_PlayerOrientMtx[craft->player];
        o2->pos.x = craft->pos.x;
        o2->pos.y = craft->pos.y;
        o2->pos.z = craft->pos.z;
        if (craft->craft_type == 5) { set_sc(&scale, 0.021875f); } else { set_sc(&scale, 0.0125f); }
        hal_MtxMul(o2, &scale, &F5_PTR_GET(craft->model, CraftModel)->local);
        g_PlayerEulerAngles[craft->player].euler = craft->angles;
        cam = F5_PTR_GET(g_Viewports[craft->player].cam, CamState);
        if (cam->mode == 4) {
            if (cam->rollOffset < 0.0f) {
                cam->rollOffset += 0.5f;
                if (cam->rollOffset > 0.0f) {
                    F5_PTR_GET(g_Viewports[craft->player].cam, CamState)->rollOffset = 0.0f;
                }
            } else {
                cam->rollOffset -= 0.5f;
                if (cam->rollOffset < 0.0f) {
                    F5_PTR_GET(g_Viewports[craft->player].cam, CamState)->rollOffset = 0.0f;
                }
            }
        }
    }
}

static __inline__ s32 pick_snd(s32 a, s32 b) {
    if (g_GameInfo.level != 0xF) {
        return b;
    } else {
        return a;
    }
}

static __inline__ u8 play_once(s32 snd, u16 prio) {
    s32 i;
    if (snd == 0x28C) {
        return 0;
    }
    for (i = 0; i < 0xE; i++) {
        if (g_PilotLines[i] == snd) {
            if (g_PilotLineSaid[i] != 0) {
                return 0;
            }
            g_PilotLineSaid[i] = 1;
            i = 0xE;
            break;
        }
    }
    if ((g_GameInfo.level != 0xF && snd == 0x104) || (g_GameInfo.level == 0xF && snd == 0x28C)) {
        Speech_Queue(snd, 0x78, 0.0f, prio);
    } else {
        Speech_Queue(snd, 0x73, 0.0f, prio);
    }
    g_LastPilotLine = snd;
    g_WarningTimer = 5.0f;
    return 1;
}

static __inline__ u8 check_shield(CraftDamageVars *p) {
    if (p->shield_t > 0.0f) {
        if (p->shield_t == 1.0f) {
            p->shield_t -= 0.01f;
        }
        return 1;
    }
    return 0;
}

s32 CraftFx_ApplyDamage(CraftDamageVars *craft, f32 damage) {
    craft->hp -= check_shield(craft) ? 0.0f : damage;
    if (craft->hp <= 0.0f) {
        Craft_Die((CraftDieSlot *)craft);
        craft_contrail_disable(0);
        return 1;
    }

    switch (craft->craft_id) {
    case CRAFT_XWING:
    case CRAFT_NABOO:
        if (g_RegenEnabled != 0 && (craft->hp / craft->max_hp) < 0.25f) {
                        play_once(pick_snd(0x28C, 0x272), 0);
                        play_once(pick_snd(0x28C, 0x104), 1);
            g_RegenEnabled = 0;
        } else {
            CraftFx_DamageSpeech(craft);
        }
        break;
    case CRAFT_YWING:
                if (!play_once(pick_snd(0x206, 0x122), 1)) {
                        if (!play_once(pick_snd(0x207, 0x123), 1)) {
                if (g_RegenEnabled != 0 && (craft->hp / craft->max_hp) < 0.25f) {
                                        play_once(pick_snd(0x28C, 0x272), 0);
                                        play_once(pick_snd(0x28C, 0x104), 1);
                    g_RegenEnabled = 0;
                } else {
                    CraftFx_DamageSpeech(craft);
                }
            }
        }
        break;
    case CRAFT_AWING:
                if (!play_once(pick_snd(0x208, 0x124), 1)) {
            CraftFx_DamageSpeech(craft);
        }
        break;
    case CRAFT_FALCON:
                if (!play_once(pick_snd(0x28C, 0x132), 1)) {
            CraftFx_DamageSpeech(craft);
        }
        break;
    default:
        CraftFx_DamageSpeech(craft);
        break;
    }
    return 0;
}

static __inline__ void Craft_PlayForceEffect(CraftVars *cv, s32 effect) {
    if (!(g_GameInfo.flags & 0x60) && g_LoopMode == 0) {
        if (cv->ffPrio <= effect || !get_pad_record_active_flag((u8)cv->player)) {
            if (cv->ffHandle != -1) {
                sync_acquire_release_cycle(cv->ffHandle);
            }
            cv->ffHandle = pad_press_record_author((u8)cv->player, &g_CraftFFParams[effect]);
            if (cv->ffHandle != -1) {
                cv->ffPrio = effect;
            }
        }
    }
}

static __inline__ void Craft_SayHitComment(void) {
    s32 r = Rand_Next() & 3;
    if (r >= 3) {
        r = 2;
    }
    Speech_Queue((g_GameInfo.level != 0xF) ? (r + 0x116) : (r + 0x1FE), 0x73, 0.0f, 0x30);
}

static __inline__ u8 Craft_InCrashGrace(CraftVars *cv) {
    u8 grace = 0;
    if (cv->crashGrace > 0.0f) {
        grace = 1;
        if (cv->crashGrace == 1.0f) {
            cv->crashGrace -= 0.01f;
        }
    }
    return grace;
}

static __inline__ void Craft_PlayCrashSound(CraftVars *cv, s32 heavy) {
    if (heavy) {
        sndAddEmitter(0, &cv->body.pos, &cv->body.vel, 20.0f, 0.2f, 0, 0x3D, 0x7A, 0x28);
    } else {
        sndAddEmitter(0, &cv->body.pos, &cv->body.vel, 24.0f, 0.2f, 0, 0xB, 0x73, 0x28);
    }
}

static __inline__ void Craft_PlayWindSound(CraftVars *cv) {
    sndAddEmitter(0, &cv->body.pos, &cv->body.vel, 24.0f, 0.5f, 0, 0x21, 0x7E, 0x32);
}

static __inline__ void Mtx_SetUniformScale(Matrix3x4 *m, f32 s) {

    hal_MtxSetScale(m, s, s, s);
}

void Craft_Fly(CraftVars *cv, f32 dt) {
    Vec3f a;
    Vec3f b;
    Vec3f moveFwd;
    Matrix4x4 rot;
    Vec3f fwd;
    Vec3f levelUp;
    Vec3f levelLeft;
    Vec3f right;
    Matrix3x4 scaleMtx;
    u8 padStack[0x60];
    f32 pitch0;
    f32 yaw0;
    f32 roll0;
    u8 autoLevel;
    u8 groundHit;
    u8 rightDown;
    ObjBody *body;
    f32 bankPull;
    f32 turnIn;
    f32 pitchIn;
    Matrix3x4 *m;
    f32 yawRate;
    f32 rollRate;
    f32 pitchRate;
    f32 bank;
    f32 pitchDeg;
    f32 bankTarget;
    f32 rollStep;
    f32 scaledTurn;

    autoLevel = 0;
    rightDown = 0;
    body = &cv->body;
    bankPull = 0.0f;
    bankTarget = 0.0f;
    rollStep = 0.0f;

    if (g_LoopMode == 7) {
        return;
    }

    if (cv->crashGrace > 0.0f && cv->crashGrace < 1.0f) {
        cv->crashGrace -= dt;
        if (cv->crashGrace < 0.0f) {
            cv->crashGrace = 0.0f;
        }
    }

    if (cv->deadzoneX < fabs(g_CtrlAxes[cv->player][0])) {
        turnIn = g_CtrlAxes[cv->player][0] - ((g_CtrlAxes[cv->player][0] > 0.0f) ? cv->deadzoneX : -cv->deadzoneX);
    } else {
        turnIn = 0.0f;
    }
    if (cv->deadzoneY < fabs(g_CtrlAxes[cv->player][1])) {
        pitchIn = g_CtrlAxes[cv->player][1] - ((g_CtrlAxes[cv->player][1] > 0.0f) ? cv->deadzoneX : -cv->deadzoneY);
    } else {
        pitchIn = 0.0f;
    }

    if (F5_PTR_GET(g_Viewports[cv->player].cam, CamState)->mode == 2 || F5_PTR_GET(g_Viewports[cv->player].cam, CamState)->mode == 3) {
        turnIn *= 0.85f;
        pitchIn *= 0.85f;
    }
    if (!(g_GameInfo.playerCtrlFlags[cv->player] & 0x40)) {
        switch (cv->craftType) {
            case CRAFT_VWING:
            case CRAFT_SPEEDER:
                break;
            default:
                turnIn = (f32)((f64)turnIn * fabs(turnIn));
                pitchIn = (f32)((f64)pitchIn * fabs(pitchIn));
                break;
        }
    }

    m = &g_Players[cv->player].orient;
    if (g_WarningTimer > 0.0f) {
        g_WarningTimer -= dt;
    }

    if (g_PlayerDying != 0 && (F5_PTR_GET(g_Viewports[cv->player].cam, CamState)->flags & 0x80)) {
        return;
    }

    if (g_Players[cv->player].statusFlags & 8) {
        Sfx_DebrisHandler((CraftDebrisObj *)cv, dt);
        return;
    }
    if (g_Players[cv->player].statusFlags & 0x10) {
        Craft_UpdateCrashed((CraftCrashedObj *)cv, dt);
        return;
    }
    if (g_Players[cv->player].statusFlags & 0x20) {
        return;
    }
    if (g_Players[cv->player].statusFlags & 0x40) {
        cv->invulnTimer -= dt;
        if (cv->invulnTimer <= 0.0f) {
            cv->invulnDone = 1;
        }
    }

    if (!(cv->health <= 0.0f) && g_Difficulty != 3 && cv->health != cv->maxHealth && g_RegenEnabled != 0) {
        switch (cv->craftType) {
            case CRAFT_XWING:
            case CRAFT_YWING:
            case CRAFT_FALCON:
            case CRAFT_NABOO:
                cv->health += (cv->maxHealth / 180.0f) * dt;
                if (cv->health > cv->maxHealth) {
                    cv->health = cv->maxHealth;
                }
                break;
        }
    }

    yaw0 = cv->angles.x;
    pitch0 = cv->angles.y;
    roll0 = cv->angles.z;
    yawRate = 0.0f;
    rollRate = 0.0f;
    pitchRate = 0.0f;

    a.x = m->m[0];
    a.y = m->m[3];
    a.z = m->m[6];
    b.x = 0.0f;
    b.y = -1.0f;
    b.z = 0.0f;
    if (three_component_dot_product(&a, &b) > 0.0f) {
        rightDown = 1;
    }

    scaledTurn = turnIn * cv->turnScale;
    if ((g_GameInfo.playerCtrlFlags[cv->player] & 0x01000000) && (g_PadStates[cv->player][0] & g_CtrlBindings[cv->player].viewMask)) {
        rollRate = scaledTurn * cv->rollGain * cv->bankTurnGain;
        if (cv->craftType == 0 || cv->craftType == 5) {
            rollRate *= 1.2f;
        }
    } else {
        rollRate -= -scaledTurn * cv->rollGain * cv->bankTurnGain;
    }

    if (!(g_GameInfo.playerCtrlFlags[cv->player] & 0x01000000) || !(g_PadStates[cv->player][0] & g_CtrlBindings[cv->player].viewMask)) {
        scaledTurn = turnIn * cv->turnScale;
        yawRate -= scaledTurn * cv->yawGain * cv->turnScale;
        switch (cv->craftType) {
            case CRAFT_XWING:
            case CRAFT_YWING:
            case CRAFT_AWING:
            case CRAFT_FALCON:
            case CRAFT_TIE:
            case CRAFT_T16:
            case CRAFT_NABOO:
                levelUp.x = 0.0f;
                levelUp.y = 1.0f;
                levelUp.z = 0.0f;
                fwd.x = m->m[2];
                fwd.y = m->m[5];
                fwd.z = m->m[8];
                hal_VecCross(&levelLeft, &levelUp, &fwd);
                hal_VecNormalize(&levelLeft);
                hal_VecCross(&levelUp, &fwd, &levelLeft);
                hal_VecNormalize(&levelUp);
                right.x = m->m[0];
                right.y = m->m[3];
                right.z = m->m[6];
                bank = (-math_scalar_util(three_component_dot_product(&right, &levelUp)) * 180.0f) / 3.1415927f;
                if (fabs(bank) >= cv->bankLimit) {
                    yawRate *= 0.5f;
                }
                bankPull = (f32)(fabs(yawRate) * (f64)dt);
                bankPull = (f32)((f64)bankPull * (fabs(turnIn) * 2.5 * (fabs(bank) / (f64)cv->bankLimit)));
                break;
        }
        if (yawRate < 0.0f) {
            if (rightDown) {
                yawRate *= 0.5f;
                rollRate *= 1.5f;
            }
        } else if (!rightDown) {
            yawRate *= 0.5f;
            rollRate *= 1.5f;
        }
    }

    if ((rightDown && turnIn > 0.0f) || (!rightDown && turnIn < 0.0f)) {
        bankPull = 0.0f;
    }

    {
        f32 pitchDelta = (cv->pitchGain * cv->turnScale) * -(pitchIn * cv->turnScale);
        if (g_GameInfo.playerCtrlFlags[cv->player] & 4) {
            pitchDelta = -pitchDelta;
        }
        pitchRate += pitchDelta;
    }

    cv->angles.z += cv->rollImpulse;
    if (cv->rollImpulse > 0.0f) {
        cv->rollImpulse -= cv->rollImpulseDecay;
        if (cv->rollImpulse < 0.0f) {
            cv->rollImpulse = 0.0f;
        }
    } else {
        cv->rollImpulse += cv->rollImpulseDecay;
        if (cv->rollImpulse > 0.0f) {
            cv->rollImpulse = 0.0f;
        }
    }
    cv->angles.y += cv->pitchImpulse;
    if (cv->pitchImpulse > 0.0f) {
        cv->pitchImpulse -= cv->pitchImpulseDecay;
        if (cv->pitchImpulse < 0.0f) {
            cv->pitchImpulse = 0.0f;
        }
    } else {
        cv->pitchImpulse += cv->pitchImpulseDecay;
        if (cv->pitchImpulse > 0.0f) {
            cv->pitchImpulse = 0.0f;
        }
    }

    if (!(g_Players[cv->player].statusFlags & 2)) {
        cv->yawRate = yawRate;
        cv->pitchRate = pitchRate;
        cv->rollRate = rollRate;
    }
    cv->yawRate *= dt;
    cv->pitchRate *= dt;
    cv->rollRate *= dt;

    a.x = m->m[2];
    a.y = m->m[5];
    a.z = m->m[8];
    a.y = 0.0f;
    Vec_SafeNormalize(&a);
    b.x = m->m[2];
    b.y = m->m[5];
    b.z = m->m[8];
    pitchDeg = 90.0f - math_scalar_util(three_component_dot_product(&a, &b)) * 57.29578f;

    if (!(g_GameInfo.playerCtrlFlags[cv->player] & 1)) {
        g_AutoPitchActive = 0;
    } else if (pitchIn == 0.0f && turnIn == 0.0f && !(g_PadStates[cv->player][0] & g_CtrlBindings[cv->player].viewMask)) {
        if (fabs(pitchDeg) > 60.0) {
            if (m->m[5] < 0.0f || g_GameInfo.level == 0xA) {
                g_AutoPitchActive = 1;
            }
        }
        if (fabs(pitchDeg) < 0.5) {
            g_AutoPitchActive = 0;
        }
    } else {
        g_AutoPitchActive = 0;
    }

    if ((g_GameInfo.playerCtrlFlags[cv->player] & 2) && pitchIn == 0.0f && turnIn == 0.0f) {
        if (g_GameInfo.playerCtrlFlags[cv->player] & 0x01000000) {
            if (g_PadStates[cv->player][0] & g_CtrlBindings[cv->player].viewMask) {
                autoLevel = 0;
            } else {
                autoLevel = 1;
            }
        } else {
            autoLevel = 1;
        }
    }
    if (!(g_GameInfo.playerCtrlFlags[cv->player] & 0x01000000)) {
        if (pitchIn == 0.0f && turnIn == 0.0f) {
            autoLevel = 1;
        } else {
            autoLevel = 0;
        }
    }
    if (fabs(pitchDeg) >= 75.0) {
        autoLevel = 0;
    }
    if (fabs(pitchDeg) >= 60.0) {
        cv->yawRate = 0.0f;
    }
    if (fabs(pitchDeg) >= 45.0) {
        bankPull = (f32)((f64)bankPull * (1.0 - (fabs(pitchDeg) - 45.0) / 45.0));
    }
    cv->pitchRate -= bankPull;

    Craft_SteerInBounds(cv, dt);
    Craft_LimitAltitude(cv, dt, &pitch0, &yaw0, &roll0, &g_AutoPitchActive, &autoLevel);

    if (g_Players[cv->player].statusFlags & 2) {
        g_AutoPitchActive = 1;
        autoLevel = 1;
    } else if (g_PadStates[cv->player][0] & g_CtrlBindings[cv->player].lookMask) {
        cv->yawRate = 0.0f;
        cv->pitchRate = 0.0f;
        cv->rollRate = 0.0f;
    }
    cv->pitchRate += cv->pitchImpulse;
    cv->rollRate += cv->rollImpulse;

    levelUp.x = 0.0f;
    levelUp.y = 1.0f;
    levelUp.z = 0.0f;
    fwd.x = m->m[2];
    fwd.y = m->m[5];
    fwd.z = m->m[8];
    hal_VecCross(&levelLeft, &levelUp, &fwd);
    hal_VecNormalize(&levelLeft);
    hal_VecCross(&levelUp, &fwd, &levelLeft);
    hal_VecNormalize(&levelUp);
    right.x = m->m[0];
    right.y = m->m[3];
    right.z = m->m[6];
    bank = (-math_scalar_util(three_component_dot_product(&right, &levelUp)) * 180.0f) / 3.1415927f;

    Craft_ApplyKnockback(cv, dt);

    a = cv->body.fwd;
    switch (Craft_Collide(cv, dt, &pitch0, &yaw0, &roll0, &groundHit)) {
        case CRAFT_COLL_GLANCE:
            g_AutoPitchActive = 0;
            if (!(g_GameInfo.playerCtrlFlags[cv->player] & 0x800000) && !(g_Players[cv->player].statusFlags & 0x78)) {
                cv->health = cv->health - (Craft_InCrashGrace(cv) ? 0.0f : 20.0f);
                if (cv->health <= 0.0f) {
                    if (groundHit == 0) {
                        Craft_Explode(cv, groundHit);
                        Craft_SayHitComment();
                    } else {
                        Craft_Die(cv);
                    }
                    craft_contrail_disable(0);
                } else if (groundHit == 0) {
                    Craft_PlayCrashSound(cv, 1);
                    Craft_PlayForceEffect(cv, 7);
                } else {
                    f32 d = three_component_dot_product(&a, &cv->body.fwd);
                    if (d > 0.9961946f) {
                        Craft_PlayForceEffect(cv, 4);
                    } else if (d > 0.9659258f) {
                        Craft_PlayForceEffect(cv, 5);
                    } else {
                        Craft_PlayForceEffect(cv, 6);
                    }
                    Craft_PlayCrashSound(cv, 0);
                }
            }
            break;
        case CRAFT_COLL_CRASH:
            g_AutoPitchActive = 0;
            Craft_PlayWindSound(cv);
            if (!(g_GameInfo.playerCtrlFlags[cv->player] & 0x800000) && !(g_Players[cv->player].statusFlags & 0x78)) {
                if (groundHit == 0) {
                    Craft_PlayCrashSound(cv, 1);
                } else {
                    Craft_PlayCrashSound(cv, 0);
                    if (World_GetSurfaceType(cv->body.pos.x, cv->body.pos.z, &g_HeightCache) != 1) {
                        cv->body.fwd.y = 0.0f;
                        hal_VecNormalize(&cv->body.fwd);
                        cv->body.up.x = 0.0f;
                        cv->body.up.y = 1.0f;
                        cv->body.up.z = 0.0f;
                        basis_orthonormalize(&cv->body);
                        pose_to_mtx34_scaled(&g_Players[cv->player].orient, &cv->body, 1.0f);
                        shadow_spawn_static_decal(&cv->body, 0.375f, 0.46875f, 0xC);
                    }
                }
                Craft_Explode(cv, groundHit);
                Craft_SayHitComment();
                craft_contrail_disable(0);
                basis_orthonormalize(&cv->body);
            }
            break;
    }

    if (cv->body.up.y < 0.0f) {
        bank = (rightDown ? 180.0f : -180.0f) - bank;
    }
    {
        f32 levelRoll = -bank * cv->levelRate;
        levelRoll *= dt;
        if (autoLevel && fabs(bank) > 0.1f) {
            cv->rollRate = levelRoll;
        }
        if (g_Players[cv->player].statusFlags & 2) {
            cv->rollRate = levelRoll;
        }
    }

    if (g_AutoPitchActive != 0) {
        a.x = m->m[2];
        a.y = m->m[5];
        a.z = m->m[8];
        a.y = 0.0f;
        Vec_SafeNormalize(&a);
        b.x = m->m[2];
        b.y = m->m[5];
        b.z = m->m[8];
        pitchDeg = 90.0f - math_scalar_util(three_component_dot_product(&a, &b)) * 57.29578f;
        if (cv->body.fwd.y < 0.0f) {
            cv->pitchRate = pitchDeg * cv->pitchRecoverRate * dt;
        } else {
            cv->pitchRate = -pitchDeg * cv->pitchRecoverRate * dt;
        }
    }

    bankTarget = bank + cv->rollRate;
    if (!(g_PadStates[cv->player][0] & g_CtrlBindings[cv->player].viewMask) &&
        (g_GameInfo.playerCtrlFlags[cv->player] & 0x01000000) &&
        !(g_Players[cv->player].statusFlags & 2) &&
        !(g_PadStates[cv->player][0] & g_CtrlBindings[cv->player].lookMask) &&
        fabs(m->m[5]) < 0.4f &&
        g_CtrlAxes[cv->player][1] < 0.5f) {
        bankTarget = -turnIn * cv->bankLimit * cv->bankTurnGain;
        if (turnIn != 0.0f) {
            rollStep = (f32)(fabs(bankTarget - bank) * (f64)dt);
            if (fabs(cv->rollRate) > rollStep) {
                cv->rollRate = rollStep;
            }
            cv->rollRate = fabsf(cv->rollRate);
            if (bankTarget > 0.0f) {
                if (bank > bankTarget) {
                    cv->rollRate = -cv->rollRate;
                }
            } else if (bank > bankTarget) {
                cv->rollRate = -cv->rollRate;
            }
        }
    }

    if ((!(g_GameInfo.playerCtrlFlags[cv->player] & 0x01000000) ||
         (!(g_Players[cv->player].statusFlags & 2) &&
          !(g_PadStates[cv->player][0] & g_CtrlBindings[cv->player].viewMask) &&
          !autoLevel)) &&
        cv->bankLimit <= fabs(bankTarget) &&
        ((rightDown && turnIn < 0.0f) || (!rightDown && turnIn > 0.0f)) &&
        (!(g_GameInfo.playerCtrlFlags[cv->player] & 0x01000000) || fabs(m->m[5]) < 0.3f)) {
        if (rightDown) {
            cv->rollRate = (f32)(((f64)cv->bankLimit - fabs(bank)) * (f64)dt);
        } else {
            cv->rollRate = (f32)(-((f64)cv->bankLimit - fabs(bank)) * (f64)dt);
        }
    }

    if (fabs(cv->yawRate) < 0.1f) {
        cv->yawRate = 0.0f;
    }
    if (fabs(cv->pitchRate) < 0.1f) {
        cv->pitchRate = 0.0f;
    }
    if (fabs(cv->rollRate) < 0.1f) {
        cv->rollRate = 0.0f;
    }

    cv->angles.x = yaw0 + cv->yawRate;
    cv->angles.x = float_fmod_wrap(cv->angles.x + 180.0f, 360.0f) - 180.0f;
    cv->angles.y = pitch0 + cv->pitchRate;
    cv->angles.y = float_fmod_wrap(cv->angles.y + 180.0f, 360.0f) - 180.0f;
    cv->angles.z = roll0 + cv->rollRate;
    cv->angles.z = float_fmod_wrap(cv->angles.z + 180.0f, 360.0f) - 180.0f;

    a.x = m->m[2];
    a.y = m->m[5];
    a.z = m->m[8];
    b.x = 0.0f;
    b.y = -1.0f;
    b.z = 0.0f;
    {
        f32 climb = math_scalar_util(three_component_dot_product(&a, &b)) * 57.29578f;
        if (climb > cv->pitchLimit && cv->pitchRate < 0.0f) {
            cv->pitchRate = 0.0f;
            cv->angles.y = pitch0;
        }
        if (climb < -cv->pitchLimit && cv->pitchRate > 0.0f) {
            cv->pitchRate = 0.0f;
            cv->angles.y = pitch0;
        }
    }

    switch (cv->craftType) {
        case CRAFT_VWING:
        case CRAFT_SPEEDER:
            mtx33_from_euler_deg(m, cv->angles.x, cv->angles.y, 0.0f);
            break;
        case CRAFT_XWING:
        case CRAFT_YWING:
        case CRAFT_AWING:
        case CRAFT_FALCON:
        case CRAFT_TIE:
        case CRAFT_T16:
        case CRAFT_NABOO:
        default:
            mtx33_from_euler_deg((Matrix3x4 *)&rot, cv->yawRate, cv->pitchRate, cv->rollRate);
            hal_MtxMul(m, (Matrix3x4 *)&rot, m);
            break;
    }
    switch (cv->craftType) {
        case CRAFT_VWING:
        case CRAFT_SPEEDER:
            mtx33_from_euler_deg((Matrix3x4 *)&rot, 0.0f, 0.0f, cv->angles.z);
            hal_MtxMul(m, (Matrix3x4 *)&rot, m);
            break;
    }

    moveFwd.x = m->m[2];
    moveFwd.y = m->m[5];
    moveFwd.z = m->m[8];
    Vec_SafeNormalize(&moveFwd);
    body->vel.x = cv->speed * moveFwd.x;
    body->vel.y = cv->speed * moveFwd.y;
    body->vel.z = cv->speed * moveFwd.z;
    body->fwd = moveFwd;
    L3d_CheckZone(body, dt, cv->zones);
    Vec_AddScaled(body, body, dt, &body->vel);
    body->up.x = m->m[1];
    body->up.y = m->m[4];
    body->up.z = m->m[7];

    {
        Matrix3x4 *om = &g_Players[cv->player].orient;
        om->m[9] = cv->body.pos.x;
        om->m[10] = cv->body.pos.y;
        om->m[11] = cv->body.pos.z;
        if (cv->craftType == 5) {
            Mtx_SetUniformScale(&scaleMtx, 0.021875f);
        } else {
            Mtx_SetUniformScale(&scaleMtx, 0.0125f);
        }
        hal_MtxMul(om, &scaleMtx, &F5_PTR_GET(cv->model, CraftModel)->local);
        {
            Vec3fSlot *anglesBase = (Vec3fSlot *)&g_Players[0].angles;
            anglesBase[cv->player].euler = cv->angles;
        }
    }
}

void Craft_ResetControls(CraftVars *craft) {
    g_CtrlKeyLatch_ovl0[craft->player] |= g_CtrlBindings[craft->player].btnMask0;
    g_CtrlKeyLatch_ovl0[craft->player] |= g_CtrlBindings[craft->player].btnMask2;
    g_CtrlKeyLatch_ovl0[craft->player] |= g_CtrlBindings[craft->player].btnMask1;
    g_CtrlKeyLatch_ovl0[craft->player] |= g_CtrlBindings[craft->player].btnMask15;
}

void Craft_InitSpeed(CraftInitVars *craft) {
    f32 grace;
    s32 objId;

    g_WarningTimer = 0.0f;
    g_LastPilotLine = -1;
    craft->velXBits = 0;
    craft->velYBits = 0;
    craft->velZBits = 0;
    g_RegenEnabled = 1;
    if (!(g_Players[craft->player].statusFlags & 0x40)) {
        craft->weaponMode = 2;
        craft->invulnTimer = 0.0f;
        craft->boostTimer = 0;
        craft->attachedList = 0xFFFFU;
    } else {
        craft->invulnTimer = 2.0f;
    }
    if (craft->attachedList != 0xFFFF) {
        do {
            objId = Ref_GetId(craft->attachedList) & 0xFFFF;
            if (objId == 0xFFFF) {
                break;
            }
            actor_destroy(objId);
        } while (1);
        List_Free(craft->attachedList);
        craft->attachedList = 0xFFFFU;
    }
    if (craft->scrapeActive != 0) {
        craft->scrapeActive = 0U;
        _sndRemoveEmitter(craft->scrapeEmitter);
    }
    craft->attachedList = actor_list_alloc_node(0);
    if (g_GameInfo.playerCtrlFlags[craft->player] & 0x200) {
        craft->damageScale = 2.0f;
    } else {
        craft->damageScale = 1.0f;
    }
    grace = 0.0f;
    if (g_SavedCheatFlags & 0x10000) {
        grace = 1.0f;
    }
    craft->crashGrace = grace;
    craft->crashState = 0;
    craft->deathTimerBits = 0;
    craft->boostState = 0;
    Camera_Setup(craft->player, craft->craftType, (s32)F5_PTR_ADDR(&craft->pos));
    g_GroundPitchBlend = 0.0f;
    g_GroundRollBlend = 0.0f;
    craft->impulseZBits = 0;
    craft->impulseYBits = 0;
    craft->impulseXBits = 0;
    g_LoopFlags &= ~0x100;
    Craft_ResetControls((CraftVars *)craft);
    Craft_ResetGlobals();

    switch (craft->craftType) {
    case CRAFT_VWING:
    case CRAFT_SPEEDER:
        g_GameInfo.playerCtrlFlags[craft->player] &= ~0x01000000;
        break;
    default:
        g_GameInfo.playerCtrlFlags[craft->player] |= 0x01000000;
        break;
    }

    craft_rumble_effects_init((CraftRumbleInit *)craft);
    g_AutoPitchActive = 0;
    craft->groundNormalValid = 0;
}

void Craft_OnHit(CraftVars *craft, CraftHitMsg *hit) {
    Vec3f hitDir;
    Msg20 wingmanMsg;
    Vec3f fxPos;
    f32 dy;
    f32 fxScale;
    f32 shakeScale;
    s32 playerIdx;
    s32 ffHandle;
    s32 newHandle;
    Vec3f *hitPos;

    hitPos = F5_PTR_GET(hit->hitPos, Vec3f);
    if (g_PlayerDying == 0 && g_MissionOver == 0) {
        playerIdx = craft->player;
        if (!(g_GameInfo.playerCtrlFlags[playerIdx] & 0x800000) && !(g_Players[playerIdx].statusFlags & 0x78)) {
            if (hitPos != NULL) {
                sndAddEmitter(0, &craft->body.pos, &craft->body.vel, 24.0f, 0.6f, 0, 0x1A, 0x7F, 0x5A);
                switch (craft->craftType) {
                case CRAFT_XWING:
                case CRAFT_AWING:
                case CRAFT_NABOO:
                    fxScale = 0.2f;
                    break;
                case CRAFT_VWING:
                case CRAFT_SPEEDER:
                case CRAFT_TIE:
                    fxScale = 0.3f;
                    break;
                case CRAFT_YWING:
                case CRAFT_T16:
                    fxScale = 0.55f;
                    break;
                case CRAFT_FALCON:
                    fxScale = 0.8f;
                    break;
                }
                switch (hit->shotType) {
                case SHOT_MISSILE:
                case SHOT_AI_MISSILE:
                case SHOT_TORPEDO:
                    fx_predict_position(hitPos, 0, &fxPos, -0.1f);
                    ion_spark_spawn(&fxPos, fxScale * 0.6f);
                    break;
                case SHOT_ION:
                    fx_predict_position(hitPos, 0, &fxPos, -0.1f);
                    spark_arc_actor_spawn(&fxPos, 0xFFFF, fxScale * 0.5f, 0);
                    break;
                default:
                    fx_predict_position(hitPos, 0, &fxPos, -0.1f);
                    Sfx_SpawnSmokePuff(&fxPos, fxScale * 0.04f, 0.02f);
                    break;
                }
            }
            CraftFx_ApplyDamage((CraftDamageVars *)craft, (f32)(s32)hit->damage);
            shakeScale = (f32)(s32)hit->damage / 20.0f;
            if (shakeScale > 1.0f) {
                shakeScale = 1.0f;
            }
            if (shakeScale < 0.0f) {
                shakeScale = 0.0f;
            }
            if (!(g_GameInfoFlags[0] & 0x60) && g_LoopMode == 0 && (g_LoopMode >= craft->ffPrio || !get_pad_record_active_flag(F5_U32_B3(&craft->player)))) {
                ffHandle = craft->ffHandle;
                if (ffHandle != -1) {
                    sync_acquire_release_cycle(ffHandle);
                }
                newHandle = pad_press_record_author(F5_U32_B3(&craft->player), g_CraftFFParams);
                craft->ffHandle = newHandle;
                if (newHandle != -1) {
                    craft->ffPrio = 0;
                }
            }
            if (hitPos != NULL) {
                hitDir.x = craft->body.pos.x - hitPos->x;
                dy = craft->body.pos.y - hitPos->y;
                hitDir.y = dy;
                hitDir.z = craft->body.pos.z - hitPos->z;
                if ((dy > 0.0f && craft->body.up.y > 0.0f) || (dy < 0.0f && craft->body.up.y < 0.0f)) {
                    craft->pitchImpulse += craft->pitchImpulseScale * shakeScale;
                } else {
                    craft->pitchImpulse -= craft->pitchImpulseScale * shakeScale;
                }
                Vec_SafeNormalize(&hitDir);
                if (three_component_dot_product(&hitDir, &craft->body.fwd) > 0.0f) {
                    craft->rollImpulse += craft->rollImpulseScale * shakeScale;
                } else {
                    craft->rollImpulse -= craft->rollImpulseScale * shakeScale;
                }
                Cockpit_HitShake(craft, &hitDir, shakeScale);
            }
            SongMgr_Stub2(0, 0);
            wingmanMsg.eventId = 0xB;
            actor_send_msg(g_ObjListWingmen, 9, &wingmanMsg);
        }
    }
}

void craft_play_force_effect(CraftRec *craft, s32 effect) {
    s32 res;

    if ((g_GameInfoFlags[0] & 0x60) != 0) {
        return;
    }
    if (g_LoopMode != 0) {
        return;
    }
    if (effect < craft->rec_prio && (get_pad_record_active_flag(F5_U32_B3(&craft->player)) & 0xFF) != 0) {
        return;
    }
    if (craft->rec_handle != -1) {
        sync_acquire_release_cycle(craft->rec_handle);
    }
    res = pad_press_record_author(F5_U32_B3(&craft->player), &g_CraftFFParams[effect]);
    craft->rec_handle = res;
    if (res != -1) {
        craft->rec_prio = effect;
    }
}

void Craft_StopForceEffects(CraftVars *craft) {
    s32 handle;

    handle = craft->ffHandle;
    if (handle != -1) {
        sync_acquire_release_cycle(handle);
        craft->ffHandle = -1;
    }
}

void Craft_SayWarning(s32 speechId, s32 prio) {
    if ((speechId != g_LastPilotLine) && (speechId != 0x28C)) {
        Speech_Queue(speechId, 0x73, 0.0f, (u16)(prio & 0xFFFF));
        g_LastPilotLine = speechId;
        g_WarningTimer = 5.0f;
    }
}

s32 Craft_SayOnce(s32 speechId, u16 prio) {
    s32 i;
    s32 *p;
    u8 *q;
    if (speechId == 0x28C) {
        return 0;
    }
    i = 0;
    do { p = g_PilotLines; } while (0);
    do { do { q = g_PilotLineSaid; } while (0); } while (0);
    {
    s32 one = (s32)(1U | (((u32)p << 1) & 1U));
loop:
    if (p[i] == speechId) {
        if (*F5_PTR(u8, (u32)i + F5_PTR_ADDR(q)) == 0) {
            *F5_PTR(u8, (u32)i + F5_PTR_ADDR(q)) = one;
            goto found;
        }
        return 0;
    }
    i++;
    if (i < 0xE) {
        goto loop;
    }
    }
found:
    if ((g_GameInfo.level != 0xF && speechId == 0x104) || (g_GameInfo.level == 0xF && speechId == 0x28C)) {
        Speech_Queue(speechId, 0x78, 0.0f, prio);
    } else {
        Speech_Queue(speechId, 0x73, 0.0f, prio);
    }
    g_LastPilotLine = speechId;
    g_WarningTimer = 5.0f;
    return 1;
}

void Craft_ResetSayOnce(s32 speechId) {
    s32 i;
    s32 *p;
    u8 *q;

    if (speechId == 0x28C) {
        return;
    }
    i = 0;
    p = g_PilotLines;
    q = g_PilotLineSaid;
loop:
    if (p[i] == speechId) {
        *F5_PTR(u8, (u32)i + F5_PTR_ADDR(q)) = 0;
        return;
    }
    i++;
    if (i < 14) {
        goto loop;
    }
}

void Craft_SetKnockback(s32 player, Vec3f *impulse) {
    g_Players[(u8)player].knockback = *impulse;
}

void Craft_FreeAttached(CraftVars *craft) {
    s32 objId;

    if (craft->attachedList != 0xFFFF) {
        do {
            objId = Ref_GetId(craft->attachedList) & 0xFFFF;
            if (objId == 0xFFFF) {
                break;
            }
            actor_destroy(objId);
        } while (1);
        List_Free(craft->attachedList);
        craft->attachedList = 0xFFFFU;
    }
    if (craft->scrapeActive != 0) {
        craft->scrapeActive = 0U;
        _sndRemoveEmitter(craft->scrapeEmitter);
    }
}

void Craft_TickWarningTimer(s32 unused, f32 dt) {
    if (g_WarningTimer > 0.0f) {
        g_WarningTimer -= dt;
    }
}

f32 Craft_GetMinHeight(void) {
    return g_CraftMinY;
}

void Craft_RegenShields(CraftShield *shield, f32 dt) {
    if (shield->cur <= 0.0f) {
        return;
    }
    if (g_Difficulty == 3) {
        return;
    }
    if (shield->cur == shield->max) {
        return;
    }
    if (g_RegenEnabled == 0) {
        return;
    }
    switch (shield->type) {
        case CRAFT_XWING:
        case CRAFT_YWING:
        case CRAFT_FALCON:
        case CRAFT_NABOO:
            shield->cur += (shield->max / 180.0f) * dt;
            if (shield->cur > shield->max) {
                shield->cur = shield->max;
            }
            break;
    }
}
