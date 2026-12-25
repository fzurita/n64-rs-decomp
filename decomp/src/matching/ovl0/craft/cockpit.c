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
    u16 *onPulse;
    u16 *offPulse;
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
    u8 pad3C[0x2A0 - 0x3C];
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
    u8 flag24C;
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
    void *targetCam;
    u8 padC4[0xD8 - 0xC4];
    f32 rollOffset;
    u8 padDC[0x3E0 - 0xDC];
} CamState;
typedef struct {
    u32 id;
    CamState *cam;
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
    s32 f60;
    s32 f64;
    s32 f68;
} NodeA1148;
typedef struct {
    u32 count;
    NodeA1148 **items;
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
    s32 model;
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
    s32 model;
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
    CraftModel *model;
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
    u8 pad138[4];
    f32 rollImpulse;
    f32 rollImpulseDecay;
    u8 pad144[8];
    f32 pitchImpulse;
    f32 pitchImpulseDecay;
    u8 pad154[0x2C];
    s16 invulnDone;
    u8 pad182[2];
    f32 invulnTimer;
    u8 pad188[0x38];
    s32 ffHandle;
    s32 ffPrio;
} CraftVars;
typedef struct {
    u8 level;
    u8 pad1[0xB];
    s32 playerCtrlFlags[1];
    s32 flags;
} GameInfo;
typedef struct {
    u8 pad0[6];
    u16 lookMask;
    u8 pad8[0x18];
    u16 viewMask;
    u16 pad22;
} CtrlBindings;
typedef struct {
    u8 pad0[0xC];
} ForceEffect;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 pad[0x18];
    u16 f1E;
    u8 pad2[4];
} BindA4;
typedef struct {
    u8 pad_0[0x28];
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
    u8 pad_B[0x7E];
    u8 scrapeActive;
} CraftInitVars;
typedef struct {
    u8 pad[0xC];
    s32 playerCtrlFlags[4];
} GameInfoCtrl;
typedef struct {
    u8 pad[0x18];
    s8 f18;
    u8 pad2[7];
} Msg20;
typedef struct {
    u8 pad_0[0x4];
    u16 shotType;
    u16 damage;
    Vec3f *hitPos;
} CraftHitMsg;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} PadRecEntry;
typedef struct {
    u8 pad0[0xBB];
    u8 pad_idx;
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
extern CamState *g_ViewCamera;
extern f32 g_CraftMinY;
extern f32 g_CraftMaxY;
extern f32 g_CtrlAxesPlayer0Y;
extern f32 g_GroundPitchBlend;
extern f32 g_GroundRollBlend;
extern s32 g_CurrentLevelId;
extern NodeList *g_TrigGrid;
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
extern void pad_record_flags_clear_by_channel(u8);
extern f32 math_scalar_util(f32);
extern f32 fabsf(f32);
extern f32 vec3_length(Vec3f *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void sndUpdateEmitter(void *, Vec3f *, Vec3f *, s32);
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
extern void glow_pulse_spawn_simple(Vec3f *, u16, f32, f32, f32);
extern void water_splash_spawn(Vec3f *, f32, f32, f32, f32, f32);
extern void Speeder_NotifyCableCut(void);
extern void actor_entry_mark_dead(void *);
extern void hud_target_visibility(void);
extern void actor_list_add(u16, void *);
extern void Camera_StartDeathView(CraftDieSlot *);
extern u16 debris_trail_emitter_create(u16, Vec3f *, f32, f32, f32);
extern void Vec_Scale(Vec3f *, f32, Vec3f *);
extern void craft_contrail_disable(s32);
extern f32 float_fmod_wrap(f32, f32);
extern void L3d_CheckZone(ObjBody *, f32, u8 *);
extern s32 Camera_Setup();
extern s32 actor_send_msg(u16, s32, Msg20 *);
extern s32 Sfx_SpawnSmokePuff(Vec3f *, f32, f32);
extern s32 spark_arc_actor_spawn(Vec3f *, u16, f32, s32);
extern s32 fx_predict_position(Vec3f *, s32, Vec3f *, f32);
extern void Cockpit_HitShake(void *, Vec3f *, f32);
extern void SongMgr_Stub2(s32, s32);

void craft_rumble_effects_init(CraftRumbleInit *arg0) {
    extern RumbleParams g_CraftFFParams[13];

    s32 i;
    s32 j;
    f32 f1;
    f32 f2;

    pad_controllers_reset_all();
    pad_record_flags_clear_by_channel(((u8 *)arg0)[0xBB]);
    arg0->ffPrio = 0;
    arg0->ffHandle = -1;

    for (i = 0; i < 13; i++) {
        g_CraftFFParams[i].duration = g_craft_rumble_duration[arg0->player];
        g_CraftFFParams[i].stepCount = g_craft_rumble_step_count[arg0->player];
        g_CraftFFParams[i].onPulse = g_CraftRumbleOnTable[i];
        g_CraftFFParams[i].offPulse = g_CraftRumbleOffTable[i];
        f1 = g_craft_rumble_on_pulse[i];
        f2 = g_craft_rumble_off_pulse[i];
        for (j = 0; j < g_craft_rumble_step_count[arg0->player]; j++) {
            g_CraftRumbleOnTable[i][j] = (u16)(u32)f1;
            g_CraftRumbleOffTable[i][j] = (u16)(u32)f2;
            f1 *= 1.1f;
            f2 *= 0.9f;
        }
    }
}

void Craft_SteerInBounds(CraftSteerState *arg0, f32 arg1) {
    extern OrientSlot g_PlayerOrientMtx[];
    extern f32 three_component_dot_product(Vec3f *, Vec3f *);
    extern void Vec_SafeNormalize(Vec3f *);

    Vec3f v1;
    Vec3f v2;
    Vec3f *pos;
    OrientSlot *slot;
    f32 dist;
    f32 dot;
    f32 ang;
    f32 cross;

    pos = &arg0->pos;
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

    slot = &g_PlayerOrientMtx[arg0->player];
    v1.x = slot->row0[0];
    v1.y = slot->row1[0];
    v1.z = slot->row2[0];

    v2.x = 0.0f;
    v2.z = 0.0f;
    v2.y = -1.0f;

    dot = three_component_dot_product(&v1, &v2);
    {
        f32 tmp = math_scalar_util(dot) * 57.295780181884766f;
        do {
            do {
                ang = fabsf(tmp);
            } while (0);
        } while (0);
    }

    if (dist > 0.0f) {
        arg0->statusFlags |= 2;
        v1.x = g_LevelCentre.x - pos->x;
        v1.y = g_LevelCentre.y - pos->y;
        v1.z = g_LevelCentre.z - pos->z;
        v1.y = 0.0f;
        Vec_SafeNormalize(&v1);
        v2 = arg0->fwd;
        v2.y = 0.0f;
        Vec_SafeNormalize(&v2);
        dot = three_component_dot_product(&v2, &v1);
        cross = v1.x * v2.z - v1.z * v2.x;
        if (dot < 0.9961946f && ang < 10.0f) {
            f32 diff = 90.0f - math_scalar_util(dot) * 57.295780181884766f;
            if (cross < 0.0f) {
                arg0->yawRate = diff * arg1;
            } else {
                arg0->yawRate = -(diff * arg1);
            }
        }
    } else {
        arg0->statusFlags &= ~2;
    }
}

void Craft_ResetGlobals(void) {
    extern s32 g_PilotLines[];
    extern u8 g_PilotLineSaid[];
    extern u8 g_GameInfo;

    s32 i;

    for (i = 0; i < 14; i++) {
        g_PilotLineSaid[i] = 0;
    }
    g_PilotLines[0] = (g_GameInfo != 0xF) ? 0x104 : 0x28C;
    g_PilotLines[1] = (g_GameInfo != 0xF) ? 0x272 : 0x28C;
    g_PilotLines[2] = (g_GameInfo != 0xF) ? 0x134 : 0x28C;
    g_PilotLines[3] = (g_GameInfo != 0xF) ? 0x122 : 0x206;
    g_PilotLines[4] = (g_GameInfo != 0xF) ? 0x123 : 0x207;
    g_PilotLines[5] = (g_GameInfo != 0xF) ? 0x124 : 0x208;
    g_PilotLines[6] = (g_GameInfo != 0xF) ? 0x12B : 0x20F;
    g_PilotLines[7] = (g_GameInfo != 0xF) ? 0x12E : 0x212;
    g_PilotLines[8] = (g_GameInfo != 0xF) ? 0x12F : 0x213;
    g_PilotLines[9] = (g_GameInfo != 0xF) ? 0x12D : 0x211;
    g_PilotLines[10] = (g_GameInfo != 0xF) ? 0x130 : 0x214;
    g_PilotLines[11] = (g_GameInfo != 0xF) ? 0x131 : 0x28C;
    g_PilotLines[12] = (g_GameInfo != 0xF) ? 0x132 : 0x28C;
    g_PilotLines[13] = (g_GameInfo != 0xF) ? 0x133 : 0x28C;
}

void CraftFx_DamageSpeech(void *arg0) {
    extern s32 Rand_Next(void);
    extern void Speech_Queue(s32, u8, f32, u16);
    extern u8 g_GameInfo;

    f32 temp_f0;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f0_2;
    s32 var_s0;

    var_s0 = g_LastPilotLine;
    if (!(g_WarningTimer > 0.0f) && !(((f32) (Rand_Next() & 0x3F) * 0.015625f) >= 0.5f)) {
        while (var_s0 == g_LastPilotLine) {
            if (g_GameInfo != 0xF) {
                var_s0 = g_HitLines[(s32) ((f32) (Rand_Next() & 0x3F) / 10.666667f)];
            } else {
                var_s0 = g_HitLines15[(s32) ((f32) (Rand_Next() & 0x3F) / 10.666667f)];
            }
        }
        switch (*(u16 *)((s8 *)(arg0) + (0xB4))) {
        case CRAFT_XWING:
        case CRAFT_YWING:
        case CRAFT_NABOO:
            if (g_RegenEnabled == 1) {
                if ((((f32) (Rand_Next() & 0x3F) * 0.015625f) < 0.2f) && (g_LastPilotLine != 0x112) && (((*(f32 *)((s8 *)(arg0) + (0xC0))) / (*(f32 *)((s8 *)(arg0) + (0xC4)))) > 0.25f)) {
                    var_s0 = 0x112;
                    g_LastPilotLine = 0x112;
                    break;
                }
                if (((f32) (Rand_Next() & 0x3F) * 0.015625f) < 0.1f) {
                    do {
                        temp_f0 = (f32) (Rand_Next() & 0x3F) * 0.03125f;
                        var_s0 = (s32)((g_GameInfo != 0xF) ? (temp_f0 + 265.0f) : (temp_f0 + 652.0f));
                    } while (var_s0 == g_LastPilotLine);
                    if ((var_s0 != g_LastPilotLine) && (var_s0 != 0x28C)) {
                        Speech_Queue(var_s0, 0x73, 0.0f, 0);
                        g_LastPilotLine = var_s0;
                        g_WarningTimer = 5.0f;
                    }
                    g_LastPilotLine = var_s0;
                    temp_f2 = (f32) (Rand_Next() & 0x3F) * 0.03125f;
                    if (g_GameInfo != 0xF) {
                        var_f0_2 = temp_f2 + 620.0f;
                    } else {
                        var_f0_2 = temp_f2 + 652.0f;
                    }
                    var_s0 = (s32) var_f0_2;
                    break;
                } else if (((f32) (Rand_Next() & 0x3F) * 0.015625f) < 0.1f) {
                    var_s0 = 0x28C;
                    if (g_GameInfo != 0xF) {
                        var_s0 = 0x102;
                    }
                    g_LastPilotLine = var_s0;
                    break;
                }
                break;
            }
        default:
            g_LastPilotLine = var_s0;
            break;
        }
        Speech_Queue(var_s0, 0x73, 0.0f, 1);
        g_WarningTimer = 5.0f;
    }
}

#define PLAY_RUMBLE(s, prio_val) \
    do { \
        s32 prio = (prio_val); \
        if ((g_GameInfoFlags & 0x60) == 0 && g_LoopMode == 0) { \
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
void Craft_ApplyKnockback(CraftKnockbackSlot *arg0, f32 arg1) {
    extern u8 get_pad_record_active_flag(u8);
    extern void sync_acquire_release_cycle(s32);
    extern s32 pad_press_record_author(u8, RumbleRec *);
    extern u32 g_GameInfoFlags;
    extern RumbleRec g_CraftFFParams[];

    f32 len;

    arg0->pos.x += arg0->impulse.x * arg1;
    arg0->pos.y += arg0->impulse.y * arg1;
    arg0->pos.z += arg0->impulse.z * arg1;

    if (arg0->impulse.x != 0.0f || arg0->impulse.y != 0.0f || arg0->impulse.z != 0.0f) {
        len = vec3_length(&arg0->impulse);
        if (len < 10.0f) {
            PLAY_RUMBLE(arg0, 3);
        } else if (len < 20.0f) {
            PLAY_RUMBLE(arg0, 2);
        } else {
            PLAY_RUMBLE(arg0, 1);
        }
    }
    arg0->impulse.x = arg0->impulse.y = arg0->impulse.z = 0.0f;
}

void Craft_PlayScrapeSound(CraftScrapeState *arg0) {
    extern s32 World_GetSurfaceType(f32, f32, void *);
    extern void sndAddEmitter(void *, void *, void *, f32, f32, s32, s32, s32, s32);
    extern PlayerCraft g_Players[];
    extern s32 g_HeightCache;

    s32 surf;

    if (arg0->flag24C != 0) {
        return;
    }
    if (g_LoopMode != 0) {
        return;
    }
    if ((g_Players[arg0->craft_idx].statusFlags & 1) == 0) {
        return;
    }
    arg0->flag24C = 1;
    surf = World_GetSurfaceType(arg0->pos_x, arg0->pos_z, &g_HeightCache);
    switch (surf) {
        case SURFACE_GROUND:
        default:
            sndAddEmitter(arg0->scrapeEmitter, &arg0->pos_x, &arg0->vel_x, 18.0f, 0.6f, 15, 125, 125, 80);
            break;
        case SURFACE_WATER:
            sndAddEmitter(arg0->scrapeEmitter, &arg0->pos_x, &arg0->vel_x, 18.0f, 0.6f, 15, 126, 125, 80);
            break;
    }
}

void Craft_LimitAltitude(CraftAltVars *cv, f32 dt, f32 *pitch, f32 *yaw, f32 *roll, u8 *autoPitch, u8 *autoLevel) {
    extern PlayerCraftOrient g_Players[];
    extern u8 g_HeightCache[];
    extern f32 g_CtrlAxes;
    extern void _sndRemoveEmitter(void *);
    extern f32 World_GetHeight(f32, f32, void *, s32);
    extern void hal_VecNormalize(Vec3f *);
    extern f32 three_component_dot_product(Vec3f *, Vec3f *);
    extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
    extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);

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
        if (g_LoopMode == 0 && (g_Players[cv->player].flags & 1)) {
            sndUpdateEmitter(&cv->emitter, &cv->pos, &cv->fwd, 0x7D);
        }
    }

    clearance = World_GetHeight(cv->pos.x, cv->pos.z, g_HeightCache, 0) - cv->pos.y;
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
            if (g_ViewCamera->mode != 3) {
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
        if (g_ViewCamera->mode != 3) {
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
            groundAhead = -World_GetHeightEx(probePos.x, probePos.z, g_HeightCache, &ground[0]);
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
            World_GetHeightEx(probePos.x, probePos.z, g_HeightCache, &ground[1]);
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
                f32 tmp;
                oldFwd.x = __sinf(*yaw * -0.01745329238474369f);
                oldFwd.y = 0.0f;
                oldFwd.z = __cosf(*yaw * -0.01745329238474369f);
                gp[0] = -math_scalar_util(three_component_dot_product(&cv->groundNormal[0], &oldFwd)) * 57.2957763671875f;
                gp[1] = -math_scalar_util(three_component_dot_product(&cv->groundNormal[1], &oldFwd)) * 57.2957763671875f;
                tmp = oldFwd.z;
                oldFwd.z = -oldFwd.x;
                oldFwd.x = tmp;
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
            if (fabs((f64)g_CtrlAxes) > (f64)0.2f) {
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

    g_Players[cv->player].orient_t.x = cv->pos.x;
    g_Players[cv->player].orient_t.y = cv->pos.y;
    g_Players[cv->player].orient_t.z = cv->pos.z;
}

NodeA1148 *Craft_FindCheckpoint(Vec3f *arg0) {
    Vec3f diff;
    f32 best_dist = 10000000.0f;
    NodeA1148 *best = NULL;
    u32 i;
    NodeA1148 *node;
    f32 d;

    for (i = 0; i < g_TrigGrid->count; i++) {
        node = g_TrigGrid->items[i];
        if (node->type == 2) {
            if ((node->f60 == 0 || g_ScriptFlags[node->f60 - 1] != 0) &&
                (node->f64 == 0 || g_GameCounters[node->f64 - 1] >= node->f68)) {
                diff.x = arg0->x - node->pos.x;
                diff.y = arg0->y - node->pos.y;
                diff.z = arg0->z - node->pos.z;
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

void Craft_PlaceAtStart(CraftStartObj *arg0, s32 arg1) {
    extern f32 World_GetHeight(f32, f32, s32 *, s32);
    extern void mtx43_decompose_pos_euler(OrientSlot *, Vec3f *, f32 *);
    extern void mtx33_from_euler_deg(OrientSlot *, f32, f32, f32);
    extern OrientSlot g_PlayerOrientMtx[];
    extern s32 g_HeightCache;

    Vec3f rot;
    SpawnNode *node;

    if (arg1 == 0 || (node = Craft_FindCheckpoint(arg1)) == NULL) {
        SpawnNode *node2 = Actor_Find("player_StartPosition");
        if (node2 != NULL) {
            arg0->pos.x = node2->pos.x;
            arg0->pos.y = node2->pos.y;
            arg0->pos.z = node2->pos.z;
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
            arg0->pos.x = world_hmap.min_x + (world_hmap.max_x - world_hmap.min_x) * 0.5f;
            arg0->pos.z = world_hmap.min_z + (world_hmap.max_z - world_hmap.min_z) * 0.5f;
            arg0->pos.y = World_GetHeight(arg0->pos.x, arg0->pos.z, &g_HeightCache, 0) - 10.0f;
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
        arg0->pos.x = node->pos.x;
        arg0->pos.y = node->pos.y;
        arg0->pos.z = node->pos.z;
        rot = node->rot;
    }
    mtx33_from_euler_deg(&g_PlayerOrientMtx[arg0->player], 0.0f, 0.0f, 0.0f);
    sincos_rotate_buffer_scaled(&g_PlayerOrientMtx[arg0->player], rot.x);
    rot_matrix_angle_neg_call(&g_PlayerOrientMtx[arg0->player], rot.y);
    rot_matrix_angle_fill(&g_PlayerOrientMtx[arg0->player], rot.z);
    g_PlayerOrientMtx[arg0->player].pos.x = arg0->pos.x;
    g_PlayerOrientMtx[arg0->player].pos.y = arg0->pos.y;
    g_PlayerOrientMtx[arg0->player].pos.z = arg0->pos.z;
    matrix_scatter_copy_orthonormalize(&arg0->pos, &g_PlayerOrientMtx[arg0->player]);
    mtx43_decompose_pos_euler(&g_PlayerOrientMtx[arg0->player], &rot, &arg0->eulerX);
    actor_entry_clear_dead(Obj_Get(arg0->obj_id));
}

static __inline__ void play_force(CraftExplodeSlot *arg0, s32 eff) {
    extern s32 pad_press_record_author(u8, void *);
    extern void sync_acquire_release_cycle(s32);
    extern u8 get_pad_record_active_flag(u8);
    extern s32 g_CraftFFParams[];
    extern s32 g_GameInfoFlags[1];

    if ((g_GameInfoFlags[0] & 0x60) == 0 && g_LoopMode == 0 &&
        (arg0->pad_rec_prio <= eff || !get_pad_record_active_flag(arg0->player))) {
        if (arg0->pad_rec != -1) {
            sync_acquire_release_cycle(arg0->pad_rec);
        }
        arg0->pad_rec = pad_press_record_author(arg0->player, (u8 *)g_CraftFFParams + eff * 12);
        if (arg0->pad_rec != -1) {
            arg0->pad_rec_prio = eff;
        }
    }
}

void Craft_Explode(CraftExplodeSlot *arg0, u8 arg1) {
    extern s32 Rand_Next(void);
    extern u16 actor_list_alloc_node(s32);
    extern void actor_destroy(u16);
    extern void List_Free(u16);
    extern u16 Ref_GetId(u16);
    extern void ion_spark_spawn(Vec3f *, f32);
    extern f32 World_GetHeight(f32, f32, s32 *, GroundInfo *);
    extern s32 World_GetSurfaceType(f32, f32, s32 *);
    extern void _sndRemoveEmitter(s32 *);
    extern PlayerExplodeEntry g_Players[];
    extern s32 g_HeightCache;
    extern Viewport g_Viewports[];

    Vec3f diff;
    Vec3f v;
    Vec3f p;
    Color4 color = { 0x9C, 0x52, 0x10, 0xFF };
    GroundInfo ground;
    u16 flags = g_Players[arg0->player].craft.status_flags;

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
        if (arg0->attached_list != 0xFFFF) {
            u16 id;
            while ((id = Ref_GetId(arg0->attached_list)) != 0xFFFF) {
                actor_destroy(id);
            }
            List_Free(arg0->attached_list);
            arg0->attached_list = 0xFFFF;
        }
        if (arg0->snd_active != 0) {
            arg0->snd_active = 0;
            _sndRemoveEmitter(&arg0->snd_handle);
        }
        arg0->attached_list = actor_list_alloc_node(0);
        World_GetHeight(arg0->pos.x, arg0->pos.z, &g_HeightCache, &ground);
        if (ground.y <= arg0->pos.y) {
            arg0->pos.y = ground.y - 0.125f;
        }
        arg0->vel_y = 0;
        g_LoopFlags |= 0x100;
        arg0->status_flags = (arg0->status_flags & 0xFFF6) | 0x190;
        arg0->timer = 0.5f;
        actor_entry_mark_dead(Obj_Get(arg0->obj_id));
        arg0->roll_rate = 0;
        cam = g_Viewports[arg0->player].cam;
        diff.x = arg0->pos.x - cam->pos.x;
        diff.y = arg0->pos.y - cam->pos.y;
        diff.z = arg0->pos.z - cam->pos.z;
        dist = vec3_length(&diff);
        if (g_Viewports[arg0->player].cam->mode == 3 ||
            ((cam->flags & 0x10) == 0 && cam->mode == 2 && dist < 0.75f)) {
            Camera_StartExplodeView(arg0);
        } else if (cam != &g_TrackCameraDeath[arg0->player]) {
            if ((cam->flags & 0x10) == 0) {
                Camera_StartExplodeView(arg0);
            } else if (cam->camType != 4 || cam->targetCam != &g_TrackCameraDeath[arg0->player]) {
                Camera_StartExplodeView(arg0);
            }
        }
        arg0->healthZero = 0;
        play_force(arg0, 0xC);
        World_GetHeight(arg0->pos.x, arg0->pos.z, &g_HeightCache, &ground);
        if (ground.y <= arg0->pos.y) {
            arg0->pos.y = ground.y - 0.125f;
        }
        if (arg0->snd_active != 0) {
            arg0->snd_active = 0;
            _sndRemoveEmitter(&arg0->snd_handle);
        }
        if (arg1 == 1 && World_GetSurfaceType(arg0->pos.x, arg0->pos.z, &g_HeightCache) == 1) {
            water_splash_spawn(&arg0->pos, 0.2f, 2.0f, 2.0f, 4.0f, 1.0f);
        } else {
            glow_pulse_spawn_simple(&arg0->pos, arg0->obj_id, 1.875f, 5.625f, 0.2f);
            shockwave_spawn(0x8002, &arg0->pos, NULL, NULL, 0.1875f, 1.875f, 1.0f, 0.6f);
            shockwave_spawn(0x8001, &arg0->pos, NULL, &color, 0.1875f, 1.875f, 1.0f, 0.4f);
            count = ((s16)Rand_Next() % 3) + 2;
            for (i = 0; i < count; i++) {
                f32 r = fabsf(((f32)(Rand_Next() & 0x7F) - 64.0f) / 21.333334f + 1.0f);
                ion_spark_spawn(&arg0->pos, r);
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
            Sfx_SpawnDebris(&arg0->pos, &v, a, b, c);
        }
    }
}

void Craft_Die(CraftDieSlot *arg0) {
    extern s32 pad_press_record_author(u8, void *);
    extern void sync_acquire_release_cycle(s32);
    extern u8 get_pad_record_active_flag(u8);
    extern s32 Rand_Next(void);
    extern f32 three_component_dot_product(Vec3f *, Vec3f *);
    extern void Speech_Queue(s32, u8, f32, u16);
    extern void _sndRemoveEmitter(s32 *);
    extern void Vec_SafeNormalize(Vec3f *);
    extern s32 g_CraftFFParams[];
    extern u8 g_GameInfo;
    extern s32 g_GameInfoFlags;
    extern PlayerDieEntry g_Players[];

    Vec3f horiz;
    Vec3f fwd;
    u16 flags = g_Players[arg0->player].craft.status_flags;

    if ((flags & 8) != 0) {
        return;
    }
    if ((flags & 0x10) != 0) {
        return;
    }
    if ((flags & 0x20) == 0) {
        f32 *ob = g_Players[0].craft.orient;
        u16 fire_id;
        horiz.x = ((f32 *)((u8 *)ob + arg0->player * sizeof(PlayerDieEntry)))[2];
        horiz.y = ((f32 *)((u8 *)ob + arg0->player * sizeof(PlayerDieEntry)))[5];
        horiz.z = ((f32 *)((u8 *)ob + arg0->player * sizeof(PlayerDieEntry)))[8];
        horiz.y = 0.0f;
        Vec_SafeNormalize(&horiz);
        fwd.x = ((f32 *)((u8 *)ob + arg0->player * sizeof(PlayerDieEntry)))[2];
        fwd.y = ((f32 *)((u8 *)ob + arg0->player * sizeof(PlayerDieEntry)))[5];
        fwd.z = ((f32 *)((u8 *)ob + arg0->player * sizeof(PlayerDieEntry)))[8];
        if (90.0f - math_scalar_util(three_component_dot_product(&horiz, &fwd)) * 57.29578f > 60.0f &&
            g_Players[arg0->player].craft.orient[5] < 0.0f) {
            s32 r;
            Craft_Explode((CraftExplodeSlot *)arg0, 0);
            r = Rand_Next() & 3;
            if (r >= 3) {
                r = 2;
            }
            Speech_Queue(g_GameInfo != 0xF ? r + 0x116 : r + 0x1FE, 0x73, 0.0f, 0x30);
            return;
        }
        hud_target_visibility();
        Speeder_NotifyCableCut();
        g_LoopFlags |= 0x100;
        arg0->status_flags = (arg0->status_flags & ~1) | 8;
        if ((f32)(Rand_Next() & 0x3F) / 64.0f < 0.5f) {
            arg0->spinRollRate = -60.0f;
        } else {
            arg0->spinRollRate = 60.0f;
        }
        arg0->healthZero = 0;
        {
            s32 r = Rand_Next() & 3;
            if (r >= 3) {
                r = 2;
            }
            Speech_Queue(g_GameInfo != 0xF ? r + 0x116 : r + 0x1FE, 0x73, 0.0f, 0x30);
        }
        arg0->deathTimer = 6.0f;
        Camera_StartDeathView(arg0);
        fire_id = debris_trail_emitter_create(arg0->obj_id, &arg0->pos, 1.0f, 20.0f, 3.0f);
        if (fire_id != 0xFFFF) {
            actor_list_add(arg0->attached_list, Obj_Get(fire_id));
        }
        actor_entry_mark_dead(Obj_Get(arg0->obj_id));
        {
            s32 eff = 0xB;
            if ((g_GameInfoFlags & 0x60) == 0 && g_LoopMode == 0 &&
                (arg0->pad_rec_prio <= eff || !get_pad_record_active_flag(arg0->player))) {
                if (arg0->pad_rec != -1) {
                    sync_acquire_release_cycle(arg0->pad_rec);
                }
                arg0->pad_rec = pad_press_record_author(arg0->player, (u8 *)g_CraftFFParams + eff * 12);
                if (arg0->pad_rec != -1) {
                    arg0->pad_rec_prio = eff;
                }
            }
        }
        if (arg0->snd_active != 0) {
            arg0->snd_active = 0;
            _sndRemoveEmitter(&arg0->snd_handle);
        }
    }
}

static __inline__ void set_sc(Matrix3x4 *m, f32 s) {
    extern void hal_MtxSetScale(Matrix3x4 *, f32, f32, f32);

    hal_MtxSetScale(m, s, s, s);
}

void Sfx_DebrisHandler(CraftDebrisObj *arg0, f32 arg1) {
    extern void hal_MtxMul(OrientSlot *, Matrix3x4 *, s32);
    extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
    extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
    extern f32 hal_VecNormalize(Vec3f *);
    extern void pose_to_mtx34_scaled(OrientSlot *, Vec3f *, f32);
    extern void basis_orthonormalize(Vec3f *);
    extern s32 World_GetSurfaceType(f32, f32, s32 *);
    extern void shadow_spawn_static_decal(Vec3f *, f32, f32, s32);
    extern void sndAddEmitter(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
    extern void mtx43_decompose_pos_euler(OrientSlot *, Vec3f *, Vec3f *);
    extern void Vec_SafeNormalize(Vec3f *);
    extern void Vec_AddScaled(Vec3f *, Vec3f *, f32, Vec3f *);
    extern u8 Craft_Collide(CraftDebrisObj *, f32, f32 *, f32 *, f32 *, u8 *);
    extern OrientSlot g_PlayerOrientMtx[];
    extern s32 g_HeightCache;

    Quat q;
    Vec3f tmp_eul;
    Matrix3x4 scale;
    u8 hit_ground;
    OrientSlot *orient = &g_PlayerOrientMtx[arg0->player];
    OrientSlot *o2;

    if (arg0->fwd.y < 0.0f) {
        arg0->fwd.y += arg1 * 0.5f;
    } else {
        arg0->fwd.y += arg1 * 0.25f;
    }
    if (arg0->fwd.y > 0.5f) {
        arg0->fwd.y = 0.5f;
    }
    Vec_SafeNormalize(&arg0->fwd);
    drive_trig_pair_step(&q, &arg0->fwd, arg0->roll_rate * arg1);
    quat_rotate_vector(&q, &arg0->up, &arg0->up);
    Vec_SafeNormalize(&arg0->up);
    basis_orthonormalize(&arg0->pos);
    pose_to_mtx34_scaled(orient, &arg0->pos, 1.0f);
    arg0->vel.x = arg0->speed * arg0->fwd.x;
    arg0->vel.y = arg0->speed * arg0->fwd.y;
    arg0->vel.z = arg0->speed * arg0->fwd.z;
    arg0->speed *= 1.01f;
    Vec_AddScaled(&arg0->pos, &arg0->pos, arg1, &arg0->vel);
    orient->pos.x = arg0->pos.x;
    orient->pos.y = arg0->pos.y;
    orient->pos.z = arg0->pos.z;
    mtx43_decompose_pos_euler(orient, &tmp_eul, &arg0->eul);
    matrix_scatter_copy_orthonormalize(&arg0->pos, orient);
    if (arg0->timer > 0.0f) {
        arg0->timer -= arg1;
        if (arg0->timer < 0.0f) {
            arg0->timer = 0.0f;
            Craft_Explode((CraftExplodeSlot *)arg0, 0);
        }
    }
    Craft_ApplyKnockback((CraftKnockbackSlot *)arg0, arg1);
    switch (Craft_Collide(arg0, arg1, &arg0->eul.x, &arg0->eul.y, &arg0->eul.z, &hit_ground)) {
    case CRAFT_COLL_GLANCE:
        if (hit_ground == 0) {
            sndAddEmitter(NULL, &arg0->pos, &arg0->vel, 20.0f, 0.2f, 0, 0x3D, 0x7A, 0x28);
        } else {
            sndAddEmitter(NULL, &arg0->pos, &arg0->vel, 24.0f, 0.2f, 0, 0xB, 0x73, 0x28);
            if (World_GetSurfaceType(arg0->pos.x, arg0->pos.z, &g_HeightCache) != 1) {
                arg0->fwd.y = 0.0f;
                hal_VecNormalize(&arg0->fwd);
                arg0->up.x = 0.0f;
                arg0->up.y = 1.0f;
                arg0->up.z = 0.0f;
                basis_orthonormalize(&arg0->pos);
                pose_to_mtx34_scaled(&g_PlayerOrientMtx[arg0->player], &arg0->pos, 1.0f);
                shadow_spawn_static_decal(&arg0->pos, 0.375f, 0.46875f, 0xC);
            }
        }
        Craft_Explode((CraftExplodeSlot *)arg0, hit_ground);
        break;
    case CRAFT_COLL_CRASH:
        if (hit_ground == 0) {
            sndAddEmitter(NULL, &arg0->pos, &arg0->vel, 20.0f, 0.2f, 0, 0x3D, 0x7A, 0x28);
        } else {
            sndAddEmitter(NULL, &arg0->pos, &arg0->vel, 24.0f, 0.2f, 0, 0xB, 0x73, 0x28);
            if (World_GetSurfaceType(arg0->pos.x, arg0->pos.z, &g_HeightCache) != 1) {
                arg0->fwd.y = 0.0f;
                hal_VecNormalize(&arg0->fwd);
                arg0->up.x = 0.0f;
                arg0->up.y = 1.0f;
                arg0->up.z = 0.0f;
                basis_orthonormalize(&arg0->pos);
                pose_to_mtx34_scaled(&g_PlayerOrientMtx[arg0->player], &arg0->pos, 1.0f);
                shadow_spawn_static_decal(&arg0->pos, 0.375f, 0.46875f, 0xC);
            }
        }
        Craft_Explode((CraftExplodeSlot *)arg0, hit_ground);
        basis_orthonormalize(&arg0->pos);
        break;
    default:
        if (arg0->roll_rate > 0.0f) {
            arg0->roll_rate += 2.0f;
            if (arg0->roll_rate > 180.0f) {
                arg0->roll_rate = 180.0f;
            }
        } else {
            arg0->roll_rate -= 2.0f;
            if (arg0->roll_rate < -180.0f) {
                arg0->roll_rate = -180.0f;
            }
        }
        break;
    }
    basis_orthonormalize(&arg0->pos);
    pose_to_mtx34_scaled(orient, &arg0->pos, 1.0f);
    o2 = &g_PlayerOrientMtx[arg0->player];
    o2->pos.x = arg0->pos.x;
    o2->pos.y = arg0->pos.y;
    o2->pos.z = arg0->pos.z;
    if (arg0->craft_type == 5) {
        set_sc(&scale, 0.021875f);
    } else {
        set_sc(&scale, 0.0125f);
    }
    hal_MtxMul(o2, &scale, arg0->model + 0x28);
    g_PlayerEulerAngles[arg0->player].euler = arg0->eul;
}

void Craft_UpdateCrashed(CraftCrashedObj *arg0, f32 arg1) {
    extern void hal_MtxMul(OrientSlot *, Matrix3x4 *, s32);
    extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
    extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
    extern void pose_to_mtx34_scaled(OrientSlot *, Vec3f *, f32);
    extern void basis_orthonormalize(Vec3f *);
    extern f32 World_GetHeight(f32, f32, s32 *, GroundInfo *);
    extern void Vec_SafeNormalize(Vec3f *);
    extern OrientSlot g_PlayerOrientMtx[];
    extern s32 g_HeightCache;
    extern Viewport g_Viewports[];

    Quat q;
    GroundInfo ground;
    Matrix3x4 scale;
    OrientSlot *orient = &g_PlayerOrientMtx[arg0->player];

    arg0->timer -= arg1;
    if (arg0->timer <= 0.0f) {
        arg0->status_flags |= 0x100;
        if ((*(u16 *)((u8 *)&g_PlayerOrientMtx[arg0->player] - 0xD0) & 0x20) == 0) {
            arg0->status_flags = (arg0->status_flags & 0xFFE6) | 0x20;
            arg0->health = 0.0f;
            arg0->timer = 20.0f;
            basis_orthonormalize(&arg0->pos);
            World_GetHeight(arg0->pos.x, arg0->pos.z, &g_HeightCache, &ground);
            if (ground.y <= arg0->pos.y) {
                arg0->pos.y = ground.y - 0.125f;
            }
            if (g_LoopMode == 0) {
                g_CurPlayer = arg0->player;
                g_LoopEvents |= 2;
            }
        }
    } else {
        OrientSlot *o2;
        CamState *cam;
        if (arg0->vel.x > 0.0f || arg0->vel.z > 0.0f) {
            arg0->pos.x += arg0->vel.x * arg1;
            arg0->pos.z += arg0->vel.z * arg1;
            Vec_Scale(&arg0->vel, 0.75f, &arg0->vel);
            if (vec3_length(&arg0->vel) < 0.025f) {
                arg0->vel.x = 0.0f;
                arg0->vel.y = 0.0f;
                arg0->vel.z = 0.0f;
                arg0->speed = 0.0f;
            }
        }
        World_GetHeight(arg0->pos.x, arg0->pos.z, &g_HeightCache, &ground);
        if (ground.y <= arg0->pos.y) {
            arg0->pos.y = ground.y - 0.125f;
        }
        Vec_SafeNormalize(&arg0->fwd);
        drive_trig_pair_step(&q, &arg0->fwd, 0.0f);
        quat_rotate_vector(&q, &arg0->up, &arg0->up);
        Vec_SafeNormalize(&arg0->up);
        basis_orthonormalize(&arg0->pos);
        pose_to_mtx34_scaled(orient, &arg0->pos, 1.0f);
        o2 = &g_PlayerOrientMtx[arg0->player];
        o2->pos.x = arg0->pos.x;
        o2->pos.y = arg0->pos.y;
        o2->pos.z = arg0->pos.z;
        if (arg0->craft_type == 5) { set_sc(&scale, 0.021875f); } else { set_sc(&scale, 0.0125f); }
        hal_MtxMul(o2, &scale, arg0->model + 0x28);
        g_PlayerEulerAngles[arg0->player].euler = arg0->angles;
        cam = g_Viewports[arg0->player].cam;
        if (cam->mode == 4) {
            if (cam->rollOffset < 0.0f) {
                cam->rollOffset += 0.5f;
                if (cam->rollOffset > 0.0f) {
                    g_Viewports[arg0->player].cam->rollOffset = 0.0f;
                }
            } else {
                cam->rollOffset -= 0.5f;
                if (cam->rollOffset < 0.0f) {
                    g_Viewports[arg0->player].cam->rollOffset = 0.0f;
                }
            }
        }
    }
}

static __inline__ s32 pick_snd(s32 a, s32 b) {
    extern u8 g_GameInfo;

    if (g_GameInfo != 0xF) {
        return b;
    } else {
        return a;
    }
}

static __inline__ u8 play_once(s32 snd, u16 prio) {
    extern void Speech_Queue(s32, u8, f32, u16);
    extern s32 g_PilotLines[14];
    extern u8 g_PilotLineSaid[14];
    extern u8 g_GameInfo;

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
    if ((g_GameInfo != 0xF && snd == 0x104) || (g_GameInfo == 0xF && snd == 0x28C)) {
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

s32 CraftFx_ApplyDamage(CraftDamageVars *arg0, f32 arg1) {
    arg0->hp -= check_shield(arg0) ? 0.0f : arg1;
    if (arg0->hp <= 0.0f) {
        Craft_Die((CraftDieSlot *)arg0);
        craft_contrail_disable(0);
        return 1;
    }

    switch (arg0->craft_id) {
    case CRAFT_XWING:
    case CRAFT_NABOO:
        if (g_RegenEnabled != 0 && (arg0->hp / arg0->max_hp) < 0.25f) {
                        play_once(pick_snd(0x28C, 0x272), 0);
                        play_once(pick_snd(0x28C, 0x104), 1);
            g_RegenEnabled = 0;
        } else {
            CraftFx_DamageSpeech(arg0);
        }
        break;
    case CRAFT_YWING:
                if (!play_once(pick_snd(0x206, 0x122), 1)) {
                        if (!play_once(pick_snd(0x207, 0x123), 1)) {
                if (g_RegenEnabled != 0 && (arg0->hp / arg0->max_hp) < 0.25f) {
                                        play_once(pick_snd(0x28C, 0x272), 0);
                                        play_once(pick_snd(0x28C, 0x104), 1);
                    g_RegenEnabled = 0;
                } else {
                    CraftFx_DamageSpeech(arg0);
                }
            }
        }
        break;
    case CRAFT_AWING:
                if (!play_once(pick_snd(0x208, 0x124), 1)) {
            CraftFx_DamageSpeech(arg0);
        }
        break;
    case CRAFT_FALCON:
                if (!play_once(pick_snd(0x28C, 0x132), 1)) {
            CraftFx_DamageSpeech(arg0);
        }
        break;
    default:
        CraftFx_DamageSpeech(arg0);
        break;
    }
    return 0;
}

static __inline__ void Craft_PlayForceEffect(CraftVars *cv, s32 effect) {
    extern GameInfo g_GameInfo;
    extern ForceEffect g_CraftFFParams[];
    extern u8 get_pad_record_active_flag(u8);
    extern void sync_acquire_release_cycle(s32);
    extern s32 pad_press_record_author(u8, ForceEffect *);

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
    extern GameInfo g_GameInfo;
    extern s16 Rand_Next(void);
    extern void Speech_Queue(s32, s32, s32, s32);

    s32 r = Rand_Next() & 3;
    if (r >= 3) {
        r = 2;
    }
    if (g_GameInfo.level != 0xF) {
        Speech_Queue(r + 0x116, 0x73, 0, 0x30);
    } else {
        Speech_Queue(r + 0x1FE, 0x73, 0, 0x30);
    }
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
    extern void sndAddEmitter(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);

    if (heavy) {
        sndAddEmitter(0, &cv->body.pos, &cv->body.vel, 20.0f, 0.2f, 0, 0x3D, 0x7A, 0x28);
    } else {
        sndAddEmitter(0, &cv->body.pos, &cv->body.vel, 24.0f, 0.2f, 0, 0xB, 0x73, 0x28);
    }
}

static __inline__ void Craft_PlayWindSound(CraftVars *cv) {
    extern void sndAddEmitter(s32, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);

    sndAddEmitter(0, &cv->body.pos, &cv->body.vel, 24.0f, 0.5f, 0, 0x21, 0x7E, 0x32);
}

static __inline__ void Mtx_SetUniformScale(Matrix3x4 *m, f32 s) {
    extern void hal_MtxSetScale(Matrix3x4 *, f32, f32, f32);

    hal_MtxSetScale(m, s, s, s);
}

void Craft_Fly(CraftVars *cv, f32 dt) {
    extern f32 g_CtrlAxes[][2];
    extern Viewport g_Viewports[];
    extern GameInfo g_GameInfo;
    extern PlayerCraft g_Players[];
    extern CtrlBindings g_CtrlBindings[];
    extern s32 g_HeightCache;
    extern f32 three_component_dot_product(Vec3f *, Vec3f *);
    extern void hal_VecNormalize(Vec3f *);
    extern void Vec_SafeNormalize(Vec3f *);
    extern u8 Craft_Collide(CraftVars *, f32, f32 *, f32 *, f32 *, u8 *);
    extern s32 World_GetSurfaceType(f32, f32, s32 *);
    extern void basis_orthonormalize(ObjBody *);
    extern void pose_to_mtx34_scaled(Matrix3x4 *, ObjBody *, f32);
    extern void shadow_spawn_static_decal(ObjBody *, f32, f32, s32);
    extern void mtx33_from_euler_deg(Matrix3x4 *, f32, f32, f32);
    extern void hal_MtxMul(Matrix3x4 *, Matrix3x4 *, Matrix3x4 *);
    extern void Vec_AddScaled(ObjBody *, ObjBody *, f32, Vec3f *);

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

    if (g_Viewports[cv->player].cam->mode == 2 || g_Viewports[cv->player].cam->mode == 3) {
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

    if (g_PlayerDying != 0 && (g_Viewports[cv->player].cam->flags & 0x80)) {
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
        hal_MtxMul(om, &scaleMtx, &cv->model->local);
        {
            u8 *base = (u8 *)&g_Players[0].angles;
            *(Vec3f *)(base + cv->player * (s32)sizeof(PlayerCraft)) = cv->angles;
        }
    }
}

void Craft_ResetControls(void *arg0) {
    extern BindA4 g_CtrlBindings[];

    g_CtrlKeyLatch_ovl0[*(s32 *)((s8 *)arg0 + 0xB8)] |= g_CtrlBindings[*(s32 *)((s8 *)arg0 + 0xB8)].f0;
    g_CtrlKeyLatch_ovl0[*(s32 *)((s8 *)arg0 + 0xB8)] |= g_CtrlBindings[*(s32 *)((s8 *)arg0 + 0xB8)].f4;
    g_CtrlKeyLatch_ovl0[*(s32 *)((s8 *)arg0 + 0xB8)] |= g_CtrlBindings[*(s32 *)((s8 *)arg0 + 0xB8)].f2;
    g_CtrlKeyLatch_ovl0[*(s32 *)((s8 *)arg0 + 0xB8)] |= g_CtrlBindings[*(s32 *)((s8 *)arg0 + 0xB8)].f1E;
}

void Craft_InitSpeed(CraftInitVars *arg0) {
    extern s32 actor_list_alloc_node();
    extern s32 actor_destroy();
    extern void List_Free();
    extern u16 Ref_GetId();
    extern s32 _sndRemoveEmitter();
    extern GameInfoCtrl g_GameInfo;
    extern PlayerCraft g_Players[];

    f32 var_f0; s32 temp_a0; u16 temp_v1;
    g_WarningTimer = 0.0f; g_LastPilotLine = -1; arg0->velXBits = 0; arg0->velYBits = 0; arg0->velZBits = 0; g_RegenEnabled = 1;
    if (!(g_Players[arg0->player].statusFlags & 0x40)) { arg0->weaponMode = 2; arg0->invulnTimer = 0.0f; arg0->boostTimer = 0; arg0->attachedList = 0xFFFFU; } else { arg0->invulnTimer = 2.0f; }
    if (arg0->attachedList != 0xFFFF) { do { temp_a0 = Ref_GetId(arg0->attachedList) & 0xFFFF; if (temp_a0 == 0xFFFF) break; actor_destroy(temp_a0); } while (1); List_Free(arg0->attachedList); arg0->attachedList = 0xFFFFU; }
    if (arg0->scrapeActive != 0) { arg0->scrapeActive = 0U; _sndRemoveEmitter((unsigned char *)(arg0) + 0x208); }
    arg0->attachedList = actor_list_alloc_node(0);
    if (g_GameInfo.playerCtrlFlags[arg0->player] & 0x200) { arg0->damageScale = 2.0f; } else { arg0->damageScale = 1.0f; }
    var_f0 = 0.0f; if (g_SavedCheatFlags & 0x10000) var_f0 = 1.0f; arg0->crashGrace = var_f0;
    arg0->crashState = 0; arg0->deathTimerBits = 0; arg0->boostState = 0;
    Camera_Setup(arg0->player, arg0->craftType, (unsigned char *)(arg0) + 4);
    g_GroundPitchBlend = 0.0f; g_GroundRollBlend = 0.0f; arg0->impulseZBits = 0; arg0->impulseYBits = 0; arg0->impulseXBits = 0;
    g_LoopFlags &= ~0x100; Craft_ResetControls(arg0); Craft_ResetGlobals();

    switch (arg0->craftType) {
    case CRAFT_VWING:
    case CRAFT_SPEEDER:
        g_GameInfo.playerCtrlFlags[arg0->player] &= ~0x01000000;
        break;
    default:
        g_GameInfo.playerCtrlFlags[arg0->player] |= 0x01000000;
        break;
    }

    craft_rumble_effects_init((CraftRumbleInit *)arg0); g_AutoPitchActive = 0; arg0->groundNormalValid = 0;
}

void Craft_OnHit(void *arg0, CraftHitMsg *arg1) {
    extern s32 pad_press_record_author(u8, void *);
    extern s32 sync_acquire_release_cycle(s32);
    extern u8 get_pad_record_active_flag(u8);
    extern f32 three_component_dot_product(Vec3f *, void *);
    extern s32 ion_spark_spawn(Vec3f *, f32);
    extern void Vec_SafeNormalize(Vec3f *);
    extern s32 sndAddEmitter(s32, void *, void *, f32, f32, s32, s32, s32, s32);
    extern s32 g_CraftFFParams;
    extern GameInfoCtrl g_GameInfo;
    extern s32 g_GameInfoFlags;
    extern PlayerCraft g_Players[];

    Vec3f sp28;
    Msg20 sp38;
    Vec3f sp58;
    f32 temp_f4;
    f32 var_f20;
    f32 var_f20_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v0;
    Vec3f *temp_s2;

    temp_s2 = arg1->hitPos;
    if (g_PlayerDying == 0 && g_MissionOver == 0) {
        temp_a0 = *(s32 *)((s8 *)arg0 + 0xB8);
        if (!(g_GameInfo.playerCtrlFlags[temp_a0] & 0x800000) && !(g_Players[temp_a0].statusFlags & 0x78)) {
            if (temp_s2 != NULL) {
                sndAddEmitter(0, (u8 *)arg0 + 4, (u8 *)arg0 + 0x28, 24.0f, 0.6f, 0, 0x1A, 0x7F, 0x5A);
                switch (*(u16 *)((s8 *)arg0 + 0xB4)) {
                case CRAFT_XWING:
                case CRAFT_AWING:
                case CRAFT_NABOO:
                    var_f20 = 0.2f;
                    break;
                case CRAFT_VWING:
                case CRAFT_SPEEDER:
                case CRAFT_TIE:
                    var_f20 = 0.3f;
                    break;
                case CRAFT_YWING:
                case CRAFT_T16:
                    var_f20 = 0.55f;
                    break;
                case CRAFT_FALCON:
                    var_f20 = 0.8f;
                    break;
                }
                switch (arg1->shotType) {
                case SHOT_MISSILE:
                case SHOT_AI_MISSILE:
                case SHOT_TORPEDO:
                    fx_predict_position(temp_s2, 0, &sp58, -0.1f);
                    ion_spark_spawn(&sp58, var_f20 * 0.6f);
                    break;
                case SHOT_ION:
                    fx_predict_position(temp_s2, 0, &sp58, -0.1f);
                    spark_arc_actor_spawn(&sp58, 0xFFFF, var_f20 * 0.5f, 0);
                    break;
                default:
                    fx_predict_position(temp_s2, 0, &sp58, -0.1f);
                    Sfx_SpawnSmokePuff(&sp58, var_f20 * 0.04f, 0.02f);
                    break;
                }
            }
            CraftFx_ApplyDamage(arg0, (f32)(s32)arg1->damage);
            var_f20_2 = (f32)(s32)arg1->damage / 20.0f;
            if (var_f20_2 > 1.0f) {
                var_f20_2 = 1.0f;
            }
            if (var_f20_2 < 0.0f) {
                var_f20_2 = 0.0f;
            }
            if (!(g_GameInfoFlags & 0x60) && g_LoopMode == 0 && (g_LoopMode >= *(s32 *)((s8 *)arg0 + 0x1C4) || !get_pad_record_active_flag(*(u8 *)((s8 *)arg0 + 0xBB)))) {
                temp_a0_2 = *(s32 *)((s8 *)arg0 + 0x1C0);
                if (temp_a0_2 != -1) {
                    sync_acquire_release_cycle(temp_a0_2);
                }
                temp_v0 = pad_press_record_author(*(u8 *)((s8 *)arg0 + 0xBB), &g_CraftFFParams);
                *(s32 *)((s8 *)arg0 + 0x1C0) = temp_v0;
                if (temp_v0 != -1) {
                    *(s32 *)((s8 *)arg0 + 0x1C4) = 0;
                }
            }
            if (temp_s2 != NULL) {
                sp28.x = *(f32 *)((s8 *)arg0 + 4) - temp_s2->x;
                temp_f4 = *(f32 *)((s8 *)arg0 + 8) - temp_s2->y;
                sp28.y = temp_f4;
                sp28.z = *(f32 *)((s8 *)arg0 + 0xC) - temp_s2->z;
                if ((temp_f4 > 0.0f && *(f32 *)((s8 *)arg0 + 0x20) > 0.0f) || (temp_f4 < 0.0f && *(f32 *)((s8 *)arg0 + 0x20) < 0.0f)) {
                    *(f32 *)((s8 *)arg0 + 0x14C) += *(f32 *)((s8 *)arg0 + 0x148) * var_f20_2;
                } else {
                    *(f32 *)((s8 *)arg0 + 0x14C) -= *(f32 *)((s8 *)arg0 + 0x148) * var_f20_2;
                }
                Vec_SafeNormalize(&sp28);
                if (three_component_dot_product(&sp28, (u8 *)arg0 + 0x10) > 0.0f) {
                    *(f32 *)((s8 *)arg0 + 0x13C) += *(f32 *)((s8 *)arg0 + 0x138) * var_f20_2;
                } else {
                    *(f32 *)((s8 *)arg0 + 0x13C) -= *(f32 *)((s8 *)arg0 + 0x138) * var_f20_2;
                }
                Cockpit_HitShake(arg0, &sp28, var_f20_2);
            }
            SongMgr_Stub2(0, 0);
            sp38.f18 = 0xB;
            actor_send_msg(g_ObjListWingmen, 9, &sp38);
        }
    }
}

void craft_play_force_effect(CraftRec *arg0, s32 arg1) {
    extern s32 pad_press_record_author(s32, PadRecEntry *);
    extern void sync_acquire_release_cycle(s32);
    extern s32 get_pad_record_active_flag(s32);
    extern PadRecEntry g_CraftFFParams[];
    extern s32 g_GameInfoFlags;

    s32 res;

    if ((g_GameInfoFlags & 0x60) != 0) {
        return;
    }
    if (g_LoopMode != 0) {
        return;
    }
    if (arg1 < arg0->rec_prio && (get_pad_record_active_flag(arg0->pad_idx) & 0xFF) != 0) {
        return;
    }
    if (arg0->rec_handle != -1) {
        sync_acquire_release_cycle(arg0->rec_handle);
    }
    res = pad_press_record_author(arg0->pad_idx, &g_CraftFFParams[arg1]);
    arg0->rec_handle = res;
    if (res != -1) {
        arg0->rec_prio = arg1;
    }
}

void Craft_StopForceEffects(void *arg0) {
    extern s32 sync_acquire_release_cycle();

    s32 temp_a0;

    temp_a0 = (*(s32 *)((s8 *)(arg0) + (0x1C0)));
    if (temp_a0 != -1) {
        sync_acquire_release_cycle(temp_a0);
        (*(s32 *)((s8 *)(arg0) + (0x1C0))) = -1;
    }
}

void Craft_SayWarning(s32 arg0, s32 arg1) {
    extern void Speech_Queue(s32, s32, s32, s32);

    if ((arg0 != g_LastPilotLine) && (arg0 != 0x28C)) {
        Speech_Queue(arg0, 0x73, 0, arg1 & 0xFFFF);
        g_LastPilotLine = arg0;
        g_WarningTimer = 5.0f;
    }
}

s32 Craft_SayOnce(s32 arg0, u16 arg1) {
    extern void Speech_Queue(s32, u8, f32, u16);
    extern s32 g_PilotLines[];
    extern u8 g_PilotLineSaid[];
    extern u8 g_GameInfo;

    s32 i;
    s32 *p;
    u8 *q;
    if (arg0 == 0x28C) {
        return 0;
    }
    i = 0;
    do { p = g_PilotLines; } while (0);
    do { do { q = g_PilotLineSaid; } while (0); } while (0);
    {
    s32 one = (s32)(1U | (((u32)p << 1) & 1U));
loop:
    if (p[i] == arg0) {
        if (*(u8 *)((u32)i + (u32)q) == 0) {
            *(u8 *)((u32)i + (u32)q) = one;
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
    if ((g_GameInfo != 0xF && arg0 == 0x104) || (g_GameInfo == 0xF && arg0 == 0x28C)) {
        Speech_Queue(arg0, 0x78, 0.0f, arg1);
    } else {
        Speech_Queue(arg0, 0x73, 0.0f, arg1);
    }
    g_LastPilotLine = arg0;
    g_WarningTimer = 5.0f;
    return 1;
}

void Craft_ResetSayOnce(s32 arg0) {
    extern s32 g_PilotLines[];
    extern u8 g_PilotLineSaid[];

    s32 i;
    s32 *p;
    u8 *q;

    if (arg0 == 0x28C) {
        return;
    }
    i = 0;
    p = g_PilotLines;
    q = g_PilotLineSaid;
loop:
    if (p[i] == arg0) {
        *(u8 *)((u32)i + (u32)q) = 0;
        return;
    }
    i++;
    if (i < 14) {
        goto loop;
    }
}

void Craft_SetKnockback(s32 arg0, Vec3f *arg1) {
    extern PlayerCraft g_Players[];

    g_Players[(u8)arg0].knockback = *arg1;
}

void Craft_FreeAttached(void *arg0) {
    extern s32 actor_destroy();
    extern s32 List_Free();
    extern s32 Ref_GetId();
    extern s32 _sndRemoveEmitter();

    s32 temp_a0;

    if ((*(u16 *)((s8 *)(arg0) + (0x1CC))) != 0xFFFF) {
        do {
            temp_a0 = Ref_GetId((*(u16 *)((s8 *)(arg0) + (0x1CC)))) & 0xFFFF;
            if (temp_a0 == 0xFFFF) {
                break;
            }
            actor_destroy(temp_a0);
        } while (1);
        List_Free((*(u16 *)((s8 *)(arg0) + (0x1CC))));
        (*(u16 *)((s8 *)(arg0) + (0x1CC))) = 0xFFFFU;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x24C))) != 0) {
        (*(u8 *)((s8 *)(arg0) + (0x24C))) = 0U;
        _sndRemoveEmitter((unsigned char *)(arg0) + 0x208);
    }
}

void Craft_TickWarningTimer(s32 arg0, f32 arg1) {
    if (g_WarningTimer > 0.0f) {
        g_WarningTimer -= arg1;
    }
}

f32 Craft_GetMinHeight(void) {
    return g_CraftMinY;
}

void Craft_RegenShields(CraftShield *arg0, f32 arg1) {
    if (arg0->cur <= 0.0f) {
        return;
    }
    if (g_Difficulty == 3) {
        return;
    }
    if (arg0->cur == arg0->max) {
        return;
    }
    if (g_RegenEnabled == 0) {
        return;
    }
    switch (arg0->type) {
        case CRAFT_XWING:
        case CRAFT_YWING:
        case CRAFT_FALCON:
        case CRAFT_NABOO:
            arg0->cur += (arg0->max / 180.0f) * arg1;
            if (arg0->cur > arg0->max) {
                arg0->cur = arg0->max;
            }
            break;
    }
}
