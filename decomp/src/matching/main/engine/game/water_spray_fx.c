/* Merged Pure-C TU: main/engine/game/water_spray_fx (29 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    f32 radius;
    Vec3 pos;
    Vec3 vel;
    f32 f_0x1c;
    Vec3 dir;
    Vec3 side;
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    f32 f_0x44;
    f32 f_0x48;
    f32 life;
    f32 f_0x50;
    f32 drag;
    f32 unk58;
    f32 f_0x5c;
    s32 f_0x60;
    void *frames;
    void *colors;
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
    f32 f_0x1c;       // 0x1c (sp+0x2c)
    Vec3 dir;         // 0x20 (sp+0x30)
    Vec3 side;        // 0x2c (sp+0x3c)
    f32 spawnRadius;  // 0x38 (sp+0x48)
    s16 spreadDir;    // 0x3c (sp+0x4c)
    s16 spreadSide;   // 0x3e (sp+0x4e)
    f32 rate;         // 0x40 (sp+0x50)
    s32 f_0x44;       // 0x44 (sp+0x54)
    s32 f_0x48;       // 0x48 (sp+0x58)
    f32 life;         // 0x4c (sp+0x5c)
    s32 f_0x50;       // 0x50 (sp+0x60)
    f32 drag;         // 0x54 (sp+0x64)
    f32 unk58;        // 0x58 (sp+0x68)
    s32 f_0x5c;       // 0x5c (sp+0x6c)
    s32 f_0x60;       // 0x60 (sp+0x70)
    void *frames;     // 0x64 (sp+0x74)
    void *colors;     // 0x68 (sp+0x78)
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
} SfxEmitterParams_u1;
typedef struct { f32 m[9]; Vec3 t; } Mat43;
typedef struct { u8 pad_0[0x28]; Mat43 view; } Viewport;
typedef struct {
    f32 radius;
    Vec3 pos;
    Vec3 vel;
    f32 f_0x1c;
    Vec3 dir;
    Vec3 side;
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    s32 f_0x44;
    s32 f_0x48;
    f32 life;
    s32 f_0x50;
    f32 drag;
    f32 unk58;
    s32 f_0x5c;
    s32 f_0x60;
    void *frames;
    void *colors;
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
} SfxEmitterParams_u3;
typedef struct {
    f32 x, y, z;
} Vec3f;
typedef struct {
    u8 c[4];
} Color4;
typedef struct SprPrim SprPrim;
struct SprPrim {
    SprPrim *next;
    SprPrim *prev;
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
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
    SprPrim spr;
    Color4 splashColour;
    f32 unk64;
    f32 age;
} SfxEmber;
typedef struct {
    Vec3f *pos;
    Color4 *colour;
    Color4 *splashColour;
    f32 size;
} SfxEmberParams;
typedef struct {
    u32 f00;
    SfxEmber *data;
    u8 pad08[0x0E];
    u16 id;
} GameObj;
typedef struct {
    f32 m[3][3];
    Vec3f pos;
} CamMtx;
typedef struct {
    u8 pad00[0x28];
    CamMtx view;
} CamView;
typedef struct {
    u8 pad00[0x20];
    SprPrim *prims;
} HalObject;
typedef struct {
    void *view;
    u8 pad04[0x14];
    Vec3f camPos;
    u8 pad24[0x24];
    HalObject *overlay;
} DrawMsgArgs;
typedef struct {
    Vec3f *vel;
    Vec3f *pos;
    Color4 *colour;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    u16 f1C;
    u16 f1E;
} WaterColParams;
typedef struct { f32 m[3][3]; Vec3 t; } Mat43_u5;
typedef struct { u8 pad_0[0x28]; Mat43_u5 view; } Viewport_u5;
typedef struct {
    Vec3 *pos;
    u8 *colA;
    u8 *colB;
    f32 size;
    u16 id;
    u16 pad;
} EmberParams;
typedef struct {
    void *f_0x00;
    Vec3 *pos;
    u32 pad_0x08;
    f32 f_0x0c;
    f32 f_0x10;
    u32 pad_0x14;
    f32 f_0x18;
    u16 id;
    u16 type;
    f32 f_0x20;
    f32 f_0x24;
    f32 f_0x28;
} WaterRingParams;
typedef struct M2cAutoStruct_func_80069674_arg1 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_80069674_arg1;
typedef struct M2cAutoStruct_func_80069674_arg2 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_80069674_arg2;
typedef struct M2cAutoStruct_func_80069674_temp_s0 { u8 pad_0[0x4]; f32 f_0x4; f32 f_0x8; f32 f_0xC; f32 f_0x10; f32 f_0x14; f32 f_0x18; f32 f_0x1C; f32 f_0x20; } M2cAutoStruct_func_80069674_temp_s0;
typedef struct M2cAutoStruct_func_80069674_temp_s1 { void *f_0x0; u8 pad_0[0x24]; f32 f_0x28; } M2cAutoStruct_func_80069674_temp_s1;
typedef struct M2cAutoStruct_func_80069674_temp_s2 { u8 pad_0[0x5C]; f32 f_0x5C; u8 pad_1[0x8]; f32 f_0x68; } M2cAutoStruct_func_80069674_temp_s2;
typedef struct M2cAutoStruct_func_80069674_temp_s3 { u8 pad_0[0x4]; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_80069674_temp_s3;
typedef struct M2cAutoStruct_func_80069674_temp_s4 { u8 pad_0[0x4]; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_80069674_temp_s4;
typedef struct {
    f32 m[3][4];
} HalMatrix;
typedef struct HalNode HalNode;
struct HalNode {
    HalNode *next;
    HalNode *prev;
    void *parent;
    void *children;
    void *objects;
    u32 unk14;
    u8 pad18[4];
    HalMatrix local;
};
typedef struct HalSprite HalSprite;
struct HalSprite {
    HalSprite *next;
    HalSprite *prev;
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
    void *next;
    void *prev;
    void *source;
    u32 flags;
    void *lights;
    s32 numVerts;
    s32 numNormals;
    u32 pad1C;
    HalSprite *prims;
} HalObject_u8;
typedef struct {
    Vec3f pos;
    f32 frame;
    HalNode node;
    HalObject_u8 obj;
    u8 pad80[0x38];
    HalSprite spr;
    f32 phase;
    f32 alpha;
    f32 baseSize;
    f32 size;
    f32 growth;
    f32 surfaceScale;
    Vec3f local;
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
    SfxWreckSmoke *data;
    u8 pad08[0x0E];
    u16 id;
} GameObj_u8;
typedef struct {
    HalNode *renderList;
} DrawView;
typedef struct {
    DrawView *view;
} DrawMsgArgs_u8;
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
    u8 pad_0x00[0x28];
    u8 view[0x30];
} CameraObj;
typedef struct { u8 c[4]; } U4_8006a0b4;
typedef struct { f32 x, y, z; } Vec3_8006a0b4;
typedef struct {
    Vec3_8006a0b4 pos;
    f32 fC;
    u16 f10;
    u16 pad12;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 pad1A;
    f32 f1C;
} Crater_8006a0b4;
typedef struct {
    u8 pad_0[0x4];
    void *data;
    u8 pad_1[0xE];
    u16 id;
} Obj_8006a238;
typedef struct {
    Vec3 *pos;
    f32 f_0x4;
    f32 f_0x8;
    f32 f_0xC;
    f32 f_0x10;
    f32 f_0x14;
    f32 f_0x18;
    f32 f_0x1C;
    f32 f_0x20;
} Init_8006a238;
typedef struct {
    void *cam;
    u8 pad_0[0x14];
    Vec3 cam_pos;
    u8 pad_1[0x24];
    void *f_0x48;
} Draw_8006a238;
typedef struct {
    void *next;
    void *prev;
    s16 sx;
    s16 sy;
    s16 sz;
    u8 pad_0[0x2];
    s16 f_0x10;
    u16 f_0x12;
    u8 pad_1[0x8];
    s32 f_0x1C;
    f32 f_0x20;
    f32 f_0x24;
    s16 f_0x28;
    s16 f_0x2A;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    Vec3 pos;
    f32 f_0x3C;
    f32 f_0x40;
    f32 f_0x44;
    f32 f_0x48;
    f32 f_0x4C;
    f32 f_0x50;
    f32 f_0x54;
    f32 f_0x58;
    f32 f_0x5C;
    f32 f_0x60;
    f32 f_0x64;
} State_8006a238;
typedef struct {
    u8 pad[0x20];
    u16 f_0x20;
} G801217d8;
typedef struct {
    u8 pad[0x24];
    Vec3 pos;
} Sub801298ec;
typedef struct {
    u8 pad[0x28];
    Sub801298ec sub;
} G801298ec;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} ObjFrame_u12;
typedef struct {
    u8 pad00[0x4C];
    Vec3f pos;
} CamView_u12;
typedef struct M2cAutoStruct_func_8006ab44_arg1 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_8006ab44_arg1;
typedef struct M2cAutoStruct_func_8006ab44_arg2 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_8006ab44_arg2;
typedef struct M2cAutoStruct_func_8006ab44_arg3 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_8006ab44_arg3;
typedef struct { s32 x, y, z; } Vec3i_8006ad68;
typedef struct { f32 x, y, z; } Vec3_8006ad68;
typedef struct { f32 x, y, z; f32 vx, vy, vz; } PosVel_8006ad68;
typedef struct { u32 f0; u16 type; u16 pad; PosVel_8006ad68 *pos; } Hit_8006ad68;
typedef struct {
    f32 m[3][3];
    Vec3f t;
} CamMtx_u15;
typedef struct {
    u8 pad00[0x28];
    CamMtx_u15 view;
} CamView_u15;
typedef struct {
    u8 pad00[0x10];
    Vec3f pos;
} LevelActor;
typedef struct {
    u8 pad00[0x10];
    u32 numPoints;
    LevelActor **points;
} LevelActorTable;
typedef struct {
    Vec3f *pos;
    Color4 *colA;
    Color4 *colB;
    f32 size;
    u16 unk10;
} EmberParams_u15;
typedef struct {
    f32 radius;
    Vec3 pos;
    Vec3 vel;
    f32 f_0x1c;
    Vec3 dir;
    Vec3 side;
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    s32 f_0x44;
    s32 f_0x48;
    f32 life;
    s32 f_0x50;
    f32 drag;
    f32 unk58;
    s32 f_0x5c;
    s32 f_0x60;
    void *frames;
    void *colors;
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
} SfxEmitterParams_u16;
typedef struct {
    f32 x, y, z, w;
} Quat_u17;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f unk24;
} SfxFrame;
typedef struct {
    u8 pad00[0x44];
    f32 sphereScale;
} ModelDef;
typedef struct {
    ModelDef *def;
    u8 pad04[0x24];
    u32 local;
} ModelInst;
typedef struct {
    SfxFrame left;
    SfxFrame right;
    Vec3f fwd;
    Vec3f up;
    ModelInst *inst;
    ModelInst *inst2;
    Vec3f scale;
    Vec3f growth;
    u8 tint[4];
    f32 radius;
    f32 rate;
    f32 age;
} SfxWake;
typedef struct {
    SfxFrame *frame;
    Vec3f *vel;
    u8 *colA;
    void *colB;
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
    SfxWake *data;
    u8 pad08[0x0E];
    u16 id;
} GameObj_u17;
typedef struct {
    void *view;
} DrawMsgArgs_u17;
typedef struct {
    u8 c[4];
} Col4;
typedef struct {
    Vec3 pos;
    u8 pad_0x0c[0x18];
    Vec3 vel;
} ObjBody;
typedef struct {
    Vec3 *pos;
    Vec3 *vel;
    void *colA;
    void *colB;
    f32 halfSize;
    f32 c;
    f32 a;
    f32 b;
    f32 invLife;
    f32 scale;
    f32 k;
    u16 objId;
    u16 pad_0x2e;
} SfxWakeParams_u18;
typedef struct {
    Vec3 *pos;
    void *colA;
    void *colB;
    f32 size;
    u16 id;
    u16 pad_0x12;
} SfxEmberParams_u18;
typedef struct {
    f32 m[4][3];
} Mat43_u18;
typedef struct {
    u8 pad_0x00[0x28];
    Mat43_u18 mtx;
} CameraObj_u18;
typedef struct {
    f32 f_0x0;
    f32 f_0x4;
    s16 f_0x8;
} UnkArgs;
typedef struct M2cAutoStruct_func_8006c124_arg0 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_8006c124_arg0;
typedef struct M2cAutoStruct_func_8006c124_temp_v0 { u8 pad_0[0x24]; f32 f_0x24; f32 f_0x28; f32 f_0x2C; } M2cAutoStruct_func_8006c124_temp_v0;
typedef struct {
    s32 f_0x0;
    f32 f_0x4;
    f32 f_0x8;
    f32 f_0xc;
    f32 f_0x10;
    f32 f_0x14;
    f32 f_0x18;
    f32 f_0x1c;
    f32 f_0x20;
    s16 f_0x24;
} UnkArgs_u21;
typedef struct {
    s32 f_0x0;
    f32 f_0x4;
    f32 f_0x8;
    f32 f_0xc;
    f32 f_0x10;
    f32 f_0x14;
    f32 f_0x18;
    f32 f_0x1c;
    f32 f_0x20;
    s16 f_0x24;
} UnkArgs_u22;
typedef struct {
    void *f0;
    u8 pad[0x18];
    u16 f1C;
    u16 f1E;
} Param_8006c320;
typedef struct { u8 pad[0x19]; s8 prio; } Obj_8006c320;
typedef struct { f32 x, y, z; } Vec3_8006c388;
typedef struct {
    Vec3_8006c388 *f0;
    Vec3_8006c388 *f4;
    u32 f8;
    f32 fC;
    f32 f10;
    u32 f14;
    f32 f18;
    u16 f1C;
    u16 f1E;
} Param_8006c388;
typedef struct {
    u8 *f_0x0;
    s32 f_0x4;
    s32 *f_0x8;
    s32 f_0xc;
    f32 f_0x10;
    f32 f_0x14;
    f32 f_0x18;
    f32 f_0x1c;
    f32 f_0x20;
    f32 f_0x24;
    f32 f_0x28;
    s16 f_0x2c;
} UnkArgs_u27;

extern u8 *particle_colors;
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
extern LevelActorTable *g_TrigGrid;
extern f32 g_sfxNextStrikeTime;
extern f32 g_sfxNextImpactTime;

extern void Particle_AttachEmitter(u16, u16, void *, f32);
extern void particle_emitter_add_force_field(u16, void *);
extern f32 math_acos_via_asin_complement(f32);
extern void hal_VecNormalizeTo(Vec3f *, Vec3f *);
extern void actor_destroy(u16);
extern void basis_orthonormalize(SfxEmber *);
extern void random_cone_dir(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void vec3_scale_random_range(Vec3f *, f32, f32);
extern s32 World_GetSurfaceType(f32, f32, void *);
extern u16 Player_GetObjId(s32);
extern void debris_chunk_spawn(f32, f32, f32, f32, s32);
extern void hal_MtxInverse();
extern f32 sqrtf(f32);
extern f64 fabs(f64);
extern void *heap_alloc(u32, u32);
extern void node_pending_pair_clear(HalObject_u8 *);
extern void cast_walk_rec_init_triple(HalMatrix *, f32, f32, f32);
extern void List_Free(u16);
extern u16 Obj_MakeRef(u16, u16);
extern u16 Ref_GetId(u16);
extern void matrix_scatter_copy_orthonormalize(ObjFrame *, void *);
extern void drive_trig_pair_step(Quat *, Vec3 *, f32);
extern void hal_VecNormalize(Vec3 *);
extern f32 math_scalar_util(f32);
extern void DLight_Handler(void);
extern f32 __cosf(f32);
extern void ion_spark_spawn(void *, f32);
extern void sndAddEmitter(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern ModelInst *hob_inst_create_cloned_mesh(char *);
extern void hob_inst_tint_vertex_colors(ModelInst *, u8 *);
extern void hob_inst_destroy(ModelInst *);
extern void Model_Draw(void *, ModelInst *, SfxFrame *, f32);
extern void Model_SetDrawFlags(ModelInst *, void *, u32, s32);
extern void pose_to_mtx34_vec_scale(void *, SfxFrame *, Vec3f *);
extern void shockwave_spawn_oriented(Vec3_8006c388 *, void *, s32, f32, f32, f32);
f32 fx_dist_to_camera(M2cAutoStruct_func_8006c124_arg0 *arg0);
void spark_arc_spawn_tmp(u16 arg0, void *arg1, f32 arg2);

u16 dust_cloud_emitter_spawn(Vec3 *pos, u16 parentObj, f32 size, f32 a, f32 rate, f32 count) {
    extern u8 *g_ParticleSprites;
    extern u16 particle_emitter_create(SfxEmitterParams *);

    SfxEmitterParams p;
    f32 s0 = a * 0.5f;
    f32 s1 = a * 3.0f * 0.5f;
    u16 id;

    p.radius = 5.0f;
    p.pos = *pos;
    p.vel.x = 0.0f;
    p.vel.y = -rate;
    p.vel.z = 0.0f;
    p.f_0x1c = 0.0f;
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
    p.f_0x44 = 0.0f;
    p.f_0x48 = 0.0f;
    p.life = size / rate;
    p.f_0x50 = 0.0f;
    p.drag = 0.8f;
    p.unk58 = 1.0f;
    p.f_0x5c = 0.0f;
    p.frames = g_ParticleSprites + 0x18;
    p.numFrames = 2;
    p.colors = particle_colors;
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
    extern u8 *g_ParticleSprites;
    extern u16 particle_emitter_create(SfxEmitterParams_u1 *);

    SfxEmitterParams_u1 p;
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
    p.f_0x1c = 0.0f;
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
    p.f_0x44 = 0;
    p.f_0x48 = 0;
    p.life = 0.5f;
    p.f_0x50 = 0;
    p.drag = 0.05f;
    p.unk58 = 1.0f;
    p.f_0x5c = 0;
    p.frames = g_ParticleSprites + 0x1C;
    p.numFrames = 1;
    if (g_CurrentLevelId == 4) { p.colors = particle_colors + 0xC0; } else { p.colors = particle_colors + 0x80; }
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
    extern u16 particle_emitter_create(SfxEmitterParams *);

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
    p.f_0x1c = 0.0f;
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
    p.f_0x44 = 0.0f;
    p.f_0x48 = 0.0f;
    p.life = size / rate;
    p.f_0x50 = 0.0f;
    p.drag = 0.8f;
    p.unk58 = 1.0f;
    p.f_0x5c = 0.0f;
    p.frames = g_explo_texmat_ids;
    p.numFrames = 0x14;
    p.pad6e = 0x1400;
    p.colors = NULL;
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

static inline u8 Sfx_IsVisible(Vec3 *pos, f32 *outDist) {
    extern Viewport *g_ViewCamera;
    extern f32 vec3_length(Vec3 *);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);

    Mat43 *v = &g_ViewCamera->view;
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
    extern u8 *g_ParticleSprites;
    extern u16 particle_emitter_create(SfxEmitterParams_u3 *);

    SfxEmitterParams_u3 p;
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
    p.f_0x1c = 0.0f;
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
    p.f_0x44 = 0;
    p.f_0x48 = 0;
    p.life = 1.0f;
    p.f_0x50 = 0;
    p.drag = 0.0f;
    p.unk58 = 1.0f;
    p.f_0x5c = 0;
    p.frames = g_ParticleSprites + 0x1E;
    p.numFrames = 1;
    p.colors = particle_colors + 0x100;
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

static inline void spawn_water_col(Vec3f *pos, Color4 *colour, f32 r0, f32 r1, f32 a, f32 b, f32 life) {
    extern u16 actor_create(void *, void *, s32, s32);
    extern s32 actor_water_spray_handler(void *, u16, void *);

    WaterColParams prm;
    f32 dims[3];

    if (g_sfxWaterSpray != 0) {
        dims[1] = a;
        dims[0] = r0;
        dims[2] = r0;
        prm.f1C = 0xFFFF;
        prm.f1E = 3;
        prm.pos = pos;
        prm.vel = (Vec3f *)dims;
        prm.f18 = b;
        prm.f10 = 1.0f / life;
        prm.f0C = r1 - r0;
        prm.colour = colour;
        actor_create(&actor_water_spray_handler, &prm, 1, 0xF);
    }
}

s32 Sfx_EmberHandler(GameObj *obj, u16 msg, void *data) {
    extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
    extern u8 frustum_sphere_test(void *, void *, Vec3f *, f32, void *);
    extern f32 three_component_dot_product(Vec3f *, Vec3f *);
    extern void actor_list_add(u16, GameObj *);
    extern f32 World_GetHeight(f32, f32, void *, void *);
    extern u16 *g_ParticleSprites;
    extern s32 g_HeightCache;
    extern CamView *g_ViewCamera;
    extern u16 g_ObjListMisc[1];

    SfxEmber *m = obj->data;

    switch (msg) {
    case 1: {
        m->spr.flags = 0x201;
        m->spr.rgba = *((SfxEmberParams *)data)->colour;
        m->spr.pivotY = 0;
        m->spr.pivotX = 0;
        m->spr.width = ((SfxEmberParams *)data)->size;
        m->spr.height = ((SfxEmberParams *)data)->size;
        m->spr.angle = 0.0f;
        m->pos = *((SfxEmberParams *)data)->pos;
        m->age = 0.0f;
        m->splashColour = *((SfxEmberParams *)data)->splashColour;
        random_cone_dir(&m->up, &m->fwd, 0.0f, 0x32, 0, 0);
        m->up.x = 1.0f - m->fwd.x;
        m->up.y = 1.0f - m->fwd.y;
        m->up.z = 1.0f - m->fwd.z;
        basis_orthonormalize(m);
        m->vel = m->fwd;
        vec3_scale_random_range(&m->vel, 0.8f, 3.5f);
        m->unk64 = 0.0f;
        actor_list_add(g_ObjListMisc[0], obj);
        return 1;
    }
    case 2:
        return 1;
    case 3: {
        Vec3f cr;
        Vec3f v = { 0.0f, -1.0f, 0.0f };
        f32 dt = *(f32 *)data;
        f32 angle;
        CamMtx *cam;

        m->pos.x += m->vel.x * dt;
        m->pos.y += m->vel.y * dt;
        m->pos.z += m->vel.z * dt;
        m->vel.y += dt * 5.0f;
        hal_VecNormalizeTo(&m->fwd, &m->vel);
        angle = math_acos_via_asin_complement(three_component_dot_product(&v, &m->fwd)) * 57.29578f;
        cam = &g_ViewCamera->view;
        v.x = m->pos.x - cam->pos.x;
        v.y = m->pos.y - cam->pos.y;
        v.z = m->pos.z - cam->pos.z;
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
        angle = World_GetHeight(m->pos.x, m->pos.z, &g_HeightCache, NULL);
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
    case 4: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        if (!frustum_sphere_test(args->view, NULL, &m->pos, 1.0f, NULL)) {
            return 1;
        }
        m->spr.material = g_ParticleSprites[(s32)m->age + 6];
        m->spr.pos[0] = (s16)(s32)((m->pos.x - args->camPos.x) * 256.0f);
        m->spr.pos[1] = (s16)(s32)((m->pos.y - args->camPos.y) * 256.0f);
        m->spr.pos[2] = (s16)(s32)((m->pos.z - args->camPos.z) * 256.0f);
        m->spr.next = args->overlay->prims;
        if (m->spr.next != NULL) {
            m->spr.next->prev = &m->spr;
        }
        m->spr.prev = NULL;
        args->overlay->prims = &m->spr;
        break;
    }
    default:
        break;
    }
    return 1;
}

void Sfx_SpawnEmbers(Vec3 *pos, f32 size, f32 arg2, f32 arg3) {
    extern Viewport_u5 *g_ViewCamera;
    extern s32 g_HeightCache;
    extern f32 vec3_length(Vec3 *);
    extern f32 World_GetHeight(f32, f32, void *, s32);
    extern s16 Rand_Next(void);
    extern u16 actor_create(void *, void *, s32, s32);
    extern void shockwave_spawn(u16, Vec3 *, void *, u8 *, f32, f32, f32, f32);

    EmberParams prm;
    u8 colA[4] = { 0x80, 0x30, 0x30, 0xFF };
    u8 colB[4] = { 0x7C, 0x22, 0x06, 0xFF };
    Vec3 p;
    Vec3 diff;
    Mat43_u5 *v = &g_ViewCamera->view;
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
    p.y = World_GetHeight(p.x, p.z, &g_HeightCache, 0);
    prm.pos = &p;
    prm.id = 0xFFFF;
    prm.colA = colA;
    prm.colB = colB;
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
    extern u16 actor_create(void *, void *, s32, s32);
    extern void actor_water_spray_handler(void);

    WaterRingParams r;

    if (g_sfxWaterSpray) {
        r.id = id;
        r.type = type;
        r.pos = pos;
        r.f_0x20 = r0;
        r.f_0x28 = r0;
        r.f_0x24 = a;
        r.f_0x00 = &r.f_0x20;
        r.f_0x18 = life;
        r.f_0x10 = 1.0f / life;
        r.f_0x0c = r1 - r0;
        actor_create(actor_water_spray_handler, &r, 1, 0xF);
    }
}

s32 weapon_impact_fx_spawn(Vec3 *pos, Vec3 *vel, u16 objId) {
    extern u8 g_HeightCache[];
    extern u8 g_dust_ramp_secondary[];
    extern void smoke_puff_spawn(Vec3 *, f32, void *);
    extern s32 Rand_Next(void);
    extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);
    extern f32 World_GetHeight(f32, f32, void *, s32);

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

void actor_local_to_world_pos(u16 arg0, M2cAutoStruct_func_80069674_arg1 *arg1, M2cAutoStruct_func_80069674_arg2 *arg2) {
    extern void hal_MtxTransformPoint();
    extern void * Obj_Get();
    extern void * Obj_GetFrame();
    extern void pose_to_mtx34_scaled(void *, void *, f32);

    f32 sp10[12];
    f32 sp40[12];
    f32 sp70[3];
    f32 sp80[3];
    M2cAutoStruct_func_80069674_temp_s0 *temp_s0;
    M2cAutoStruct_func_80069674_temp_s3 *temp_s3;
    M2cAutoStruct_func_80069674_temp_s4 *temp_s4;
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
    M2cAutoStruct_func_80069674_temp_s1 *temp_s1;
    M2cAutoStruct_func_80069674_temp_s2 *temp_s2;
    temp_s7 = arg0;
    temp_s1 = (*(s32 **)((s8 *)(Obj_Get(temp_s7)) + (0xC)));
    temp_s0 = (unsigned char *)(temp_s1) + 0x28;
    temp_s2 = temp_s1->f_0x0;
    temp_s4 = (unsigned char *)(temp_s2) + 0x5C;
    hal_MtxTransformPoint(temp_s0, temp_s4, sp70);
    temp_s3 = (unsigned char *)(temp_s2) + 0x68;
    hal_MtxTransformPoint(temp_s0, temp_s3, sp80);
    temp_f4 = temp_s1->f_0x28;
    temp_f0 = temp_s0->f_0xC;
    temp_f2 = temp_s0->f_0x18;
    arg1->f_0x0 = (f32) ((temp_s2->f_0x68 - temp_s2->f_0x5C) * sqrtf((temp_f4 * temp_f4) + (temp_f0 * temp_f0) + (temp_f2 * temp_f2)));
    temp_f4_2 = temp_s0->f_0x4;
    temp_f0_2 = temp_s0->f_0x10;
    temp_f2_2 = temp_s0->f_0x1C;
    arg1->f_0x4 = (f32) ((temp_s3->f_0x4 - temp_s4->f_0x4) * sqrtf((temp_f4_2 * temp_f4_2) + (temp_f0_2 * temp_f0_2) + (temp_f2_2 * temp_f2_2)));
    temp_f4_3 = temp_s0->f_0x8;
    temp_f0_3 = temp_s0->f_0x14;
    temp_f2_3 = temp_s0->f_0x20;
    arg1->f_0x8 = (f32) ((temp_s3->f_0x8 - temp_s4->f_0x8) * sqrtf((temp_f4_3 * temp_f4_3) + (temp_f0_3 * temp_f0_3) + (temp_f2_3 * temp_f2_3)));
    if (arg2 != NULL) {
        arg2->f_0x0 = sp70[0] + ((sp80[0] - sp70[0]) * 0.5f);
        arg2->f_0x4 = (f32) (sp70[1] + ((sp80[1] - sp70[1]) * 0.5f));
        arg2->f_0x8 = (f32) (sp70[2] + ((sp80[2] - sp70[2]) * 0.5f));
        pose_to_mtx34_scaled(sp40, Obj_GetFrame(temp_s7), 1.0f);
        hal_MtxInverse(sp10, sp40);
        hal_MtxTransformPoint(sp10, arg2, arg2);
    }
}

s32 actor_spark_arc_handler(GameObj_u8 *obj, u16 msg, void *data) {
    extern s32 Rand_Next(void);
    extern void hal_MtxTransformPoint(HalMatrix *, Vec3f *, Vec3f *);
    extern u8 frustum_sphere_test(DrawView *, void *, Vec3f *, f32, void *);
    extern void actor_list_add(u16, GameObj_u8 *);
    extern void *Obj_GetFrame(u16);
    extern void pose_to_mtx34_scaled(HalMatrix *, void *, f32);
    extern u16 g_ObjListMisc[1];

    SfxWreckSmoke *m = obj->data;

    switch (msg) {
    case 1: {
        m = (SfxWreckSmoke *)heap_alloc(sizeof(SfxWreckSmoke), 0);
        obj->data = m;
        m->node.children = NULL;
        m->node.parent = NULL;
        m->node.prev = NULL;
        m->node.next = NULL;
        m->node.unk14 = 0;
        m->node.objects = &m->obj;
        m->obj.source = NULL;
        m->obj.prev = NULL;
        m->obj.next = NULL;
        m->obj.flags = 0x49000000U;
        m->obj.lights = NULL;
        m->obj.numNormals = 0;
        m->obj.numVerts = 0;
        m->obj.prims = &m->spr;
        m->spr.prev = NULL;
        m->spr.next = NULL;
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
    case 2:
        if (m->ref != 0xFFFF) {
            List_Free(m->ref);
        }
        return 1;
    case 3: {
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
    case 4: {
        cast_walk_rec_init_triple(&m->node.local, m->pos.x, m->pos.y, m->pos.z);
        m->spr.material = g_ion_exp2_texmat_ids[(s32)m->frame % 8];
        if (frustum_sphere_test(((DrawMsgArgs_u8 *)data)->view, NULL, &m->pos, 1.0f, NULL)) {
            m->node.next = ((DrawMsgArgs_u8 *)data)->view->renderList;
            if (m->node.next != NULL) {
                ((DrawMsgArgs_u8 *)data)->view->renderList->prev = &m->node;
            }
            ((DrawMsgArgs_u8 *)data)->view->renderList = &m->node;
            m->node.prev = NULL;
        }
        break;
    }
    default:
        return 1;
    }
    return 1;
}

void fx_random_dir_toward_camera(Vec3 *outScaled, Vec3 *dir, f32 scale, s32 spread, s32 base, u8 mode) {
    extern CameraObj *g_ViewCamera;
    extern void quat_from_unit_axis_angle(Quat *, Vec3 *, f32);
    extern void hal_QuatMul(Quat *, Quat *, Quat *);
    extern void quat_rotate_vector(Quat *, Vec3 *, Vec3 *);
    extern void hal_VecCross(Vec3 *, Vec3 *, Vec3 *);
    extern f32 vec3_length(Vec3 *);
    extern f32 three_component_dot_product(Vec3 *, Vec3 *);
    extern s32 Rand_Next(void);

    ObjFrame cam;
    Quat q;
    Quat q1;
    Quat q2;

    matrix_scatter_copy_orthonormalize(&cam, g_ViewCamera->view);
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

void ground_shockwave_spawn(Vec3_8006a0b4 *arg0, f32 arg1) {
    extern u16 actor_create(void *, void *, s32, u8);
    extern f32 World_GetHeight(f32, f32, void *, s32);
    extern void shockwave_spawn(s32, Vec3_8006a0b4 *, void *, U4_8006a0b4 *, f32, f32, f32, f32);
    extern s32 g_HeightCache;

    U4_8006a0b4 col = {{0xE7, 0xFA, 0xFF, 0xFF}};
    Crater_8006a0b4 p;
    f32 h;
    shockwave_spawn(3, arg0, NULL, &col, arg1 * 0.1f, arg1 * 0.7f, arg1 * 0.7f, arg1 * 0.37f);
    shockwave_spawn(1, arg0, NULL, &col, arg1 * 0.15f, arg1 * 1.5f, arg1 * 0.5f, arg1 * 0.7f);
    h = World_GetHeight(arg0->x, arg0->z, &g_HeightCache, 0) - 2.0f;
    if (h < arg0->y) {
        p.pos.x = arg0->x;
        p.pos.y = h;
        p.pos.z = arg0->z;
        p.f14 = g_weapon_lights_pal;
        p.f18 = 0x30;
        p.f19 = 0x40;
        p.fC = 4.0f;
        p.f10 = 0x300;
        p.f1C = 30.0f;
        actor_create(&DLight_Handler, &p, 2, 15);
    }
}

s32 actor_glow_pulse_handler(Obj_8006a238 *arg0, u16 arg1, void *arg2) {
    extern u8 frustum_sphere_test(void *, void *, Vec3 *, f32, void *);
    extern void actor_list_add(u16, Obj_8006a238 *);
    extern G801217d8 *g_ParticleSprites;
    extern G801298ec *g_ViewCamera;
    extern u16 g_ObjListMisc;

    State_8006a238 *s0 = (State_8006a238 *)arg0->data;

    switch (arg1) {
    case 1: {
        Init_8006a238 *init = (Init_8006a238 *)arg2;
        s0->f_0x10 = 0x301;
        s0->r = 0xFF;
        s0->g = 0xFF;
        s0->b = 0xFF;
        s0->a = 0xFF;
        s0->sz = 0;
        s0->sy = 0;
        s0->sx = 0;
        s0->f_0x2A = 0;
        s0->f_0x28 = 0;
        s0->f_0x1C = 0;
        s0->f_0x3C = init->f_0x4;
        s0->f_0x44 = init->f_0x10;
        s0->f_0x12 = g_ParticleSprites->f_0x20;
        s0->f_0x20 = 0.001f;
        s0->f_0x24 = 0.001f;
        s0->pos = *init->pos;
        s0->f_0x60 = 0.0f;
        s0->f_0x40 = init->f_0xC;
        s0->f_0x58 = 1.0f;
        s0->f_0x5C = 1.0f;
        s0->f_0x54 = init->f_0x8 - init->f_0x4;
        s0->f_0x50 = init->f_0x1C;
        s0->f_0x48 = init->f_0x14;
        s0->f_0x4C = init->f_0x18;
        s0->f_0x64 = init->f_0x20;
        if (s0->f_0x64 == 0.0f) {
            s0->f_0x64 = 0.033333335f;
        }
        actor_list_add(g_ObjListMisc, arg0);
        return 1;
    }
    case 2:
        break;
    case 3: {
        f32 dt = *(f32 *)arg2;
        s0->f_0x60 += s0->f_0x40 * dt;
        if (s0->f_0x60 < 1.0f) {
            s0->f_0x58 = s0->f_0x3C + ((1.0f - __cosf(s0->f_0x60 * 3.1415927f * 0.5f)) * s0->f_0x54 * (s0->f_0x44 * 3.0f) * s0->f_0x48);
            s0->f_0x5C = s0->f_0x3C + ((1.0f - __cosf(s0->f_0x60 * 3.1415927f * 0.5f)) * s0->f_0x54 * (s0->f_0x44 * 0.25f) * s0->f_0x4C);
            s0->f_0x20 = s0->f_0x58;
            if (s0->f_0x20 < 0.001f) {
                s0->f_0x20 = 0.001f;
            }
            s0->f_0x24 = s0->f_0x5C;
            if (s0->f_0x24 < 0.001f) {
                s0->f_0x24 = 0.001f;
            }
            if (s0->f_0x60 > s0->f_0x64) {
                s0->a = (u8)((1.0f - s0->f_0x60) * (1.0f / s0->f_0x64) * 255.0f);
            }
            if (s0->f_0x50 > 0.0f) {
                f32 diff[3];
                Sub801298ec *sub = &g_ViewCamera->sub;
                diff[0] = sub->pos.x - s0->pos.x;
                diff[1] = sub->pos.y - s0->pos.y;
                diff[2] = sub->pos.z - s0->pos.z;
                s0->pos.x += diff[0] * s0->f_0x50 * dt;
                s0->pos.y += diff[1] * s0->f_0x50 * dt;
                s0->pos.z += diff[2] * s0->f_0x50 * dt;
            }
        } else {
            actor_destroy(arg0->id);
            return 1;
        }
        break;
    }
    case 4: {
        Draw_8006a238 *draw = (Draw_8006a238 *)arg2;
        if (frustum_sphere_test(draw->cam, NULL, &s0->pos, (s0->f_0x58 > s0->f_0x5C) ? s0->f_0x58 : s0->f_0x5C, NULL)) {
            void *head;
            s0->sx = (s16)((s0->pos.x - draw->cam_pos.x) * 256.0f);
            s0->sy = (s16)((s0->pos.y - draw->cam_pos.y) * 256.0f);
            s0->sz = (s16)((s0->pos.z - draw->cam_pos.z) * 256.0f);
            head = *(void **)((u8 *)draw->f_0x48 + 0x20);
            s0->next = head;
            if (head != NULL) {
                *(void **)((u8 *)head + 0x4) = s0;
            }
            s0->prev = NULL;
            *(void **)((u8 *)draw->f_0x48 + 0x20) = s0;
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
void spark_arc_spawn(u16 objId, Vec3f *outWorld, Vec3f *outLocal, f32 scale) {
    extern s32 Rand_Next(void);
    extern void hal_MtxTransformPoint(HalMatrix *, Vec3f *, Vec3f *);
    extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
    extern f32 vec3_length(Vec3f *);
    extern f32 three_component_dot_product(Vec3f *, Vec3f *);
    extern ObjFrame_u12 *Obj_GetFrame(u16);
    extern void pose_to_mtx34_scaled(HalMatrix *, ObjFrame_u12 *, f32);
    extern CamView_u12 *g_ViewCamera;

    Vec3f v;
    Vec3f p;
    Vec3f center;
    HalMatrix fm;
    CamView_u12 *cam = g_ViewCamera;
    ObjFrame_u12 *f = Obj_GetFrame(objId);
    f32 dotFwd, dotUp, dotRight;

    v.x = f->pos.x - cam->pos.x;
    v.y = f->pos.y - cam->pos.y;
    v.z = f->pos.z - cam->pos.z;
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
    case 0:
        p.x = RAND_AXIS(v.x, scale);
        p.y = RAND_AXIS(v.y, scale);
        if (dotFwd >= 0.0f) {
            p.z = v.z * -0.5f * scale;
        } else {
            p.z = v.z * 0.5f * scale;
        }
        break;
    case 1:
        p.x = RAND_AXIS(v.x, scale);
        if (dotUp >= 0.0f) {
            p.y = v.y * -0.5f * scale;
        } else {
            p.y = v.y * 0.5f * scale;
        }
        p.z = RAND_AXIS(v.z, scale);
        break;
    case 2:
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

void spark_arc_spawn_between(u16 arg0, M2cAutoStruct_func_8006ab44_arg1 *arg1, M2cAutoStruct_func_8006ab44_arg2 *arg2, M2cAutoStruct_func_8006ab44_arg3 *arg3, f32 arg4) {
    extern void hal_MtxTransformPoint();
    extern void * Obj_GetFrame();
    extern void pose_to_mtx34_scaled(void *, void *, f32);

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
    arg2->f_0x0 = (f32) (sp30[0] - arg1->f_0x0);
    arg2->f_0x4 = (f32) (sp30[1] - arg1->f_0x4);
    arg2->f_0x8 = (f32) (sp30[2] - arg1->f_0x8);
    sp30[0] = sp20[0] - (sp10[0] * 0.5f * arg4);
    sp30[1] = sp20[1] + (sp10[1] * 0.5f * arg4);
    sp30[2] = sp20[2] + (sp10[2] * 0.5f * arg4);
    hal_MtxTransformPoint(sp40, sp30, sp30);
    arg3->f_0x0 = (f32) (sp30[0] - arg1->f_0x0);
    arg3->f_0x4 = (f32) (sp30[1] - arg1->f_0x4);
    arg3->f_0x8 = (f32) (sp30[2] - arg1->f_0x8);
}

static inline void backtrack(PosVel_8006ad68 *src, Vec3_8006ad68 *out, f32 dt) {
    out->x = src->x - src->vx * dt;
    out->y = src->y - src->vy * dt;
    out->z = src->z - src->vz * dt;
}

void weapon_hit_fx_spawn(Hit_8006ad68 *arg0) {
    extern void ion_flash_spawn(void *, f32, f32, s32);

    PosVel_8006ad68 *src = arg0->pos;
    if (src != NULL) {
        Vec3_8006ad68 pos;
        Vec3_8006ad68 unused;
        if (g_LoopMode == 0) {
            backtrack(src, &pos, 0.2f);
        } else {
            *(Vec3i_8006ad68 *)&pos = *(Vec3i_8006ad68 *)src;
        }
        switch (arg0->type) {
        case 8:
        case 9:
            break;
        case 12:
            ion_flash_spawn(&pos, 0.4f, 0.8f, 0);
            break;
        case 10:
        case 11:
        case 13:
        case 14:
            ion_spark_spawn(&pos, 0.6f);
            break;
        default:
            Sfx_SpawnSmokePuff(&pos, 0.05f, 0.2f);
            ion_spark_spawn(&pos, 0.2f);
            break;
        }
    }
}

static inline f32 dist_to_cam(Vec3f *pos) {
    extern f32 vec3_length(Vec3f *);
    extern CamView_u15 *g_ViewCamera;

    CamMtx_u15 *m = &g_ViewCamera->view;
    Vec3f diff;
    diff.x = pos->x - m->t.x;
    diff.y = pos->y - m->t.y;
    diff.z = pos->z - m->t.z;
    return vec3_length(&diff);
}

void Sfx_UpdateLevelStrikes(void) {
    extern s16 Rand_Next(void);
    extern f32 three_component_dot_product(Vec3f *, Vec3f *);
    extern u16 actor_create(void *, void *, s32, s32);
    extern void smoke_puff_spawn(Vec3f *, f32, void *);
    extern f32 World_GetHeight(f32, f32, void *, void *);
    extern void Sfx_SpawnDebris(Vec3f *, Vec3f *, f32, f32, f32);
    extern void shockwave_spawn(s32, Vec3f *, void *, Color4 *, f32, f32, f32, f32);
    extern s32 g_HeightCache;
    extern CamView_u15 *g_ViewCamera;
    extern s32 g_dust_ramp_secondary;

    Vec3f d;
    Vec3f camPos;
    Vec3f fwd;
    Vec3f vel;
    u8 cand[12];
    EmberParams_u15 prm;
    s32 count;
    u32 i;
    s32 cont;
    CamMtx_u15 *m;
    LevelActor *point;
    f32 dist;
    f32 size;
    s32 n;

    if (g_CurrentLevelId == 13 && g_MissionTime > g_sfxNextStrikeTime) {
        m = &g_ViewCamera->view;
        camPos.x = m->t.x;
        camPos.y = m->t.y;
        camPos.z = m->t.z;
        fwd.x = m->m[0][2];
        fwd.y = m->m[1][2];
        fwd.z = m->m[2][2];
        i = 0;
        count = 0;
        do {
            f32 distSq;
            if (i >= g_TrigGrid->numPoints) {
                break;
            }
            point = g_TrigGrid->points[i];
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
            Vec3f pos;
            Vec3f epos;

            point = g_TrigGrid->points[cand[Rand_Next() % count]];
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
            pos.y = World_GetHeight(pos.x, pos.z, &g_HeightCache, NULL);
            prm.unk10 = 0xFFFF;
            prm.colA = &colA;
            prm.colB = &colB;
            prm.pos = &epos;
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
            smoke_puff_spawn(&pos, 2.5f, &g_dust_ramp_secondary);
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
    extern u8 *g_ParticleSprites;
    extern u16 particle_emitter_create(SfxEmitterParams_u16 *);

    SfxEmitterParams_u16 p;
    f32 s0 = size * 0.5f;
    f32 s1 = size * 3.0f * 0.5f;
    u16 id;

    p.radius = 5.0f;
    p.pos = *pos;
    p.vel.x = 0.0f;
    p.vel.y = -rate;
    p.vel.z = 0.0f;
    p.f_0x1c = 0.0f;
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
    p.f_0x44 = 0;
    p.f_0x48 = 0;
    p.life = 0.5f;
    p.f_0x50 = 0;
    p.drag = 0.05f;
    p.unk58 = 1.0f;
    p.f_0x5c = 0;
    p.frames = g_ParticleSprites + 0x1C;
    p.numFrames = 1;
    if (colors == NULL) {
        if (g_CurrentLevelId == 4) {
            p.colors = particle_colors + 0xC0;
        } else {
            p.colors = particle_colors + 0x80;
        }
        p.numColors = 0x10;
    } else {
        p.colors = colors;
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

s32 actor_craft_wake_handler(GameObj_u17 *obj, u16 msg, void *data) {
    extern s32 Rand_Next(void);
    extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
    extern void quat_rotate_vector(Quat_u17 *, Vec3f *, Vec3f *);
    extern void quat_from_unit_axis_angle(Quat_u17 *, Vec3f *, f32);
    extern void hal_QuatMul(Quat_u17 *, Quat_u17 *, Quat_u17 *);
    extern void actor_list_add(u16, GameObj_u17 *);
    extern u16 g_ObjListMisc[1];

    SfxWake *wake = obj->data;

    switch (msg) {
    case 1: {
        SfxWakeParams *p = (SfxWakeParams *)data;
        Vec3f right;
        Vec3f at;
        Quat_u17 q, q1, q2;
        f32 off;

        wake->inst = hob_inst_create_cloned_mesh("wake");
        Model_SetDrawFlags(wake->inst, NULL, 0x09010000, 0);
        wake->inst2 = hob_inst_create_cloned_mesh("wake");
        Model_SetDrawFlags(wake->inst2, NULL, 0x09010000, 0);

        wake->left = *p->frame;
        hal_VecCross(&right, &wake->left.up, &wake->left.fwd);
        off = ((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / p->halfSize);
        at.x = wake->left.pos.x + right.x * off;
        at.y = wake->left.pos.y + right.y * off;
        at.z = wake->left.pos.z + right.z * off;
        Sfx_AttachEmitterToNode(p->objId, &at, p->vel, p->scale, p->k, p->colB);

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

        wake->right = *p->frame;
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

        wake->tint[0] = p->colA[0];
        wake->tint[1] = p->colA[1];
        wake->tint[2] = p->colA[2];
        wake->tint[3] = 0xFF;
        hob_inst_tint_vertex_colors(wake->inst, wake->tint);
        hob_inst_tint_vertex_colors(wake->inst2, wake->tint);

        wake->radius = wake->inst->def->sphereScale;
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
    case 2:
        hob_inst_destroy(wake->inst);
        hob_inst_destroy(wake->inst2);
        return 1;
    case 3: {
        f32 dt = *(f32 *)data;

        wake->age += dt * wake->rate;
        if (wake->age < 1.0f) {
            wake->tint[3] = (u8)(255.0f - wake->age * 255.0f);
            hob_inst_tint_vertex_colors(wake->inst, wake->tint);
            hob_inst_tint_vertex_colors(wake->inst2, wake->tint);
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
    case 4: {
        DrawMsgArgs_u17 *args = (DrawMsgArgs_u17 *)data;

        pose_to_mtx34_vec_scale(&wake->inst->local, &wake->left, &wake->scale);
        Model_Draw(args->view, wake->inst, &wake->left, wake->radius);
        pose_to_mtx34_vec_scale(&wake->inst2->local, &wake->right, &wake->scale);
        Model_Draw(args->view, wake->inst2, &wake->right, wake->radius);
        return 1;
    }
    default:
        break;
    }
    return 1;
}

void craft_wake_spawn_alt(u16 objId, ObjBody *pos, f32 size, f32 a, f32 b, f32 c, f32 d, Vec3 *vel, f32 scale) {
    extern u8 g_HeightCache[];
    extern u8 k_water_spray_white_rgba[];
    extern CameraObj_u18 *g_ViewCamera;
    extern f32 vec3_length(Vec3 *);
    extern u16 actor_create(void *, void *, s32, s32);
    extern f32 World_GetHeight(f32, f32, void *, s32);
    extern s32 Rand_Next(void);

    SfxWakeParams_u18 p;

    if (!g_sfxWaterSpray) {
        return;
    }
    if (g_MissionTime < g_sfxNextImpactTime) {
        return;
    }
    g_sfxNextImpactTime = g_MissionTime + (4.0f / 30.0f);

    if (c > 0.0f && vec3_length(&pos->vel) > 0.0f) {
        if (World_GetSurfaceType(pos->pos.x, pos->pos.z, g_HeightCache) == 0) {
            p.colA = p.colB = g_dust_ramp_primary;
        } else {
            p.colA = k_water_spray_white_rgba;
            p.colB = NULL;
        }
        p.pos = &pos->pos;
        p.halfSize = size * 0.5f;
        p.c = c;
        p.a = a;
        p.b = b;
        p.invLife = 1.0f / d;
        p.objId = objId;
        p.vel = vel;
        p.scale = scale;
        p.k = 0.3f;
        actor_create(actor_craft_wake_handler, &p, 2, 0xF);
    }

    if (g_CurrentLevelId == 0xD) {
        SfxEmberParams_u18 prm;
        Color4 colA = {{0xC4, 0x60, 0x60, 0xFF}};
        Color4 colB = {{0xA6, 0x39, 0x1C, 0xFF}};
        Vec3 p3;
        Vec3 diff;
        Mat43_u18 *camMtx = &g_ViewCamera->mtx;
        f32 dist;
        f32 sz;
        s32 n;
        s32 i;

        diff.x = pos->pos.x - camMtx->m[3][0];
        diff.y = pos->pos.y - camMtx->m[3][1];
        diff.z = pos->pos.z - camMtx->m[3][2];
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

        prm.pos = &p3;
        prm.id = 0xFFFF;
        prm.colA = &colA;
        prm.colB = &colB;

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

void spark_arc_actor_spawn(s32 arg0, s16 arg1, f32 arg2, u8 arg3) {
    extern void ion_flash_spawn(s32, f32, f32, s32);
    extern u16 actor_create(void *, void *, s32, s32);

    UnkArgs args;
    if (arg0 != 0) {
        ion_flash_spawn(arg0, arg2, arg2 + arg2, 0);
    }
    if (arg3 != 0) {
        args.f_0x8 = arg1;
        args.f_0x4 = arg2;
        args.f_0x0 = 0.6f;
        actor_create(actor_spark_arc_handler, &args, 4, 10);
    }
}

f32 fx_dist_to_camera(M2cAutoStruct_func_8006c124_arg0 *arg0) {
    extern f32 vec3_length();
    extern s32 g_ViewCamera;

    f32 sp10[3];
    M2cAutoStruct_func_8006c124_temp_v0 *temp_v0;
    temp_v0 = g_ViewCamera + 0x28;
    sp10[0] = arg0->f_0x0 - temp_v0->f_0x24;
    sp10[1] = arg0->f_0x4 - temp_v0->f_0x28;
    sp10[2] = arg0->f_0x8 - temp_v0->f_0x2C;
    return vec3_length(sp10);
}

static inline u16 helper(s32 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    extern u16 actor_create(void *, void *, s32, s32);

    UnkArgs_u21 args;
    args.f_0x0 = arg0;
    args.f_0xc = 1.0f;
    if (arg9 > 0.0f) {
        args.f_0xc = 1.0f / arg9;
    }
    args.f_0x10 = arg4;
    args.f_0x1c = arg7;
    args.f_0x4 = arg2;
    args.f_0x8 = arg3;
    args.f_0x14 = arg5;
    args.f_0x18 = arg6;
    args.f_0x20 = arg8;
    args.f_0x24 = arg1;
    return actor_create(actor_glow_pulse_handler, &args, 1, 100);
}

u16 glow_pulse_spawn_simple(s32 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4) {
    return helper(arg0, arg1, arg2, arg3, 4.0f / 3.0f, 1.0f, 1.0f, 3.0f, 0.5f, arg4);
}

u16 glow_pulse_spawn(s32 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    extern u16 actor_create(void *, void *, s32, s32);

    UnkArgs_u22 args;
    args.f_0x0 = arg0;
    args.f_0xc = 1.0f;
    if (arg9 > 0.0f) {
        args.f_0xc = 1.0f / arg9;
    }
    args.f_0x10 = arg4;
    args.f_0x14 = arg5;
    args.f_0x18 = arg6;
    args.f_0x1c = arg7;
    args.f_0x20 = arg8;
    args.f_0x4 = arg2;
    args.f_0x8 = arg3;
    args.f_0x24 = arg1;
    return actor_create(actor_glow_pulse_handler, &args, 1, 100);
}

void fx_predict_position(void *arg0, s32 arg1, void *arg2, f32 arg3) {
    (*(f32 *)(arg2)) = (f32) ((*(f32 *)(arg0)) - ((*(f32 *)((s8 *)(arg0) + (0xC))) * arg3));
    (*(f32 *)((s8 *)(arg2) + (4))) = (f32) ((*(f32 *)((s8 *)(arg0) + (4))) - ((*(f32 *)((s8 *)(arg0) + (0x10))) * arg3));
    (*(f32 *)((s8 *)(arg2) + (8))) = (f32) ((*(f32 *)((s8 *)(arg0) + (8))) - ((*(f32 *)((s8 *)(arg0) + (0x14))) * arg3));
}

void spark_arc_spawn_simple(u16 arg0, s32 arg1, f32 arg2) {
    spark_arc_spawn(arg0, arg1, NULL, arg2);
}

u16 water_spray_spawn_at_actor(u16 arg0, void *arg1) {
    extern u16 actor_create(void *, void *, s32, u8);
    extern Obj_8006c320 *Obj_Get(u16);
    extern void actor_water_spray_handler(void);

    Param_8006c320 p;
    if (g_sfxWaterSpray != 0) {
        p.f1C = arg0;
        p.f0 = arg1;
        p.f1E = 0;
        return actor_create(&actor_water_spray_handler, &p, 1, Obj_Get(arg0)->prio + 1);
    }
    return 0xFFFF;
}

void water_splash_spawn(Vec3_8006c388 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    extern u16 actor_create(void *, void *, s32, u8);
    extern void actor_water_spray_handler(void);

    if (g_sfxWaterSpray != 0) {
        Param_8006c388 p;
        Vec3_8006c388 v;
        p.f1C = 0xFFFF;
        v.y = arg3;
        p.f1E = 2;
        p.f4 = arg0;
        v.x = arg1;
        v.z = arg1;
        p.f0 = &v;
        p.f18 = arg4;
        p.f10 = 1.0f / arg5;
        p.fC = arg2 - arg1;
        actor_create(&actor_water_spray_handler, &p, 1, 15);
        ground_dust_burst_spawn(arg0, arg2 * 0.75f, arg4 * 0.4f);
        v.x = arg0->x;
        v.y = (arg0->y - g_WaterAmpY) - 0.05f;
        v.z = arg0->z;
        shockwave_spawn_oriented(&v, NULL, 0, arg1 * 0.3f, arg2 * 0.6f, arg5 * 2.2f);
    }
}

void craft_wake_spawn(s16 arg0, u8 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, s32 arg7, f32 arg8) {
    extern s32 k_water_spray_white_rgba;
    extern f32 vec3_length(u8 *);
    extern u16 actor_create(void *, void *, s32, s32);

    UnkArgs_u27 args;
    if (g_sfxWaterSpray != 0 && arg5 > 0.0f && vec3_length(arg1 + 0x24) > 0.0f) {
        args.f_0x0 = arg1;
        args.f_0x14 = arg5;
        args.f_0x18 = arg3;
        args.f_0x2c = arg0;
        args.f_0xc = 0;
        args.f_0x1c = arg4;
        args.f_0x20 = 1.0f / arg6;
        args.f_0x4 = arg7;
        args.f_0x10 = arg2 * 0.5f;
        args.f_0x28 = 0.3f;
        args.f_0x24 = arg8;
        args.f_0x8 = &k_water_spray_white_rgba;
        actor_create(actor_craft_wake_handler, &args, 2, 15);
    }
}

void spark_arc_spawn_tmp(u16 arg0, void *arg1, f32 arg2) {
    f32 sp10[3];
    spark_arc_spawn(arg0, sp10, arg1, arg2);
}
