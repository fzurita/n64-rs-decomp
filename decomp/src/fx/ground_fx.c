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
    u32 pad00;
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
    f32 grow;
    f32 invLife;
    f32 reserved14;
    f32 extra;
    u16 parentObj;
    u16 type;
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
typedef struct {
    f32 m00, m01, m02;
    f32 m10, m11, m12;
    f32 m20, m21, m22;
    Vec3 t;
} ModelLocalMtx;
typedef struct {
    u8 pad_0[0x5C];
    Vec3 minBounds;
    Vec3 maxBounds;
} ModelDefBounds;
typedef struct {
    F5_PTR_CELL(ModelDefBounds) def;
    u8 pad_0[0x24];
    ModelLocalMtx local;
} ModelInstBounds;
typedef struct {
    u8 pad_0[0xC];
    F5_PTR_CELL(ModelInstBounds) inst;
} ObjInstRef;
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
    u32 pad00;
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
    F5_PTR_CELL(HalObject) overlay;
} GlowPulseDrawArgs;
typedef struct {
    F5_PTR_CELL(SprPrim) next;
    F5_PTR_CELL(SprPrim) prev;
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
typedef struct { u32 ids; u16 type; u16 pad; F5_PTR_CELL(HitPosVel) pos; } WeaponHitInfo;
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
    u32 pad00;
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
    F5_PTR_CELL(ObjBody) frame;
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
f32 fx_dist_to_camera(Vec3 *pos);
void spark_arc_spawn_tmp(u16 objId, void *outLocal, f32 scale);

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
        prm.parentObj = 0xFFFF;
        prm.type = 3;
        F5_PTR_SET(prm.pos, Vec3, pos);
        F5_PTR_SET(prm.vel, Vec3, (Vec3 *)dims);
        prm.extra = b;
        prm.invLife = 1.0f / life;
        prm.grow = r1 - r0;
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

void Sfx_SpawnEmbers(Vec3 *pos, f32 size, f32 unusedA, f32 unusedB) {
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

s32 weapon_impact_fx_spawn(Vec3 *pos, Vec3 *vel, u16 objId, s32 unused) {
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

void actor_local_to_world_pos(u16 objId, Vec3 *outDims, Vec3 *outCenter) {
    f32 invMtx[12];
    f32 frameMtx[12];
    f32 worldMin[3];
    f32 worldMax[3];
    ModelLocalMtx *localMtx;
    Vec3 *maxBounds;
    Vec3 *minBounds;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m00;
    f32 m01;
    f32 m02;
    s32 id;
    ModelInstBounds *inst;
    ModelDefBounds *def;
    id = objId;
    inst = F5_PTR_GET(((ObjInstRef *)Obj_Get(id))->inst, ModelInstBounds);
    localMtx = &inst->local;
    def = F5_PTR_GET(inst->def, ModelDefBounds);
    minBounds = &def->minBounds;
    hal_MtxTransformPoint(localMtx, minBounds, worldMin);
    maxBounds = &def->maxBounds;
    hal_MtxTransformPoint(localMtx, maxBounds, worldMax);
    m00 = inst->local.m00;
    m10 = localMtx->m10;
    m20 = localMtx->m20;
    outDims->x = (f32) ((def->maxBounds.x - def->minBounds.x) * sqrtf((m00 * m00) + (m10 * m10) + (m20 * m20)));
    m01 = localMtx->m01;
    m11 = localMtx->m11;
    m21 = localMtx->m21;
    outDims->y = (f32) ((maxBounds->y - minBounds->y) * sqrtf((m01 * m01) + (m11 * m11) + (m21 * m21)));
    m02 = localMtx->m02;
    m12 = localMtx->m12;
    m22 = localMtx->m22;
    outDims->z = (f32) ((maxBounds->z - minBounds->z) * sqrtf((m02 * m02) + (m12 * m12) + (m22 * m22)));
    if (outCenter != NULL) {
        outCenter->x = worldMin[0] + ((worldMax[0] - worldMin[0]) * 0.5f);
        outCenter->y = (f32) (worldMin[1] + ((worldMax[1] - worldMin[1]) * 0.5f));
        outCenter->z = (f32) (worldMin[2] + ((worldMax[2] - worldMin[2]) * 0.5f));
        pose_to_mtx34_scaled(frameMtx, Obj_GetFrame(id), 1.0f);
        hal_MtxInverse(invMtx, frameMtx);
        hal_MtxTransformPoint(invMtx, outCenter, outCenter);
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

void ground_shockwave_spawn(Vec3 *pos, f32 scale) {
    Color4 col = {{0xE7, 0xFA, 0xFF, 0xFF}};
    DLightParams p;
    f32 h;
    shockwave_spawn(3, pos, NULL, &col, scale * 0.1f, scale * 0.7f, scale * 0.7f, scale * 0.37f);
    shockwave_spawn(1, pos, NULL, &col, scale * 0.15f, scale * 1.5f, scale * 0.5f, scale * 0.7f);
    h = World_GetHeight(pos->x, pos->z, g_HeightCache, 0) - 2.0f;
    if (h < pos->y) {
        p.pos.x = pos->x;
        p.pos.y = h;
        p.pos.z = pos->z;
        p.palette = g_weapon_lights_pal;
        p.colour = 0x30;
        p.colour2 = 0x40;
        p.radius = 4.0f;
        p.flags = 0x300;
        p.rate = 30.0f;
        actor_create(&DLight_Handler, &p, 2, 15);
    }
}

s32 actor_glow_pulse_handler(GlowPulseObj *obj, u16 msg, void *data) {
    SfxSprite *spr = (SfxSprite *)F5_PTR_GET(obj->data, void);

    switch (msg) {
    case MSG_CREATE: {
        SfxSpriteParams *init = (SfxSpriteParams *)data;
        spr->flags = 0x301;
        spr->r = 0xFF;
        spr->g = 0xFF;
        spr->b = 0xFF;
        spr->a = 0xFF;
        spr->sz = 0;
        spr->sy = 0;
        spr->sx = 0;
        spr->pivotY = 0;
        spr->pivotX = 0;
        spr->angle = 0;
        spr->size = init->size;
        spr->speed = init->speed;
        spr->material = F5_PTR_GET(g_ParticleSprites, u16)[0x10];
        spr->sprWidth = 0.001f;
        spr->sprHeight = 0.001f;
        spr->pos = *F5_PTR_GET(init->pos, Vec3);
        spr->age = 0.0f;
        spr->rate = init->rate;
        spr->width = 1.0f;
        spr->height = 1.0f;
        spr->growth = init->endSize - init->size;
        spr->pull = init->pull;
        spr->widthScale = init->width;
        spr->heightScale = init->height;
        spr->fadeLen = init->fadeLen;
        if (spr->fadeLen == 0.0f) {
            spr->fadeLen = 0.033333335f;
        }
        actor_list_add(g_ObjListMisc[0], obj);
        return 1;
    }
    case MSG_DESTROY:
        break;
    case MSG_UPDATE: {
        f32 dt = *(f32 *)data;
        spr->age += spr->rate * dt;
        if (spr->age < 1.0f) {
            spr->width = spr->size + ((1.0f - __cosf(spr->age * 3.1415927f * 0.5f)) * spr->growth * (spr->speed * 3.0f) * spr->widthScale);
            spr->height = spr->size + ((1.0f - __cosf(spr->age * 3.1415927f * 0.5f)) * spr->growth * (spr->speed * 0.25f) * spr->heightScale);
            spr->sprWidth = spr->width;
            if (spr->sprWidth < 0.001f) {
                spr->sprWidth = 0.001f;
            }
            spr->sprHeight = spr->height;
            if (spr->sprHeight < 0.001f) {
                spr->sprHeight = 0.001f;
            }
            if (spr->age > spr->fadeLen) {
                spr->a = (u8)((1.0f - spr->age) * (1.0f / spr->fadeLen) * 255.0f);
            }
            if (spr->pull > 0.0f) {
                f32 diff[3];
                Mat43 *sub = &F5_PTR_GET(g_ViewCamera, Viewport)->view;
                diff[0] = sub->t.x - spr->pos.x;
                diff[1] = sub->t.y - spr->pos.y;
                diff[2] = sub->t.z - spr->pos.z;
                spr->pos.x += diff[0] * spr->pull * dt;
                spr->pos.y += diff[1] * spr->pull * dt;
                spr->pos.z += diff[2] * spr->pull * dt;
            }
        } else {
            actor_destroy(obj->id);
            return 1;
        }
        break;
    }
    case MSG_DRAW: {
        GlowPulseDrawArgs *draw = (GlowPulseDrawArgs *)data;
        if (frustum_sphere_test(F5_PTR_GET(draw->cam, void), NULL, &spr->pos, (spr->width > spr->height) ? spr->width : spr->height, NULL)) {
            SprPrim *head;
            spr->sx = (s16)((spr->pos.x - draw->cam_pos.x) * 256.0f);
            spr->sy = (s16)((spr->pos.y - draw->cam_pos.y) * 256.0f);
            spr->sz = (s16)((spr->pos.z - draw->cam_pos.z) * 256.0f);
            head = F5_PTR_GET(F5_PTR_GET(draw->overlay, HalObject)->prims, SprPrim);
            F5_PTR_SET(spr->next, SprPrim, head);
            if (head != NULL) {
                F5_PTR_SET(head->prev, SprPrim, (SprPrim *)spr);
            }
            F5_PTR_SET(spr->prev, SprPrim, NULL);
            F5_PTR_SET(F5_PTR_GET(draw->overlay, HalObject)->prims, SprPrim, (SprPrim *)spr);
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

void spark_arc_spawn_between(u16 objId, Vec3 *outOrigin, Vec3 *outEdgeX, Vec3 *outEdgeZ, f32 scale) {
    f32 dims[3];
    f32 center[3];
    f32 corner[3];
    f32 frameMtx[12];
    s32 id;
    id = objId;
    pose_to_mtx34_scaled(frameMtx, Obj_GetFrame(id), 1.0f);
    actor_local_to_world_pos(id, dims, center);
    corner[0] = center[0] - (dims[0] * 0.5f * scale);
    corner[1] = center[1] + (dims[1] * 0.5f * scale);
    corner[2] = center[2] - (dims[2] * 0.5f * scale);
    hal_MtxTransformPoint(frameMtx, corner, outOrigin);
    corner[0] = center[0] + (dims[0] * 0.5f * scale);
    corner[1] = center[1] + (dims[1] * 0.5f * scale);
    corner[2] = center[2] - (dims[2] * 0.5f * scale);
    hal_MtxTransformPoint(frameMtx, corner, corner);
    outEdgeX->x = (f32) (corner[0] - outOrigin->x);
    outEdgeX->y = (f32) (corner[1] - outOrigin->y);
    outEdgeX->z = (f32) (corner[2] - outOrigin->z);
    corner[0] = center[0] - (dims[0] * 0.5f * scale);
    corner[1] = center[1] + (dims[1] * 0.5f * scale);
    corner[2] = center[2] + (dims[2] * 0.5f * scale);
    hal_MtxTransformPoint(frameMtx, corner, corner);
    outEdgeZ->x = (f32) (corner[0] - outOrigin->x);
    outEdgeZ->y = (f32) (corner[1] - outOrigin->y);
    outEdgeZ->z = (f32) (corner[2] - outOrigin->z);
}

static inline void backtrack(HitPosVel *src, Vec3 *out, f32 dt) {
    out->x = src->x - src->vx * dt;
    out->y = src->y - src->vy * dt;
    out->z = src->z - src->vz * dt;
}

void weapon_hit_fx_spawn(WeaponHitInfo *hit) {
    HitPosVel *src = F5_PTR_GET(hit->pos, HitPosVel);
    if (src != NULL) {
        Vec3 pos;
        Vec3 unused;
        if (g_LoopMode == 0) {
            backtrack(src, &pos, 0.2f);
        } else {
            *(Vec3i *)&pos = *(Vec3i *)src;
        }
        switch (hit->type) {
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

void spark_arc_actor_spawn(void *pos, s16 objId, f32 size, u8 spawnArc) {
    SparkArcParams args;
    if (pos != 0) {
        ion_flash_spawn(pos, size, size + size, 0);
    }
    if (spawnArc != 0) {
        args.objId = objId;
        args.size = size;
        args.surfaceScale = 0.6f;
        actor_create(actor_spark_arc_handler, &args, 4, 10);
    }
}

f32 fx_dist_to_camera(Vec3 *pos) {
    f32 diff[3];
    Mat43 *camView;
    camView = &F5_PTR_GET(g_ViewCamera, Viewport)->view;
    diff[0] = pos->x - camView->t.x;
    diff[1] = pos->y - camView->t.y;
    diff[2] = pos->z - camView->t.z;
    return vec3_length(diff);
}

static inline u16 helper(Vec3 *pos, s16 parentId, f32 size, f32 endSize, f32 speed, f32 width, f32 height, f32 pull, f32 fadeLen, f32 life) {
    GlowPulseParams args;
    F5_PTR_SET(args.pos, Vec3, pos);
    args.rate = 1.0f;
    if (life > 0.0f) {
        args.rate = 1.0f / life;
    }
    args.speed = speed;
    args.pull = pull;
    args.size = size;
    args.endSize = endSize;
    args.width = width;
    args.height = height;
    args.fadeLen = fadeLen;
    args.parentId = parentId;
    return actor_create(actor_glow_pulse_handler, &args, 1, 100);
}

u16 glow_pulse_spawn_simple(Vec3 *pos, s16 parentId, f32 size, f32 endSize, f32 life) {
    return helper(pos, parentId, size, endSize, 4.0f / 3.0f, 1.0f, 1.0f, 3.0f, 0.5f, life);
}

u16 glow_pulse_spawn(Vec3 *pos, s16 parentId, f32 size, f32 endSize, f32 speed, f32 width, f32 height, f32 pull, f32 fadeLen, f32 life) {
    GlowPulseParams args;
    F5_PTR_SET(args.pos, Vec3, pos);
    args.rate = 1.0f;
    if (life > 0.0f) {
        args.rate = 1.0f / life;
    }
    args.speed = speed;
    args.width = width;
    args.height = height;
    args.pull = pull;
    args.fadeLen = fadeLen;
    args.size = size;
    args.endSize = endSize;
    args.parentId = parentId;
    return actor_create(actor_glow_pulse_handler, &args, 1, 100);
}

void fx_predict_position(HitPosVel *src, void *unused, Vec3 *out, f32 dt) {
    out->x = src->x - src->vx * dt;
    out->y = src->y - src->vy * dt;
    out->z = src->z - src->vz * dt;
}

void spark_arc_spawn_simple(u16 objId, Vec3 *outWorld, f32 scale) {
    spark_arc_spawn(objId, outWorld, NULL, scale);
}

u16 water_spray_spawn_at_actor(u16 parentObj, void *dims) {
    WaterSprayAttachParams p;
    if (g_sfxWaterSpray != 0) {
        p.parentObj = parentObj;
        F5_PTR_SET(p.dims, void, dims);
        p.type = 0;
        return actor_create(&actor_water_spray_handler, &p, 1, ((ActorPrioObj *)Obj_Get(parentObj))->prio + 1);
    }
    return 0xFFFF;
}

void water_splash_spawn(Vec3 *pos, f32 r0, f32 r1, f32 height, f32 extra, f32 life) {
    if (g_sfxWaterSpray != 0) {
        WaterSplashParams p;
        Vec3 v;
        p.parentObj = 0xFFFF;
        v.y = height;
        p.type = 2;
        F5_PTR_SET(p.pos, Vec3, pos);
        v.x = r0;
        v.z = r0;
        F5_PTR_SET(p.dims, Vec3, &v);
        p.extra = extra;
        p.invLife = 1.0f / life;
        p.grow = r1 - r0;
        actor_create(&actor_water_spray_handler, &p, 1, 15);
        ground_dust_burst_spawn(pos, r1 * 0.75f, extra * 0.4f);
        v.x = pos->x;
        v.y = (pos->y - g_WaterAmpY) - 0.05f;
        v.z = pos->z;
        shockwave_spawn_oriented(&v, NULL, 0, r0 * 0.3f, r1 * 0.6f, life * 2.2f);
    }
}

void craft_wake_spawn(s16 objId, ObjBody *body, f32 size, f32 angleA, f32 angleB, f32 lengthScale, f32 life, Vec3 *vel, f32 scale) {
    CraftWakeSpawnParams args;
    if (g_sfxWaterSpray != 0 && lengthScale > 0.0f && vec3_length(&body->vel) > 0.0f) {
        F5_PTR_SET(args.frame, ObjBody, body);
        args.c = lengthScale;
        args.a = angleA;
        args.objId = objId;
        F5_PTR_SET(args.colB, void, NULL);
        args.b = angleB;
        args.invLife = 1.0f / life;
        F5_PTR_SET(args.vel, Vec3, vel);
        args.halfSize = size * 0.5f;
        args.k = 0.3f;
        args.scale = scale;
        F5_PTR_SET(args.colA, u8, k_water_spray_white_rgba);
        actor_create(actor_craft_wake_handler, &args, 2, 15);
    }
}

void spark_arc_spawn_tmp(u16 objId, void *outLocal, f32 scale) {
    f32 worldPos[3];
    spark_arc_spawn(objId, worldPos, outLocal, scale);
}
