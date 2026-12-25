/* Merged Pure-C TU: main/engine/game/water_spray_fx (29 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"
#include "rs_enums.h"

enum SparkFaceAxis {
    SPARK_FACE_Z = 0,
    SPARK_FACE_Y = 1,
    SPARK_FACE_X = 2
};

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    f32 radius;
    Vec3 pos;
    Vec3 vel;
    f32 speedVar;
    Vec3 dir;
    Vec3 side;
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    f32 rateVar;
    f32 rateDecay;
    f32 life;
    f32 lifeVar;
    f32 drag;
    f32 dragScale;
    f32 velScale;
    s32 childHandler;
    F5_PTR_CELL(void) frames;
    F5_PTR_CELL(void) colors;
    u8 numFrames;
    u8 numColors;
    u16 pad6e;
    u16 sizeStart;
    u16 sizeEnd;
    u16 maxParticles;
    u16 pad76;
    u32 meshFlags;
    u16 flags;
    u16 pad7e;
} SfxEmitterParams;
typedef struct {
    f32 radius;       // 0x00 (sp+0x10)
    Vec3 pos;         // 0x04 (sp+0x14)
    Vec3 vel;         // 0x10 (sp+0x20)
    f32 speedVar;     // 0x1c (sp+0x2c)
    Vec3 dir;         // 0x20 (sp+0x30)
    Vec3 side;        // 0x2c (sp+0x3c)
    f32 spawnRadius;  // 0x38 (sp+0x48)
    s16 spreadDir;    // 0x3c (sp+0x4c)
    s16 spreadSide;   // 0x3e (sp+0x4e)
    f32 rate;         // 0x40 (sp+0x50)
    s32 rateVar;      // 0x44 (sp+0x54)
    s32 rateDecay;    // 0x48 (sp+0x58)
    f32 life;         // 0x4c (sp+0x5c)
    s32 lifeVar;      // 0x50 (sp+0x60)
    f32 drag;         // 0x54 (sp+0x64)
    f32 dragScale;    // 0x58 (sp+0x68)
    s32 velScale;     // 0x5c (sp+0x6c)
    s32 childHandler; // 0x60 (sp+0x70)
    F5_PTR_CELL(void) frames;     // 0x64 (sp+0x74)
    F5_PTR_CELL(void) colors;     // 0x68 (sp+0x78)
    u8 numFrames;     // 0x6c (sp+0x7c)
    u8 numColors;     // 0x6d (sp+0x7d)
    u16 pad6e;        // 0x6e (sp+0x7e)
    u16 sizeStart;    // 0x70 (sp+0x80)
    u16 sizeEnd;      // 0x72 (sp+0x82)
    u16 maxParticles; // 0x74 (sp+0x84)
    u16 pad76;        // 0x76 (sp+0x86)
    u32 meshFlags;    // 0x78 (sp+0x88)
    u16 flags;        // 0x7c (sp+0x8c)
    u16 pad7e;        // 0x7e (sp+0x8e)
} SfxEmitterParamsInt;
typedef struct { f32 m[9]; Vec3 t; } Mat43;
typedef struct { u8 pad_0[0x28]; Mat43 view; } Viewport;
typedef struct {
    u8 c[4];
} Color4;
typedef struct SprPrim SprPrim;
struct SprPrim {
    F5_PTR_CELL(SprPrim) next;
    F5_PTR_CELL(SprPrim) prev;
    s16 pos[3];
    u16 pad0E;
    u16 flags;
    u16 material;
    u8 pad14[8];
    f32 angle;
    f32 width;
    f32 height;
    s16 pivotX;
    s16 pivotY;
    Color4 rgba;
};
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
    SprPrim spr;
    Color4 splashColour;
    f32 reserved64;
    f32 age;
} SfxEmber;
typedef struct {
    F5_PTR_CELL(Vec3) pos;
    F5_PTR_CELL(Color4) colour;
    F5_PTR_CELL(Color4) splashColour;
    f32 size;
} SfxEmberParams;
typedef struct {
    u32 f00;
    F5_PTR_CELL(SfxEmber) data;
    u8 pad08[0x0E];
    u16 id;
} GameObj;
typedef struct {
    u8 pad00[0x20];
    F5_PTR_CELL(SprPrim) prims;
} HalObject;
typedef struct {
    F5_PTR_CELL(void) view;
    u8 pad04[0x14];
    Vec3 camPos;
    u8 pad24[0x24];
    F5_PTR_CELL(HalObject) overlay;
} DrawMsgArgs;
typedef struct {
    F5_PTR_CELL(Vec3) vel;
    F5_PTR_CELL(Vec3) pos;
    F5_PTR_CELL(Color4) colour;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    u16 f1C;
    u16 f1E;
} WaterColParams;
typedef struct {
    F5_PTR_CELL(Vec3) pos;
    F5_PTR_CELL(u8) colA;
    F5_PTR_CELL(u8) colB;
    f32 size;
    u16 id;
    u16 pad;
} EmberParams;
typedef struct {
    F5_PTR_CELL(void) dims;
    F5_PTR_CELL(Vec3) pos;
    u32 pad_0x08;
    f32 grow;
    f32 invLife;
    u32 pad_0x14;
    f32 extra;
    u16 id;
    u16 type;
    f32 dimX;
    f32 dimY;
    f32 dimZ;
} WaterRingParams;
typedef struct { u8 pad_0[0x4]; f32 m01; f32 m02; f32 m10; f32 m11; f32 m12; f32 m20; f32 m21; f32 m22; } ModelLocalMtx;
typedef struct { F5_PTR_CELL(void) def; u8 pad_0[0x24]; f32 m00; } ModelInstBounds;
typedef struct { u8 pad_0[0x5C]; f32 minX; u8 pad_1[0x8]; f32 maxX; } ModelDefBounds;
typedef struct { u8 pad_0[0x4]; f32 y; f32 z; } BoundsYZ;
typedef struct {
    f32 m[3][4];
} HalMatrix;
typedef struct HalNode HalNode;
struct HalNode {
    F5_PTR_CELL(HalNode) next;
    F5_PTR_CELL(HalNode) prev;
    F5_PTR_CELL(void) parent;
    F5_PTR_CELL(void) children;
    F5_PTR_CELL(void) objects;
    u32 flags;
    u8 pad18[4];
    HalMatrix local;
};
typedef struct HalSprite HalSprite;
struct HalSprite {
    F5_PTR_CELL(HalSprite) next;
    F5_PTR_CELL(HalSprite) prev;
    s16 pos[3];
    u16 pad0E;
    u16 flags;
    u16 material;
    u8 pad14[0x0C];
    f32 width;
    f32 height;
    u8 pad28[4];
    u8 rgba[4];
};
typedef struct {
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) source;
    u32 flags;
    F5_PTR_CELL(void) lights;
    s32 numVerts;
    s32 numNormals;
    u32 pad1C;
    F5_PTR_CELL(HalSprite) prims;
} HalSpriteObject;
typedef struct {
    Vec3 pos;
    f32 frame;
    HalNode node;
    HalSpriteObject obj;
    u8 pad80[0x38];
    HalSprite spr;
    f32 phase;
    f32 alpha;
    f32 baseSize;
    f32 size;
    f32 growth;
    f32 surfaceScale;
    Vec3 local;
    u16 objId;
    u16 ref;
} SfxWreckSmoke;
typedef struct {
    f32 surfaceScale;
    f32 size;
    u16 objId;
} SfxWreckSmokeParams;
typedef struct {
    u32 f00;
    F5_PTR_CELL(SfxWreckSmoke) data;
    u8 pad08[0x0E];
    u16 id;
} WreckSmokeObj;
typedef struct {
    F5_PTR_CELL(HalNode) renderList;
} DrawView;
typedef struct {
    F5_PTR_CELL(DrawView) view;
} WreckSmokeDrawArgs;
typedef struct {
    f32 w, x, y, z;
} Quat;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 right;
} ObjFrame;
typedef struct {
    Vec3 pos;
    f32 radius;
    u16 flags;
    u16 pad12;
    s32 palette;
    u8 colour;
    u8 colour2;
    u16 pad1A;
    f32 rate;
} DLightParams;
typedef struct {
    u8 pad_0[0x4];
    F5_PTR_CELL(void) data;
    u8 pad_1[0xE];
    u16 id;
} GlowPulseObj;
typedef struct {
    F5_PTR_CELL(Vec3) pos;
    f32 size;
    f32 endSize;
    f32 rate;
    f32 speed;
    f32 width;
    f32 height;
    f32 pull;
    f32 fadeLen;
} SfxSpriteParams;
typedef struct {
    F5_PTR_CELL(void) cam;
    u8 pad_0[0x14];
    Vec3 cam_pos;
    u8 pad_1[0x24];
    F5_PTR_CELL(void) overlay;
} GlowPulseDrawArgs;
typedef struct {
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
    s16 sx;
    s16 sy;
    s16 sz;
    u8 pad_0[0x2];
    s16 flags;
    u16 material;
    u8 pad_1[0x8];
    s32 angle;
    f32 sprWidth;
    f32 sprHeight;
    s16 pivotX;
    s16 pivotY;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    Vec3 pos;
    f32 size;
    f32 rate;
    f32 speed;
    f32 widthScale;
    f32 heightScale;
    f32 pull;
    f32 growth;
    f32 width;
    f32 height;
    f32 age;
    f32 fadeLen;
} SfxSprite;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} SparkObjFrame;
typedef struct { s32 x, y, z; } Vec3i;
typedef struct { f32 x, y, z; f32 vx, vy, vz; } HitPosVel;
typedef struct { u32 f0; u16 type; u16 pad; F5_PTR_CELL(HitPosVel) pos; } WeaponHitInfo;
typedef struct {
    u8 pad00[0x10];
    Vec3 pos;
} LevelActor;
typedef struct {
    u8 pad00[0x10];
    u32 numPoints;
    F5_PTR_CELL(F5Ptr32) points;
} LevelActorTable;
typedef struct {
    F5_PTR_CELL(Vec3) pos;
    F5_PTR_CELL(Color4) colA;
    F5_PTR_CELL(Color4) colB;
    f32 size;
    u16 id;
} StrikeEmberParams;
typedef struct {
    f32 x, y, z, w;
} QuatXYZW;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
} SfxFrame;
typedef struct {
    u8 pad00[0x44];
    f32 sphereScale;
} ModelDef;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    u8 pad04[0x24];
    u32 local;
} ModelInst;
typedef struct {
    SfxFrame left;
    SfxFrame right;
    Vec3 fwd;
    Vec3 up;
    F5_PTR_CELL(ModelInst) inst;
    F5_PTR_CELL(ModelInst) inst2;
    Vec3 scale;
    Vec3 growth;
    u8 tint[4];
    f32 radius;
    f32 rate;
    f32 age;
} SfxWake;
typedef struct {
    F5_PTR_CELL(SfxFrame) frame;
    F5_PTR_CELL(Vec3) vel;
    F5_PTR_CELL(u8) colA;
    F5_PTR_CELL(void) colB;
    f32 halfSize;
    f32 c;
    f32 a;
    f32 b;
    f32 invLife;
    f32 scale;
    f32 k;
    u16 objId;
} SfxWakeParams;
typedef struct {
    u32 f00;
    F5_PTR_CELL(SfxWake) data;
    u8 pad08[0x0E];
    u16 id;
} WakeObj;
typedef struct {
    F5_PTR_CELL(void) view;
} WakeDrawArgs;
typedef struct {
    Vec3 pos;
    u8 pad_0x0c[0x18];
    Vec3 vel;
} ObjBody;
typedef struct {
    F5_PTR_CELL(Vec3) pos;
    F5_PTR_CELL(Vec3) vel;
    F5_PTR_CELL(void) colA;
    F5_PTR_CELL(void) colB;
    f32 halfSize;
    f32 c;
    f32 a;
    f32 b;
    f32 invLife;
    f32 scale;
    f32 k;
    u16 objId;
    u16 pad_0x2e;
} CraftWakeAltParams;
typedef struct {
    F5_PTR_CELL(Vec3) pos;
    F5_PTR_CELL(void) colA;
    F5_PTR_CELL(void) colB;
    f32 size;
    u16 id;
    u16 pad_0x12;
} WakeEmberParams;
typedef struct {
    f32 surfaceScale;
    f32 size;
    s16 objId;
} SparkArcParams;
typedef struct {
    F5_PTR_CELL(Vec3) pos;
    f32 size;
    f32 endSize;
    f32 rate;
    f32 speed;
    f32 width;
    f32 height;
    f32 pull;
    f32 fadeLen;
    s16 parentId;
} GlowPulseParams;
typedef struct {
    F5_PTR_CELL(void) dims;
    u8 pad[0x18];
    u16 parentObj;
    u16 type;
} WaterSprayAttachParams;
typedef struct { u8 pad[0x19]; s8 prio; } ActorPrioObj;
typedef struct {
    F5_PTR_CELL(Vec3) dims;
    F5_PTR_CELL(Vec3) pos;
    u32 dir;
    f32 grow;
    f32 invLife;
    u32 reserved14;
    f32 extra;
    u16 parentObj;
    u16 type;
} WaterSplashParams;
typedef struct {
    F5_PTR_CELL(u8) frame;
    F5_PTR_CELL(Vec3) vel;
    F5_PTR_CELL(u8) colA;
    F5_PTR_CELL(void) colB;
    f32 halfSize;
    f32 c;
    f32 a;
    f32 b;
    f32 invLife;
    f32 scale;
    f32 k;
    s16 objId;
} CraftWakeSpawnParams;

extern F5_PTR_CELL(u8) particle_colors;
extern s32 g_CurrentLevelId;
extern s32 g_sfxForceDust;
extern u16 g_explo_texmat_ids[];
extern s32 g_sfxForceSmoke;
extern u8 g_sfxWaterSpray;
extern u8 g_dust_ramp_primary[];
extern f32 g_lastDecalTime;
extern f32 g_MissionTime;
extern f32 g_WaterAmpY;
extern u16 g_ion_exp2_texmat_ids[];
extern s32 g_weapon_lights_pal;
extern s32 g_LoopMode;
extern F5_PTR_CELL(LevelActorTable) g_TrigGrid;
extern f32 g_sfxNextStrikeTime;
extern f32 g_sfxNextImpactTime;
extern u8 g_HeightCache[];
extern u16 g_ObjListMisc[1];
extern F5_PTR_CELL(u16) g_ParticleSprites;
extern F5_PTR_CELL(Viewport) g_ViewCamera;
extern u8 g_dust_ramp_secondary[];
extern u8 k_water_spray_white_rgba[];

extern void *Obj_Get(u16);
extern void *Obj_GetFrame(u16);
extern s16 Rand_Next(void);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern u16 actor_create(void *, void *, s32, u8);
extern u16 actor_list_add(u16, void *);
extern s32 actor_water_spray_handler(void *, u16, void *);
extern u8 frustum_sphere_test(void *, void *, Vec3 *, f32, void *);
extern void hal_MtxTransformPoint(void *, void *, void *);
extern void hal_QuatMul(void *, void *, void *);
extern void ion_flash_spawn(void *, f32, f32, void *);
extern u16 particle_emitter_create(void *);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void quat_from_unit_axis_angle(void *, Vec3 *, f32);
extern void quat_rotate_vector(void *, Vec3 *, Vec3 *);
extern void shockwave_spawn(s32, Vec3 *, void *, void *, f32, f32, f32, f32);
extern f32 vec3_length(void *);

extern void Particle_AttachEmitter(u16, u16, void *, f32);
extern void particle_emitter_add_force_field(u16, void *);
extern f32 math_acos_via_asin_complement(f32);
extern f32 hal_VecNormalizeTo(void *, void *);
extern void actor_destroy(u16);
extern void basis_orthonormalize(SfxEmber *);
extern void random_cone_dir(Vec3 *, Vec3 *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3 *, f32, f32);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern u16 Player_GetObjId(s32);
extern u16 debris_chunk_spawn(f32, f32, f32, f32, s16);
extern void hal_MtxInverse(void *, void *);
extern f32 sqrtf(f32);
extern f64 fabs(f64);
extern void *heap_alloc(u32, u32);
extern s32 node_pending_pair_clear(void *);
extern void cast_walk_rec_init_triple(HalMatrix *, f32, f32, f32);
extern void List_Free(u16);
extern u16 Obj_MakeRef(u16, u16);
extern u16 Ref_GetId(u16);
extern void matrix_scatter_copy_orthonormalize(ObjFrame *, void *);
extern void drive_trig_pair_step(Quat *, Vec3 *, f32);
extern f32 hal_VecNormalize(void *);
extern f32 math_scalar_util(f32);
extern s32 DLight_Handler(void *, u32, void *);
extern f32 __cosf(f32);
extern void ion_spark_spawn(void *, f32);
extern void sndAddEmitter(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern ModelInst *hob_inst_create_cloned_mesh(char *);
extern void hob_inst_tint_vertex_colors(ModelInst *, u8 *);
extern void hob_inst_destroy(ModelInst *);
extern s32 Model_Draw(void *, void *, void *, f32);
extern void Model_SetDrawFlags(ModelInst *, void *, u32, s32);
extern void pose_to_mtx34_vec_scale(void *, SfxFrame *, Vec3 *);
extern void shockwave_spawn_oriented(void *, void *, void *, f32, f32, f32);
f32 fx_dist_to_camera(Vec3 *arg0);
void spark_arc_spawn_tmp(u16 arg0, void *arg1, f32 arg2);

u16 dust_cloud_emitter_spawn(Vec3 *pos, u16 parentObj, f32 size, f32 a, f32 rate, f32 count) {
    SfxEmitterParams p;
    f32 s0 = a * 0.5f;
    f32 s1 = a * 3.0f * 0.5f;
    u16 id;

    p.radius = 5.0f;
    p.pos = *pos;
    p.vel.x = 0.0f;
    p.vel.y = -rate;
    p.vel.z = 0.0f;
    p.speedVar = 0.0f;
    p.dir.x = 0.0f;
    p.dir.y = 0.0f;
    p.dir.z = 1.0f;
    p.side.x = 1.0f;
    p.side.y = 0.0f;
    p.side.z = 0.0f;
    p.spawnRadius = size * 0.1f * 0.25f;
    p.spreadDir = 0;
    p.spreadSide = 0;
    p.rate = size * 4.0f;
    p.rateVar = 0.0f;
    p.rateDecay = 0.0f;
    p.life = size / rate;
    p.lifeVar = 0.0f;
    p.drag = 0.8f;
    p.dragScale = 1.0f;
    p.velScale = 0.0f;
    F5_PTR_SET(p.frames, void, F5_PTR_GET(g_ParticleSprites, u16) + 12);
    p.numFrames = 2;
    F5_PTR_SET(p.colors, void, F5_PTR_GET(particle_colors, u8));
    p.numColors = 0x10;
    p.sizeStart = (u16)(s0 * 256.0f + 1.0f);
    p.sizeEnd = (u16)(s1 * 256.0f + 1.0f);
    p.maxParticles = (u16)(p.rate * count);
    p.meshFlags = 0x09000000;
    p.flags = 3;
    id = particle_emitter_create(&p);
    if (parentObj != 0xFFFF) {
        Particle_AttachEmitter(id, parentObj, NULL, 0.0f);
    }
    return id;
}

u16 ground_dust_burst_spawn(Vec3 *pos, f32 size, f32 life) {
    SfxEmitterParamsInt p;
    f32 s0, s1;
    u16 id;

    size = size * (fx_dist_to_camera(pos) / 4.5f);
    s0 = size * 0.5f;
    s1 = size * 3.0f * 0.5f;

    p.radius = 5.0f;
    p.pos = *pos;
    p.vel.x = 0.0f;
    p.vel.y = -life;
    p.vel.z = 0.0f;
    p.speedVar = 0.0f;
    p.dir.x = 0.0f;
    p.dir.y = 0.0f;
    p.dir.z = 1.0f;
    p.side.x = 1.0f;
    p.side.y = 0.0f;
    p.side.z = 0.0f;
    p.spawnRadius = 0.025f;
    p.spreadDir = 30;
    p.spreadSide = 30;
    p.rate = 60.0f;
    p.rateVar = 0;
    p.rateDecay = 0;
    p.life = 0.5f;
    p.lifeVar = 0;
    p.drag = 0.05f;
    p.dragScale = 1.0f;
    p.velScale = 0;
    F5_PTR_SET(p.frames, void, F5_PTR_GET(g_ParticleSprites, u16) + 14);
    p.numFrames = 1;
    if (g_CurrentLevelId == 4) { F5_PTR_SET(p.colors, void, F5_PTR_GET(particle_colors, u8) + 0xC0); } else { F5_PTR_SET(p.colors, void, F5_PTR_GET(particle_colors, u8) + 0x80); }
    p.numColors = 0x10;
    p.sizeStart = (u16)(s0 * 256.0f + 1.0f);
    p.sizeEnd = (u16)(s1 * 256.0f + 1.0f);
    p.maxParticles = 0x14;
    p.meshFlags = 0x09000000;
    p.flags = 3;
    id = particle_emitter_create(&p);
    particle_emitter_add_force_field(id, &g_sfxForceDust);
    return id;
}

u16 smoke_trail_emitter_spawn(Vec3 *pos, u16 parentObj, f32 size, f32 a, f32 rate, f32 count) {
    SfxEmitterParams p;
    f32 s0, s1;
    u16 id;

    if (parentObj == 0xFFFF) {
        return 0xFFFF;
    }
    s0 = a * 0.5f;
    s1 = a * 3.0f * 0.5f;
    if (rate == 0.0f) {
        rate = 1.0f;
    }
    p.radius = 5.0f;
    p.pos = *pos;
    p.vel.x = 0.0f;
    p.vel.y = -0.0001f;
    p.vel.z = 0.0f;
    p.speedVar = 0.0f;
    p.dir.x = 0.0f;
    p.dir.y = 0.0f;
    p.dir.z = 1.0f;
    p.side.x = 1.0f;
    p.side.y = 0.0f;
    p.side.z = 0.0f;
    p.spawnRadius = size * 0.1f * 0.25f;
    p.spreadDir = 0;
    p.spreadSide = 0;
    p.rate = size * 4.0f;
    p.rateVar = 0.0f;
    p.rateDecay = 0.0f;
    p.life = size / rate;
    p.lifeVar = 0.0f;
    p.drag = 0.8f;
    p.dragScale = 1.0f;
    p.velScale = 0.0f;
    F5_PTR_SET(p.frames, void, g_explo_texmat_ids);
    p.numFrames = 0x14;
    p.pad6e = 0x1400;
    F5_PTR_SET(p.colors, void, NULL);
    p.numColors = 0;
    p.sizeStart = (u16)(s0 * 256.0f + 1.0f);
    p.sizeEnd = (u16)(s1 * 256.0f + 1.0f);
    p.maxParticles = (u16)(p.rate * count);
    p.meshFlags = 0x09000000;
    p.flags = 0x1B;
    id = particle_emitter_create(&p);
    if (parentObj != 0xFFFF) {
        Particle_AttachEmitter(id, parentObj, NULL, 0.0f);
    }
    return id;
}

extern f32 three_component_dot_product(Vec3 *, Vec3 *);
extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
extern void smoke_puff_spawn(Vec3 *, f32, void *);
extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);

static inline u8 Sfx_IsVisible(Vec3 *pos, f32 *outDist) {
    Mat43 *v = &F5_PTR_GET(g_ViewCamera, Viewport)->view;
    Vec3 d;
    Vec3 fwd;
    d.x = pos->x - v->t.x;
    d.y = pos->y - v->t.y;
    d.z = pos->z - v->t.z;
    fwd.x = v->m[2];
    fwd.y = v->m[5];
    fwd.z = v->m[8];
    *outDist = vec3_length(&d);
    if (*outDist > 0.0f && three_component_dot_product(&fwd, &d) / *outDist > 0.173648f) {
        return 1;
    }
    return 0;
}

u16 Sfx_SpawnSmokePuff(Vec3 *pos, f32 size, f32 life) {
    SfxEmitterParamsInt p;
    f32 dist;
    s32 maxP;
    f32 s1, s2;
    u16 id;

    if (!Sfx_IsVisible(pos, &dist)) {
        return 0xFFFF;
    }
    maxP = 20;
    if (dist > 6.0f) {
        maxP = (s32)(120.0f / dist);
        if (maxP < 1) {
            maxP = 1;
        }
    }
    size = (dist / 4.5f) * size;
    s1 = size * 3.0f * 0.5f;
    s2 = size * 0.0005f;
    p.radius = 5.0f;
    p.pos = *pos;
    p.vel.x = 0.0f;
    p.vel.y = -life;
    p.vel.z = 0.0f;
    p.speedVar = 0.0f;
    p.dir.x = 0.0f;
    p.dir.y = 0.0f;
    p.dir.z = 1.0f;
    p.side.x = 1.0f;
    p.side.y = 0.0f;
    p.side.z = 0.0f;
    p.spawnRadius = 0.025f;
    p.spreadDir = 360;
    p.spreadSide = 360;
    p.rate = 120.0f;
    p.rateVar = 0;
    p.rateDecay = 0;
    p.life = 1.0f;
    p.lifeVar = 0;
    p.drag = 0.0f;
    p.dragScale = 1.0f;
    p.velScale = 0;
    F5_PTR_SET(p.frames, void, F5_PTR_GET(g_ParticleSprites, u16) + 15);
    p.numFrames = 1;
    F5_PTR_SET(p.colors, void, F5_PTR_GET(particle_colors, u8) + 0x100);
    p.numColors = 0x10;
    p.sizeStart = (u16)(s1 * 256.0f + 1.0f);
    p.sizeEnd = (u16)(s2 * 256.0f + 1.0f);
    p.maxParticles = (u16)maxP;
    p.meshFlags = 0x09000000;
    p.flags = 0x0B;
    id = particle_emitter_create(&p);
    particle_emitter_add_force_field(id, &g_sfxForceSmoke);
    return id;
}

static inline void spawn_water_col(Vec3 *pos, Color4 *colour, f32 r0, f32 r1, f32 a, f32 b, f32 life) {
    WaterColParams prm;
    f32 dims[3];

    if (g_sfxWaterSpray != 0) {
        dims[1] = a;
        dims[0] = r0;
        dims[2] = r0;
        prm.f1C = 0xFFFF;
        prm.f1E = 3;
        F5_PTR_SET(prm.pos, Vec3, pos);
        F5_PTR_SET(prm.vel, Vec3, (Vec3 *)dims);
        prm.f18 = b;
        prm.f10 = 1.0f / life;
        prm.f0C = r1 - r0;
        F5_PTR_SET(prm.colour, Color4, colour);
        actor_create(&actor_water_spray_handler, &prm, 1, 0xF);
    }
}

s32 Sfx_EmberHandler(GameObj *obj, u16 msg, void *data) {
    SfxEmber *m = F5_PTR_GET(obj->data, SfxEmber);

    switch (msg) {
    case MSG_CREATE: {
        m->spr.flags = 0x201;
        m->spr.rgba = *F5_PTR_GET(((SfxEmberParams *)data)->colour, Color4);
        m->spr.pivotY = 0;
        m->spr.pivotX = 0;
        m->spr.width = ((SfxEmberParams *)data)->size;
        m->spr.height = ((SfxEmberParams *)data)->size;
        m->spr.angle = 0.0f;
        m->pos = *F5_PTR_GET(((SfxEmberParams *)data)->pos, Vec3);
        m->age = 0.0f;
        m->splashColour = *F5_PTR_GET(((SfxEmberParams *)data)->splashColour, Color4);
        random_cone_dir(&m->up, &m->fwd, 0.0f, 0x32, 0, 0);
        m->up.x = 1.0f - m->fwd.x;
        m->up.y = 1.0f - m->fwd.y;
        m->up.z = 1.0f - m->fwd.z;
        basis_orthonormalize(m);
        m->vel = m->fwd;
        vec3_scale_random_range(&m->vel, 0.8f, 3.5f);
        m->reserved64 = 0.0f;
        actor_list_add(g_ObjListMisc[0], obj);
        return 1;
    }
    case MSG_DESTROY:
        return 1;
    case MSG_UPDATE: {
        Vec3 cr;
        Vec3 v = { 0.0f, -1.0f, 0.0f };
        f32 dt = *(f32 *)data;
        f32 angle;
        Mat43 *cam;

        m->pos.x += m->vel.x * dt;
        m->pos.y += m->vel.y * dt;
        m->pos.z += m->vel.z * dt;
        m->vel.y += dt * 5.0f;
        hal_VecNormalizeTo(&m->fwd, &m->vel);
        angle = math_acos_via_asin_complement(three_component_dot_product(&v, &m->fwd)) * 57.29578f;
        cam = &F5_PTR_GET(g_ViewCamera, Viewport)->view;
        v.x = m->pos.x - cam->t.x;
        v.y = m->pos.y - cam->t.y;
        v.z = m->pos.z - cam->t.z;
        hal_VecCross(&cr, &v, &m->fwd);
        if (cr.y >= 0.0f) {
            m->spr.angle = -angle + 45.0f;
        } else {
            m->spr.angle = angle + 45.0f;
        }
        if (m->vel.y > 0.0f) {
            m->age += dt * 10.0f;
            if (m->age > 5.0f) {
                m->age = 5.0f;
            }
        }
        angle = World_GetHeight(m->pos.x, m->pos.z, g_HeightCache, NULL);
        if (angle < m->pos.y) {
            v.x = m->pos.x;
            v.y = angle - 0.2f;
            v.z = m->pos.z;
            spawn_water_col(&v, &m->splashColour, 0.05f, 0.2f, 0.2f, 0.4f, 0.5f);
            actor_destroy(obj->id);
            return 1;
        }
        return 1;
    }
    case MSG_DRAW: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        if (!frustum_sphere_test(F5_PTR_GET(args->view, void), NULL, &m->pos, 1.0f, NULL)) {
            return 1;
        }
        m->spr.material = F5_PTR_GET(g_ParticleSprites, u16)[(s32)m->age + 6];
        m->spr.pos[0] = (s16)(s32)((m->pos.x - args->camPos.x) * 256.0f);
        m->spr.pos[1] = (s16)(s32)((m->pos.y - args->camPos.y) * 256.0f);
        m->spr.pos[2] = (s16)(s32)((m->pos.z - args->camPos.z) * 256.0f);
        F5_PTR_SET(m->spr.next, SprPrim, F5_PTR_GET(F5_PTR_GET(args->overlay, HalObject)->prims, SprPrim));
        if (F5_PTR_GET(m->spr.next, SprPrim) != NULL) {
            F5_PTR_SET(F5_PTR_GET(m->spr.next, SprPrim)->prev, SprPrim, &m->spr);
        }
        F5_PTR_SET(m->spr.prev, SprPrim, NULL);
        F5_PTR_SET(F5_PTR_GET(args->overlay, HalObject)->prims, SprPrim, &m->spr);
        break;
    }
    default:
        break;
    }
    return 1;
}

void Sfx_SpawnEmbers(Vec3 *pos, f32 size, f32 arg2, f32 arg3) {
    EmberParams prm;
    u8 colA[4] = { 0x80, 0x30, 0x30, 0xFF };
    u8 colB[4] = { 0x7C, 0x22, 0x06, 0xFF };
    Vec3 p;
    Vec3 diff;
    Mat43 *v = &F5_PTR_GET(g_ViewCamera, Viewport)->view;
    f32 d;
    s32 n, i;

    diff.x = pos->x - v->t.x;
    diff.y = pos->y - v->t.y;
    diff.z = pos->z - v->t.z;
    d = vec3_length(&diff) / 2.5f;
    size *= d;
    n = (d > 0.0f) ? (s32)(7.0f / d) : 1;
    if (n > 7) {
        n = 7;
    }
    p.x = pos->x;
    p.z = pos->z;
    p.y = World_GetHeight(p.x, p.z, g_HeightCache, 0);
    F5_PTR_SET(prm.pos, Vec3, &p);
    prm.id = 0xFFFF;
    F5_PTR_SET(prm.colA, u8, colA);
    F5_PTR_SET(prm.colB, u8, colB);
    for (i = 0; i < n; i++) {
        prm.size = size + ((f32)(Rand_Next() & 0x7F) - 64.0f) / 1280.0f;
        if (prm.size <= 0.0f) {
            prm.size = 0.001f;
        }
        actor_create(Sfx_EmberHandler, &prm, 1, 10);
    }
    shockwave_spawn(0x8002, &p, NULL, colA, 0.05f, 0.18f, 0.4f, 0.5f);
    Sfx_SpawnSmokePuff(&p, 0.1f, 0.4f);
}

static inline void spawn_ring(Vec3 *pos, f32 r0, f32 r1, f32 life, f32 a, u16 id, u16 type) {
    WaterRingParams r;

    if (g_sfxWaterSpray) {
        r.id = id;
        r.type = type;
        F5_PTR_SET(r.pos, Vec3, pos);
        r.dimX = r0;
        r.dimZ = r0;
        r.dimY = a;
        F5_PTR_SET(r.dims, void, &r.dimX);
        r.extra = life;
        r.invLife = 1.0f / life;
        r.grow = r1 - r0;
        actor_create(actor_water_spray_handler, &r, 1, 0xF);
    }
}

s32 weapon_impact_fx_spawn(Vec3 *pos, Vec3 *vel, u16 objId, s32 arg3) {
    s32 type;
    Vec3 p;

    type = World_GetSurfaceType(pos->x, pos->z, g_HeightCache);
    if (type == 0) {
        smoke_puff_spawn(pos, 0.5f, g_dust_ramp_primary);
        if (objId != Player_GetObjId(0)) {
            return 0;
        }
        if (g_lastDecalTime + 0.1f < g_MissionTime) {
            g_lastDecalTime = g_MissionTime;
            debris_chunk_spawn(pos->x, pos->z, 0.08f, 0.08f, 12);
        }
        type = (s16)Rand_Next() % 100;
        if (type < 2) {
            p.x = vel->x;
            p.y = -1.0f;
            p.z = vel->z;
            Sfx_SpawnDebris(pos, &p, 20.0f, 0.5f, 0.1f);
        } else if (type < 10) {
            dust_cloud_emitter_spawn(pos, 0xFFFF, 1.2f, 0.25f, 0.8f, 0.5f);
        }
        if (g_CurrentLevelId == 0xD && pos->y >= 10.0f) {
            Sfx_SpawnEmbers(pos, 0.1f, 0.4f, 1.0f);
        }
        return 0;
    }

    if (type != 1) {
        return 0;
    }

    p.x = pos->x;
    p.z = pos->z;
    p.y = World_GetHeight(p.x, p.z, g_HeightCache, 0) - g_WaterAmpY;
    if (g_CurrentLevelId != 0xD) {
        ground_dust_burst_spawn(&p, 0.1f, 0.4f);
        smoke_puff_spawn(&p, 0.5f, g_dust_ramp_secondary);
        spawn_ring(&p, 0.05f, 0.4f, 0.3f, 0.3f, 0xFFFF, 1);
    } else if (objId == Player_GetObjId(0)) {
        Sfx_SpawnEmbers(pos, 0.1f, 0.4f, 1.0f);
    }
    return 1;
}

void actor_local_to_world_pos(u16 arg0, Vec3 *arg1, Vec3 *arg2) {
    f32 sp10[12];
    f32 sp40[12];
    f32 sp70[3];
    f32 sp80[3];
    ModelLocalMtx *temp_s0;
    BoundsYZ *temp_s3;
    BoundsYZ *temp_s4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    s32 temp_s7;
    ModelInstBounds *temp_s1;
    ModelDefBounds *temp_s2;
    temp_s7 = arg0;
    temp_s1 = (ModelInstBounds *)F5_PTR_LOAD((s8 *)(Obj_Get(temp_s7)) + 0xC, s32);
    temp_s0 = (unsigned char *)(temp_s1) + 0x28;
    temp_s2 = F5_PTR_GET(temp_s1->def, void);
    temp_s4 = (unsigned char *)(temp_s2) + 0x5C;
    hal_MtxTransformPoint(temp_s0, temp_s4, sp70);
    temp_s3 = (unsigned char *)(temp_s2) + 0x68;
    hal_MtxTransformPoint(temp_s0, temp_s3, sp80);
    temp_f4 = temp_s1->m00;
    temp_f0 = temp_s0->m10;
    temp_f2 = temp_s0->m20;
    arg1->x = (f32) ((temp_s2->maxX - temp_s2->minX) * sqrtf((temp_f4 * temp_f4) + (temp_f0 * temp_f0) + (temp_f2 * temp_f2)));
    temp_f4_2 = temp_s0->m01;
    temp_f0_2 = temp_s0->m11;
    temp_f2_2 = temp_s0->m21;
    arg1->y = (f32) ((temp_s3->y - temp_s4->y) * sqrtf((temp_f4_2 * temp_f4_2) + (temp_f0_2 * temp_f0_2) + (temp_f2_2 * temp_f2_2)));
    temp_f4_3 = temp_s0->m02;
    temp_f0_3 = temp_s0->m12;
    temp_f2_3 = temp_s0->m22;
    arg1->z = (f32) ((temp_s3->z - temp_s4->z) * sqrtf((temp_f4_3 * temp_f4_3) + (temp_f0_3 * temp_f0_3) + (temp_f2_3 * temp_f2_3)));
    if (arg2 != NULL) {
        arg2->x = sp70[0] + ((sp80[0] - sp70[0]) * 0.5f);
        arg2->y = (f32) (sp70[1] + ((sp80[1] - sp70[1]) * 0.5f));
        arg2->z = (f32) (sp70[2] + ((sp80[2] - sp70[2]) * 0.5f));
        pose_to_mtx34_scaled(sp40, Obj_GetFrame(temp_s7), 1.0f);
        hal_MtxInverse(sp10, sp40);
        hal_MtxTransformPoint(sp10, arg2, arg2);
    }
}

s32 actor_spark_arc_handler(WreckSmokeObj *obj, u16 msg, void *data) {
    SfxWreckSmoke *m = F5_PTR_GET(obj->data, SfxWreckSmoke);

    switch (msg) {
    case MSG_CREATE: {
        m = (SfxWreckSmoke *)heap_alloc(sizeof(SfxWreckSmoke), 0);
        F5_PTR_SET(obj->data, SfxWreckSmoke, m);
        F5_PTR_SET(m->node.children, void, NULL);
        F5_PTR_SET(m->node.parent, void, NULL);
        F5_PTR_SET(m->node.prev, HalNode, NULL);
        F5_PTR_SET(m->node.next, HalNode, NULL);
        m->node.flags = 0;
        F5_PTR_SET(m->node.objects, void, &m->obj);
        F5_PTR_SET(m->obj.source, void, NULL);
        F5_PTR_SET(m->obj.prev, void, NULL);
        F5_PTR_SET(m->obj.next, void, NULL);
        m->obj.flags = 0x49000000U;
        F5_PTR_SET(m->obj.lights, void, NULL);
        m->obj.numNormals = 0;
        m->obj.numVerts = 0;
        F5_PTR_SET(m->obj.prims, HalSprite, &m->spr);
        F5_PTR_SET(m->spr.prev, HalSprite, NULL);
        F5_PTR_SET(m->spr.next, HalSprite, NULL);
        m->spr.pos[2] = 0;
        m->spr.pos[1] = 0;
        m->spr.pos[0] = 0;
        m->spr.flags = 0x300;
        m->spr.flags |= Rand_Next() & 0x1C00;
        m->spr.rgba[2] = 0xFF;
        m->spr.rgba[1] = 0xFF;
        m->spr.rgba[0] = 0xFF;
        m->spr.rgba[3] = 0xFF;
        m->alpha = 255.0f;
        m->baseSize = ((SfxWreckSmokeParams *)data)->size;
        m->size = (f32)((fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.00390625f) + 0.625) * m->baseSize);
        m->growth = m->size * 2.0f - m->size;
        m->spr.height = m->size + 0.0001f;
        m->spr.width = m->spr.height;
        m->spr.material = g_ion_exp2_texmat_ids[0];
        node_pending_pair_clear(&m->obj);
        m->pos.x = -100.0f;
        m->pos.y = -100.0f;
        m->pos.z = -100.0f;
        m->phase = (f32)fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 160.0f);
        m->frame = m->phase * 16.0f;
        m->alpha = 255.0f - m->phase * 255.0f * 2.0f;
        m->objId = ((SfxWreckSmokeParams *)data)->objId;
        m->ref = Obj_MakeRef(0xFFFF, ((SfxWreckSmokeParams *)data)->objId);
        if (m->ref == 0xFFFF) {
            actor_destroy(obj->id);
            return 1;
        }
        m->surfaceScale = ((SfxWreckSmokeParams *)data)->surfaceScale;
        actor_list_add(g_ObjListMisc[0], obj);
        spark_arc_spawn_tmp(m->objId, &m->local, m->surfaceScale);
        return 1;
    }
    case MSG_DESTROY:
        if (m->ref != 0xFFFF) {
            List_Free(m->ref);
        }
        return 1;
    case MSG_UPDATE: {
        HalMatrix fm;
        if (Ref_GetId(m->ref) == 0xFFFF) {
            actor_destroy(obj->id);
            return 1;
        }
        m->phase += *(f32 *)data;
        m->frame = m->phase * 16.0f;
        m->alpha = 255.0f - m->phase * 255.0f * 2.0f;
        m->size += m->growth * *(f32 *)data * 2.0f;
        m->spr.height = m->baseSize;
        m->spr.width = m->spr.height;
        if (m->phase <= 0.5f) {
            m->spr.rgba[3] = (u8)(u32)m->alpha;
        } else {
            m->alpha = 255.0f;
            m->phase = 0.0f;
            m->frame = 0.0f;
            spark_arc_spawn_tmp(m->objId, &m->local, m->surfaceScale);
            m->size = (f32)((fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.00390625f) + 0.625) * m->baseSize);
            m->growth = m->size * 2.0f - m->size;
            m->spr.height = m->size;
            m->spr.width = m->spr.height;
        }
        pose_to_mtx34_scaled(&fm, Obj_GetFrame(m->objId), 1.0f);
        hal_MtxTransformPoint(&fm, &m->local, &m->pos);
        return 1;
    }
    case MSG_DRAW: {
        cast_walk_rec_init_triple(&m->node.local, m->pos.x, m->pos.y, m->pos.z);
        m->spr.material = g_ion_exp2_texmat_ids[(s32)m->frame % 8];
        if (frustum_sphere_test(F5_PTR_GET(((WreckSmokeDrawArgs *)data)->view, DrawView), NULL, &m->pos, 1.0f, NULL)) {
            F5_PTR_SET(m->node.next, HalNode, F5_PTR_GET(F5_PTR_GET(((WreckSmokeDrawArgs *)data)->view, DrawView)->renderList, HalNode));
            if (F5_PTR_GET(m->node.next, HalNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(((WreckSmokeDrawArgs *)data)->view, DrawView)->renderList, HalNode)->prev, HalNode, &m->node);
            }
            F5_PTR_SET(F5_PTR_GET(((WreckSmokeDrawArgs *)data)->view, DrawView)->renderList, HalNode, &m->node);
            F5_PTR_SET(m->node.prev, HalNode, NULL);
        }
        break;
    }
    default:
        return 1;
    }
    return 1;
}

void fx_random_dir_toward_camera(Vec3 *outScaled, Vec3 *dir, f32 scale, s32 spread, s32 base, u8 mode) {
    ObjFrame cam;
    Quat q;
    Quat q1;
    Quat q2;

    matrix_scatter_copy_orthonormalize(&cam, &F5_PTR_GET(g_ViewCamera, Viewport)->view);
    if (mode == 0) {
        if (spread == 0) {
            quat_from_unit_axis_angle(&q, &cam.up, (f32)base);
        } else {
            s32 r = (s16)Rand_Next() % spread;
            quat_from_unit_axis_angle(&q1, &cam.up, (f32)(base + r));
            quat_from_unit_axis_angle(&q2, &cam.fwd, (f32)(s16)Rand_Next());
            hal_QuatMul(&q2, &q1, &q);
        }
        quat_rotate_vector(&q, &cam.fwd, dir);
    } else if (spread == 0) {
        Vec3 right;
        Vec3 worldUp = {0.0f, 1.0f, 0.0f};
        Vec3 side;
        f32 len;

        hal_VecCross(&right, &cam.up, &cam.fwd);
        hal_VecCross(&side, &worldUp, &cam.fwd);
        len = vec3_length(&side);
        if (len > 1e-5f) {
            side.x /= len;
            side.y /= len;
            side.z /= len;
            hal_VecCross(&worldUp, &cam.fwd, &side);
            hal_VecNormalize(&worldUp);
            len = -math_scalar_util(three_component_dot_product(&right, &worldUp)) * 57.295780181884766f;
            quat_from_unit_axis_angle(&q, &cam.fwd, len);
            quat_rotate_vector(&q, &cam.up, &side);
        }
        hal_VecCross(&right, &side, &cam.fwd);
        if (vec3_length(&right) > 1e-5f) {
            drive_trig_pair_step(&q, &right, (f32)base);
            quat_rotate_vector(&q, &side, dir);
        }
    } else {
        s32 r = (s16)Rand_Next() % spread;
        quat_from_unit_axis_angle(&q1, &cam.fwd, (f32)(base + r));
        quat_from_unit_axis_angle(&q2, &cam.up, (f32)(s16)Rand_Next());
        hal_QuatMul(&q2, &q1, &q);
        quat_rotate_vector(&q, &cam.up, dir);
    }

    if (outScaled != NULL) {
        outScaled->x = dir->x * scale;
        outScaled->y = dir->y * scale;
        outScaled->z = dir->z * scale;
    }
}

void ground_shockwave_spawn(Vec3 *arg0, f32 arg1) {
    Color4 col = {{0xE7, 0xFA, 0xFF, 0xFF}};
    DLightParams p;
    f32 h;
    shockwave_spawn(3, arg0, NULL, &col, arg1 * 0.1f, arg1 * 0.7f, arg1 * 0.7f, arg1 * 0.37f);
    shockwave_spawn(1, arg0, NULL, &col, arg1 * 0.15f, arg1 * 1.5f, arg1 * 0.5f, arg1 * 0.7f);
    h = World_GetHeight(arg0->x, arg0->z, g_HeightCache, 0) - 2.0f;
    if (h < arg0->y) {
        p.pos.x = arg0->x;
        p.pos.y = h;
        p.pos.z = arg0->z;
        p.palette = g_weapon_lights_pal;
        p.colour = 0x30;
        p.colour2 = 0x40;
        p.radius = 4.0f;
        p.flags = 0x300;
        p.rate = 30.0f;
        actor_create(&DLight_Handler, &p, 2, 15);
    }
}

s32 actor_glow_pulse_handler(GlowPulseObj *arg0, u16 arg1, void *arg2) {
    SfxSprite *s0 = (SfxSprite *)F5_PTR_GET(arg0->data, void);

    switch (arg1) {
    case MSG_CREATE: {
        SfxSpriteParams *init = (SfxSpriteParams *)arg2;
        s0->flags = 0x301;
        s0->r = 0xFF;
        s0->g = 0xFF;
        s0->b = 0xFF;
        s0->a = 0xFF;
        s0->sz = 0;
        s0->sy = 0;
        s0->sx = 0;
        s0->pivotY = 0;
        s0->pivotX = 0;
        s0->angle = 0;
        s0->size = init->size;
        s0->speed = init->speed;
        s0->material = F5_PTR_GET(g_ParticleSprites, u16)[0x10];
        s0->sprWidth = 0.001f;
        s0->sprHeight = 0.001f;
        s0->pos = *F5_PTR_GET(init->pos, Vec3);
        s0->age = 0.0f;
        s0->rate = init->rate;
        s0->width = 1.0f;
        s0->height = 1.0f;
        s0->growth = init->endSize - init->size;
        s0->pull = init->pull;
        s0->widthScale = init->width;
        s0->heightScale = init->height;
        s0->fadeLen = init->fadeLen;
        if (s0->fadeLen == 0.0f) {
            s0->fadeLen = 0.033333335f;
        }
        actor_list_add(g_ObjListMisc[0], arg0);
        return 1;
    }
    case MSG_DESTROY:
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)arg2;
        s0->age += s0->rate * dt;
        if (s0->age < 1.0f) {
            s0->width = s0->size + ((1.0f - __cosf(s0->age * 3.1415927f * 0.5f)) * s0->growth * (s0->speed * 3.0f) * s0->widthScale);
            s0->height = s0->size + ((1.0f - __cosf(s0->age * 3.1415927f * 0.5f)) * s0->growth * (s0->speed * 0.25f) * s0->heightScale);
            s0->sprWidth = s0->width;
            if (s0->sprWidth < 0.001f) {
                s0->sprWidth = 0.001f;
            }
            s0->sprHeight = s0->height;
            if (s0->sprHeight < 0.001f) {
                s0->sprHeight = 0.001f;
            }
            if (s0->age > s0->fadeLen) {
                s0->a = (u8)((1.0f - s0->age) * (1.0f / s0->fadeLen) * 255.0f);
            }
            if (s0->pull > 0.0f) {
                f32 diff[3];
                Mat43 *sub = &F5_PTR_GET(g_ViewCamera, Viewport)->view;
                diff[0] = sub->t.x - s0->pos.x;
                diff[1] = sub->t.y - s0->pos.y;
                diff[2] = sub->t.z - s0->pos.z;
                s0->pos.x += diff[0] * s0->pull * dt;
                s0->pos.y += diff[1] * s0->pull * dt;
                s0->pos.z += diff[2] * s0->pull * dt;
            }
        } else {
            actor_destroy(arg0->id);
            return 1;
        }
        break;
    }
    case MSG_DRAW: {
        GlowPulseDrawArgs *draw = (GlowPulseDrawArgs *)arg2;
        if (frustum_sphere_test(F5_PTR_GET(draw->cam, void), NULL, &s0->pos, (s0->width > s0->height) ? s0->width : s0->height, NULL)) {
            void *head;
            s0->sx = (s16)((s0->pos.x - draw->cam_pos.x) * 256.0f);
            s0->sy = (s16)((s0->pos.y - draw->cam_pos.y) * 256.0f);
            s0->sz = (s16)((s0->pos.z - draw->cam_pos.z) * 256.0f);
            head = F5_PTR_LOAD((u8 *)F5_PTR_GET(draw->overlay, void) + 0x20, void);
            F5_PTR_SET(s0->next, void, head);
            if (head != NULL) {
                F5_PTR_STORE((u8 *)head + 0x4, void, s0);
            }
            F5_PTR_SET(s0->prev, void, NULL);
            F5_PTR_STORE((u8 *)F5_PTR_GET(draw->overlay, void) + 0x20, void, s0);
            break;
        }
        return 1;
    }
    default:
        return 1;
    }
    return 1;
}

#define RAND_AXIS(half, sc) (((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / ((half) * 0.5f * (sc))))
void spark_arc_spawn(u16 objId, Vec3 *outWorld, Vec3 *outLocal, f32 scale) {
    Vec3 v;
    Vec3 p;
    Vec3 center;
    HalMatrix fm;
    Viewport *cam = F5_PTR_GET(g_ViewCamera, Viewport);
    SparkObjFrame *f = Obj_GetFrame(objId);
    f32 dotFwd, dotUp, dotRight;

    v.x = f->pos.x - cam->view.t.x;
    v.y = f->pos.y - cam->view.t.y;
    v.z = f->pos.z - cam->view.t.z;
    dotFwd = vec3_length(&v);
    if (dotFwd == 0.0f) {
        *outWorld = f->pos;
        return;
    }
    v.x /= dotFwd;
    v.y /= dotFwd;
    v.z /= dotFwd;
    dotFwd = three_component_dot_product(&f->fwd, &v);
    dotUp = three_component_dot_product(&f->up, &v);
    hal_VecCross(&p, &f->up, &f->fwd);
    dotRight = three_component_dot_product(&p, &v);
    actor_local_to_world_pos(objId, &v, &center);
    switch ((s16)((s16)Rand_Next() % 3)) {
    case SPARK_FACE_Z:
        p.x = RAND_AXIS(v.x, scale);
        p.y = RAND_AXIS(v.y, scale);
        if (dotFwd >= 0.0f) {
            p.z = v.z * -0.5f * scale;
        } else {
            p.z = v.z * 0.5f * scale;
        }
        break;
    case SPARK_FACE_Y:
        p.x = RAND_AXIS(v.x, scale);
        if (dotUp >= 0.0f) {
            p.y = v.y * -0.5f * scale;
        } else {
            p.y = v.y * 0.5f * scale;
        }
        p.z = RAND_AXIS(v.z, scale);
        break;
    case SPARK_FACE_X:
        if (dotRight >= 0.0f) {
            p.x = v.x * -0.5f * scale;
        } else {
            p.x = v.x * 0.5f * scale;
        }
        p.y = RAND_AXIS(v.y, scale);
        p.z = RAND_AXIS(v.z, scale);
        break;
    }
    p.x = center.x + p.x;
    p.y = center.y + p.y;
    p.z = center.z + p.z;
    if (outLocal != NULL) {
        *outLocal = p;
    }
    pose_to_mtx34_scaled(&fm, f, 1.0f);
    hal_MtxTransformPoint(&fm, &p, outWorld);
}

void spark_arc_spawn_between(u16 arg0, Vec3 *arg1, Vec3 *arg2, Vec3 *arg3, f32 arg4) {
    f32 sp10[3];
    f32 sp20[3];
    f32 sp30[3];
    f32 sp40[12];
    s32 temp_s0;
    temp_s0 = arg0;
    pose_to_mtx34_scaled(sp40, Obj_GetFrame(temp_s0), 1.0f);
    actor_local_to_world_pos(temp_s0, sp10, sp20);
    sp30[0] = sp20[0] - (sp10[0] * 0.5f * arg4);
    sp30[1] = sp20[1] + (sp10[1] * 0.5f * arg4);
    sp30[2] = sp20[2] - (sp10[2] * 0.5f * arg4);
    hal_MtxTransformPoint(sp40, sp30, arg1);
    sp30[0] = sp20[0] + (sp10[0] * 0.5f * arg4);
    sp30[1] = sp20[1] + (sp10[1] * 0.5f * arg4);
    sp30[2] = sp20[2] - (sp10[2] * 0.5f * arg4);
    hal_MtxTransformPoint(sp40, sp30, sp30);
    arg2->x = (f32) (sp30[0] - arg1->x);
    arg2->y = (f32) (sp30[1] - arg1->y);
    arg2->z = (f32) (sp30[2] - arg1->z);
    sp30[0] = sp20[0] - (sp10[0] * 0.5f * arg4);
    sp30[1] = sp20[1] + (sp10[1] * 0.5f * arg4);
    sp30[2] = sp20[2] + (sp10[2] * 0.5f * arg4);
    hal_MtxTransformPoint(sp40, sp30, sp30);
    arg3->x = (f32) (sp30[0] - arg1->x);
    arg3->y = (f32) (sp30[1] - arg1->y);
    arg3->z = (f32) (sp30[2] - arg1->z);
}

static inline void backtrack(HitPosVel *src, Vec3 *out, f32 dt) {
    out->x = src->x - src->vx * dt;
    out->y = src->y - src->vy * dt;
    out->z = src->z - src->vz * dt;
}

void weapon_hit_fx_spawn(WeaponHitInfo *arg0) {
    HitPosVel *src = F5_PTR_GET(arg0->pos, HitPosVel);
    if (src != NULL) {
        Vec3 pos;
        Vec3 unused;
        if (g_LoopMode == 0) {
            backtrack(src, &pos, 0.2f);
        } else {
            *(Vec3i *)&pos = *(Vec3i *)src;
        }
        switch (arg0->type) {
        case SHOT_BOMB:
        case SHOT_AI_BOMB:
            break;
        case SHOT_ION:
            ion_flash_spawn(&pos, 0.4f, 0.8f, 0);
            break;
        case SHOT_MISSILE:
        case SHOT_AI_MISSILE:
        case SHOT_TORPEDO:
        case SHOT_CLUSTER:
            ion_spark_spawn(&pos, 0.6f);
            break;
        default:
            Sfx_SpawnSmokePuff(&pos, 0.05f, 0.2f);
            ion_spark_spawn(&pos, 0.2f);
            break;
        }
    }
}

static inline f32 dist_to_cam(Vec3 *pos) {
    Mat43 *m = &F5_PTR_GET(g_ViewCamera, Viewport)->view;
    Vec3 diff;
    diff.x = pos->x - m->t.x;
    diff.y = pos->y - m->t.y;
    diff.z = pos->z - m->t.z;
    return vec3_length(&diff);
}

void Sfx_UpdateLevelStrikes(void) {
    Vec3 d;
    Vec3 camPos;
    Vec3 fwd;
    Vec3 vel;
    u8 cand[12];
    StrikeEmberParams prm;
    s32 count;
    u32 i;
    s32 cont;
    Mat43 *m;
    LevelActor *point;
    f32 dist;
    f32 size;
    s32 n;

    if (g_CurrentLevelId == 13 && g_MissionTime > g_sfxNextStrikeTime) {
        m = &F5_PTR_GET(g_ViewCamera, Viewport)->view;
        camPos.x = m->t.x;
        camPos.y = m->t.y;
        camPos.z = m->t.z;
        fwd.x = m->m[2];
        fwd.y = m->m[5];
        fwd.z = m->m[8];
        i = 0;
        count = 0;
        do {
            f32 distSq;
            if (i >= F5_PTR_GET(g_TrigGrid, LevelActorTable)->numPoints) {
                break;
            }
            point = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(g_TrigGrid, LevelActorTable)->points, F5Ptr32), i, LevelActor);
            d.x = point->pos.x - camPos.x;
            d.y = point->pos.y - camPos.y;
            d.z = point->pos.z - camPos.z;
            distSq = d.x * d.x + d.y * d.y + d.z * d.z;
            if (distSq < 900.0f) {
                f32 len = sqrtf(distSq);
                if (len > 0.0f && three_component_dot_product(&fwd, &d) / len >= 0.0f) {
                    cand[count] = i;
                    count++;
                }
            }
            i++;
        } while ((1U ^ (((u32)cand << 1) & 1U)) != 0);
        if (count != 0) {
            Color4 colA = { { 0xF2, 0x90, 0x90, 0xFF } };
            Color4 colB = { { 0xA6, 0x39, 0x1C, 0xFF } };
            Vec3 pos;
            Vec3 epos;

            point = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(g_TrigGrid, LevelActorTable)->points, F5Ptr32), cand[Rand_Next() % count], LevelActor);
            size = 0.2f;
            dist = dist_to_cam(&point->pos);
            if (dist > 4.0f) {
                dist = 4.0f;
            }
            dist /= 2.5f;
            size *= dist;
            n = (dist > 0.0f) ? (s32)(12.0f / dist) : 1;
            if (n >= 8) {
                n = 12;
            }
            pos.x = point->pos.x;
            pos.z = point->pos.z;
            pos.y = World_GetHeight(pos.x, pos.z, g_HeightCache, NULL);
            prm.id = 0xFFFF;
            F5_PTR_SET(prm.colA, Color4, &colA);
            F5_PTR_SET(prm.colB, Color4, &colB);
            F5_PTR_SET(prm.pos, Vec3, &epos);
            epos.y = pos.y;
            for (i = 0; (s32)i < n; i++) {
                epos.x = pos.x + ((f32)(Rand_Next() & 0x7F) - 64.0f) / 106.666664f;
                epos.z = pos.z + ((f32)(Rand_Next() & 0x7F) - 64.0f) / 106.666664f;
                prm.size = size + ((f32)(Rand_Next() & 0x7F) - 64.0f) / 640.0f;
                if (prm.size <= 0.0f) {
                    prm.size = 0.001f;
                }
                actor_create(&Sfx_EmberHandler, &prm, 1, 10);
            }
            shockwave_spawn(0x8002, &pos, NULL, &colA, 0.4f, 1.3f, 0.4f, 0.5f);
            pos.y -= 0.3f;
            Sfx_SpawnSmokePuff(&pos, 0.2f, 0.4f);
            smoke_puff_spawn(&pos, 2.5f, g_dust_ramp_secondary);
            if (Rand_Next() & 3) {
                f32 life;
                f32 scale;
                random_cone_dir(&fwd, &vel, 0.6f, 40, 0, 0);
                pos.x += fwd.x;
                pos.y += fwd.y;
                pos.z += fwd.z;
                vec3_scale_random_range(&vel, 0.5f, 1.5f);
                life = -(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f + 3.0f);
                scale = ((f32)(Rand_Next() & 0x7F) - 64.0f) / 320.0f + 0.8f;
                Sfx_SpawnDebris(&pos, &vel, 10.0f, life, scale);
            }
            fwd.x = fwd.y = fwd.z = 0.0f;
            sndAddEmitter(NULL, &pos, &fwd, 18.0f, 0.5f, 0, 124, 90, 20);
            g_sfxNextStrikeTime = (f32)((f64)g_MissionTime + (fabs((f64)(((f32)(Rand_Next() & 0x7F) - 64.0f) * 0.015625f)) + 0.5) / (f64)((f32)count / 3.0f));
        } else {
            g_sfxNextStrikeTime = g_MissionTime;
        }
    }
}

u16 Sfx_AttachEmitterToNode(u16 parent, Vec3 *pos, void *offset, f32 size, f32 rate, void *colors) {
    SfxEmitterParamsInt p;
    f32 s0 = size * 0.5f;
    f32 s1 = size * 3.0f * 0.5f;
    u16 id;

    p.radius = 5.0f;
    p.pos = *pos;
    p.vel.x = 0.0f;
    p.vel.y = -rate;
    p.vel.z = 0.0f;
    p.speedVar = 0.0f;
    p.dir.x = 0.0f;
    p.dir.y = 0.0f;
    p.dir.z = 1.0f;
    p.side.x = 1.0f;
    p.side.y = 0.0f;
    p.side.z = 0.0f;
    p.spawnRadius = 0.025f;
    p.spreadDir = 30;
    p.spreadSide = 30;
    p.rate = 10.0f;
    p.rateVar = 0;
    p.rateDecay = 0;
    p.life = 0.5f;
    p.lifeVar = 0;
    p.drag = 0.05f;
    p.dragScale = 1.0f;
    p.velScale = 0;
    F5_PTR_SET(p.frames, void, F5_PTR_GET(g_ParticleSprites, u16) + 14);
    p.numFrames = 1;
    if (colors == NULL) {
        if (g_CurrentLevelId == 4) {
            F5_PTR_SET(p.colors, void, F5_PTR_GET(particle_colors, u8) + 0xC0);
        } else {
            F5_PTR_SET(p.colors, void, F5_PTR_GET(particle_colors, u8) + 0x80);
        }
        p.numColors = 0x10;
    } else {
        F5_PTR_SET(p.colors, void, colors);
        p.numColors = 0x10;
    }
    p.sizeStart = (u16)(s0 * 256.0f + 1.0f);
    p.sizeEnd = (u16)(s1 * 256.0f + 1.0f);
    p.maxParticles = 5;
    p.meshFlags = 0x09000000;
    p.flags = 3;
    id = particle_emitter_create(&p);
    particle_emitter_add_force_field(id, &g_sfxForceDust);
    Particle_AttachEmitter(id, parent, offset, 0.0f);
    return id;
}

s32 actor_craft_wake_handler(WakeObj *obj, u16 msg, void *data) {
    SfxWake *wake = F5_PTR_GET(obj->data, SfxWake);

    switch (msg) {
    case MSG_CREATE: {
        SfxWakeParams *p = (SfxWakeParams *)data;
        Vec3 right;
        Vec3 at;
        QuatXYZW q, q1, q2;
        f32 off;

        F5_PTR_SET(wake->inst, ModelInst, hob_inst_create_cloned_mesh("wake"));
        Model_SetDrawFlags(F5_PTR_GET(wake->inst, ModelInst), NULL, 0x09010000, 0);
        F5_PTR_SET(wake->inst2, ModelInst, hob_inst_create_cloned_mesh("wake"));
        Model_SetDrawFlags(F5_PTR_GET(wake->inst2, ModelInst), NULL, 0x09010000, 0);

        wake->left = *F5_PTR_GET(p->frame, SfxFrame);
        hal_VecCross(&right, &wake->left.up, &wake->left.fwd);
        off = ((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / p->halfSize);
        at.x = wake->left.pos.x + right.x * off;
        at.y = wake->left.pos.y + right.y * off;
        at.z = wake->left.pos.z + right.z * off;
        Sfx_AttachEmitterToNode(p->objId, &at, F5_PTR_GET(p->vel, Vec3), p->scale, p->k, F5_PTR_GET(p->colB, void));

        wake->fwd = wake->left.fwd;
        wake->up = wake->left.up;

        wake->left.pos.x -= right.x * p->halfSize;
        wake->left.pos.y -= right.y * p->halfSize;
        wake->left.pos.z -= right.z * p->halfSize;

        quat_from_unit_axis_angle(&q, &right, 5.0f);
        quat_from_unit_axis_angle(&q1, &wake->left.fwd, p->b);
        hal_QuatMul(&q, &q1, &q2);
        q1 = q2;
        quat_from_unit_axis_angle(&q2, &wake->left.up, p->a);
        hal_QuatMul(&q1, &q2, &q);
        quat_rotate_vector(&q, &wake->left.fwd, &wake->left.fwd);
        quat_rotate_vector(&q, &wake->left.up, &wake->left.up);

        wake->right = *F5_PTR_GET(p->frame, SfxFrame);
        wake->right.pos.x += right.x * p->halfSize;
        wake->right.pos.y += right.y * p->halfSize;
        wake->right.pos.z += right.z * p->halfSize;

        quat_from_unit_axis_angle(&q, &right, 5.0f);
        quat_from_unit_axis_angle(&q1, &wake->right.fwd, -p->b);
        hal_QuatMul(&q, &q1, &q2);
        q1 = q2;
        quat_from_unit_axis_angle(&q2, &wake->right.up, -p->a);
        hal_QuatMul(&q1, &q2, &q);
        quat_rotate_vector(&q, &wake->right.fwd, &wake->right.fwd);
        quat_rotate_vector(&q, &wake->right.up, &wake->right.up);

        wake->tint[0] = F5_PTR_GET(p->colA, u8)[0];
        wake->tint[1] = F5_PTR_GET(p->colA, u8)[1];
        wake->tint[2] = F5_PTR_GET(p->colA, u8)[2];
        wake->tint[3] = 0xFF;
        hob_inst_tint_vertex_colors(F5_PTR_GET(wake->inst, ModelInst), wake->tint);
        hob_inst_tint_vertex_colors(F5_PTR_GET(wake->inst2, ModelInst), wake->tint);

        wake->radius = F5_PTR_GET(F5_PTR_GET(wake->inst, ModelInst)->def, ModelDef)->sphereScale;
        wake->scale.x = 0.2f;
        wake->scale.y = 0.2f;
        wake->scale.z = p->c * 0.2f;
        wake->growth.x = 0.2f;
        wake->growth.y = 0.2f;
        wake->growth.z = p->c * 0.4f;
        wake->age = 0.0f;
        wake->rate = p->invLife;
        actor_list_add(g_ObjListMisc[0], obj);
        break;
    }
    case MSG_DESTROY:
        hob_inst_destroy(F5_PTR_GET(wake->inst, ModelInst));
        hob_inst_destroy(F5_PTR_GET(wake->inst2, ModelInst));
        return 1;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;

        wake->age += dt * wake->rate;
        if (wake->age < 1.0f) {
            wake->tint[3] = (u8)(255.0f - wake->age * 255.0f);
            hob_inst_tint_vertex_colors(F5_PTR_GET(wake->inst, ModelInst), wake->tint);
            hob_inst_tint_vertex_colors(F5_PTR_GET(wake->inst2, ModelInst), wake->tint);
            wake->scale.x += wake->growth.x * dt * wake->rate;
            wake->scale.y += wake->growth.y * dt * wake->rate;
            wake->scale.z += wake->growth.z * dt * wake->rate;
            wake->left.pos.y += dt * 0.2f;
            wake->right.pos.y += dt * 0.2f;
            break;
        }
        actor_destroy(obj->id);
        return 1;
    }
    case MSG_DRAW: {
        WakeDrawArgs *args = (WakeDrawArgs *)data;

        pose_to_mtx34_vec_scale(&F5_PTR_GET(wake->inst, ModelInst)->local, &wake->left, &wake->scale);
        Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(wake->inst, ModelInst), &wake->left, wake->radius);
        pose_to_mtx34_vec_scale(&F5_PTR_GET(wake->inst2, ModelInst)->local, &wake->right, &wake->scale);
        Model_Draw(F5_PTR_GET(args->view, void), F5_PTR_GET(wake->inst2, ModelInst), &wake->right, wake->radius);
        return 1;
    }
    default:
        break;
    }
    return 1;
}

void craft_wake_spawn_alt(u16 objId, ObjBody *pos, f32 size, f32 a, f32 b, f32 c, f32 d, Vec3 *vel, f32 scale) {
    CraftWakeAltParams p;

    if (!g_sfxWaterSpray) {
        return;
    }
    if (g_MissionTime < g_sfxNextImpactTime) {
        return;
    }
    g_sfxNextImpactTime = g_MissionTime + (4.0f / 30.0f);

    if (c > 0.0f && vec3_length(&pos->vel) > 0.0f) {
        if (World_GetSurfaceType(pos->pos.x, pos->pos.z, g_HeightCache) == 0) {
            F5_PTR_SET(p.colA, void, F5_PTR_SET(p.colB, void, g_dust_ramp_primary));
        } else {
            F5_PTR_SET(p.colA, void, k_water_spray_white_rgba);
            F5_PTR_SET(p.colB, void, NULL);
        }
        F5_PTR_SET(p.pos, Vec3, &pos->pos);
        p.halfSize = size * 0.5f;
        p.c = c;
        p.a = a;
        p.b = b;
        p.invLife = 1.0f / d;
        p.objId = objId;
        F5_PTR_SET(p.vel, Vec3, vel);
        p.scale = scale;
        p.k = 0.3f;
        actor_create(actor_craft_wake_handler, &p, 2, 0xF);
    }

    if (g_CurrentLevelId == 0xD) {
        WakeEmberParams prm;
        Color4 colA = {{0xC4, 0x60, 0x60, 0xFF}};
        Color4 colB = {{0xA6, 0x39, 0x1C, 0xFF}};
        Vec3 p3;
        Vec3 diff;
        Mat43 *camMtx = &F5_PTR_GET(g_ViewCamera, Viewport)->view;
        f32 dist;
        f32 sz;
        s32 n;
        s32 i;

        diff.x = pos->pos.x - camMtx->t.x;
        diff.y = pos->pos.y - camMtx->t.y;
        diff.z = pos->pos.z - camMtx->t.z;
        dist = vec3_length(&diff) / 2.5f;
        sz = dist * 0.05f;
        if (dist > 0.0f) {
            n = (s32)(7.0f / dist);
        } else {
            n = 1;
        }
        if (n > 7) {
            n = 7;
        }

        p3.x = pos->pos.x;
        p3.z = pos->pos.z;
        p3.y = World_GetHeight(p3.x, p3.z, g_HeightCache, 0);

        F5_PTR_SET(prm.pos, Vec3, &p3);
        prm.id = 0xFFFF;
        F5_PTR_SET(prm.colA, void, &colA);
        F5_PTR_SET(prm.colB, void, &colB);

        for (i = 0; i < n; i++) {
            prm.size = sz + ((f32)(Rand_Next() & 0x7F) - 64.0f) / 1280.0f;
            if (prm.size <= 0.0f) {
                prm.size = 0.001f;
            }
            actor_create(Sfx_EmberHandler, &prm, 1, 0xA);
        }
        Sfx_SpawnSmokePuff(&p3, 0.1f, 0.5f);
    }
}

void spark_arc_actor_spawn(void *arg0, s16 arg1, f32 arg2, u8 arg3) {
    SparkArcParams args;
    if (arg0 != 0) {
        ion_flash_spawn(arg0, arg2, arg2 + arg2, 0);
    }
    if (arg3 != 0) {
        args.objId = arg1;
        args.size = arg2;
        args.surfaceScale = 0.6f;
        actor_create(actor_spark_arc_handler, &args, 4, 10);
    }
}

f32 fx_dist_to_camera(Vec3 *arg0) {
    f32 sp10[3];
    Mat43 *temp_v0;
    temp_v0 = &F5_PTR_GET(g_ViewCamera, Viewport)->view;
    sp10[0] = arg0->x - temp_v0->t.x;
    sp10[1] = arg0->y - temp_v0->t.y;
    sp10[2] = arg0->z - temp_v0->t.z;
    return vec3_length(sp10);
}

static inline u16 helper(Vec3 *arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    GlowPulseParams args;
    F5_PTR_SET(args.pos, Vec3, arg0);
    args.rate = 1.0f;
    if (arg9 > 0.0f) {
        args.rate = 1.0f / arg9;
    }
    args.speed = arg4;
    args.pull = arg7;
    args.size = arg2;
    args.endSize = arg3;
    args.width = arg5;
    args.height = arg6;
    args.fadeLen = arg8;
    args.parentId = arg1;
    return actor_create(actor_glow_pulse_handler, &args, 1, 100);
}

u16 glow_pulse_spawn_simple(Vec3 *arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4) {
    return helper(arg0, arg1, arg2, arg3, 4.0f / 3.0f, 1.0f, 1.0f, 3.0f, 0.5f, arg4);
}

u16 glow_pulse_spawn(Vec3 *arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    GlowPulseParams args;
    F5_PTR_SET(args.pos, Vec3, arg0);
    args.rate = 1.0f;
    if (arg9 > 0.0f) {
        args.rate = 1.0f / arg9;
    }
    args.speed = arg4;
    args.width = arg5;
    args.height = arg6;
    args.pull = arg7;
    args.fadeLen = arg8;
    args.size = arg2;
    args.endSize = arg3;
    args.parentId = arg1;
    return actor_create(actor_glow_pulse_handler, &args, 1, 100);
}

void fx_predict_position(void *arg0, void *arg1, void *arg2, f32 arg3) {
    (*(f32 *)(arg2)) = (f32) ((*(f32 *)(arg0)) - ((*(f32 *)((s8 *)(arg0) + (0xC))) * arg3));
    (*(f32 *)((s8 *)(arg2) + (4))) = (f32) ((*(f32 *)((s8 *)(arg0) + (4))) - ((*(f32 *)((s8 *)(arg0) + (0x10))) * arg3));
    (*(f32 *)((s8 *)(arg2) + (8))) = (f32) ((*(f32 *)((s8 *)(arg0) + (8))) - ((*(f32 *)((s8 *)(arg0) + (0x14))) * arg3));
}

void spark_arc_spawn_simple(u16 arg0, Vec3 *arg1, f32 arg2) {
    spark_arc_spawn(arg0, arg1, NULL, arg2);
}

u16 water_spray_spawn_at_actor(u16 arg0, void *arg1) {
    WaterSprayAttachParams p;
    if (g_sfxWaterSpray != 0) {
        p.parentObj = arg0;
        F5_PTR_SET(p.dims, void, arg1);
        p.type = 0;
        return actor_create(&actor_water_spray_handler, &p, 1, ((ActorPrioObj *)Obj_Get(arg0))->prio + 1);
    }
    return 0xFFFF;
}

void water_splash_spawn(Vec3 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    if (g_sfxWaterSpray != 0) {
        WaterSplashParams p;
        Vec3 v;
        p.parentObj = 0xFFFF;
        v.y = arg3;
        p.type = 2;
        F5_PTR_SET(p.pos, Vec3, arg0);
        v.x = arg1;
        v.z = arg1;
        F5_PTR_SET(p.dims, Vec3, &v);
        p.extra = arg4;
        p.invLife = 1.0f / arg5;
        p.grow = arg2 - arg1;
        actor_create(&actor_water_spray_handler, &p, 1, 15);
        ground_dust_burst_spawn(arg0, arg2 * 0.75f, arg4 * 0.4f);
        v.x = arg0->x;
        v.y = (arg0->y - g_WaterAmpY) - 0.05f;
        v.z = arg0->z;
        shockwave_spawn_oriented(&v, NULL, 0, arg1 * 0.3f, arg2 * 0.6f, arg5 * 2.2f);
    }
}

void craft_wake_spawn(s16 arg0, u8 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, Vec3 *arg7, f32 arg8) {
    CraftWakeSpawnParams args;
    if (g_sfxWaterSpray != 0 && arg5 > 0.0f && vec3_length(arg1 + 0x24) > 0.0f) {
        F5_PTR_SET(args.frame, u8, arg1);
        args.c = arg5;
        args.a = arg3;
        args.objId = arg0;
        F5_PTR_SET(args.colB, void, NULL);
        args.b = arg4;
        args.invLife = 1.0f / arg6;
        F5_PTR_SET(args.vel, Vec3, arg7);
        args.halfSize = arg2 * 0.5f;
        args.k = 0.3f;
        args.scale = arg8;
        F5_PTR_SET(args.colA, u8, k_water_spray_white_rgba);
        actor_create(actor_craft_wake_handler, &args, 2, 15);
    }
}

void spark_arc_spawn_tmp(u16 arg0, void *arg1, f32 arg2) {
    f32 sp10[3];
    spark_arc_spawn(arg0, sp10, arg1, arg2);
}
