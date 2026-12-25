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

extern u8 *D_801217d4;
extern s32 D_80121740;
extern s32 D_8012b460;
extern u16 D_8012a440[];
extern s32 D_8012b4c0;
extern u8 D_8012b4e4;
extern u8 D_8012a4f0[];
extern f32 D_8012b450;
extern f32 D_80121774;
extern f32 D_80127b78;
extern u16 D_8012a4e0[];
extern s32 D_8012a310;
extern s32 D_800fe610;
extern LevelActorTable *D_801281a8;
extern f32 D_8012b454;
extern f32 D_8012b458;

extern void func_8003915c(u16, u16, void *, f32);
extern void func_800390d8(u16, void *);
extern f32 func_80017de4(f32);
extern void func_80018918(Vec3f *, Vec3f *);
extern void func_80036144(u16);
extern void func_80051770(SfxEmber *);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void func_80066e00(Vec3f *, f32, f32);
extern s32 func_8005e338(f32, f32, void *);
extern u16 func_800613c4(s32);
extern void func_80061160(f32, f32, f32, f32, s32);
extern void func_8001700c();
extern f32 func_8002bad0(f32);
extern f64 fabs(f64);
extern void *func_800020c0(u32, u32);
extern void func_80012900(HalObject_u8 *);
extern void func_800180b0(HalMatrix *, f32, f32, f32);
extern void func_80036498(u16);
extern u16 func_80037558(u16, u16);
extern u16 func_800375e8(u16);
extern void func_80051578(ObjFrame *, void *);
extern void func_800183d4(Quat *, Vec3 *, f32);
extern void func_800188d0(Vec3 *);
extern f32 func_80016ce0(f32);
extern void func_80043a9c(void);
extern f32 func_80025000(f32);
extern void func_80058ba0(void *, f32);
extern void func_800864bc(void *, Vec3f *, Vec3f *, f32, f32, s32, s32, s32, s32);
extern ModelInst *func_8004eb9c(char *);
extern void func_8004edac(ModelInst *, u8 *);
extern void func_8004f000(ModelInst *);
extern void func_8004f4f0(void *, ModelInst *, SfxFrame *, f32);
extern void func_80050dc0(ModelInst *, void *, u32, s32);
extern void func_80051484(void *, SfxFrame *, Vec3f *);
extern void func_80067050(Vec3_8006c388 *, void *, s32, f32, f32, f32);
f32 func_8006c124(M2cAutoStruct_func_8006c124_arg0 *arg0);
void func_8006c5f0(u16 arg0, void *arg1, f32 arg2);

u16 func_80068250(Vec3 *pos, u16 parentObj, f32 size, f32 a, f32 rate, f32 count) {
    extern u8 *D_801217d8;
    extern u16 func_8003908c(SfxEmitterParams *);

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
    p.frames = D_801217d8 + 0x18;
    p.numFrames = 2;
    p.colors = D_801217d4;
    p.numColors = 0x10;
    p.sizeStart = (u16)(s0 * 256.0f + 1.0f);
    p.sizeEnd = (u16)(s1 * 256.0f + 1.0f);
    p.maxParticles = (u16)(p.rate * count);
    p.meshFlags = 0x09000000;
    p.flags = 3;
    id = func_8003908c(&p);
    if (parentObj != 0xFFFF) {
        func_8003915c(id, parentObj, NULL, 0.0f);
    }
    return id;
}

u16 func_800684a4(Vec3 *pos, f32 size, f32 life) {
    extern u8 *D_801217d8;
    extern u16 func_8003908c(SfxEmitterParams_u1 *);

    SfxEmitterParams_u1 p;
    f32 s0, s1;
    u16 id;

    size = size * (func_8006c124(pos) / 4.5f);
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
    p.frames = D_801217d8 + 0x1C;
    p.numFrames = 1;
    if (D_80121740 == 4) { p.colors = D_801217d4 + 0xC0; } else { p.colors = D_801217d4 + 0x80; }
    p.numColors = 0x10;
    p.sizeStart = (u16)(s0 * 256.0f + 1.0f);
    p.sizeEnd = (u16)(s1 * 256.0f + 1.0f);
    p.maxParticles = 0x14;
    p.meshFlags = 0x09000000;
    p.flags = 3;
    id = func_8003908c(&p);
    func_800390d8(id, &D_8012b460);
    return id;
}

u16 func_800686d8(Vec3 *pos, u16 parentObj, f32 size, f32 a, f32 rate, f32 count) {
    extern u16 func_8003908c(SfxEmitterParams *);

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
    p.frames = D_8012a440;
    p.numFrames = 0x14;
    p.pad6e = 0x1400;
    p.colors = NULL;
    p.numColors = 0;
    p.sizeStart = (u16)(s0 * 256.0f + 1.0f);
    p.sizeEnd = (u16)(s1 * 256.0f + 1.0f);
    p.maxParticles = (u16)(p.rate * count);
    p.meshFlags = 0x09000000;
    p.flags = 0x1B;
    id = func_8003908c(&p);
    if (parentObj != 0xFFFF) {
        func_8003915c(id, parentObj, NULL, 0.0f);
    }
    return id;
}

static inline u8 Sfx_IsVisible(Vec3 *pos, f32 *outDist) {
    extern Viewport *D_801298ec;
    extern f32 func_800188a4(Vec3 *);
    extern f32 func_80018960(Vec3 *, Vec3 *);

    Mat43 *v = &D_801298ec->view;
    Vec3 d;
    Vec3 fwd;
    d.x = pos->x - v->t.x;
    d.y = pos->y - v->t.y;
    d.z = pos->z - v->t.z;
    fwd.x = v->m[2];
    fwd.y = v->m[5];
    fwd.z = v->m[8];
    *outDist = func_800188a4(&d);
    if (*outDist > 0.0f && func_80018960(&fwd, &d) / *outDist > 0.173648f) {
        return 1;
    }
    return 0;
}

u16 func_8006894c(Vec3 *pos, f32 size, f32 life) {
    extern u8 *D_801217d8;
    extern u16 func_8003908c(SfxEmitterParams_u3 *);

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
    p.frames = D_801217d8 + 0x1E;
    p.numFrames = 1;
    p.colors = D_801217d4 + 0x100;
    p.numColors = 0x10;
    p.sizeStart = (u16)(s1 * 256.0f + 1.0f);
    p.sizeEnd = (u16)(s2 * 256.0f + 1.0f);
    p.maxParticles = (u16)maxP;
    p.meshFlags = 0x09000000;
    p.flags = 0x0B;
    id = func_8003908c(&p);
    func_800390d8(id, &D_8012b4c0);
    return id;
}

static inline void spawn_water_col(Vec3f *pos, Color4 *colour, f32 r0, f32 r1, f32 a, f32 b, f32 life) {
    extern u16 func_800373bc(void *, void *, s32, s32);
    extern s32 func_800679c4(void *, u16, void *);

    WaterColParams prm;
    f32 dims[3];

    if (D_8012b4e4 != 0) {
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
        func_800373bc(&func_800679c4, &prm, 1, 0xF);
    }
}

s32 func_80068c3c(GameObj *obj, u16 msg, void *data) {
    extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
    extern u8 func_8001780c(void *, void *, Vec3f *, f32, void *);
    extern f32 func_80018960(Vec3f *, Vec3f *);
    extern void func_80035a54(u16, GameObj *);
    extern f32 func_8005c7e0(f32, f32, void *, void *);
    extern u16 *D_801217d8;
    extern s32 D_80128c28;
    extern CamView *D_801298ec;
    extern u16 D_8012a144[1];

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
        func_80066b2c(&m->up, &m->fwd, 0.0f, 0x32, 0, 0);
        m->up.x = 1.0f - m->fwd.x;
        m->up.y = 1.0f - m->fwd.y;
        m->up.z = 1.0f - m->fwd.z;
        func_80051770(m);
        m->vel = m->fwd;
        func_80066e00(&m->vel, 0.8f, 3.5f);
        m->unk64 = 0.0f;
        func_80035a54(D_8012a144[0], obj);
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
        func_80018918(&m->fwd, &m->vel);
        angle = func_80017de4(func_80018960(&v, &m->fwd)) * 57.29578f;
        cam = &D_801298ec->view;
        v.x = m->pos.x - cam->pos.x;
        v.y = m->pos.y - cam->pos.y;
        v.z = m->pos.z - cam->pos.z;
        func_80013f98(&cr, &v, &m->fwd);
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
        angle = func_8005c7e0(m->pos.x, m->pos.z, &D_80128c28, NULL);
        if (angle < m->pos.y) {
            v.x = m->pos.x;
            v.y = angle - 0.2f;
            v.z = m->pos.z;
            spawn_water_col(&v, &m->splashColour, 0.05f, 0.2f, 0.2f, 0.4f, 0.5f);
            func_80036144(obj->id);
            return 1;
        }
        return 1;
    }
    case 4: {
        DrawMsgArgs *args = (DrawMsgArgs *)data;
        if (!func_8001780c(args->view, NULL, &m->pos, 1.0f, NULL)) {
            return 1;
        }
        m->spr.material = D_801217d8[(s32)m->age + 6];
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

void func_80069100(Vec3 *pos, f32 size, f32 arg2, f32 arg3) {
    extern Viewport_u5 *D_801298ec;
    extern s32 D_80128c28;
    extern f32 func_800188a4(Vec3 *);
    extern f32 func_8005c7e0(f32, f32, void *, s32);
    extern s16 func_80003b60(void);
    extern u16 func_800373bc(void *, void *, s32, s32);
    extern void func_80067184(u16, Vec3 *, void *, u8 *, f32, f32, f32, f32);

    EmberParams prm;
    u8 colA[4] = { 0x80, 0x30, 0x30, 0xFF };
    u8 colB[4] = { 0x7C, 0x22, 0x06, 0xFF };
    Vec3 p;
    Vec3 diff;
    Mat43_u5 *v = &D_801298ec->view;
    f32 d;
    s32 n, i;

    diff.x = pos->x - v->t.x;
    diff.y = pos->y - v->t.y;
    diff.z = pos->z - v->t.z;
    d = func_800188a4(&diff) / 2.5f;
    size *= d;
    n = (d > 0.0f) ? (s32)(7.0f / d) : 1;
    if (n > 7) {
        n = 7;
    }
    p.x = pos->x;
    p.z = pos->z;
    p.y = func_8005c7e0(p.x, p.z, &D_80128c28, 0);
    prm.pos = &p;
    prm.id = 0xFFFF;
    prm.colA = colA;
    prm.colB = colB;
    for (i = 0; i < n; i++) {
        prm.size = size + ((f32)(func_80003b60() & 0x7F) - 64.0f) / 1280.0f;
        if (prm.size <= 0.0f) {
            prm.size = 0.001f;
        }
        func_800373bc(func_80068c3c, &prm, 1, 10);
    }
    func_80067184(0x8002, &p, NULL, colA, 0.05f, 0.18f, 0.4f, 0.5f);
    func_8006894c(&p, 0.1f, 0.4f);
}

static inline void spawn_ring(Vec3 *pos, f32 r0, f32 r1, f32 life, f32 a, u16 id, u16 type) {
    extern u16 func_800373bc(void *, void *, s32, s32);
    extern void func_800679c4(void);

    WaterRingParams r;

    if (D_8012b4e4) {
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
        func_800373bc(func_800679c4, &r, 1, 0xF);
    }
}

s32 func_8006933c(Vec3 *pos, Vec3 *vel, u16 objId) {
    extern u8 D_80128c28[];
    extern u8 D_8012a490[];
    extern void func_80058c7c(Vec3 *, f32, void *);
    extern s32 func_80003b60(void);
    extern void func_80066e84(Vec3 *, Vec3 *, f32, f32, f32);
    extern f32 func_8005c7e0(f32, f32, void *, s32);

    s32 type;
    Vec3 p;

    type = func_8005e338(pos->x, pos->z, D_80128c28);
    if (type == 0) {
        func_80058c7c(pos, 0.5f, D_8012a4f0);
        if (objId != func_800613c4(0)) {
            return 0;
        }
        if (D_8012b450 + 0.1f < D_80121774) {
            D_8012b450 = D_80121774;
            func_80061160(pos->x, pos->z, 0.08f, 0.08f, 12);
        }
        type = (s16)func_80003b60() % 100;
        if (type < 2) {
            p.x = vel->x;
            p.y = -1.0f;
            p.z = vel->z;
            func_80066e84(pos, &p, 20.0f, 0.5f, 0.1f);
        } else if (type < 10) {
            func_80068250(pos, 0xFFFF, 1.2f, 0.25f, 0.8f, 0.5f);
        }
        if (D_80121740 == 0xD && pos->y >= 10.0f) {
            func_80069100(pos, 0.1f, 0.4f, 1.0f);
        }
        return 0;
    }

    if (type != 1) {
        return 0;
    }

    p.x = pos->x;
    p.z = pos->z;
    p.y = func_8005c7e0(p.x, p.z, D_80128c28, 0) - D_80127b78;
    if (D_80121740 != 0xD) {
        func_800684a4(&p, 0.1f, 0.4f);
        func_80058c7c(&p, 0.5f, D_8012a490);
        spawn_ring(&p, 0.05f, 0.4f, 0.3f, 0.3f, 0xFFFF, 1);
    } else if (objId == func_800613c4(0)) {
        func_80069100(pos, 0.1f, 0.4f, 1.0f);
    }
    return 1;
}

void func_80069674(u16 arg0, M2cAutoStruct_func_80069674_arg1 *arg1, M2cAutoStruct_func_80069674_arg2 *arg2) {
    extern void func_80013e38();
    extern void * func_8003750c();
    extern void * func_8003752c();
    extern void func_800513b0(void *, void *, f32);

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
    temp_s1 = (*(s32 **)((s8 *)(func_8003750c(temp_s7)) + (0xC)));
    temp_s0 = (unsigned char *)(temp_s1) + 0x28;
    temp_s2 = temp_s1->f_0x0;
    temp_s4 = (unsigned char *)(temp_s2) + 0x5C;
    func_80013e38(temp_s0, temp_s4, sp70);
    temp_s3 = (unsigned char *)(temp_s2) + 0x68;
    func_80013e38(temp_s0, temp_s3, sp80);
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
        func_800513b0(sp40, func_8003752c(temp_s7), 1.0f);
        func_8001700c(sp10, sp40);
        func_80013e38(sp10, arg2, arg2);
    }
}

s32 func_80069844(GameObj_u8 *obj, u16 msg, void *data) {
    extern s32 func_80003b60(void);
    extern void func_80013e38(HalMatrix *, Vec3f *, Vec3f *);
    extern u8 func_8001780c(DrawView *, void *, Vec3f *, f32, void *);
    extern void func_80035a54(u16, GameObj_u8 *);
    extern void *func_8003752c(u16);
    extern void func_800513b0(HalMatrix *, void *, f32);
    extern u16 D_8012a144[1];

    SfxWreckSmoke *m = obj->data;

    switch (msg) {
    case 1: {
        m = (SfxWreckSmoke *)func_800020c0(sizeof(SfxWreckSmoke), 0);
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
        m->spr.flags |= func_80003b60() & 0x1C00;
        m->spr.rgba[2] = 0xFF;
        m->spr.rgba[1] = 0xFF;
        m->spr.rgba[0] = 0xFF;
        m->spr.rgba[3] = 0xFF;
        m->alpha = 255.0f;
        m->baseSize = ((SfxWreckSmokeParams *)data)->size;
        m->size = (f32)((fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.00390625f) + 0.625) * m->baseSize);
        m->growth = m->size * 2.0f - m->size;
        m->spr.height = m->size + 0.0001f;
        m->spr.width = m->spr.height;
        m->spr.material = D_8012a4e0[0];
        func_80012900(&m->obj);
        m->pos.x = -100.0f;
        m->pos.y = -100.0f;
        m->pos.z = -100.0f;
        m->phase = (f32)fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 160.0f);
        m->frame = m->phase * 16.0f;
        m->alpha = 255.0f - m->phase * 255.0f * 2.0f;
        m->objId = ((SfxWreckSmokeParams *)data)->objId;
        m->ref = func_80037558(0xFFFF, ((SfxWreckSmokeParams *)data)->objId);
        if (m->ref == 0xFFFF) {
            func_80036144(obj->id);
            return 1;
        }
        m->surfaceScale = ((SfxWreckSmokeParams *)data)->surfaceScale;
        func_80035a54(D_8012a144[0], obj);
        func_8006c5f0(m->objId, &m->local, m->surfaceScale);
        return 1;
    }
    case 2:
        if (m->ref != 0xFFFF) {
            func_80036498(m->ref);
        }
        return 1;
    case 3: {
        HalMatrix fm;
        if (func_800375e8(m->ref) == 0xFFFF) {
            func_80036144(obj->id);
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
            func_8006c5f0(m->objId, &m->local, m->surfaceScale);
            m->size = (f32)((fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.00390625f) + 0.625) * m->baseSize);
            m->growth = m->size * 2.0f - m->size;
            m->spr.height = m->size;
            m->spr.width = m->spr.height;
        }
        func_800513b0(&fm, func_8003752c(m->objId), 1.0f);
        func_80013e38(&fm, &m->local, &m->pos);
        return 1;
    }
    case 4: {
        func_800180b0(&m->node.local, m->pos.x, m->pos.y, m->pos.z);
        m->spr.material = D_8012a4e0[(s32)m->frame % 8];
        if (func_8001780c(((DrawMsgArgs_u8 *)data)->view, NULL, &m->pos, 1.0f, NULL)) {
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

void func_80069d30(Vec3 *outScaled, Vec3 *dir, f32 scale, s32 spread, s32 base, u8 mode) {
    extern CameraObj *D_801298ec;
    extern void func_800184c0(Quat *, Vec3 *, f32);
    extern void func_8001853c(Quat *, Quat *, Quat *);
    extern void func_8001721c(Quat *, Vec3 *, Vec3 *);
    extern void func_80013f98(Vec3 *, Vec3 *, Vec3 *);
    extern f32 func_800188a4(Vec3 *);
    extern f32 func_80018960(Vec3 *, Vec3 *);
    extern s32 func_80003b60(void);

    ObjFrame cam;
    Quat q;
    Quat q1;
    Quat q2;

    func_80051578(&cam, D_801298ec->view);
    if (mode == 0) {
        if (spread == 0) {
            func_800184c0(&q, &cam.up, (f32)base);
        } else {
            s32 r = (s16)func_80003b60() % spread;
            func_800184c0(&q1, &cam.up, (f32)(base + r));
            func_800184c0(&q2, &cam.fwd, (f32)(s16)func_80003b60());
            func_8001853c(&q2, &q1, &q);
        }
        func_8001721c(&q, &cam.fwd, dir);
    } else if (spread == 0) {
        Vec3 right;
        Vec3 worldUp = {0.0f, 1.0f, 0.0f};
        Vec3 side;
        f32 len;

        func_80013f98(&right, &cam.up, &cam.fwd);
        func_80013f98(&side, &worldUp, &cam.fwd);
        len = func_800188a4(&side);
        if (len > 1e-5f) {
            side.x /= len;
            side.y /= len;
            side.z /= len;
            func_80013f98(&worldUp, &cam.fwd, &side);
            func_800188d0(&worldUp);
            len = -func_80016ce0(func_80018960(&right, &worldUp)) * 57.295780181884766f;
            func_800184c0(&q, &cam.fwd, len);
            func_8001721c(&q, &cam.up, &side);
        }
        func_80013f98(&right, &side, &cam.fwd);
        if (func_800188a4(&right) > 1e-5f) {
            func_800183d4(&q, &right, (f32)base);
            func_8001721c(&q, &side, dir);
        }
    } else {
        s32 r = (s16)func_80003b60() % spread;
        func_800184c0(&q1, &cam.fwd, (f32)(base + r));
        func_800184c0(&q2, &cam.up, (f32)(s16)func_80003b60());
        func_8001853c(&q2, &q1, &q);
        func_8001721c(&q, &cam.up, dir);
    }

    if (outScaled != NULL) {
        outScaled->x = dir->x * scale;
        outScaled->y = dir->y * scale;
        outScaled->z = dir->z * scale;
    }
}

void func_8006a0b4(Vec3_8006a0b4 *arg0, f32 arg1) {
    extern u16 func_800373bc(void *, void *, s32, u8);
    extern f32 func_8005c7e0(f32, f32, void *, s32);
    extern void func_80067184(s32, Vec3_8006a0b4 *, void *, U4_8006a0b4 *, f32, f32, f32, f32);
    extern s32 D_80128c28;

    U4_8006a0b4 col = {{0xE7, 0xFA, 0xFF, 0xFF}};
    Crater_8006a0b4 p;
    f32 h;
    func_80067184(3, arg0, NULL, &col, arg1 * 0.1f, arg1 * 0.7f, arg1 * 0.7f, arg1 * 0.37f);
    func_80067184(1, arg0, NULL, &col, arg1 * 0.15f, arg1 * 1.5f, arg1 * 0.5f, arg1 * 0.7f);
    h = func_8005c7e0(arg0->x, arg0->z, &D_80128c28, 0) - 2.0f;
    if (h < arg0->y) {
        p.pos.x = arg0->x;
        p.pos.y = h;
        p.pos.z = arg0->z;
        p.f14 = D_8012a310;
        p.f18 = 0x30;
        p.f19 = 0x40;
        p.fC = 4.0f;
        p.f10 = 0x300;
        p.f1C = 30.0f;
        func_800373bc(&func_80043a9c, &p, 2, 15);
    }
}

s32 func_8006a238(Obj_8006a238 *arg0, u16 arg1, void *arg2) {
    extern u8 func_8001780c(void *, void *, Vec3 *, f32, void *);
    extern void func_80035a54(u16, Obj_8006a238 *);
    extern G801217d8 *D_801217d8;
    extern G801298ec *D_801298ec;
    extern u16 D_8012a144;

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
        s0->f_0x12 = D_801217d8->f_0x20;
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
        func_80035a54(D_8012a144, arg0);
        return 1;
    }
    case 2:
        break;
    case 3: {
        f32 dt = *(f32 *)arg2;
        s0->f_0x60 += s0->f_0x40 * dt;
        if (s0->f_0x60 < 1.0f) {
            s0->f_0x58 = s0->f_0x3C + ((1.0f - func_80025000(s0->f_0x60 * 3.1415927f * 0.5f)) * s0->f_0x54 * (s0->f_0x44 * 3.0f) * s0->f_0x48);
            s0->f_0x5C = s0->f_0x3C + ((1.0f - func_80025000(s0->f_0x60 * 3.1415927f * 0.5f)) * s0->f_0x54 * (s0->f_0x44 * 0.25f) * s0->f_0x4C);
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
                Sub801298ec *sub = &D_801298ec->sub;
                diff[0] = sub->pos.x - s0->pos.x;
                diff[1] = sub->pos.y - s0->pos.y;
                diff[2] = sub->pos.z - s0->pos.z;
                s0->pos.x += diff[0] * s0->f_0x50 * dt;
                s0->pos.y += diff[1] * s0->f_0x50 * dt;
                s0->pos.z += diff[2] * s0->f_0x50 * dt;
            }
        } else {
            func_80036144(arg0->id);
            return 1;
        }
        break;
    }
    case 4: {
        Draw_8006a238 *draw = (Draw_8006a238 *)arg2;
        if (func_8001780c(draw->cam, NULL, &s0->pos, (s0->f_0x58 > s0->f_0x5C) ? s0->f_0x58 : s0->f_0x5C, NULL)) {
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

#define RAND_AXIS(half, sc) (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / ((half) * 0.5f * (sc))))
void func_8006a6c8(u16 objId, Vec3f *outWorld, Vec3f *outLocal, f32 scale) {
    extern s32 func_80003b60(void);
    extern void func_80013e38(HalMatrix *, Vec3f *, Vec3f *);
    extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
    extern f32 func_800188a4(Vec3f *);
    extern f32 func_80018960(Vec3f *, Vec3f *);
    extern ObjFrame_u12 *func_8003752c(u16);
    extern void func_800513b0(HalMatrix *, ObjFrame_u12 *, f32);
    extern CamView_u12 *D_801298ec;

    Vec3f v;
    Vec3f p;
    Vec3f center;
    HalMatrix fm;
    CamView_u12 *cam = D_801298ec;
    ObjFrame_u12 *f = func_8003752c(objId);
    f32 dotFwd, dotUp, dotRight;

    v.x = f->pos.x - cam->pos.x;
    v.y = f->pos.y - cam->pos.y;
    v.z = f->pos.z - cam->pos.z;
    dotFwd = func_800188a4(&v);
    if (dotFwd == 0.0f) {
        *outWorld = f->pos;
        return;
    }
    v.x /= dotFwd;
    v.y /= dotFwd;
    v.z /= dotFwd;
    dotFwd = func_80018960(&f->fwd, &v);
    dotUp = func_80018960(&f->up, &v);
    func_80013f98(&p, &f->up, &f->fwd);
    dotRight = func_80018960(&p, &v);
    func_80069674(objId, &v, &center);
    switch ((s16)((s16)func_80003b60() % 3)) {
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
    func_800513b0(&fm, f, 1.0f);
    func_80013e38(&fm, &p, outWorld);
}

void func_8006ab44(u16 arg0, M2cAutoStruct_func_8006ab44_arg1 *arg1, M2cAutoStruct_func_8006ab44_arg2 *arg2, M2cAutoStruct_func_8006ab44_arg3 *arg3, f32 arg4) {
    extern void func_80013e38();
    extern void * func_8003752c();
    extern void func_800513b0(void *, void *, f32);

    f32 sp10[3];
    f32 sp20[3];
    f32 sp30[3];
    f32 sp40[12];
    s32 temp_s0;
    temp_s0 = arg0;
    func_800513b0(sp40, func_8003752c(temp_s0), 1.0f);
    func_80069674(temp_s0, sp10, sp20);
    sp30[0] = sp20[0] - (sp10[0] * 0.5f * arg4);
    sp30[1] = sp20[1] + (sp10[1] * 0.5f * arg4);
    sp30[2] = sp20[2] - (sp10[2] * 0.5f * arg4);
    func_80013e38(sp40, sp30, arg1);
    sp30[0] = sp20[0] + (sp10[0] * 0.5f * arg4);
    sp30[1] = sp20[1] + (sp10[1] * 0.5f * arg4);
    sp30[2] = sp20[2] - (sp10[2] * 0.5f * arg4);
    func_80013e38(sp40, sp30, sp30);
    arg2->f_0x0 = (f32) (sp30[0] - arg1->f_0x0);
    arg2->f_0x4 = (f32) (sp30[1] - arg1->f_0x4);
    arg2->f_0x8 = (f32) (sp30[2] - arg1->f_0x8);
    sp30[0] = sp20[0] - (sp10[0] * 0.5f * arg4);
    sp30[1] = sp20[1] + (sp10[1] * 0.5f * arg4);
    sp30[2] = sp20[2] + (sp10[2] * 0.5f * arg4);
    func_80013e38(sp40, sp30, sp30);
    arg3->f_0x0 = (f32) (sp30[0] - arg1->f_0x0);
    arg3->f_0x4 = (f32) (sp30[1] - arg1->f_0x4);
    arg3->f_0x8 = (f32) (sp30[2] - arg1->f_0x8);
}

static inline void backtrack(PosVel_8006ad68 *src, Vec3_8006ad68 *out, f32 dt) {
    out->x = src->x - src->vx * dt;
    out->y = src->y - src->vy * dt;
    out->z = src->z - src->vz * dt;
}

void func_8006ad68(Hit_8006ad68 *arg0) {
    extern void func_80058c38(void *, f32, f32, s32);

    PosVel_8006ad68 *src = arg0->pos;
    if (src != NULL) {
        Vec3_8006ad68 pos;
        Vec3_8006ad68 unused;
        if (D_800fe610 == 0) {
            backtrack(src, &pos, 0.2f);
        } else {
            *(Vec3i_8006ad68 *)&pos = *(Vec3i_8006ad68 *)src;
        }
        switch (arg0->type) {
        case 8:
        case 9:
            break;
        case 12:
            func_80058c38(&pos, 0.4f, 0.8f, 0);
            break;
        case 10:
        case 11:
        case 13:
        case 14:
            func_80058ba0(&pos, 0.6f);
            break;
        default:
            func_8006894c(&pos, 0.05f, 0.2f);
            func_80058ba0(&pos, 0.2f);
            break;
        }
    }
}

static inline f32 dist_to_cam(Vec3f *pos) {
    extern f32 func_800188a4(Vec3f *);
    extern CamView_u15 *D_801298ec;

    CamMtx_u15 *m = &D_801298ec->view;
    Vec3f diff;
    diff.x = pos->x - m->t.x;
    diff.y = pos->y - m->t.y;
    diff.z = pos->z - m->t.z;
    return func_800188a4(&diff);
}

void func_8006ae84(void) {
    extern s16 func_80003b60(void);
    extern f32 func_80018960(Vec3f *, Vec3f *);
    extern u16 func_800373bc(void *, void *, s32, s32);
    extern void func_80058c7c(Vec3f *, f32, void *);
    extern f32 func_8005c7e0(f32, f32, void *, void *);
    extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
    extern void func_80067184(s32, Vec3f *, void *, Color4 *, f32, f32, f32, f32);
    extern s32 D_80128c28;
    extern CamView_u15 *D_801298ec;
    extern s32 D_8012a490;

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

    if (D_80121740 == 13 && D_80121774 > D_8012b454) {
        m = &D_801298ec->view;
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
            if (i >= D_801281a8->numPoints) {
                break;
            }
            point = D_801281a8->points[i];
            d.x = point->pos.x - camPos.x;
            d.y = point->pos.y - camPos.y;
            d.z = point->pos.z - camPos.z;
            distSq = d.x * d.x + d.y * d.y + d.z * d.z;
            if (distSq < 900.0f) {
                f32 len = sqrtf(distSq);
                if (len > 0.0f && func_80018960(&fwd, &d) / len >= 0.0f) {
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

            point = D_801281a8->points[cand[func_80003b60() % count]];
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
            pos.y = func_8005c7e0(pos.x, pos.z, &D_80128c28, NULL);
            prm.unk10 = 0xFFFF;
            prm.colA = &colA;
            prm.colB = &colB;
            prm.pos = &epos;
            epos.y = pos.y;
            for (i = 0; (s32)i < n; i++) {
                epos.x = pos.x + ((f32)(func_80003b60() & 0x7F) - 64.0f) / 106.666664f;
                epos.z = pos.z + ((f32)(func_80003b60() & 0x7F) - 64.0f) / 106.666664f;
                prm.size = size + ((f32)(func_80003b60() & 0x7F) - 64.0f) / 640.0f;
                if (prm.size <= 0.0f) {
                    prm.size = 0.001f;
                }
                func_800373bc(&func_80068c3c, &prm, 1, 10);
            }
            func_80067184(0x8002, &pos, NULL, &colA, 0.4f, 1.3f, 0.4f, 0.5f);
            pos.y -= 0.3f;
            func_8006894c(&pos, 0.2f, 0.4f);
            func_80058c7c(&pos, 2.5f, &D_8012a490);
            if (func_80003b60() & 3) {
                f32 life;
                f32 scale;
                func_80066b2c(&fwd, &vel, 0.6f, 40, 0, 0);
                pos.x += fwd.x;
                pos.y += fwd.y;
                pos.z += fwd.z;
                func_80066e00(&vel, 0.5f, 1.5f);
                life = -(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f + 3.0f);
                scale = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f + 0.8f;
                func_80066e84(&pos, &vel, 10.0f, life, scale);
            }
            fwd.x = fwd.y = fwd.z = 0.0f;
            func_800864bc(NULL, &pos, &fwd, 18.0f, 0.5f, 0, 124, 90, 20);
            D_8012b454 = (f32)((f64)D_80121774 + (fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f)) + 0.5) / (f64)((f32)count / 3.0f));
        } else {
            D_8012b454 = D_80121774;
        }
    }
}

u16 func_8006b4c8(u16 parent, Vec3 *pos, void *offset, f32 size, f32 rate, void *colors) {
    extern u8 *D_801217d8;
    extern u16 func_8003908c(SfxEmitterParams_u16 *);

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
    p.frames = D_801217d8 + 0x1C;
    p.numFrames = 1;
    if (colors == NULL) {
        if (D_80121740 == 4) {
            p.colors = D_801217d4 + 0xC0;
        } else {
            p.colors = D_801217d4 + 0x80;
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
    id = func_8003908c(&p);
    func_800390d8(id, &D_8012b460);
    func_8003915c(id, parent, offset, 0.0f);
    return id;
}

s32 func_8006b714(GameObj_u17 *obj, u16 msg, void *data) {
    extern s32 func_80003b60(void);
    extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
    extern void func_8001721c(Quat_u17 *, Vec3f *, Vec3f *);
    extern void func_800184c0(Quat_u17 *, Vec3f *, f32);
    extern void func_8001853c(Quat_u17 *, Quat_u17 *, Quat_u17 *);
    extern void func_80035a54(u16, GameObj_u17 *);
    extern u16 D_8012a144[1];

    SfxWake *wake = obj->data;

    switch (msg) {
    case 1: {
        SfxWakeParams *p = (SfxWakeParams *)data;
        Vec3f right;
        Vec3f at;
        Quat_u17 q, q1, q2;
        f32 off;

        wake->inst = func_8004eb9c("wake");
        func_80050dc0(wake->inst, NULL, 0x09010000, 0);
        wake->inst2 = func_8004eb9c("wake");
        func_80050dc0(wake->inst2, NULL, 0x09010000, 0);

        wake->left = *p->frame;
        func_80013f98(&right, &wake->left.up, &wake->left.fwd);
        off = ((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / p->halfSize);
        at.x = wake->left.pos.x + right.x * off;
        at.y = wake->left.pos.y + right.y * off;
        at.z = wake->left.pos.z + right.z * off;
        func_8006b4c8(p->objId, &at, p->vel, p->scale, p->k, p->colB);

        wake->fwd = wake->left.fwd;
        wake->up = wake->left.up;

        wake->left.pos.x -= right.x * p->halfSize;
        wake->left.pos.y -= right.y * p->halfSize;
        wake->left.pos.z -= right.z * p->halfSize;

        func_800184c0(&q, &right, 5.0f);
        func_800184c0(&q1, &wake->left.fwd, p->b);
        func_8001853c(&q, &q1, &q2);
        q1 = q2;
        func_800184c0(&q2, &wake->left.up, p->a);
        func_8001853c(&q1, &q2, &q);
        func_8001721c(&q, &wake->left.fwd, &wake->left.fwd);
        func_8001721c(&q, &wake->left.up, &wake->left.up);

        wake->right = *p->frame;
        wake->right.pos.x += right.x * p->halfSize;
        wake->right.pos.y += right.y * p->halfSize;
        wake->right.pos.z += right.z * p->halfSize;

        func_800184c0(&q, &right, 5.0f);
        func_800184c0(&q1, &wake->right.fwd, -p->b);
        func_8001853c(&q, &q1, &q2);
        q1 = q2;
        func_800184c0(&q2, &wake->right.up, -p->a);
        func_8001853c(&q1, &q2, &q);
        func_8001721c(&q, &wake->right.fwd, &wake->right.fwd);
        func_8001721c(&q, &wake->right.up, &wake->right.up);

        wake->tint[0] = p->colA[0];
        wake->tint[1] = p->colA[1];
        wake->tint[2] = p->colA[2];
        wake->tint[3] = 0xFF;
        func_8004edac(wake->inst, wake->tint);
        func_8004edac(wake->inst2, wake->tint);

        wake->radius = wake->inst->def->sphereScale;
        wake->scale.x = 0.2f;
        wake->scale.y = 0.2f;
        wake->scale.z = p->c * 0.2f;
        wake->growth.x = 0.2f;
        wake->growth.y = 0.2f;
        wake->growth.z = p->c * 0.4f;
        wake->age = 0.0f;
        wake->rate = p->invLife;
        func_80035a54(D_8012a144[0], obj);
        break;
    }
    case 2:
        func_8004f000(wake->inst);
        func_8004f000(wake->inst2);
        return 1;
    case 3: {
        f32 dt = *(f32 *)data;

        wake->age += dt * wake->rate;
        if (wake->age < 1.0f) {
            wake->tint[3] = (u8)(255.0f - wake->age * 255.0f);
            func_8004edac(wake->inst, wake->tint);
            func_8004edac(wake->inst2, wake->tint);
            wake->scale.x += wake->growth.x * dt * wake->rate;
            wake->scale.y += wake->growth.y * dt * wake->rate;
            wake->scale.z += wake->growth.z * dt * wake->rate;
            wake->left.pos.y += dt * 0.2f;
            wake->right.pos.y += dt * 0.2f;
            break;
        }
        func_80036144(obj->id);
        return 1;
    }
    case 4: {
        DrawMsgArgs_u17 *args = (DrawMsgArgs_u17 *)data;

        func_80051484(&wake->inst->local, &wake->left, &wake->scale);
        func_8004f4f0(args->view, wake->inst, &wake->left, wake->radius);
        func_80051484(&wake->inst2->local, &wake->right, &wake->scale);
        func_8004f4f0(args->view, wake->inst2, &wake->right, wake->radius);
        return 1;
    }
    default:
        break;
    }
    return 1;
}

void func_8006bd80(u16 objId, ObjBody *pos, f32 size, f32 a, f32 b, f32 c, f32 d, Vec3 *vel, f32 scale) {
    extern u8 D_80128c28[];
    extern u8 D_80093f70[];
    extern CameraObj_u18 *D_801298ec;
    extern f32 func_800188a4(Vec3 *);
    extern u16 func_800373bc(void *, void *, s32, s32);
    extern f32 func_8005c7e0(f32, f32, void *, s32);
    extern s32 func_80003b60(void);

    SfxWakeParams_u18 p;

    if (!D_8012b4e4) {
        return;
    }
    if (D_80121774 < D_8012b458) {
        return;
    }
    D_8012b458 = D_80121774 + (4.0f / 30.0f);

    if (c > 0.0f && func_800188a4(&pos->vel) > 0.0f) {
        if (func_8005e338(pos->pos.x, pos->pos.z, D_80128c28) == 0) {
            p.colA = p.colB = D_8012a4f0;
        } else {
            p.colA = D_80093f70;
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
        func_800373bc(func_8006b714, &p, 2, 0xF);
    }

    if (D_80121740 == 0xD) {
        SfxEmberParams_u18 prm;
        Color4 colA = {{0xC4, 0x60, 0x60, 0xFF}};
        Color4 colB = {{0xA6, 0x39, 0x1C, 0xFF}};
        Vec3 p3;
        Vec3 diff;
        Mat43_u18 *camMtx = &D_801298ec->mtx;
        f32 dist;
        f32 sz;
        s32 n;
        s32 i;

        diff.x = pos->pos.x - camMtx->m[3][0];
        diff.y = pos->pos.y - camMtx->m[3][1];
        diff.z = pos->pos.z - camMtx->m[3][2];
        dist = func_800188a4(&diff) / 2.5f;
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
        p3.y = func_8005c7e0(p3.x, p3.z, D_80128c28, 0);

        prm.pos = &p3;
        prm.id = 0xFFFF;
        prm.colA = &colA;
        prm.colB = &colB;

        for (i = 0; i < n; i++) {
            prm.size = sz + ((f32)(func_80003b60() & 0x7F) - 64.0f) / 1280.0f;
            if (prm.size <= 0.0f) {
                prm.size = 0.001f;
            }
            func_800373bc(func_80068c3c, &prm, 1, 0xA);
        }
        func_8006894c(&p3, 0.1f, 0.5f);
    }
}

void func_8006c0a0(s32 arg0, s16 arg1, f32 arg2, u8 arg3) {
    extern void func_80058c38(s32, f32, f32, s32);
    extern u16 func_800373bc(void *, void *, s32, s32);

    UnkArgs args;
    if (arg0 != 0) {
        func_80058c38(arg0, arg2, arg2 + arg2, 0);
    }
    if (arg3 != 0) {
        args.f_0x8 = arg1;
        args.f_0x4 = arg2;
        args.f_0x0 = 0.6f;
        func_800373bc(func_80069844, &args, 4, 10);
    }
}

f32 func_8006c124(M2cAutoStruct_func_8006c124_arg0 *arg0) {
    extern f32 func_800188a4();
    extern s32 D_801298ec;

    f32 sp10[3];
    M2cAutoStruct_func_8006c124_temp_v0 *temp_v0;
    temp_v0 = D_801298ec + 0x28;
    sp10[0] = arg0->f_0x0 - temp_v0->f_0x24;
    sp10[1] = arg0->f_0x4 - temp_v0->f_0x28;
    sp10[2] = arg0->f_0x8 - temp_v0->f_0x2C;
    return func_800188a4(sp10);
}

static inline u16 helper(s32 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    extern u16 func_800373bc(void *, void *, s32, s32);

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
    return func_800373bc(func_8006a238, &args, 1, 100);
}

u16 func_8006c17c(s32 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4) {
    return helper(arg0, arg1, arg2, arg3, 4.0f / 3.0f, 1.0f, 1.0f, 3.0f, 0.5f, arg4);
}

u16 func_8006c21c(s32 arg0, s16 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    extern u16 func_800373bc(void *, void *, s32, s32);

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
    return func_800373bc(func_8006a238, &args, 1, 100);
}

void func_8006c2b4(void *arg0, s32 arg1, void *arg2, f32 arg3) {
    (*(f32 *)(arg2)) = (f32) ((*(f32 *)(arg0)) - ((*(f32 *)((s8 *)(arg0) + (0xC))) * arg3));
    (*(f32 *)((s8 *)(arg2) + (4))) = (f32) ((*(f32 *)((s8 *)(arg0) + (4))) - ((*(f32 *)((s8 *)(arg0) + (0x10))) * arg3));
    (*(f32 *)((s8 *)(arg2) + (8))) = (f32) ((*(f32 *)((s8 *)(arg0) + (8))) - ((*(f32 *)((s8 *)(arg0) + (0x14))) * arg3));
}

void func_8006c2f8(u16 arg0, s32 arg1, f32 arg2) {
    func_8006a6c8(arg0, arg1, NULL, arg2);
}

u16 func_8006c320(u16 arg0, void *arg1) {
    extern u16 func_800373bc(void *, void *, s32, u8);
    extern Obj_8006c320 *func_8003750c(u16);
    extern void func_800679c4(void);

    Param_8006c320 p;
    if (D_8012b4e4 != 0) {
        p.f1C = arg0;
        p.f0 = arg1;
        p.f1E = 0;
        return func_800373bc(&func_800679c4, &p, 1, func_8003750c(arg0)->prio + 1);
    }
    return 0xFFFF;
}

void func_8006c388(Vec3_8006c388 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    extern u16 func_800373bc(void *, void *, s32, u8);
    extern void func_800679c4(void);

    if (D_8012b4e4 != 0) {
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
        func_800373bc(&func_800679c4, &p, 1, 15);
        func_800684a4(arg0, arg2 * 0.75f, arg4 * 0.4f);
        v.x = arg0->x;
        v.y = (arg0->y - D_80127b78) - 0.05f;
        v.z = arg0->z;
        func_80067050(&v, NULL, 0, arg1 * 0.3f, arg2 * 0.6f, arg5 * 2.2f);
    }
}

void func_8006c4e4(s16 arg0, u8 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, s32 arg7, f32 arg8) {
    extern s32 D_80093f70;
    extern f32 func_800188a4(u8 *);
    extern u16 func_800373bc(void *, void *, s32, s32);

    UnkArgs_u27 args;
    if (D_8012b4e4 != 0 && arg5 > 0.0f && func_800188a4(arg1 + 0x24) > 0.0f) {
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
        args.f_0x8 = &D_80093f70;
        func_800373bc(func_8006b714, &args, 2, 15);
    }
}

void func_8006c5f0(u16 arg0, void *arg1, f32 arg2) {
    f32 sp10[3];
    func_8006a6c8(arg0, sp10, arg1, arg2);
}
