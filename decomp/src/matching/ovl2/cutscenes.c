/* Merged Pure-C TU: ovl2/cutscenes (58 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_fpu_intrinsics.h"

typedef struct {
    u8 level;
    u8 pad1[0xF];
    u32 flags;
    u8 pad14[0xC];
    u8 volume[3];
    u8 expansionPak;
} GameInfo;
typedef struct {
    s32 pos[3];
    s32 padC[5];
} CsCamera;
typedef struct {
    u8 pad0[0x44];
    u32 numFrames;
    u8 pad48[8];
    f32 seconds;
    f32 fps;
    u8 pad58[0x12C0];
    CsCamera cameras[6];
} CsScript;
typedef struct {
    void *root;
    u8 pad4[0x5C];
} HalView;
typedef struct {
    u8 hidden;
    u8 nameEnd;
    u8 pad2[0x66];
    f32 animSpeed;
    u8 pad6C[0x1C];
    u8 world[0x30];
    u16 emitters;
    u8 padBA[0x82];
} CsSlot;
typedef struct {
    union {
        u8 s[0x20];
        u32 w[8];
    } model;
    u8 pad[0x2C];
} CsObject;
typedef struct {
    u8 pad0[0x4A];
    u16 numObjects;
    u8 pad1[0x138C];
    CsObject objects[1];
} CsScript_u1;
typedef struct {
    u8 pad0;
    u8 craft;
    u8 pad2[0x16];
    u32 progressFlags;
} GameInfo_u1;
typedef struct {
    f32 val;
    f32 slope;
    f32 time;
} CsKey;
typedef struct {
    u8 pad0[0x44];
    u32 numFrames;
} CsScript_u2;
typedef struct {
    f32 x, y, z;
} Vec3;
typedef struct {
    s32 count;
    void *rects;
} ClearRectList;
typedef struct {
    void *next;
    void *prev;
    void *source;
    u32 flags;
    void *lights;
    s32 numVerts;
    s32 numNormals;
    s32 unk_1c;
    void *prims;
} HalObject;
typedef struct {
    void *next;
    void *prev;
    void *parent;
    void *children;
    HalObject *objects;
    s32 unk_14;
    s32 unk_18;
    u8 local[0x40];
} HalNode;
typedef struct {
    void *view;
    void **drawList[4];
    ClearRectList *clear;
    Vec3 camPos;
    u8 pad_24[0x24];
    HalObject *overlay;
} DrawMsgArgs;
typedef struct {
    void *root;
} HalView_u4;
typedef struct HalNode_u5 {
    struct HalNode_u5 *next;
    struct HalNode_u5 *prev;
} HalNode_u5;
typedef struct HalView_u5 {
    HalNode_u5 *root;
} HalView_u5;
typedef struct HalNode_u6 {
    struct HalNode_u6 *next;
    struct HalNode_u6 *prev;
} HalNode_u6;
typedef struct {
    HalNode_u6 *root;
    s32 unk_4;
    void *bitmaps;
    void *backBitmaps;
    u8 pad[0x14];
    f32 zNear;
    f32 zFar;
} HalView_u6;
typedef struct {
    u8 pad[0xC];
    HalNode_u6 draw;
} ModelInst;
typedef struct {
    ModelInst *p;
} ModelInstSlot;
typedef struct {
    u32 d[3];
} CsKey_u7;
typedef struct {
    s32 pos[3];
    s32 axis[3];
    s32 angle;
    s32 fov;
} CsCamera_u7;
typedef struct {
    u8 pad0[0x1318];
    CsCamera_u7 cameras[0x94];
    u8 pad2598[0x14];
    CsKey_u7 keys[1];
} CsScript_u7;
typedef struct {
    u8 pad0[0x10];
    Vec3 pos;
} CsCamObj;
typedef struct {
    u32 d[3];
} CsKey_u8;
typedef union {
    s32 track;
    f32 value;
} CsValue;
typedef struct {
    char name[0x1F];
    u8 flags;
    CsValue pos[3];
    CsValue scale;
    CsValue axis[3];
    CsValue angle;
    CsValue pivot[3];
} CsObject_u8;
typedef struct {
    u8 pad0[0x13D8];
    CsObject_u8 objects[0x3C];
    u8 pad25A8[4];
    CsKey_u8 keys[1];
} CsScript_u8;
typedef struct {
    u8 pad0[2];
    u8 craft;
    u8 pad3[0x61];
    f32 scale;
    u8 pad68[0xD4];
} CsSlot_u8;
typedef struct {
    u8 pad0[0x54];
    f32 scale;
    u32 pad58;
} CraftInfo;
typedef struct {
    u8 pad0[0xC];
    u32 flags;
} HalObject_u9;
typedef struct {
    u8 pad0[0x10];
    HalObject_u9 *objects;
} HalNode_u9;
typedef struct {
    u8 pad0[0x10];
    HalNode_u9 *root;
} ModelDef;
typedef struct {
    ModelDef *def;
    void *lodDist;
    u8 pad8[0x10];
    void *child;
    u8 pad1C[0x48];
    u32 singleObjFlags;
} ModelInst_u9;
typedef struct {
    u8 pad0[0x10];
    f32 heightShift;
    f32 fadeHeight;
} Shadow;
typedef struct {
    u8 hidden;
    u8 nameEnd;
    u8 craft;
    u8 flags;
    u8 pad4[0x4C];
    ModelInst_u9 *instance;
    ModelInst_u9 *simpleInstance;
    s32 anim;
    s32 animTrack;
    void *craftFX;
    u8 pad64[8];
    Shadow *shadow;
    u8 pad70[0x94];
    u8 glows[0x38];
} CsSlot_u9;
typedef struct {
    char model[0x1F];
    u8 flags;
    u8 pad20[0x2C];
} CsObject_u9;
typedef struct {
    u8 pad0[0x4A];
    u16 numObjects;
    u8 pad1[0x138C];
    CsObject_u9 objects[1];
} CsScript_u9;
typedef struct {
    u8 package[0x20];
    u8 name[0x10];
    f32 lodDist[3];
    u8 animFile[0x1C];
    u32 flags;
} CsCraftInfo;
typedef struct {
    u16 pad0;
    u16 material;
    f32 width;
    f32 length;
    u8 padC[8];
} CsShadowInfo;
typedef struct CsNode {
    struct CsNode *next;
    struct CsNode *prev;
    struct CsNode *parent;
    struct CsNode *child;
    u8 pad10[0xC];
    u8 local[0x30];
} CsNode;
typedef struct {
    f32 pad0[17];
    f32 sphereScale;
} ModelDef_u10;
typedef struct {
    ModelDef_u10 *def;
    u8 pad4[8];
    CsNode nodes[1];
} ModelInst_u10;
typedef struct {
    u8 pad0[0x1F];
    u8 flags;
    u8 pad20[0x2C];
} CsObject_u10;
typedef struct {
    u8 pad0[0x4A];
    u16 numObjects;
    u8 pad4C[0x138C];
    CsObject_u10 objects[1];
} CsScript_u10;
typedef struct {
    u8 hidden;
    u8 pad1;
    u8 craft;
    u8 flags;
    CsNode node;
    ModelInst_u10 *instance;
    void *simpleInst;
    s32 anim;
    u8 pad5C[4];
    void *craftFX;
    f32 scale;
    f32 animSpeed;
    void *shadow;
    u8 pos[0xC];
    u8 prevPos[0xC];
    u8 world[0x30];
    u8 padB8[0x4C];
    u8 glowsType;
    u8 pad105[0x37];
} CsSlot_u10;
typedef struct {
    CsNode *root;
    u8 pad4[0x28];
    u8 matrix[0x30];
} HalView_u10;
typedef struct {
    u8 pad0[0xC];
    f32 offsetX;
    f32 offsetZ;
} ShadowInfo;
typedef struct {
    u8 r, g, b, a;
} Color4;
typedef struct {
    Color4 rgba;
    s32 word;
} CsFlashColor;
typedef struct {
    u32 kind;
    u32 frame;
    u32 arg[4];
} CsEvent;
typedef struct {
    u8 pad0[0x4A];
    u16 numObjects;
    u16 pad4C;
    u16 numEvents;
    f32 seconds;
    f32 fps;
    CsEvent events[200];
} CsScript_u11;
typedef struct {
    u8 hidden;
    u8 pad1;
    u8 craft;
    u8 flags;
    u8 pad4[0x4C];
    void *instance;
    u8 pad54[0x14];
    f32 animSpeed;
    u32 pad6C;
    Vec3 pos;
    Vec3 prevPos;
    u8 world[0x30];
    u8 padB8[0x84];
} CsSlot_u11;
typedef struct {
    const char *names[4];
} GunNames;
typedef struct {
    u16 key;
    u16 val;
} Pair16;
typedef struct {
    u8 pad0[0x4E];
    u16 numEvents;
    u8 pad1[0x8];
    CsEvent events[1];
} CsScript_u12;
typedef struct {
    f32 m[3][3];
    Vec3 t;
} HalMatrix;
typedef struct ModelNode {
    struct ModelNode *next;
    struct ModelNode *prev;
    struct ModelNode *parent;
    u8 pad[0x10];
    HalMatrix local;
} ModelNode;
typedef struct {
    u8 pad[0xC];
    ModelNode nodes[1];
} ModelInst_u13;
typedef struct {
    u8 pad0[0x50];
    ModelInst_u13 *instance;
    u8 pad1[0x1C];
    Vec3 pos;
    u8 pad2[0xC];
    HalMatrix world;
    u8 pad3[0x84];
} CsSlot_u13;
typedef struct {
    u8 pad[0x1F];
    u8 flags;
    u8 pad2[0x2C];
} CsObject_u13;
typedef struct {
    u8 pad0[0x4A];
    u16 numObjects;
    u8 pad1[0x138C];
    CsObject_u13 objects[1];
} CsScript_u13;
typedef struct {
    u8 pad0[0x10];
    u16 video_unk10;
    u16 video_width;
    u16 video_height;
    u16 video_unk16;
    u8 video_unk18;
    u8 pad19[3];
    s32 sound_freq;
    u8 sound_voices;
    u8 sound_unk21;
    u8 sound_channels;
    u8 pad23[5];
    u32 hal_flags28;
    u32 hal_unk2c;
    u32 hal_mem30;
    u32 hal_mem34;
    u32 hal_mem38;
    u16 hal_unk3c;
    u16 hal_unk3e;
    u16 borderTop;
    u16 borderBottom;
    u32 hal_flags44;
    u8 pad48[8];
} AppDescriptor;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
} MemCfg;
typedef struct {
    u8 pad0[0x10];
    u32 flags10;
    u8 pad14[0xF];
    u8 flag23;
} GameState;
typedef struct {
    void *root;
    void *lights;
    void *bitmaps;
    void *backBitmaps;
    s32 width;
    s32 height;
    u32 centerX;
    u32 centerY;
    f32 fovDeg;
    f32 zNear;
    f32 zFar;
} HalView_u14;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    u8 pad00[0x4A];
    u16 numObjects;
} CsScript_u15;
typedef struct {
    u8 pad00[2];
    u8 craft;
    u8 flags;
    u8 pad04[0x6C];
    Vec3f pos;       /* 0x70 */
    u8 pad7C[0x40];
    u8 sound[0x44];  /* 0xBC */
    u8 volume;       /* 0x100 */
    u8 pad101[0x3B];
} CsSlot_u15;
typedef struct {
    u8 pad0[0x4A];
    u16 numObjects;
} CsScript_u16;
typedef struct {
    u8 hidden;
    u8 pad1[2];
    u8 flags;
    u8 pad4[0x6C];
    Vec3 pos;
    Vec3 prevPos;
    u8 pad88[0x34];
    u8 sound[0x44];
    u8 volume;
    u8 pad101[0x3B];
} CsSlot_u16;
typedef struct {
    u8 pad0[2];
    u8 craft;
    u8 pad1[0x4D];
    void *instance;
    u8 pad2[0xE8];
} CsSlot_u17;
typedef struct {
    u32 kind;
    u32 frame;
    u16 unk8;
    u16 craft;
    u32 angle;
    u32 arg2;
    u32 arg3;
} CsEvent_u17;
typedef struct {
    u8 pad[0x4E];
    u16 numEvents;
    u8 pad2[0x8];
    CsEvent_u17 events[1];
} CsScript_u17;
typedef struct {
    f32 from;
    f32 to;
    f32 start;
    f32 end;
    u16 slot;
    u8 active;
    u8 pad13;
} CsWingRot;
typedef struct {
    u8 pad0[2];
    u8 craft;
    u8 pad3[0x4D];
    void *instance;
    u8 pad54[0xE8];
} CsSlot_u18;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_u20;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4_u20;
typedef struct {
    u8 pad0[0x48];
    f32 radiusSq;
} ModelDef_u20;
typedef struct {
    ModelDef_u20 *def;
} ModelInst_u20;
typedef struct {
    u8 pad0[0x28];
    f32 scale;
} ActorInfo;
typedef struct {
    Vec3_u20 pos;
    u8 padC[0x24];
    ModelInst_u20 *inst;
    ActorInfo *actor;
} BuildingVars;
typedef struct {
    const char *name;
} ObjMeta;
typedef struct {
    u8 pad0[4];
    BuildingVars *data;
    Vec3_u20 *frame;
    ObjMeta *meta;
} GameObj;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    s16 type;
    s16 damage;
    Vec3_u20 *posPtr;
    u32 padC;
    Vec3_u20 pos;
    Vec3_u20 up;
    s32 field28;
    f32 field2C;
    f32 field30;
    const char *field34;
} ObjHitMsg;
typedef struct {
    s16 state;
    s16 sub;
    Vec3_u20 pos;
    Vec3_u20 spread;
    f32 scaleBase;
    f32 scaleSpread;
    f32 life;
    s32 t;
} CsMissile;
typedef struct {
    u8 pad0[8];
    u32 scene;
} CsEvent_u20;
typedef struct {
    u8 pad0[0x70];
    Vec3_u20 pos;
    u8 pad7C[0xC0];
} CsSlot_u20;
typedef struct {
    u8 pad0[0xC];
    CsNode nodes[1];
} ModelInst_u21;
typedef struct {
    u16 state;
    u16 sub;
    Vec3 pos;
    Vec3 spread;
    f32 scaleBase;
    f32 scaleSpread;
    f32 life;
    f32 t;
    ModelInst_u21 *inst;
} CsMissile_u21;
typedef struct {
    Color4 rgba;
    f32 intensity;
} CsFlashColor_u21;
typedef struct {
    CsNode *root;
} HalView_u21;
typedef struct {
    u8 pad0[0x88];
    u8 world[0x30];
    u16 emitters;
    u8 padBA[0x82];
} CsSlot_u23;
typedef struct {
    u8 pad0[0x10];
    f32 vel[3];
    u32 pad1C;
    f32 dir[3];
    f32 side[3];
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    f32 rate;
    u32 pad44;
    f32 rateDecay;
    f32 life;
    u32 pad50;
    f32 drag;
    f32 unk58;
    u8 pad5C[8];
    void *frames;
    void *colors;
    s8 numFrames;
    s8 numColors;
    s16 pad6e;
    s16 sizeStart;
    s16 sizeEnd;
    s16 maxParticles;
    u16 pad76;
    u32 meshFlags;
    u16 flags;
    u16 pad7E;
} ParticleEmitterParams;
typedef struct {
    u8 pad0[0xC];
    f32 accel[3];
    u8 pad18[8];
    u8 isPoint;
    u8 pad21[3];
} SparkForce;
typedef struct {
    u32 model[8];
    u8 pad[0x2C];
} CsObject_u24;
typedef struct {
    u8 pad0[0x4E];
    u16 numEvents;
    u8 pad1[0x8];
    CsEvent events[208];
    CsObject_u24 objects[1];
} CsScript_u24;
typedef struct {
    u8 pad0[0x14];
    u32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
} FontLayer;
typedef struct {
    u8 pad0[0x14];
    u32 flags;
    f32 x;
    f32 y;
    f32 z;
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} FontLayer_u26;
typedef struct {
    u8 pad0[0x54];
    u8 *simpleInst;
    u8 pad58[0x30];
    u8 world[0x30];
    u8 padB8[0x84];
} CsSlot_u26;
typedef struct {
    u8 pad0[8];
    u32 *polys;
    s32 numPolys;
} HalMesh;
typedef struct {
    u8 pad0[0x20];
    HalMesh *prims;
    void *verts;
    void *normals;
} HalObject_u27;
typedef struct {
    u16 kind;
    u16 pad2;
    u16 width;
    u16 height;
    u32 pad8;
    u8 data[1];
} HalImage;
typedef struct {
    u8 pad0[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    u8 pad10[0x14];
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} FontLayer_u28;
typedef struct {
    u16 tileW;
    u16 tileH;
    u16 mipCount;
    u16 pad6;
    u32 numTiles;
    FontLayer_u28 *layer;
    HalImage *image;
    u16 *materialIDs;
    u8 index;
    u8 pad19[3];
    u32 flags;
    u8 pad20[0x18];
} Backdrop;
typedef struct {
    u8 *mip[8];
    void *palette;
    char *name;
    u16 width;
    u16 height;
    u8 mipCount;
    u8 pad2d;
    u16 flags;
    u16 pad30;
    u16 pad32;
} HalTexInfo;
typedef struct {
    u8 pad0[0x14];
    char name[0x10];
} HalMaterial;
typedef struct {
    u8 pad0[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    u8 pad10[0x14];
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} FontLayer_u29;
typedef struct {
    u16 tileW;
    u16 tileH;
    u16 mipCount;
    u16 pad6;
    u32 numTiles;
    FontLayer_u29 *layer;
    void *image;
    u16 *materialIDs;
    u8 index;
    u8 pad19[3];
    u32 flags;
    u8 pad20[0x18];
} Backdrop_u29;
typedef struct {
    u32 w[5];
    char name[0x10];
} HalMaterial_u29;
typedef struct {
    u32 kind;
    u32 frame;
    u32 args[4];
} CsEvent_u34;
typedef struct {
    u8 pad[0x4E];
    u16 numEvents;
    u8 pad2[0x8];
    CsEvent_u34 events[1];
} CsScript_u34;
typedef struct {
    s32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    s16 f10;
    u8 f12;
    u8 pad13;
} WingEntry;
typedef struct {
    u8 pad[0x1C];
    u8 local[0x40];
} ModelNode_u39;
typedef struct {
    u8 pad[0x4C];
    u32 flags;
    Vec3 pivot;
    Vec3 scale;
    f32 rot[4];
    Vec3 offset;
} CsNodeInfo;
typedef struct {
    u8 pad0[0x88];
    u8 world[0x30];
    u16 emitters;
    u8 pad1[0x82];
} CsSlot_u40;
typedef struct {
    u8 pad[0x4A];
    u16 numObjects;
} CsScript_u40;
typedef struct {
    u8 pad_0[0xB8];
    u16 f_0xB8;
    u8 pad_end[0x82];
} CutObj;
typedef struct {
    u16 f0;
    u8 pad[0x2E];
} Ovl2Entry30;
typedef struct {
    u8 pad0[0x28];
    f32 mtx[16];
} ModelInst_u47;
typedef struct {
    u8 pad[0x30];
    u8 *locators;
} ModelDef_u50;
typedef struct {
    ModelDef_u50 *def;
} ModelInst_u50;
typedef struct {
    u8 pad[0x1C];
    f32 refreshPeriod;
    f32 flipTime;
    u8 pad2[0x4];
} HalFrameTiming;
typedef struct { u8 pad0[0x14]; u32 flags; f32 x; f32 y; f32 fog; f32 scaleX; f32 scaleY; } FontLayer_u52;
typedef struct { u8 pad0[0xC]; FontLayer_u52 *layer; } Backdrop_u52;
typedef struct { u8 pad0[0x10]; s32 width; s32 height; } HalView_u52;
typedef struct {
    u8 pad[0x2F];
    u8 alpha;
} Layer;
typedef struct {
    u8 pad[0xC];
    Layer *layer;
} Backdrop_u54;

extern u8 ovl2_D_800a1990;
extern void *ovl2_D_800a1adc;
extern u8 ovl2_D_800a1af4;
extern u8 ovl2_D_800a1afc;
extern u8 ovl2_D_800a1afd;
extern u8 ovl2_D_800a1afe;
extern u8 ovl2_D_800a1aff;
extern u16 ovl2_D_800a1b02;
extern u16 ovl2_D_800a1b04;
extern s32 ovl2_D_800a1b08;
extern f32 ovl2_D_800a1b0c;
extern u8 ovl2_D_800a2918[];
extern u8 D_80121708;
extern u8 D_80121709;
extern u8 D_80121770;
extern f32 D_80121774;
extern s32 D_801288b4;
extern s32 D_8012946c;
extern u16 D_8012a130[];
extern const char *ovl2_D_800a0690[];
extern u16 ovl2_D_800a1b00;
extern u16 ovl2_D_800a18ec[];
extern void *ovl2_D_800a1ae4;
extern void *ovl2_D_800a1ae8;
extern void *ovl2_D_800a1aec;
extern void *ovl2_D_800a1af0;
extern u8 D_80121732;
extern u16 D_80121772;
extern f32 D_80127b7c;
extern f32 D_80127b8c;
extern s32 ovl2_D_800a19c0[];
extern HalObject ovl2_D_800a1a30;
extern Vec3 ovl2_D_800a1920;
extern u16 ovl2_D_800a1994;
extern u16 ovl2_D_800a1996;
extern CsCamObj ovl2_D_800a28f0;
extern CsCamObj *D_801298ec;
extern Vec3 ovl2_D_800a1930;
extern f32 ovl2_D_800a1b10;
extern void *ovl2_D_800a1b20[0x20];
extern u32 D_80121728;
extern u8 ovl2_D_800a19a4[];
extern u32 ovl2_D_800a069c;
extern u16 ovl2_D_800a069e;
extern u16 ovl2_D_800a06c8[];
extern u8 ovl2_D_800a2a10;
extern u32 ovl2_D_800a2e80[];
extern u32 ovl2_D_800a2ec0;
extern u32 ovl2_D_800a2ec4;
extern s32 D_801294f0;
extern MemCfg ovl2_D_800a170c[][20];
extern u16 ovl2_D_800a1992;
extern u16 ovl2_D_800a1998;
extern s32 D_801288cc;
extern u16 D_8012a14c;
extern SparkForce ovl2_D_800a2ad0;
extern u32 *D_801217d4;
extern u16 *D_801217d8;
extern u16 D_8012a440[];
extern u32 D_80129468;
extern u32 D_801294f8;
extern f32 ovl2_D_800a06a0[][3];
extern u8 ovl2_D_800a1b14[4];
extern u16 ovl2_D_800a2b00[0x40];
extern Vec3 ovl2_D_800a2b80[0x40];
extern u8 ovl2_D_800a06c4;
extern s32 D_8002e514;
extern u8 ovl2_D_800a1918;
extern f32 ovl2_D_800a2ec8;

extern void pad_records_pump(void);
extern void ring_cursor_zeroer(void);
extern void dl_frame_seal(void);
extern void present_barrier_and_frame_record_drain(void);
extern void frame_post_seal_gc(void);
extern void dc0_retry_wait(void);
extern void ovl_heap_region_disable(void);
extern void Water_Update(f32);
extern void World_UpdateTexAnims(f32);
extern void L3d_UpdateTriggersAt(void *);
extern void TexAnim_Tick(f32);
extern void Subtitles_Update(f32);
extern void sound_bank_shutdown(void);
extern void speech_set_volume_scale(f32);
extern void speech_update(f32);
extern void save_unlock_flag_set(u8);
extern void audio_options_apply(void);
extern u8 save_unlock_flag_get(u8);
extern void pad_button_states_update(void);
extern u32 Input_GetMenuKeys(u8);
extern void *heap_alloc(u32, u32);
extern s32 sprintf(char *, const void *, ...);
extern s32 strlen(const void *);
extern s32 TileTexCache_Init(u32);
extern void fb_reinit_then_dc0_lock_sequence(void);
extern s32 tex_alt_state_flag_set();
extern u16 actor_create();
extern void particles_init();
extern s32 World_Handler();
extern void World_Init();
extern s32 World_SetViewAspect(f32);
extern s32 TexAnim_Init();
extern s32 hob_model_init();
extern void weapons_init();
extern u8 Speech_Init();
extern s32 shadow_tex_table_init();
extern s32 node_pending_pair_clear(HalObject *);
extern u32 dl_segment_begin();
extern s32 frame_counter_reset();
extern s32 color_rgb_bytes_store();
extern void Model_InitSystem();
extern s32 dl_append_rect_arg_b_set();
extern s32 dl_append_rect_arg_a_set();
extern s32 dl_ushort_table_ptr_set();
extern void Subtitles_Draw();
extern void *LayerPool_BuildDrawList();
extern void hal_MtxInverse(void *, void *);
extern void drive_trig_pair_step(void *, Vec3 *, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void *Glow_Create(ModelInst_u9 *);
extern ModelInst_u9 *hob_inst_create_cloned_mesh(const void *);
extern void Model_SetDrawFlags(ModelInst_u9 *, void *, u32, s32);
extern void Particle_UncacheModel(ModelInst_u9 *);
extern Shadow *shadow_mesh_alloc(f32, f32, u16);
extern s32 Sfx_AttachCraftGlows(void *, ModelInst_u9 *);
extern s32 Devastator_SplitDebris(void *, ModelInst_u9 *);
extern s32 asys_Create(void *, void *);
extern s32 asys_Relocate(void *);
extern s32 asys_EnableTrack(s32, s32);
extern s32 asys_SetLength(s32, f32);
extern u8 frustum_sphere_test(HalView_u10 *, void *, void *, f32, s32 *);
extern f32 float_fmod_wrap(f32, f32);
extern void Glow_Draw(void *, void *, f32);
extern void shadow_mesh_submit(void *, HalView_u10 *, f32 *, void *);
extern void model_flares_submit(void *, ModelInst_u10 *, void *);
extern void Sfx_AnimateGlows(void *, ModelInst_u10 *, f32);
extern void asys_SetTime(s32, f32);
extern void asys_Apply(s32);
extern s16 func_80003b60(void);
extern s32 hob_inst_get_hardpoint(void *, const char *, s32, f32 *, void *, s32);
extern void weapon_fire_projectile(s32, s32, f32 *, Vec3 *, u16, f32, f32);
extern void Shockwave_Spawn(Vec3 *);
extern void ion_spark_spawn(Vec3 *, f32);
extern void *sound_get_song_data(u16);
extern void Speech_Queue(s32, u8, f32, u16);
extern void spark_arc_actor_spawn(Vec3 *, u16, f32, u8);
extern void water_splash_spawn(Vec3 *, f32, f32, f32, f32, f32);
extern void sndSeqVolume(u8, u16, s32, u8);
extern s32 sndSeqPlay(u16, u16, void *, void *);
extern s32 sndFXStart(u16, u8, u8);
extern void sndFXKeyOff(s32);
extern s32 sound_load_song_data(s32, u32);
extern u8 Audio_PushGroup(s32);
extern void func_80013c14(HalMatrix *, HalMatrix *, HalMatrix *);
extern s32 level_load_core_dispatch();
extern s32 drive_mount_load();
extern u32 hal_SetDefaultRenderMode();
extern s32 ovl_heap_region_enable();
extern s32 actor_list_init();
extern s32 actor_pool_init();
extern void TextRes_LoadGame();
extern void Subtitles_Init();
extern void Subtitles_SetPosition();
extern s32 ObjLists_Create();
extern void *LayerPool_Create();
extern void sound_bank_init();
extern u32 sndAddEmitterEx(void *em, Vec3f *pos, Vec3f *dir, f32 maxDis, f32 comp, u32 flags, u16 fxId, u32 groupId, u8 maxVol, u8 minVol);
extern u32 sndAddListener(void *li, Vec3f *pos, Vec3f *dir, Vec3f *heading, Vec3f *up, f32 frontSurDis, f32 backSurDis, f32 soundSpeed, u32 flags, u8 vol);
extern f32 vec3_length(Vec3 *);
extern void sndUpdateListener(void *, Vec3 *, Vec3 *, Vec3 *, Vec3 *, s32);
extern void sndUpdateEmitter(void *, Vec3 *, Vec3 *, u8);
extern f32 math_ease_in_out_quad(f32);
extern f64 fabs(f64);
extern u16 List_Next(void *);
extern GameObj *Obj_Get(u16);
extern void glow_pulse_spawn(Vec3_u20 *, u16, f32, f32, f32, f32, f32, f32, f32, f32);
extern f32 __sinf(f32);
extern void hob_inst_destroy(ModelInst_u21 *);
extern u16 Obj_MakeRef(u16, u16);
extern void particle_emitter_cfg_init(ParticleEmitterParams *, f32 *, s32);
extern u16 particle_emitter_create(ParticleEmitterParams *);
extern void particle_emitter_add_force_field(u16, SparkForce *);
extern f32 __cosf(f32);
extern void hob_inst_tint_vertex_colors(void *, u8 *);
extern void func_80013e38(void *, Vec3 *, Vec3 *);
extern void func_80013ef4(void *, Vec3 *, Vec3 *);
extern void heap_free(void *);
extern HalImage *asset_load_file(const char *);
extern s32 drive_mount_release();
extern s32 string_table_free();
extern void particle_emitter_set_pos(u16, Vec3 *);
extern s32 particle_emitter_destroy();
extern s32 actor_destroy();
extern s32 World_Shutdown();
extern s32 Subtitles_Shutdown();
extern s32 speech_shutdown();
extern s32 sample_frame_time_ratios(HalFrameTiming *);
extern s32 attract_state_word_set_b(s32);
extern void attract_state_word_set_a();
extern void ui_layer_list_remove();
CsScript_u1 *Cutscene_LoadScript(u8 level, u8 type);
void FloatBits(s32 arg0, s32 unused1);
void Cutscene_InitNodeMatrices(HalView_u4 *view, void *m);
void Cutscene_SendDrawMessages(HalView_u5 *view, u8 unused1);
void Cutscene_RenderView(HalView_u6 *v, u8 flag);
void *Cutscene_CreateInstance(u8 *arg0, CsScript_u7 *arg1, u8 arg2, void *arg3, f32 arg4);
void Cutscene_CreateCrafts(CsScript_u9 *script, u8 level, u8 pass);
void Cutscene_UpdateTracks(HalView_u10 *view, CsScript_u10 *script, f32 dt, f32 glowDt);
u8 Cutscene_ProcessEvent(CsScript_u11 *script, u32 id, u8 a, f32 b, u8 c);
void Cutscene_ResetState(CsScript_u12 *script);
void Cutscene_UpdateTimers(CsScript_u13 *script);
void Cutscene_InitDisplay(HalView_u14 *view, u8 level, u8 type);
void Cutscene_UpdateListener(CsScript_u15 *script, f32 *view);
void Cutscene_UpdateSound3D(CsScript_u16 *script, HalMatrix *view, f32 dt);
void Cutscene_UpdateWingRot(f32 dt);
void Cutscene_BuildScene(CsEvent_u20 *ev);
void Cutscene_UpdateMissiles(HalView_u21 *view, f32 dt);
void Cutscene_InitFire(void);
void Cutscene_UpdateObject(u8 id, u8 kind, Vec3 *pos, Vec3 *out);
void Cutscene_LoadCraftModel(CsScript_u24 *script, u8 craft);
f32 Cutscene_SetFovA(u32 a);
void Cutscene_SetFovB(u32 a, f32 unused1);
void Cutscene_ProjectPoint(HalObject_u27 *a, void *m, f32 *p, f32 scale);
Backdrop *Cutscene_CreateBackdrop(const char *name, u16 w, u16 h, u8 mode);
u8 Cutscene_IsPlayable(u8 arg0, u8 arg1);
void Cutscene_UpdateExtraObjects(CsScript_u34 *script);
void Cutscene_NoOp2(void *unused0);
void Cutscene_ReleaseResources(void);
void Cutscene_ClearSlots(void);
void Cutscene_AllocSlot(u16 arg0, f32 arg1, f32 arg2, f32 arg3);
void hob_node_build_xform_mtx(ModelNode_u39 *nodeA, ModelNode_u39 *nodeB, CsNodeInfo *infoA, CsNodeInfo *infoB, f32 angle);
void Cutscene_ComputeBounds(CsScript_u40 *script, f32 unused1);
void Cutscene_SendListMessage(u8 arg0);
void Cutscene_ClearMissiles(void);
void Cutscene_FindFreeMissile(s32 arg0);
s32 Cutscene_FindGroup(u32 arg0);
void Cutscene_FreeList(s32 arg0);
void Cutscene_CreateObject(u8 arg0, u8 arg1);
void Cutscene_UpdateYWing(f32 *pos, void *rotMtx);
void Cutscene_ShutdownWorld(void);
u8 Cutscene_BytesDiffer(u8 *arg0, u8 *arg1, u32 arg2);
u8 Cutscene_FindNode(ModelInst_u50 *model, const u8 *name, s32 flag);
f32 Cutscene_GetFrameTime(void);
void Cutscene_FadeBegin(s32 arg0, HalView_u52 *arg1, f32 arg2);
u8 Cutscene_FadeIsActive(void);
u8 Cutscene_FadeUpdate(s32 arg0, s32 arg1, f32 arg2);
void Cutscene_FadeEnd(s32 arg0, void *unused1);
s32 Cutscene_GetBackdropLayer(void *arg0);
f32 Cutscene_GetFadeProgress(void);

void FettMain_FruteLoop(u16 level, u8 type, u8 flag) {
    extern void actor_send_msg(u16, s32, f32 *);
    extern void sndVolume(s32, s32, s32);
    extern void *ovl2_D_800a19a0[4];
    extern CsScript *ovl2_D_800a28e4;
    extern void *ovl2_D_800a29e8;
    extern GameInfo D_80121710;
    extern u32 D_80121740;

    HalView view;
    f32 msgDt;
    u8 wasEnhanced;
    u8 savedMaster;
    u8 savedMusic;
    u8 savedSpeech;
    s8 cam;
    s32 k;
    f32 speed;
    f32 t;

    if (!Cutscene_IsPlayable((u8)level, type)) {
        return;
    }
    wasEnhanced = D_80121710.flags & 1;
    savedMaster = D_80121710.volume[0];
    savedMusic = D_80121710.volume[1];
    savedSpeech = D_80121710.volume[2];
    if (type == 2 || (D_80121710.flags & 0x20)) {
        D_80121710.volume[0] = 0x7F;
        D_80121710.volume[1] = 0x7F;
        D_80121710.volume[2] = 0x7F;
        if (D_80121710.expansionPak != 0) {
            D_80121710.flags |= 1;
        }
        audio_options_apply();
    }
    D_80121710.level = (u8)(D_80121740 = level);
    D_801288b4 = 0;
    ovl2_D_800a1b02 = 0;
    ovl2_D_800a1b0c = 0.0f;
    ovl2_D_800a1aff = 0;
    D_8012946c = 0;
    ovl2_D_800a1990 = 3;
    D_80121709 = 1;
    D_80121770 = (type == 1);
    D_80121708 = (type == 2 && level == 3);
    ovl2_D_800a1afc = 0;
    ovl2_D_800a1b04 = 0;
    ovl2_D_800a1af4 = 0;
    ovl2_D_800a1afd = 0;
    D_80121774 = 0.0f;
    Cutscene_InitDisplay(&view, (u8)level, type);
    FloatBits(level, type);
    Cutscene_CreateObject((u8)level, type);
    ovl2_D_800a28e4 = Cutscene_LoadScript((u8)level, type);
    Cutscene_ClearSlots();
    Cutscene_ClearMissiles();
    speed = 1.0f;
    t = 0.0f;
    ovl2_D_800a1b08 = 0;
    for (cam = 0; cam < 6; cam++) {
        if (ovl2_D_800a28e4->cameras[cam].pos[0] != 0) {
            break;
        }
    }
    view.root = NULL;
    for (k = 0; k < 4; k++) {
        ovl2_D_800a19a0[k] = NULL;
    }
    ovl2_D_800a29e8 = Cutscene_CreateInstance(&view, ovl2_D_800a28e4, (u8)cam, ovl2_D_800a2918, 0.0f);
    Cutscene_UpdateListener(ovl2_D_800a28e4, ovl2_D_800a2918);

    for (;;) {
        f32 dt = Cutscene_GetFrameTime();
        f32 fade;
        u8 skip;

        pad_records_pump();
        pad_button_states_update();
        ovl2_D_800a1b0c += dt;
        D_80121774 += dt;
        if (Cutscene_FadeUpdate(ovl2_D_800a1adc, &view, dt)) {
            break;
        }
        fade = Cutscene_GetFadeProgress();
        if (fade != 1.0f) {
            speech_set_volume_scale(fade);
        }
        t += (dt * speed) / ovl2_D_800a28e4->seconds;
        t = (t < 0.99995f) ? t : 0.99995f;
        ovl2_D_800a1b08 = (s32)(t * ovl2_D_800a28e4->fps * ovl2_D_800a28e4->seconds);

        if (type != 2) {
            if (D_80121710.flags & 0x20) {
                skip = 1;
            } else {
                skip = save_unlock_flag_get((u8)(level + (type == 0 ? 6 : 0x16)));
            }
        } else if (level == 0x13) {
            skip = (ovl2_D_800a1b08 < 0x5F) ? 0 : save_unlock_flag_get(0);
        } else {
            skip = 0;
        }
        if (D_80121708 != 0) {
            switch (ovl2_D_800a1afe) {
            case 0:
                if (ovl2_D_800a1b08 >= 0x222) {
                    ovl2_D_800a1afc = 1;
                }
                break;
            case 1:
                if (ovl2_D_800a1b08 >= 0x222) {
                    ovl2_D_800a1afc = 1;
                }
                break;
            case 2:
                if (ovl2_D_800a1b08 >= 0x47F) {
                    ovl2_D_800a1afc = 1;
                }
                break;
            }
        }
        if (D_80121710.flags & 0x400) {
            skip = 1;
        }
        if (D_80121710.flags & 0x20) {
            skip = 1;
        }
        {
            u8 pressed = 0;
            if (skip) {
                pressed = (Input_GetMenuKeys(flag) & 0x9000) != 0;
            }
            skip = pressed;
            if (((D_80121710.flags & 0x400) || (D_80121710.flags & 0x20)) && skip) {
                D_80121710.flags |= 0x800;
            }
            skip = (skip || ovl2_D_800a1afc != 0);
        }
        if ((u32)ovl2_D_800a1b08 >= ovl2_D_800a28e4->numFrames - 0xA || skip) {
            if (!Cutscene_FadeIsActive()) {
                Cutscene_FadeBegin(ovl2_D_800a1adc, &view, D_80121708 ? 6.0f : 16.0f);
                sndVolume(0, D_80121708 ? 0x546 : 0x12C, 0xFD);
                sndVolume(0, 0x12C, 0xFE);
            }
        }
        dc0_retry_wait();
        cam = Cutscene_ProcessEvent(ovl2_D_800a28e4, ovl2_D_800a1b08, (u8)cam, t, 0);
        ovl2_D_800a29e8 = Cutscene_CreateInstance(&view, ovl2_D_800a28e4, (u8)cam, ovl2_D_800a2918, t);
        Cutscene_InitNodeMatrices(&view, ovl2_D_800a2918);
        Cutscene_UpdateTracks(&view, ovl2_D_800a28e4, t, dt);
        Cutscene_UpdateWingRot(t);
        Cutscene_UpdateMissiles(&view, dt);
        Cutscene_ComputeBounds(ovl2_D_800a28e4, dt);
        msgDt = dt;
        actor_send_msg(D_8012a130[6], 3, &msgDt);
        actor_send_msg(D_8012a130[8], 3, &msgDt);
        actor_send_msg(D_8012a130[10], 3, &msgDt);
        actor_send_msg(D_8012a130[3], 3, &msgDt);
        actor_send_msg(D_8012a130[4], 3, &msgDt);
        actor_send_msg(D_8012a130[7], 3, &msgDt);
        actor_send_msg(D_8012a130[27], 3, &msgDt);
        Water_Update(dt);
        TexAnim_Tick(dt);
        World_UpdateTexAnims(dt);
        if (type == 2) {
            if (level != 3) {
                if (level == 0x13) {
                    speed = Cutscene_SetFovA(ovl2_D_800a1b08);
                }
            } else {
                Cutscene_SetFovB(ovl2_D_800a1b08, dt);
            }
        }
        L3d_UpdateTriggersAt(ovl2_D_800a29e8);
        Cutscene_SendDrawMessages(&view, (u8)level);
        speech_update(dt);
        Subtitles_Update(dt);
        Cutscene_UpdateSound3D(ovl2_D_800a28e4, ovl2_D_800a2918, dt);
        ring_cursor_zeroer();
        Cutscene_RenderView(&view, (u8)level);
        dl_frame_seal();
        frame_post_seal_gc();
    }

    present_barrier_and_frame_record_drain();
    Cutscene_FadeEnd(ovl2_D_800a1adc, &view);
    sound_bank_shutdown();
    Cutscene_NoOp2(ovl2_D_800a28e4);
    Cutscene_ShutdownWorld();
    Cutscene_ReleaseResources();
    if (type == 2 || (D_80121710.flags & 0x20)) {
        D_80121710.volume[0] = savedMaster;
        D_80121710.volume[1] = savedMusic;
        D_80121710.volume[2] = savedSpeech;
        audio_options_apply();
        D_80121710.flags &= ~1;
        if (wasEnhanced != 0) {
            D_80121710.flags |= 1;
        }
    }
    D_80121709 = 0;
    D_80121770 = 0;
    D_80121708 = 0;
    if (type == 2 && level == 0x13) {
        save_unlock_flag_set(0);
    }
    if (!(D_80121710.flags & 0x20) && type != 2) {
        save_unlock_flag_set((u8)(level + (type == 0 ? 6 : 0x16)));
    }
    ovl_heap_region_disable();
}

static const char s_ovl2_611c[] = "cuts/id%d_%s";
static const char s_ovl2_612c[] = "pl_crafts/vwing";
static const char s_ovl2_613c[] = "pl_crafts/t16";

CsScript_u1 *Cutscene_LoadScript(u8 level, u8 type) {
    extern s32 string_compare_strlen_bound(const void *, const void *);
    extern s32 mem_fill_byte_fast(void *, s32, u32);
    extern void hal_MtxIdentity(void *);
    extern CsScript_u1 *Data_LoadResourceEx(const char *, u32);
    extern CsSlot *ovl2_D_800a28e0;
    extern u32 ovl2_D_800a29f0[4];
    extern u32 ovl2_D_800a2a00[4];
    extern GameInfo_u1 D_80121710;

    char name[0x20];
    CsScript_u1 *script;
    u32 i;

    sprintf(name, (char *)s_ovl2_611c, level, ovl2_D_800a0690[type]);
    script = Data_LoadResourceEx(name, 0x10);
    Cutscene_LoadCraftModel(script, D_80121710.craft);
    ovl2_D_800a1b00 = 0;
    if (level == 0x13 && (D_80121710.progressFlags & 2)) {
        __builtin_memcpy(script->objects[32].model.w, (char *)s_ovl2_612c, 16);
        __builtin_memcpy(script->objects[35].model.w, (char *)s_ovl2_612c, 16);
    }
    ovl2_D_800a28e0 = heap_alloc(script->numObjects * sizeof(CsSlot), 0x10);
    mem_fill_byte_fast(ovl2_D_800a28e0, 0, script->numObjects * sizeof(CsSlot));
    for (i = 0; i < script->numObjects; i++) {
        s32 k;

        ovl2_D_800a28e0[i].hidden = 0;
        ovl2_D_800a28e0[i].animSpeed = 5.0f;
        ovl2_D_800a28e0[i].emitters = 0xFFFF;
        hal_MtxIdentity(ovl2_D_800a28e0[i].world);
        k = strlen(script->objects[i].model.s) - 1;
        ovl2_D_800a28e0[i].nameEnd = k;
        if (string_compare_strlen_bound(script->objects[i].model.s, (char *)s_ovl2_613c) != 0 &&
            (u32)(script->objects[i].model.s[k] - '0') < 10) {
            do {
                k--;
            } while ((u32)(script->objects[i].model.s[k] - '0') < 10 ||
                     script->objects[i].model.s[k] == '_');
            ovl2_D_800a28e0[i].nameEnd = k;
        }
    }
    Cutscene_UpdateExtraObjects(script);
    Cutscene_CreateCrafts(script, level, 0);
    fb_reinit_then_dc0_lock_sequence();
    Cutscene_CreateCrafts(script, level, 1);
    if (level != 0xA) {
        TileTexCache_Init(0x5DC0);
    }
    Cutscene_ResetState(script);
    for (i = 0; i < 4; i++) {
        ovl2_D_800a29f0[i] = 0xFFFFFFFF;
        ovl2_D_800a2a00[i] = 0xFFFFFFFF;
    }
    return script;
}

static inline u16 Cutscene_FindKeyframe(const CsKey *a, f32 *out, f32 t) {
    u16 i = 0;
    while (a[i].time <= t) {
        i++;
    }
    if (i != 0) {
        i--;
    }
    *out = (t - a[i].time) * a[i].slope + a[i].val;
    return i;
}

void Cutscene_PlaceObject(const CsKey *a, f32 *out, f32 t, f32 c, u8 d) {
    extern CsScript_u2 *ovl2_D_800a28e4;

    u16 idxs[4];
    f32 v[4];
    f32 u[4];
    f32 w[4];
    f32 k[4];
    s32 idx;
    u16 j;
    f32 dt;

    idx = (s32)(t * ((f32)ovl2_D_800a28e4->numFrames / c));
    k[0] = (f32)(idx - 1) / ((f32)ovl2_D_800a28e4->numFrames / c);
    k[1] = (f32)idx / ((f32)ovl2_D_800a28e4->numFrames / c);
    k[2] = (f32)(idx + 1) / ((f32)ovl2_D_800a28e4->numFrames / c);
    k[3] = (f32)(idx + 2) / ((f32)ovl2_D_800a28e4->numFrames / c);
    if (k[0] < 0.0f || k[2] > 1.0f || k[3] > 1.0f || (ovl2_D_800a1b02 != 0 && d == 0)) {
        Cutscene_FindKeyframe(a, out, t);
        return;
    }
    for (j = 0; j < 4; j++) {
        idxs[j] = Cutscene_FindKeyframe(a, &v[j], k[j]);
    }
    dt = k[2] - k[1];
    if (dt < 5.0e-5f) {
        dt = 5.0e-5f;
    }
    u[1] = (t - k[1]) / dt;
    u[2] = u[1] * u[1];
    u[3] = u[2] * u[1];
    w[0] = (u[3] * -0.5f) + u[2] + (u[1] * -0.5f);
    w[1] = (u[3] * 1.5f) + (u[2] * -2.5f) + 1.0f;
    w[2] = (u[3] * -1.5f) + (u[2] + u[2]) + (u[1] * 0.5f);
    w[3] = (u[3] * 0.5f) + (u[2] * -0.5f);
    *out = (w[0] * v[0]) + (w[1] * v[1]) + (w[2] * v[2]) + (w[3] * v[3]);
}

static const char s_ovl2_6198[] = "big_cor";
static const char s_ovl2_61a0[] = "imp_stuff/atst";
static const char s_ovl2_61b0[] = "imp_stuff/atat";
static const char s_ovl2_61c0[] = "imp_stuff/wrld_dvfx";
static const char s_ovl2_61d4[] = "nin";
static const char s_ovl2_61d8[] = "f5";
static const char s_ovl2_61dc[] = "factor";

void FloatBits(s32 arg0, s32 unused1) {
    extern s32 World_SetDetail(f32, f32);
    extern s32 hob_model_load();
    extern void ui_layer_list_insert_sorted();
    extern s32 ovl2_D_800a1ae0;
    extern u8 D_801279e8[];

    hob_model_init();
    D_80127b8c = 0.9f;
    D_80127b7c = 5.0f;
    tex_alt_state_flag_set(1);
    World_Init(ovl2_D_800a18ec[arg0]);
    World_SetDetail(16.0f, 24.0f);
    World_SetViewAspect(1.4117647f);
    D_80121772 = actor_create(&World_Handler, 0, 4, 0x64);
    switch (arg0) {
    case 2:
        D_80127b8c = 0.3f;
        break;
    case 3:
        if (D_80121708 != 0) {
            D_801279e8[0] = 0;
            D_801279e8[1] = 0;
            D_801279e8[2] = 0;
            ovl2_D_800a1af0 = Cutscene_CreateBackdrop((char *)s_ovl2_6198, 0x40, 0x20, 0);
            ui_layer_list_insert_sorted(ovl2_D_800a1ae0, Cutscene_GetBackdropLayer(ovl2_D_800a1af0), 0x14);
            Cutscene_InitFire();
        }
        break;
    case 6:
        hob_model_load((char *)s_ovl2_61a0, 0, 1, 0);
        hob_model_load((char *)s_ovl2_61b0, 0, 1, 0);
        break;
    case 15:
        hob_model_load((char *)s_ovl2_61c0, 0, 0, 0);
        break;
    case 19:
        World_SetViewAspect(1.0f);
        D_801279e8[0] = 0xFF;
        D_801279e8[1] = 0xFF;
        D_801279e8[2] = 0xFF;
        ovl2_D_800a1ae4 = Cutscene_CreateBackdrop((char *)s_ovl2_61d4, 0x40, 0x40, 0);
        ovl2_D_800a1ae8 = Cutscene_CreateBackdrop((char *)s_ovl2_61d8, 0x40, 0x20, 0);
        ovl2_D_800a1aec = Cutscene_CreateBackdrop((char *)s_ovl2_61dc, 0x80, 0x20, 1);
        ui_layer_list_insert_sorted(ovl2_D_800a1ae0, Cutscene_GetBackdropLayer(ovl2_D_800a1ae4), 0x14);
        ui_layer_list_insert_sorted(ovl2_D_800a1ae0, Cutscene_GetBackdropLayer(ovl2_D_800a1ae8), 0x16);
        ui_layer_list_insert_sorted(ovl2_D_800a1ae0, Cutscene_GetBackdropLayer(ovl2_D_800a1aec), 0x14);
        D_80127b8c = 0.975f;
        D_80127b7c = 5.0f;
        break;
    }
    weapons_init();
    TexAnim_Init(0x10);
    shadow_tex_table_init();
    particles_init();
    Speech_Init(0, D_80121732);
}

void Cutscene_InitNodeMatrices(HalView_u4 *view, void *m) {
    extern s32 cast_walk_rec_init_triple(void *, f32, f32, f32);
    extern void matrix_scatter_copy_orthonormalize(void *, void *);
    extern void *ovl2_D_800a19a0[4];
    extern ClearRectList ovl2_D_800a19b0;
    extern DrawMsgArgs ovl2_D_800a19e0;
    extern HalNode ovl2_D_800a1a90;

    u8 i;
    HalNode *node;
    HalObject *obj;

    view->root = NULL;
    for (i = 0; i < 4; i++) {
        ovl2_D_800a19a0[i] = NULL;
    }
    ovl2_D_800a19e0.view = view;
    ovl2_D_800a19e0.drawList[0] = &ovl2_D_800a19a0[0];
    ovl2_D_800a19e0.drawList[1] = &ovl2_D_800a19a0[1];
    ovl2_D_800a19e0.drawList[2] = &ovl2_D_800a19a0[2];
    ovl2_D_800a19e0.drawList[3] = &ovl2_D_800a19a0[3];
    ovl2_D_800a19e0.clear = &ovl2_D_800a19b0;
    ovl2_D_800a19e0.overlay = &ovl2_D_800a1a30;
    ovl2_D_800a19b0.count = 0;
    ovl2_D_800a19b0.rects = ovl2_D_800a19c0;
    matrix_scatter_copy_orthonormalize(&ovl2_D_800a19e0.camPos, m);
    node = &ovl2_D_800a1a90;
    node->children = NULL;
    node->parent = NULL;
    node->prev = NULL;
    node->next = NULL;
    node->unk_14 = 0;
    node->objects = &ovl2_D_800a1a30;
    cast_walk_rec_init_triple(node->local, ovl2_D_800a19e0.camPos.x, ovl2_D_800a19e0.camPos.y, ovl2_D_800a19e0.camPos.z);
    obj = &ovl2_D_800a1a30;
    obj->source = NULL;
    obj->prev = NULL;
    obj->next = NULL;
    obj->flags = 0x49000000;
    obj->lights = NULL;
    obj->numNormals = 0;
    obj->numVerts = 0;
    obj->prims = NULL;
    node_pending_pair_clear(obj);
}

void Cutscene_SendDrawMessages(HalView_u5 *view, u8 unused1) {
    extern s32 actor_send_msg();
    extern s32 ovl2_D_800a19e0;
    extern HalNode_u5 ovl2_D_800a1a90;

    actor_send_msg(D_8012a130[3], 4, &ovl2_D_800a19e0);
    actor_send_msg(D_8012a130[4], 4, &ovl2_D_800a19e0);
    actor_send_msg(D_8012a130[6], 4, &ovl2_D_800a19e0);
    actor_send_msg(D_8012a130[8], 4, &ovl2_D_800a19e0);
    actor_send_msg(D_8012a130[10], 4, &ovl2_D_800a19e0);
    actor_send_msg(D_8012a130[7], 4, &ovl2_D_800a19e0);
    actor_send_msg(D_80121772, 4, &ovl2_D_800a19e0);
    do {
        ovl2_D_800a1a90.next = view->root;
        if (ovl2_D_800a1a90.next != NULL) {
            ovl2_D_800a1a90.next->prev = &ovl2_D_800a1a90;
        }
        ovl2_D_800a1a90.prev = NULL;
        view->root = &ovl2_D_800a1a90;
    } while (0);
}

void Cutscene_RenderView(HalView_u6 *v, u8 flag) {
    extern HalNode_u6 *ovl2_D_800a19a0[4];
    extern s32 ovl2_D_800a19b0;
    extern void *ovl2_D_800a1ae0;
    extern ModelInstSlot ovl2_D_800a1af8;
    extern u8 D_801279e8[];

    HalNode_u6 *savedList;

    if (ovl2_D_800a1990 > 0) {
        color_rgb_bytes_store(0, 0, 0);
        dl_ushort_table_ptr_set(NULL);
        Model_InitSystem(1);
        v->root = NULL;
        v->bitmaps = NULL;
        v->backBitmaps = NULL;
        Subtitles_Draw(v);
        dl_segment_begin(v);
        ovl2_D_800a1990--;
        return;
    }
    if (flag != 0x13) {
        if (flag == 10) {
            Model_InitSystem(0);
        } else if (ovl2_D_800a19b0 == 0) {
            Model_InitSystem(0);
        } else {
            dl_ushort_table_ptr_set(&ovl2_D_800a19b0);
            Model_InitSystem(1);
        }
    } else {
        Model_InitSystem(1);
    }
    savedList = v->root;
    v->root = ovl2_D_800a19a0[0];
    v->bitmaps = NULL;
    v->backBitmaps = LayerPool_BuildDrawList(ovl2_D_800a1ae0);
    color_rgb_bytes_store(D_801279e8[0], D_801279e8[1], D_801279e8[2]);
    dl_segment_begin(v);
    frame_counter_reset();
    Model_InitSystem(0);
    v->backBitmaps = NULL;
    v->root = ovl2_D_800a19a0[1];
    if (ovl2_D_800a1afd != 0) {
        v->root = v->root->next;
    }
    dl_segment_begin(v);
    frame_counter_reset();
    v->root = savedList;
    v->bitmaps = LayerPool_BuildDrawList(ovl2_D_800a1adc);
    Subtitles_Draw(v);
    dl_segment_begin(v);
    if (ovl2_D_800a1af8.p != NULL && ovl2_D_800a1af4 != 0) {
        f32 saveA;
        f32 saveB;
        ModelInst *ywing;

        frame_counter_reset();
        dl_segment_begin(v);
        saveA = v->zNear;
        saveB = v->zFar;
        v->zNear = 0.1171875f;
        v->zFar = 27.34375f;
        Model_InitSystem(1);
        dl_append_rect_arg_a_set(0);
        dl_append_rect_arg_b_set(1);
        dl_ushort_table_ptr_set(NULL);
        v->root = NULL;
        ywing = ovl2_D_800a1af8.p;
        do {
            ywing->draw.next = v->root;
            if (ywing->draw.next != NULL) {
                ywing->draw.next->prev = &ywing->draw;
            }
            ywing->draw.prev = NULL;
            v->root = &ywing->draw;
        } while (0);
        dl_segment_begin(v);
        dl_append_rect_arg_a_set(1);
        Model_InitSystem(0);
        v->zNear = saveA;
        v->zFar = saveB;
    }
}

void *Cutscene_CreateInstance(u8 *arg0, CsScript_u7 *arg1, u8 arg2, void *arg3, f32 arg4) {
    extern void vec3_add_inplace(void *, f32, f32, f32);
    extern void hal_MtxSetScale(void *, f32, f32, f32);
    extern void quat_to_matrix_convert_b(void *, void *);

    Vec3 target;
    f32 rotMtx[4];
    f32 bank;
    f32 aspect;
    CsCamera_u7 *cam;

    Cutscene_PlaceObject(&arg1->keys[arg1->cameras[arg2].fov], (f32 *)(arg0 + 0x20), arg4, 8.0f, 1);
    Cutscene_PlaceObject(&arg1->keys[arg1->cameras[arg2].pos[0]], &ovl2_D_800a1920.x, arg4, 8.0f, 0);
    Cutscene_PlaceObject(&arg1->keys[arg1->cameras[arg2].pos[1]], &ovl2_D_800a1920.y, arg4, 8.0f, 0);
    Cutscene_PlaceObject(&arg1->keys[arg1->cameras[arg2].pos[2]], &ovl2_D_800a1920.z, arg4, 8.0f, 0);
    Cutscene_PlaceObject(&arg1->keys[arg1->cameras[arg2].angle], &bank, arg4, 2.5f, 1);
    Cutscene_PlaceObject(&arg1->keys[arg1->cameras[arg2].axis[0]], &target.x, arg4, 2.5f, 1);
    Cutscene_PlaceObject(&arg1->keys[arg1->cameras[arg2].axis[1]], &target.y, arg4, 2.5f, 1);
    Cutscene_PlaceObject(&arg1->keys[arg1->cameras[arg2].axis[2]], &target.z, arg4, 2.5f, 1);
    aspect = (f32)ovl2_D_800a1994 / (f32)ovl2_D_800a1996;
    ovl2_D_800a1920.x *= 0.25f;
    ovl2_D_800a1920.y *= 0.25f;
    ovl2_D_800a1920.z *= 0.25f;
    hal_MtxSetScale(arg3, aspect, aspect, 1.0f);
    drive_trig_pair_step(rotMtx, &target, bank);
    quat_to_matrix_convert_b(arg3, rotMtx);
    vec3_add_inplace(arg3, ovl2_D_800a1920.x, ovl2_D_800a1920.y, ovl2_D_800a1920.z);
    D_801298ec = &ovl2_D_800a28f0;
    ovl2_D_800a28f0.pos = ovl2_D_800a1920;
    hal_MtxInverse(arg0 + 0x2C, arg3);
    Cutscene_UpdateYWing(&ovl2_D_800a1920, rotMtx);
    return &ovl2_D_800a1920;
}

static const char s_ovl2_6264[] = "l_";

Vec3 *Cutscene_AttachObject(CsScript_u8 *script, u8 id, void *m, f32 t) {
    extern void vec3_add_inplace(void *, f32, f32, f32);
    extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
    extern void quat_to_matrix_convert_b(void *, void *);
    extern CraftInfo ovl2_D_800a090c[];
    extern CsSlot_u8 *ovl2_D_800a28e0;

    f32 axis[3];
    f32 pivot[3];
    f32 q[4];
    f32 scale;
    f32 angle;
    CsObject_u8 *rec = &script->objects[id];

    if (rec->flags & 0x40) {
        Cutscene_PlaceObject(&script->keys[rec->pos[0].track], &ovl2_D_800a1930.x, t, 6.0f, 0);
        Cutscene_PlaceObject(&script->keys[rec->pos[1].track], &ovl2_D_800a1930.y, t, 6.0f, 0);
        Cutscene_PlaceObject(&script->keys[rec->pos[2].track], &ovl2_D_800a1930.z, t, 6.0f, 0);
        Cutscene_PlaceObject(&script->keys[rec->scale.track], &scale, t, 6.0f, 0);
        Cutscene_PlaceObject(&script->keys[rec->pivot[0].track], &pivot[0], t, 3.5f, 0);
        Cutscene_PlaceObject(&script->keys[rec->pivot[1].track], &pivot[1], t, 3.5f, 0);
        Cutscene_PlaceObject(&script->keys[rec->pivot[2].track], &pivot[2], t, 3.5f, 0);
        Cutscene_PlaceObject(&script->keys[rec->axis[0].track], &axis[0], t, 3.5f, 1);
        Cutscene_PlaceObject(&script->keys[rec->axis[1].track], &axis[1], t, 3.5f, 1);
        Cutscene_PlaceObject(&script->keys[rec->axis[2].track], &axis[2], t, 3.5f, 1);
        Cutscene_PlaceObject(&script->keys[rec->angle.track], &angle, t, 3.5f, 1);
    } else {
        float _htf0;
        ovl2_D_800a1930.x = rec->pos[0].value;
        _htf0 = rec->pos[1].value;
        ovl2_D_800a1930.y = _htf0;
        ovl2_D_800a1930.z = rec->pos[2].value;
        do { scale = rec->scale.value; } while (0);
        pivot[0] = rec->pivot[0].value;
        do { pivot[1] = rec->pivot[1].value; pivot[2] = rec->pivot[2].value; } while (0);
        axis[0] = rec->axis[0].value;
        axis[1] = rec->axis[1].value;
        axis[2] = rec->axis[2].value;
        angle = rec->angle.value;
    }
    ovl2_D_800a1930.x *= 0.25f;
    ovl2_D_800a1930.y *= 0.25f;
    ovl2_D_800a1930.z *= 0.25f;
    pivot[0] *= 0.25f;
    pivot[1] *= 0.25f;
    pivot[2] *= 0.25f;
    if (rec->flags & 0x80) {
        if (!Cutscene_BytesDiffer(rec->name, (char *)s_ovl2_6264, 2)) {
            scale = ovl2_D_800a090c[ovl2_D_800a28e0[id].craft].scale;
        } else {
            f32 craftScale = ovl2_D_800a090c[ovl2_D_800a28e0[id].craft].scale;
            scale *= 0.22222222f;
            if (craftScale != 0.0f) {
                scale *= craftScale;
            }
        }
    } else {
        scale = 1.0f;
    }
    ovl2_D_800a28e0[id].scale = scale;
    cast_walk_rec_init_triple(m, -pivot[0], -pivot[1], -pivot[2]);
    if (ovl2_D_800a28e0[id].craft == 0x1A) {
        rot_matrix_angle_neg_call(m, 180.0f);
    } else if (ovl2_D_800a28e0[id].craft == 0x1B) {
        rot_matrix_angle_neg_call(m, 180.0f);
    }
    drive_trig_pair_step(q, (Vec3 *)axis, angle);
    quat_to_matrix_convert_b(m, q);
    matrix_scale_mul(m, scale, scale, scale);
    if (ovl2_D_800a28e0[id].craft == 0x1B) {
        matrix_scale_mul(m, ovl2_D_800a1b10, ovl2_D_800a1b10, ovl2_D_800a1b10);
    }
    vec3_add_inplace(m, pivot[0] + ovl2_D_800a1930.x, pivot[1] + ovl2_D_800a1930.y, pivot[2] + ovl2_D_800a1930.z);
    return &ovl2_D_800a1930;
}

static __inline__ u8 bytes_differ(const u8 *a, const u8 *b, u32 len) {
    u16 i;

    for (i = 0; i < len; i++) {
        if (a[i] != b[i]) {
            return 1;
        }
    }
    return 0;
}

static const char s_ovl2_627c[] = "***";
static const char s_ovl2_6280[] = "pl_crafts/rmobil";

void Cutscene_CreateCrafts(CsScript_u9 *script, u8 level, u8 pass) {
    extern s32 name_table_entry_walk(void *, const void *);
    extern s32 string_compare_strlen_bound(const void *, const void *);
    extern void hob_model_load(const void *, void *, s32, u32);
    extern ModelInst_u9 *hob_inst_create(const void *);
    extern void *Data_LoadResourceEx(const void *, u32);
    extern CsCraftInfo ovl2_D_800a090c[];
    extern CsShadowInfo ovl2_D_800a148c[];
    extern CsSlot_u9 *ovl2_D_800a28e0;
    extern u32 D_80121720;

    u8 path[0x40];
    u8 name[0x40];
    u8 loaded[60][0x20];
    u8 nloaded = 0;
    s16 i;

    for (i = 0; i < 0x20; i++) {
        ovl2_D_800a1b20[i] = NULL;
    }
    for (i = 0; i < script->numObjects; i++) {
        s16 k;
        s16 j;
        u8 lod_index;

        if (!(script->objects[i].flags & 0x80)) {
            continue;
        }
        name_table_entry_walk(path, script->objects[i].model);
        path[ovl2_D_800a28e0[i].nameEnd + 1] = 0;
        k = strlen(path) - 1;
        for (; k >= 0; k--) {
            if (path[k] == '/') {
                k++;
                break;
            }
        }
        if (k < 0) {
            k = 0;
        }
        if (!bytes_differ((const u8 *)&path[k], (const u8 *)(char *)s_ovl2_6264, 2)) {
            k += 2;
        }
        name_table_entry_walk(name, path);
        for (j = k; (u32)j < (u32)strlen(&name[k]); j++) {
            if ((u8)(name[j] - 'A') < 26) {
                name[j] |= 0x20;
            }
            j++;
        }
        lod_index = 0;
        while (string_compare_strlen_bound(ovl2_D_800a090c[lod_index].name, (char *)s_ovl2_627c) != 0) {
            if (string_compare_strlen_bound(&name[k], ovl2_D_800a090c[lod_index].name) == 0) {
                break;
            }
            lod_index++;
        }
        if (bytes_differ((const u8 *)path, (const u8 *)(char *)s_ovl2_6264, 2)) {
            u8 found = 0;
            const void *pkg = (strlen(ovl2_D_800a090c[lod_index].package) != 0) ? (const void *)ovl2_D_800a090c[lod_index].package : (const void *)path;
            u8 q;

            if (level == 0x13 && (D_80121728 & 2) && string_compare_strlen_bound(pkg, (char *)s_ovl2_612c) == 0) {
                pkg = (char *)s_ovl2_6280;
            }
            for (q = 0; q < nloaded; q++) {
                if (string_compare_strlen_bound(loaded[q], pkg) == 0) {
                    found = 1;
                    break;
                }
            }
            if (!found && pass == 0) {
                hob_model_load(pkg, NULL, (ovl2_D_800a090c[lod_index].flags & 0x40) != 0,
                              (ovl2_D_800a090c[lod_index].flags & 0x20) ? 0x10000 : 0);
                name_table_entry_walk(loaded[nloaded], pkg);
                nloaded++;
            }
        }
        if (pass == 0) {
            continue;
        }
        ovl2_D_800a28e0[i].craft = lod_index;
        ovl2_D_800a28e0[i].flags = (u8)ovl2_D_800a090c[lod_index].flags;
        if (ovl2_D_800a28e0[i].flags & 0x10) {
            ovl2_D_800a28e0[i].simpleInstance = hob_inst_create_cloned_mesh(&name[k]);
            ovl2_D_800a28e0[i].instance = ovl2_D_800a28e0[i].simpleInstance;
            ovl2_D_800a28e0[i].instance->def->root->objects->flags &= ~8;
            ovl2_D_800a28e0[i].simpleInstance->singleObjFlags &= ~8;
        } else {
            ovl2_D_800a28e0[i].instance = hob_inst_create(&name[k]);
            ovl2_D_800a28e0[i].simpleInstance = NULL;
            if (ovl2_D_800a28e0[i].flags & 0x20) {
                if (!(ovl2_D_800a28e0[i].flags & 0x40)) {
                    Model_SetDrawFlags(ovl2_D_800a28e0[i].instance, NULL, 0x10000, 0);
                }
            }
            Sfx_AttachCraftGlows(ovl2_D_800a28e0[i].glows, ovl2_D_800a28e0[i].instance);
        }
        ovl2_D_800a28e0[i].instance->lodDist = ovl2_D_800a090c[lod_index].lodDist;
        ovl2_D_800a28e0[i].craftFX = NULL;
        if (ovl2_D_800a28e0[i].flags & 1) {
            ovl2_D_800a28e0[i].craftFX = Glow_Create(ovl2_D_800a28e0[i].instance);
        }
        if (ovl2_D_800a28e0[i].flags & 4) {
            ovl2_D_800a28e0[i].shadow = shadow_mesh_alloc(ovl2_D_800a148c[lod_index].width,
                                                      ovl2_D_800a148c[lod_index].length,
                                                      ovl2_D_800a148c[lod_index].material);
            ovl2_D_800a28e0[i].shadow->fadeHeight = 7.0f;
            ovl2_D_800a28e0[i].shadow->heightShift = 0.2f;
        }
        ovl2_D_800a28e0[i].anim = 0xFFFF;
        if (ovl2_D_800a090c[lod_index].animFile[0] != 0) {
            if (ovl2_D_800a1b20[lod_index] == NULL) {
                ovl2_D_800a1b20[lod_index] = Data_LoadResourceEx(ovl2_D_800a090c[lod_index].animFile, 0x10);
                asys_Relocate(ovl2_D_800a1b20[lod_index]);
            }
            ovl2_D_800a28e0[i].anim = asys_Create(ovl2_D_800a28e0[i].instance->child, ovl2_D_800a1b20[lod_index]);
            ovl2_D_800a28e0[i].animTrack = asys_EnableTrack(ovl2_D_800a28e0[i].anim, 0);
            asys_SetLength(ovl2_D_800a28e0[i].anim, 1.0f);
        }
        if ((ovl2_D_800a28e0[i].flags & 8) && !(D_80121720 & 1)) {
            Model_SetDrawFlags(ovl2_D_800a28e0[i].instance, NULL, 0x20000000, 0);
            Particle_UncacheModel(ovl2_D_800a28e0[i].instance);
        }
        if (ovl2_D_800a28e0[i].craft == 0xE) {
            Devastator_SplitDebris(NULL, ovl2_D_800a28e0[i].instance);
        }
    }
}

static inline void link_node(CsNode *node, CsNode *parent) {
    CsNode *cur;
    node->parent = parent;
    cur = parent->child;
    if (cur == NULL) {
        parent->child = node;
        node->prev = NULL;
        node->next = NULL;
    } else {
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = node;
        node->prev = cur;
    }
}

static inline void unlink_node(CsNode **root, CsNode *node) {
    CsNode *cur = *root;
    if (cur == node) {
        *root = node->next;
        return;
    }
    while (cur != NULL) {
        if (cur == node) {
            if (cur->prev != NULL) {
                cur->prev->next = cur->next;
            }
            if (cur->next != NULL) {
                cur->next->prev = cur->prev;
            }
            return;
        }
        cur = cur->next;
    }
    if (node->parent->child == node) {
        node->parent->child = node->next;
        return;
    }
    cur = node->parent->child;
    while (cur != NULL) {
        if (cur == node) {
            if (cur->prev != NULL) {
                cur->prev->next = cur->next;
            }
            if (cur->next != NULL) {
                cur->next->prev = cur->prev;
            }
            return;
        }
        cur = cur->next;
    }
}

void Cutscene_UpdateTracks(HalView_u10 *view, CsScript_u10 *script, f32 dt, f32 glowDt) {
    extern void matrix_scatter_copy_orthonormalize(f32 *, void *);
    extern ShadowInfo ovl2_D_800a148c[];
    extern u8 ovl2_D_800a19e0[];
    extern CsSlot_u10 *ovl2_D_800a28e0;
    extern void *ovl2_D_800a29e8;

    u32 i;
    f32 frame[12];
    s32 depth;

    for (i = 0; i < script->numObjects; i++) {
        u8 f = script->objects[i].flags & 0x80;
        if (f == 0x80) {
            Cutscene_AttachObject(script, (u8)i, ovl2_D_800a28e0[i].instance->nodes[0].local, dt);
        } else {
            Cutscene_AttachObject(script, (u8)i, ovl2_D_800a28e0[i].node.local, dt);
        }
    }
    Cutscene_UpdateTimers(script);
    if (((u32)view << 1) & 1U) { view->root = (CsNode *)((u32)view->root ^ (u32)view); }
    for (i = 0; i < script->numObjects; i++) {
        ModelInst_u10 *inst = ovl2_D_800a28e0[i].instance;
        if (inst != NULL) {
            inst->nodes[0].prev = NULL;
            inst->nodes[0].next = NULL;
            inst->nodes[0].parent = NULL;
        } else {
            ovl2_D_800a28e0[i].node.child = NULL;
            ovl2_D_800a28e0[i].node.prev = NULL;
            ovl2_D_800a28e0[i].node.next = NULL;
            ovl2_D_800a28e0[i].node.parent = NULL;
        }
    }
    for (i = 0; i < script->numObjects; i++) {
        u8 rec = script->objects[i].flags;
        if (rec & 0x80) {
            if ((rec & 0x3F) == 0x3F) {
                CsNode *n = &ovl2_D_800a28e0[i].instance->nodes[0];
                CsNode *oldRoot = view->root;
                n->next = oldRoot;
                if (oldRoot != NULL) {
                    ovl2_D_800a28e0[i].instance->nodes[0].next->prev = &ovl2_D_800a28e0[i].instance->nodes[0];
                }
                ovl2_D_800a28e0[i].instance->nodes[0].prev = NULL;
                view->root = &ovl2_D_800a28e0[i].instance->nodes[0];
            } else {
                link_node(&ovl2_D_800a28e0[i].instance->nodes[0], &ovl2_D_800a28e0[rec & 0x3F].node);
            }
            if ((ovl2_D_800a28e0[i].flags & 4) && ovl2_D_800a28e0[i].hidden == 0) {
                matrix_scatter_copy_orthonormalize(frame, ovl2_D_800a28e0[i].world);
                frame[0] += ovl2_D_800a148c[ovl2_D_800a28e0[i].craft].offsetX;
                frame[2] += ovl2_D_800a148c[ovl2_D_800a28e0[i].craft].offsetZ;
                shadow_mesh_submit(ovl2_D_800a19a4, view, frame, ovl2_D_800a28e0[i].shadow);
            }
        } else {
            if ((rec & 0x3F) == 0x3F) {
                CsNode *n = &((CsSlot_u10 *)((u32)(i * sizeof(CsSlot_u10)) + (u32)ovl2_D_800a28e0))->node;
                n->next = view->root;
                if (n->next != NULL) {
                    n->next->prev = n;
                }
                {
                    CsNode *n2 = &((CsSlot_u10 *)((u32)(i * sizeof(CsSlot_u10)) + (u32)ovl2_D_800a28e0))->node;
                    n2->prev = NULL;
                    view->root = n2;
                }
            } else {
                link_node(&ovl2_D_800a28e0[i].node, &ovl2_D_800a28e0[rec & 0x3F].node);
            }
        }
    }
    for (i = 0; i < script->numObjects; i++) {
        if (script->objects[i].flags & 0x80) {
            CsSlot_u10 *sl = (CsSlot_u10 *)((u32)(i * sizeof(CsSlot_u10)) + (u32)ovl2_D_800a28e0);
            if (!frustum_sphere_test(view, view->matrix, sl->pos,
                               sl->instance->def->sphereScale * sl->scale, &depth) ||
                ovl2_D_800a28e0[i].hidden != 0) {
                unlink_node(&view->root, &ovl2_D_800a28e0[i].instance->nodes[0]);
            } else {
                if (ovl2_D_800a28e0[i].anim != 0xFFFF) {
                    asys_SetTime(ovl2_D_800a28e0[i].anim, float_fmod_wrap(dt * ovl2_D_800a28e0[i].animSpeed, 1.0f));
                    asys_Apply(ovl2_D_800a28e0[i].anim);
                }
                if (ovl2_D_800a28e0[i].flags & 1) {
                    Glow_Draw(ovl2_D_800a28e0[i].craftFX, ovl2_D_800a29e8, 6.0f);
                }
                if (ovl2_D_800a28e0[i].simpleInst == NULL) {
                    u8 *glows = &ovl2_D_800a28e0[i].glowsType;
                    if (*glows != 0xFF) {
                        Sfx_AnimateGlows(glows, ovl2_D_800a28e0[i].instance, glowDt);
                        model_flares_submit(&ovl2_D_800a28e0[i].glowsType, ovl2_D_800a28e0[i].instance, ovl2_D_800a19e0);
                    }
                }
            }
        }
    }
}

static const Vec3 s_ovl2_62a0 = {0.0f, 1.0f, 0.0f};
static const Color4 s_ovl2_62ac = {0xFF, 0xFF, 0xFF, 0x80};
static const char s_ovl2_62b0[] = "a";
static const char s_ovl2_62b4[] = "b";
static const char s_ovl2_62b8[] = "a_b";
static const char s_ovl2_62bc[] = "c_d";
static const GunNames s_ovl2_62c0 = {{s_ovl2_62b0, s_ovl2_62b4, s_ovl2_62b8, s_ovl2_62bc}};
static const Vec3 s_ovl2_62d0 = {1.0f, 1.0f, 1.0f};

u8 Cutscene_ProcessEvent(CsScript_u11 *script, u32 id, u8 a, f32 b, u8 c) {
    extern void hal_VecNormalize(Vec3 *);
    extern void World_SetDetail(f32, f32);
    extern void matrix_scatter_copy_orthonormalize(f32 *, void *);
    extern void random_cone_dir(Vec3 *, Vec3 *, f32, s32, s32, s32);
    extern void vec3_scale_random_range(Vec3 *, f32, f32);
    extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);
    extern void shockwave_spawn(s32, Vec3 *, Vec3 *, CsFlashColor *, f32, f32, f32, f32);
    extern void sndVolume(u8, u16, s32);
    extern u16 ovl2_D_800a0794[];
    extern CsSlot_u11 *ovl2_D_800a28e0;
    extern s32 ovl2_D_800a29f0[4];
    extern s32 ovl2_D_800a2a00[4];
    extern s32 D_80121740;

    Vec3 up;
    CsFlashColor color;
    Vec3 dir;
    Vec3 vel;
    GunNames names;
    Vec3 params;
    f32 frame[12];
    u8 result;
    u32 k;

    up = s_ovl2_62a0;
    color.rgba = s_ovl2_62ac;
    result = a;

    while (ovl2_D_800a1b00 < 200) {
        CsEvent *ev;
        if (id < script->events[ovl2_D_800a1b00].frame) {
            break;
        }
        ev = &script->events[ovl2_D_800a1b00];
        switch (ev->kind) {
        case 0:
            if (c == 0) {
                Speech_Queue(ev->arg[0], (ev->arg[1] == 0) ? 0x7F : (u8)ev->arg[1], 0.0f, 3);
            }
            break;
        case 4:
            result = (u8)ev->arg[0];
            ovl2_D_800a1990 = 3;
            break;
        case 3:
            if (c == 0) {
                ev->arg[3] &= 3;
                ovl2_D_800a2a00[ev->arg[3]] = sndFXStart(
                    ovl2_D_800a06c8[ev->arg[0]],
                    (ev->arg[1] == 0) ? 0x7F : (u8)ev->arg[1],
                    (ev->arg[2] == 0) ? 0x40 : (u8)ev->arg[2]
                );
            }
            break;
        case 5: {
            f32 scale = (ev->arg[1] == 0) ? 1.0f : ((f32)ev->arg[1] / 500.0f);
            switch (ev->arg[2]) {
            case 0:
                ion_spark_spawn(&ovl2_D_800a28e0[ev->arg[0]].pos, scale);
                Shockwave_Spawn(&ovl2_D_800a28e0[ev->arg[0]].pos);
                break;
            case 1:
                spark_arc_actor_spawn(&ovl2_D_800a28e0[ev->arg[0]].pos, 0xFFFF, scale, 0);
                break;
            case 2:
                shockwave_spawn(0, &ovl2_D_800a28e0[ev->arg[0]].pos, &up, &color, 0.5f, scale, 1.5f, 0.7f);
                scale *= 0.9f;
                shockwave_spawn(0, &ovl2_D_800a28e0[ev->arg[0]].pos, &up, &color, 0.5f, scale, 1.5f, 1.4f);
                scale *= 0.9f;
                shockwave_spawn(0, &ovl2_D_800a28e0[ev->arg[0]].pos, &up, &color, 0.5f, scale, 1.5f, 2.1f);
                break;
            case 3: {
                for (k = 0; k < 8; k++) {
                    f32 spin, life;
                    random_cone_dir(&dir, &vel, 1.0f, 0xF, 0x4B, k * 0x2D);
                    vec3_scale_random_range(&vel, 0.3f, 0.8f);
                    spin = (((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f) + 14.0f;
                    life = (((f32)(func_80003b60() & 0x7F) - 64.0f) / 256.0f) + 0.7f;
                    Sfx_SpawnDebris(&ovl2_D_800a28e0[ev->arg[0]].pos, &vel, spin, life, 0.8f);
                }
                break;
            }
            case 4:
                water_splash_spawn(&ovl2_D_800a28e0[ev->arg[0]].pos, scale / 10.0f, scale, scale / 10.0f, scale, 1.0f);
                break;
            }
            break;
        }
        case 7:
            ovl2_D_800a28e0[ev->arg[0]].hidden = 1;
            if (ev->arg[0] < script->numObjects) {
                Cutscene_SendListMessage((u8)ev->arg[0]);
            }
            break;
        case 6:
            ovl2_D_800a28e0[ev->arg[0]].hidden = 0;
            break;
        case 1:
            ev->arg[2] &= 3;
            if (ovl2_D_800a29f0[ev->arg[2]] == -1) {
                u16 song = ovl2_D_800a0794[ev->arg[0] * 2];
                s32 grp = Cutscene_FindGroup(song);
                s32 seq = sndSeqPlay((u16)grp, song, sound_get_song_data(song), NULL);
                if (seq != -1) {
                    ovl2_D_800a29f0[ev->arg[2]] = seq;
                    sndSeqVolume((ev->arg[1] == 0) ? 0x7F : (u8)ev->arg[1], ovl2_D_800a069e, ovl2_D_800a29f0[ev->arg[2]], 0);
                    ovl2_D_800a2a10 = (ev->arg[1] == 0) ? 0x7F : (u8)ev->arg[1];
                }
            }
            break;
        case 2:
            ev->arg[0] &= 3;
            if (ovl2_D_800a29f0[ev->arg[0]] != -1) {
                sndSeqVolume(0, ovl2_D_800a069e, ovl2_D_800a29f0[ev->arg[0]], 1);
                ovl2_D_800a29f0[ev->arg[0]] = -1;
            }
            break;
        case 8:
            if (ev->arg[1] < 0xF) {
                f32 speed;

                names = s_ovl2_62c0;
                params = s_ovl2_62d0;
                if (ovl2_D_800a28e0[ev->arg[0]].instance != NULL) {
                    speed = (ev->arg[2] == 0) ? 2.5f : ((f32)ev->arg[2] / 10.0f);
                    if (ev->arg[1] == 0xD) {
                        matrix_scatter_copy_orthonormalize(frame, ovl2_D_800a28e0[ev->arg[0]].world);
                        frame[9] = 0.0f;
                        frame[10] = 0.0f;
                        frame[11] = 0.0f;
                        frame[0] += 0.0f;
                        frame[1] += 0.1f;
                        frame[2] += 0.0f;
                        weapon_fire_projectile(ev->arg[1], 0xFFFF, frame, &params, 1, speed, 1.0f);
                    } else {
                        if (D_80121740 == 0x13) {
                            params.x *= 2.0f;
                            params.y *= 2.0f;
                            params.z *= 2.0f;
                        }
                        for (k = 0; k < 8; k++) {
                            if (Cutscene_FindNode(ovl2_D_800a28e0[ev->arg[0]].instance, names.names[k >> 1], k & 1) &&
                                hob_inst_get_hardpoint(ovl2_D_800a28e0[ev->arg[0]].instance, names.names[k >> 1], k & 1, frame, NULL, 0) != 0) {
                                frame[9] = 0.0f;
                                frame[10] = 0.0f;
                                frame[11] = 0.0f;
                                if (ovl2_D_800a28e0[ev->arg[0]].craft == 0xB) {
                                    frame[4] = 0.5f;
                                    hal_VecNormalize((Vec3 *)&frame[3]);
                                }
                                weapon_fire_projectile(ev->arg[1], 0xFFFF, frame, &params, 1, speed, 1.0f);
                            }
                        }
                    }
                    if (ev->arg[3] != 0) {
                        sndFXStart((u16)ev->arg[3], 0x7F, 0x40);
                    }
                }
            }
            break;
        case 9:
            ovl2_D_800a069c = ev->arg[0];
            break;
        case 10:
            ovl2_D_800a1afc = 1;
            break;
        case 11:
            if (ev->arg[2] != 0) {
                Cutscene_AllocSlot(
                    (u16)ev->arg[0],
                    (f32)ev->arg[1],
                    b,
                    (f32)(id + ev->arg[2]) / (script->fps * script->seconds)
                );
            }
            break;
        case 12:
            if (ovl2_D_800a2a00[ev->arg[0]] != -1) {
                sndFXKeyOff(ovl2_D_800a2a00[ev->arg[0]]);
                ovl2_D_800a2a00[ev->arg[0]] = -1;
            }
            break;
        case 13:
            ovl2_D_800a28e0[ev->arg[0]].animSpeed = (f32)ev->arg[1] / 10.0f;
            break;
        case 14:
            sndVolume((u8)ev->arg[0], (u16)ev->arg[1], 0xFD);
            break;
        case 15:
            Cutscene_BuildScene(ev);
            break;
        case 16:
            Cutscene_UpdateObject((u8)ev->arg[0], (u8)ev->arg[1], NULL, NULL);
            break;
        case 17:
            World_SetDetail((f32)ev->arg[0], (f32)ev->arg[1]);
            break;
        case 19:
            ovl2_D_800a1b02 = (u16)ev->arg[0];
            break;
        case 20:
            Cutscene_FreeList(3);
            break;
        case 21:
            ovl2_D_800a1b04 = (u16)ev->arg[0];
            break;
        case 22:
            ovl2_D_800a1af4 = (ev->arg[0] != 0);
            break;
        }
        ovl2_D_800a1b00++;
        if (ovl2_D_800a1b00 == script->numEvents) {
            break;
        }
    }
    return result;
}

static __inline__ s32 find_group(u32 id) {
    extern Pair16 ovl2_D_800a0794[];

    u16 ret = 0xFFFF;
    u16 i;

    for (i = 0; i < 94; i++) {
        if (ovl2_D_800a0794[i].key == id) {
            ret = ovl2_D_800a0794[i].val;
            break;
        }
    }
    return ret;
}

void Cutscene_ResetState(CsScript_u12 *script) {
    extern void sndVolume(u8, u16, u8);
    extern Pair16 ovl2_D_800a0794[];

    u32 i, j;
    u32 snd;
    s32 group;

    ovl2_D_800a2ec4 = 0;
    ovl2_D_800a2ec0 = 0;
    for (i = 0; i < script->numEvents; i++) {
        if (script->events[i].kind == 1) {
            script->events[i].arg[0] &= 0xFFFF;
        }
    }
    for (i = 0; i < script->numEvents; i++) {
        CsEvent *r = &script->events[i];
        if (r->kind == 1) {
            if ((r->arg[0] & 0x10000) != 0x10000) {
                snd = ovl2_D_800a0794[r->arg[0] & 0xFFFF].key;
                group = find_group(snd);
                Audio_PushGroup(group);
                ovl2_D_800a2ec0++;
                for (j = i + 1; j < script->numEvents; j++) {
                    if (script->events[j].kind == 1) {
                        if (find_group(ovl2_D_800a0794[script->events[j].arg[0] & 0xFFFF].key) == group) {
                            script->events[j].arg[0] |= 0x10000;
                        }
                    }
                }
            }
            if ((r->arg[0] & 0x20000) != 0x20000) {
                snd = ovl2_D_800a0794[r->arg[0] & 0xFFFF].key;
                sound_load_song_data(D_801294f0, snd);
                ovl2_D_800a2e80[ovl2_D_800a2ec4] = snd;
                ovl2_D_800a2ec4++;
                for (j = i + 1; j < script->numEvents; j++) {
                    if (script->events[j].kind == 1) {
                        if ((script->events[j].arg[0] & 0xFFFF) == (r->arg[0] & 0xFFFF)) {
                            script->events[j].arg[0] |= 0x20000;
                        }
                    }
                }
            }
        }
    }
    sndVolume(0x7B, 0xFA, 0xFE);
    sndVolume(0x7F, 0xFA, 0xFD);
    for (i = 0; i < script->numEvents; i++) {
        if (script->events[i].kind == 1) {
            script->events[i].arg[0] &= 0xFFFF;
        }
    }
}

void Cutscene_UpdateTimers(CsScript_u13 *script) {
    extern void hal_MtxIdentity(HalMatrix *);
    extern CsSlot_u13 *ovl2_D_800a28e0;

    s16 i;

    for (i = 0; i < script->numObjects; i++) {
        HalMatrix *mats[8];
        s16 n;
        ModelNode *node;
        s16 k;

        if (!(script->objects[i].flags & 0x80)) {
            ovl2_D_800a28e0[i].pos.x = 0.0f;
            ovl2_D_800a28e0[i].pos.y = 0.0f;
            ovl2_D_800a28e0[i].pos.z = 0.0f;
            hal_MtxIdentity(&ovl2_D_800a28e0[i].world);
            continue;
        }
        node = ovl2_D_800a28e0[i].instance->nodes;
        for (n = 0; ; n++) {
            mats[n] = &node->local;
            if (node->parent == NULL) break;
            node = node->parent;
        }
        hal_MtxIdentity(&ovl2_D_800a28e0[i].world);
        for (k = n; k >= 0; k--) {
            HalMatrix tmp = ovl2_D_800a28e0[i].world;
            func_80013c14(&tmp, mats[k], &ovl2_D_800a28e0[i].world);
        }
        ovl2_D_800a28e0[i].pos.x = ovl2_D_800a28e0[i].world.t.x;
        ovl2_D_800a28e0[i].pos.y = ovl2_D_800a28e0[i].world.t.y;
        ovl2_D_800a28e0[i].pos.z = ovl2_D_800a28e0[i].world.t.z;
    }
}

static const char s_ovl2_63b8[] = "data";
static const char s_ovl2_63c0[] = "game_TXT";

void Cutscene_InitDisplay(HalView_u14 *view, u8 level, u8 type) {
    extern void c_memcpy();
    extern AppDescriptor D_8002e4d0;
    extern AppDescriptor ovl2_D_800a1940;
    extern void *ovl2_D_800a1ae0;
    extern GameState D_80121710;

    AppDescriptor *app = &D_8002e4d0;

    c_memcpy(&ovl2_D_800a1940, app, sizeof(AppDescriptor));
    ovl2_D_800a1992 = 0x280;
    ovl2_D_800a1994 = 0xAA;
    ovl2_D_800a1992 = 0x140;
    ovl2_D_800a1994 = 0x154;
    ovl2_D_800a1998 = 0x46;
    if (level == 0x13) {
        ovl2_D_800a1994 = 0x1C0;
        ovl2_D_800a1998 = 0x10;
    }
    if (D_80121710.flags10 & 1) {
        ovl2_D_800a1992 = 0x190;
    }
    app->video_unk16 = 0x10;
    app->sound_voices = 0x10;
    app->sound_unk21 = 0xE;
    app->sound_channels = 7;
    app->sound_freq = 0x5622;
    app->video_unk18 = 2;
    ovl2_D_800a1996 = ovl2_D_800a1994 + ovl2_D_800a1998 * 2;
    app->borderTop = ovl2_D_800a1998;
    app->borderBottom = ovl2_D_800a1998;
    app->video_height = ovl2_D_800a1994;
    app->video_width = ovl2_D_800a1992;
    app->hal_flags44 = (ovl2_D_800a1996 >= 0xF1) ? 0x40 : 0;
    app->hal_mem34 = ovl2_D_800a170c[type][level].f6 << 10;
    app->hal_mem38 = ovl2_D_800a170c[type][level].f2 << 10;
    app->hal_mem30 = ovl2_D_800a170c[type][level].f4 << 10;
    app->hal_unk3e = ovl2_D_800a170c[type][level].f0;
    if (D_80121710.flag23 != 0) {
        app->hal_mem34 += 0x20000;
        app->hal_mem38 += 0x80000;
        app->hal_mem30 += 0x20000;
        app->hal_unk3e = 0x800;
        app->hal_unk3c = 0x800;
        app->hal_flags28 |= 0x40000;
    }
    level_load_core_dispatch(&app->video_unk10, &app->hal_unk2c, &app->sound_freq);
    D_801288cc = drive_mount_load((char *)s_ovl2_63b8);
    ovl_heap_region_enable(2);
    actor_list_init();
    actor_pool_init();
    ObjLists_Create();
    sound_bank_init();
    TextRes_LoadGame((char *)s_ovl2_63c0);
    Subtitles_Init();
    Subtitles_SetPosition(0, -4);
    view->lights = NULL;
    view->bitmaps = NULL;
    view->backBitmaps = NULL;
    view->width = ovl2_D_800a1992;
    view->height = ovl2_D_800a1994;
    view->centerX = ovl2_D_800a1992 >> 1;
    view->centerY = ovl2_D_800a1994 >> 1;
    view->fovDeg = 65.0f;
    view->zNear = 0.1171875f;
    view->zFar = 93.75f;
    hal_SetDefaultRenderMode(1);
    ovl2_D_800a1adc = LayerPool_Create(4);
    ovl2_D_800a1ae0 = LayerPool_Create(4);
}

void Cutscene_UpdateListener(CsScript_u15 *script, f32 *view) {
    extern CsSlot_u15 *ovl2_D_800a28e0;
    extern Vec3f ovl2_D_800a2a20;
    extern u8 ovl2_D_800a2a30[];
    extern void *mem_fill_byte_fast(void *dst, s32 val, u32 n);
    extern u32 sndAddEmitter(void *em, Vec3f *pos, Vec3f *dir, f32 maxDis, f32 comp, u32 flags, u16 fxId, u8 maxVol, u8 minVol);

    Vec3f eye;
    Vec3f dir;
    Vec3f up;
    Vec3f still;
    u32 i;

    mem_fill_byte_fast(&still, 0, sizeof(still));
    for (i = 0; i < script->numObjects; i++) {
        if (ovl2_D_800a28e0[i].flags & 2) {
            ovl2_D_800a28e0[i].volume = 0;
            switch (ovl2_D_800a28e0[i].craft) {
                case 0:
                    sndAddEmitter(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 10.0f, 0.3f, 0xF, 0x0E, 0x78, 0);
                    ovl2_D_800a28e0[i].volume = 0x5A;
                    break;
                case 4:
                    sndAddEmitter(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 10.0f, 0.0f, 0xF, 0x12, 0x78, 0);
                    ovl2_D_800a28e0[i].volume = 0x5A;
                    break;
                case 1:
                    sndAddEmitter(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 10.0f, 0.3f, 0xF, 0x11, 0x78, 0);
                    ovl2_D_800a28e0[i].volume = 0x64;
                    break;
                case 2:
                    sndAddEmitter(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 10.0f, 0.5f, 0xF, 0x0D, 0x78, 0);
                    ovl2_D_800a28e0[i].volume = 0x64;
                    break;
                case 3:
                    sndAddEmitter(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 10.0f, 0.3f, 0xF, 0x10, 0x78, 0);
                    ovl2_D_800a28e0[i].volume = 0x64;
                    break;
                case 5:
                    sndAddEmitter(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 12.0f, 0.6f, 0xF, 0x2D, 0x78, 0);
                    ovl2_D_800a28e0[i].volume = 0x78;
                    break;
                case 6:
                    sndAddEmitter(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 10.0f, 0.7f, 0xF, 0x6E, 0x5A, 0);
                    ovl2_D_800a28e0[i].volume = 0x6E;
                    break;
                case 7:
                case 8:
                case 9:
                case 10:
                    sndAddEmitterEx(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 21.0f, 0.6f, 0xF, 6, 1, 0x7F, 0x28);
                    ovl2_D_800a28e0[i].volume = 0x7F;
                    break;
                case 15:
                case 16:
                case 17:
                    sndAddEmitterEx(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 10.0f, 0.4f, 0xF, 0x38, 1, 0x5A, 0x28);
                    ovl2_D_800a28e0[i].volume = 0x78;
                    break;
                case 14:
                    sndAddEmitterEx(&ovl2_D_800a28e0[i].sound, &ovl2_D_800a28e0[i].pos, &still, 34.0f, 0.8f, 0xF, 0x37, 1, 0x7F, 0x50);
                    ovl2_D_800a28e0[i].volume = 0x7F;
                    break;
            }
        }
    }
    eye.x = view[9];
    eye.y = view[10];
    eye.z = view[11];
    dir.x = view[2];
    dir.y = view[5];
    dir.z = view[8];
    up.x = -view[1];
    up.y = -view[4];
    up.z = -view[7];
    sndAddListener(ovl2_D_800a2a30, &eye, &dir, &dir, &up, 2.0f, 2.0f, 50.0f, 1, 0x7F);
    ovl2_D_800a2a20 = eye;
}

void Cutscene_UpdateSound3D(CsScript_u16 *script, HalMatrix *view, f32 dt) {
    extern CsSlot_u16 *ovl2_D_800a28e0;
    extern Vec3 ovl2_D_800a2a20;
    extern u8 ovl2_D_800a2a30[0x88];

    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
    Vec3 ev;
    f32 len;
    u16 i;

    pos.x = view->t.x;
    pos.y = view->t.y;
    pos.z = view->t.z;
    if (dt > 0.0f) {
        vel.x = (pos.x - ovl2_D_800a2a20.x) / dt;
        vel.y = (pos.y - ovl2_D_800a2a20.y) / dt;
        vel.z = (pos.z - ovl2_D_800a2a20.z) / dt;
    } else {
        vel.x = 0.0f;
        vel.y = 0.0f;
        vel.z = 0.0f;
    }
    ovl2_D_800a2a20 = pos;
    len = vec3_length(&vel);
    if (len > 50.0f) {
        f32 scale = 50.0f / (len * 1.5f);
        vel.x *= scale;
        vel.y *= scale;
        vel.z *= scale;
    }
    fwd.x = view->m[0][2];
    fwd.y = view->m[1][2];
    fwd.z = view->m[2][2];
    up.x = -view->m[0][1];
    up.y = -view->m[1][1];
    up.z = -view->m[2][1];
    sndUpdateListener(ovl2_D_800a2a30, &pos, &vel, &fwd, &up, 0x7F);

    for (i = 0; i < script->numObjects; i++) {
        if (ovl2_D_800a28e0[i].flags & 2) {
            f32 vol = (ovl2_D_800a28e0[i].hidden == 1) ? 0.0f : (f32)ovl2_D_800a28e0[i].volume;
            CsSlot_u16 *slot = (CsSlot_u16 *)((u32)(i * sizeof(CsSlot_u16)) + (u32)ovl2_D_800a28e0);
            Vec3 *sp = &slot->pos;
            Vec3 *sprev = &slot->prevPos;
            ev.x = sp->x - sprev->x;
            ev.y = sp->y - sprev->y;
            ev.z = sp->z - sprev->z;
            if (dt > 0.0f) {
                f32 invDt = 1.0f / dt;
                ev.x *= invDt;
                ev.y *= invDt;
                ev.z *= invDt;
            }
            sndUpdateEmitter(slot->sound, sp, &ev, (u8)(u32)vol);
            ovl2_D_800a28e0[i].prevPos = ovl2_D_800a28e0[i].pos;
        }
    }
}

static const char s_ovl2_6458[] = "wngrot_a";
static const char s_ovl2_6464[] = "wngrot_b";

void Cutscene_StartWingRot(void) {
    extern void *hob_inst_find_node_by_name(void *, void *, void **);
    extern CsSlot_u17 *ovl2_D_800a28e0;
    extern CsScript_u17 *ovl2_D_800a28e4;

    u16 i;

    for (i = 0; i < ovl2_D_800a28e4->numEvents; i++) {
        if (ovl2_D_800a28e4->events[i].kind == 0xB &&
            ovl2_D_800a28e4->events[i].frame == 0 &&
            ovl2_D_800a28e4->events[i].arg2 == 0) {
            u16 craft = ovl2_D_800a28e4->events[i].craft;
            switch (ovl2_D_800a28e0[craft].craft) {
            case 2:
            case 15:
            case 16: {
                f32 angle = (f32)ovl2_D_800a28e4->events[i].angle;
                void *infoA;
                void *infoB;
                void *nodeA = hob_inst_find_node_by_name(ovl2_D_800a28e0[craft].instance, (char *)s_ovl2_6458, &infoA);
                void *nodeB = hob_inst_find_node_by_name(ovl2_D_800a28e0[craft].instance, (char *)s_ovl2_6464, &infoB);
                hob_node_build_xform_mtx(nodeA, nodeB, infoA, infoB, angle);
                break;
            }
            }
        }
    }
}

void Cutscene_UpdateWingRot(f32 dt) {
    extern void *hob_inst_find_node_by_name(void *, const char *, void **);
    extern CsWingRot ovl2_D_800a1ba0[16];
    extern CsSlot_u18 *ovl2_D_800a28e0;

    u16 i;
    for (i = 0; i < 0x10; i++) {
        if (ovl2_D_800a1ba0[i].active != 0) {
            CsWingRot *s = &ovl2_D_800a1ba0[i];
            u16 type = ovl2_D_800a28e0[s->slot].craft;
            f32 k = (dt - s->start) / (s->end - s->start);
            if (k > 1.0f) {
                k = 1.0f;
                s->active = 0;
                s->from = s->to;
            } else if (k < 0.0f) {
                k = 0.0f;
            }
            k = math_ease_in_out_quad(k);
            switch (type) {
            case 2:
            case 15:
            case 16: {
                f32 angle = (s->to - s->from) * k + s->from;
                void *infoA;
                void *infoB;
                void *nodeA = hob_inst_find_node_by_name(ovl2_D_800a28e0[s->slot].instance, (char *)s_ovl2_6458, &infoA);
                void *nodeB = hob_inst_find_node_by_name(ovl2_D_800a28e0[s->slot].instance, (char *)s_ovl2_6464, &infoB);
                hob_node_build_xform_mtx(nodeA, nodeB, infoA, infoB, angle);
                break;
            }
            default:
                s->active = 0;
                break;
            }
        }
    }
}

static const char s_ovl2_647c[] = "i_gtu_hi";
static const char s_ovl2_6488[] = "i_gtu_hi_dst";
static const char s_ovl2_6498[] = "i_mtu_hi";
static const char s_ovl2_64a4[] = "megaturret";
static const char s_ovl2_64b0[] = "megaturdst";
static const char s_ovl2_64bc[] = "r_tur_hi";
static const char s_ovl2_64c8[] = "r_tur_dst";
static const char s_ovl2_64d4[] = "b_ttu_hi";
static const char s_ovl2_64e0[] = "b_ttu_dst";
static const char s_ovl2_64ec[] = "bld_a_dst";
static const char s_ovl2_64f8[] = "bld_b_dst";
static const char s_ovl2_6504[] = "bld_c_dst";
static const char s_ovl2_6510[] = "fueltnk_dst";

u8 Cutscene_SpawnTurretActor(const char *name, char *dst, void *obj, u8 c) {
    extern u8 D_80121710;
    extern s32 string_compare_strlen_bound(const char *a, const char *b);
    extern void vec3_scale_random_range(f32 *v, f32 lo, f32 hi);

    u8 isTurret;
    u8 isBuilding;
    u8 play;

    isTurret = 0;
    isBuilding = 0;
    if (ovl2_D_800a1b04 != 0) {
        if (string_compare_strlen_bound((char *)s_ovl2_647c, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, (char *)s_ovl2_6488, 13);
            }
            isTurret = 1;
        }
        if (string_compare_strlen_bound((char *)s_ovl2_6498, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, (char *)s_ovl2_6488, 13);
            }
            isTurret = 1;
        }
        if (string_compare_strlen_bound((char *)s_ovl2_64a4, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, (char *)s_ovl2_64b0, 11);
            }
            isTurret = 1;
        }
        if (string_compare_strlen_bound((char *)s_ovl2_64bc, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, (char *)s_ovl2_64c8, 10);
            }
            isTurret = 1;
        }
        if (string_compare_strlen_bound((char *)s_ovl2_64d4, name) == 0) {
            if (dst != NULL) {
                __builtin_memcpy(dst, (char *)s_ovl2_64e0, 10);
            }
            isTurret = 1;
        }
        if (D_80121710 == 7 && !isTurret) {
            switch (c) {
                case 1:
                    if (dst != NULL) {
                        __builtin_memcpy(dst, (char *)s_ovl2_64ec, 10);
                    }
                    isBuilding = 1;
                    isTurret = 1;
                    break;
                case 2:
                    if (dst != NULL) {
                        __builtin_memcpy(dst, (char *)s_ovl2_64f8, 10);
                    }
                    isBuilding = 1;
                    isTurret = 1;
                    break;
                case 3:
                    if (dst != NULL) {
                        __builtin_memcpy(dst, (char *)s_ovl2_6504, 10);
                    }
                    isBuilding = 1;
                    isTurret = 1;
                    break;
                case 4:
                    if (dst != NULL) {
                        __builtin_memcpy(dst, (char *)s_ovl2_6510, 12);
                    }
                    isBuilding = 1;
                    isTurret = 1;
                    break;
            }
        }
    }
    play = 1;
    if (isBuilding) {
        ovl2_D_800a1aff++;
        if (ovl2_D_800a1aff & 1) {
            play = 0;
        }
    }
    if (isTurret && obj != NULL && play) {
        f32 v[3];
        v[0] = 0.3f;
        v[1] = 1.0f;
        v[2] = 0.2f;
        vec3_scale_random_range(v, 0.8f, 1.5f);
        Cutscene_UpdateObject(0, 5, obj, v);
    }
    return isTurret;
}

static inline GameObj *find_building(const char *targetName, u16 list, u16 *outId) {
    extern s32 string_compare_strlen_bound(const char *, const char *);
    extern u16 actor_list_iter_begin(u16, void *);

    u8 iter[8];
    u16 id;

    for (id = actor_list_iter_begin(list, iter); id != 0xFFFF; id = List_Next(iter)) {
        GameObj *obj = Obj_Get(id);
        if (obj != NULL && obj->meta != NULL && string_compare_strlen_bound(targetName, obj->meta->name) == 0) {
            if (outId != NULL) {
                *outId = id;
            }
            return obj;
        }
    }
    return NULL;
}

static const char s_ovl2_6528[] = "frontend/cut_ywng/cut_ywng";
static const char s_ovl2_6544[] = "cut_ywng";
static const char s_ovl2_6550[] = "b_fac_hi";
static const char s_ovl2_655c[] = "b_pwrtran_hi";
static const char s_ovl2_656c[] = "cb_trns8";
static const char s_ovl2_6578[] = "b_20sb_hi";

void Cutscene_BuildScene(CsEvent_u20 *ev) {
    extern f32 hal_VecNormalize(Vec3_u20 *);
    extern void actor_send_msg(u16, s32, ObjHitMsg *);
    extern void random_cone_dir(Vec3_u20 *, Vec3_u20 *, f32, s32, s32, s32);
    extern void vec3_scale_random_range(Vec3_u20 *, f32, f32);
    extern void Sfx_SpawnDebris(Vec3_u20 *, Vec3_u20 *, f32, f32, f32);
    extern void shockwave_spawn(s32, Vec3_u20 *, Vec3_u20 *, Color4_u20 *, f32, f32, f32, f32);
    extern CsSlot_u20 *ovl2_D_800a28e0;

    Color4_u20 color = *(const Color4_u20 *)&s_ovl2_62ac;
    Vec3_u20 at;
    Vec3_u20 vel;
    ObjHitMsg msg;
    Vec3_u20 pos2;
    CsMissile rec;
    u16 id;
    u16 q;
    GameObj *obj;

    msg.sourceId = 0xFFFF;
    msg.shooterId = 0xFFFF;
    msg.type = 7;
    msg.damage = 10000;
    msg.posPtr = &msg.pos;
    msg.field28 = 0;
    msg.field34 = NULL;
    msg.up.x = 0.0f;
    msg.up.z = 0.0f;
    msg.field2C = 2.0f;
    msg.field30 = 10.0f;
    msg.up.y = 1.0f;

    switch (ev->scene) {
    case 0:
        obj = find_building((char *)s_ovl2_6550, D_8012a14c, NULL);
        if (obj != NULL) {
            CsMissile rec0;
            BuildingVars *inst = obj->data;
            rec0.state = 1;
            rec0.scaleBase = sqrtf(inst->inst->def->radiusSq) * 0.25f;
            rec0.scaleSpread = 6.0f;
            rec0.pos.x = inst->pos.x;
            rec0.pos.y = inst->pos.y - (rec0.scaleBase * 0.5f * inst->actor->scale);
            rec0.pos.z = inst->pos.z;
            rec0.life = 6.0f;
            rec0.sub = 3;
            rec0.spread.y = 5.0f;
            rec0.spread.x = 4.0f;
            rec0.spread.z = 4.0f;
            Cutscene_FindFreeMissile(&rec0);
        }
        break;
    case 1:
        obj = find_building((char *)s_ovl2_6550, D_8012a14c, &id);
        if (obj != NULL) {
            msg.pos = *obj->frame;
            msg.pos.y -= 3.0f;
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 15.0f, 1.5f, 0.7f);
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 14.0f, 1.5f, 1.4f);
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 13.0f, 1.5f, 2.1f);
            shockwave_spawn(2, &msg.pos, &msg.up, &color, 0.5f, 12.0f, 0.75f, 0.25f);
            actor_send_msg(id, 5, &msg);
        }
        /* fall through */
    case 3:
        obj = find_building((char *)s_ovl2_655c, D_8012a14c, &id);
        if (obj != NULL) {
            msg.pos = *obj->frame;
            msg.field34 = (char *)s_ovl2_656c;
            msg.pos.y -= 6.0f;
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 15.0f, 1.5f, 0.7f);
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 14.0f, 1.5f, 1.4f);
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 13.0f, 1.5f, 2.1f);
            for (q = 0; q < 12; q++) {
                f32 spin, life, scale;
                random_cone_dir(&at, &vel, 1.5f, 0x78, 0, 0);
                at.x = msg.pos.x + at.x;
                at.y = msg.pos.y + at.y;
                at.z = msg.pos.z + at.z;
                vec3_scale_random_range(&vel, 2.0f, 4.0f);
                spin = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
                life = (f32)((fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.0078125f)) + 1.0) * 3.0 + 6.0);
                scale = (f32)((fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f)) + (f64)0.6f) * 1.5);
                Sfx_SpawnDebris(&at, &vel, spin, life, scale);
            }
            actor_send_msg(id, 5, &msg);
        }
        /* fall through */
    case 4:
        obj = find_building((char *)s_ovl2_6578, D_8012a14c, &id);
        if (obj != NULL) {
            msg.pos = *obj->frame;
            msg.pos.y -= 7.0f;
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 15.0f, 1.5f, 0.7f);
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 14.0f, 1.5f, 1.4f);
            shockwave_spawn(0, &msg.pos, &msg.up, &color, 0.5f, 13.0f, 1.5f, 2.1f);
            shockwave_spawn(2, &msg.pos, &msg.up, &color, 0.5f, 8.0f, 0.75f, 0.35f);
            actor_send_msg(id, 5, &msg);

            vel.x = 0.0f;
            vel.y = 1.0f;
            vel.z = 0.0f;

            at.x = -3.2f;
            at.y = 4.0f;
            at.z = -1.2f;
            at.x = msg.pos.x + at.x;
            at.y = msg.pos.y + at.y;
            at.z = msg.pos.z + at.z;
            Cutscene_UpdateObject(0, 4, &at, &vel);

            at.y = 4.0f;
            at.x = 2.5f;
            at.z = -0.8f;
            at.x = msg.pos.x + at.x;
            at.y = msg.pos.y + at.y;
            at.z = msg.pos.z + at.z;
            Cutscene_UpdateObject(0, 4, &at, &vel);

            at.y = 4.0f;
            at.x = -1.0f;
            at.z = 1.2f;
            at.x = msg.pos.x + at.x;
            at.y = msg.pos.y + at.y;
            at.z = msg.pos.z + at.z;
            Cutscene_UpdateObject(0, 4, &at, &vel);

            at.y = 4.0f;
            at.x = 2.8f;
            at.z = 1.7f;
            at.x = msg.pos.x + at.x;
            at.y = msg.pos.y + at.y;
            at.z = msg.pos.z + at.z;
            Cutscene_UpdateObject(0, 4, &at, &vel);
        }
        break;
    case 5: {
        Vec3_u20 dummyAt;
        pos2.x = 191.93f;
        pos2.y = 4.04f;
        pos2.z = 152.96f;
        pos2.x *= 0.25f;
        pos2.y *= 0.25f;
        pos2.z *= 0.25f;
        for (q = 0; q < 12; q++) {
            f32 spin, life, scale;
            random_cone_dir(&dummyAt, &vel, 2.0f, 0x19, 0x60, -2);
            vec3_scale_random_range(&vel, 2.0f, 8.0f);
            spin = (((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.125f) + 11.0f;
            life = (((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.00390625f) + 1.25f;
            scale = (((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f) + 0.6f;
            Sfx_SpawnDebris(&pos2, &vel, spin, life, scale);
        }
        shockwave_spawn(2, &pos2, &vel, &color, 0.7f, 0.84000003f, 1.0f, 0.55f);
        shockwave_spawn(2, &pos2, &vel, &color, 0.5f, 1.26f, 1.0f, 0.5f);
        shockwave_spawn(2, &pos2, &vel, &color, 0.3f, 1.6800001f, 1.0f, 0.45f);
        rec.state = 2;
        rec.pos = pos2;
        rec.life = 3.0f;
        Cutscene_FindFreeMissile(&rec);
        rec.state = 1;
        rec.sub = 1;
        rec.scaleBase = 1.7f;
        rec.scaleSpread = 0.8f;
        rec.spread.x = 0.4f;
        rec.spread.y = 0.4f;
        rec.spread.z = 0.4f;
        rec.life = 1.5f;
        Cutscene_FindFreeMissile(&rec);
        break;
    }
    case 6:
        pos2.x = ovl2_D_800a28e0[36].pos.x - 1.25f;
        pos2.y = ovl2_D_800a28e0[36].pos.y;
        pos2.z = ovl2_D_800a28e0[36].pos.z + 0.5f;
        rec.pos = pos2;
        rec.life = 3.5f;
        rec.spread.x = 0.0f;
        rec.state = 3;
        Cutscene_FindFreeMissile(&rec);
        rec.state = 1;
        rec.sub = 2;
        rec.scaleSpread = 2.0f;
        rec.scaleBase = 5.0f;
        rec.spread.x = 9.0f;
        rec.spread.y = 0.01f;
        rec.spread.z = 4.5f;
        rec.life = 2.5f;
        Cutscene_FindFreeMissile(&rec);
        rec.life = 2.0f;
        rec.sub = 1;
        rec.spread.x *= 0.7077f;
        rec.spread.y *= 0.7077f;
        rec.spread.z *= 0.7077f;
        Cutscene_FindFreeMissile(&rec);
        vel.x = 1.0f;
        vel.y = 0.1f;
        vel.z = 0.1f;
        hal_VecNormalize(&vel);
        shockwave_spawn(0, &pos2, &vel, &color, 0.5f, 22.0f, 1.5f, 1.2f);
        shockwave_spawn(0, &pos2, &vel, &color, 0.5f, 21.0f, 1.5f, 2.4f);
        shockwave_spawn(0, &pos2, &vel, &color, 0.5f, 20.0f, 1.5f, 3.6f);
        shockwave_spawn(0, &pos2, &vel, &color, 0.5f, 19.0f, 1.5f, 4.8f);
        break;
    case 7:
        pos2.x = ovl2_D_800a28e0[36].pos.x - 1.25f;
        pos2.y = ovl2_D_800a28e0[36].pos.y;
        pos2.z = ovl2_D_800a28e0[36].pos.z + 0.5f;
        pos2.y += 2.9f;
        glow_pulse_spawn(&pos2, 0xFFFF, 10.0f, 20.0f, 1.0f, 3.0f, 2.0f, 0.45f, 0.5f, 0.2f);
        pos2.y -= 2.9f;
        color.r = 0x8C;
        color.g = 0x1E;
        color.b = 0x1E;
        color.a = 0x40;
        vel.x = 1.0f;
        vel.y = 0.1f;
        vel.z = 0.1f;
        shockwave_spawn(1, &pos2, &vel, &color, 0.5f, 6.0f, 6.5f, 1.5f);
        shockwave_spawn(1, &pos2, &vel, &color, 0.5f, 5.0f, 5.0f, 1.0f);
        break;
    case 8:
        rec.t = 0;
        rec.state = 5;
        rec.life = 6.0f;
        rec.pos.x = 82.5f;
        rec.pos.y = -1.6f;
        rec.pos.z = 77.5f;
        rec.spread.x = 1.6f;
        rec.spread.y = 0.3f;
        rec.spread.z = 1.6f;
        Cutscene_FindFreeMissile(&rec);
        break;
    case 9:
        rec.t = 0;
        rec.state = 5;
        rec.life = 20.0f;
        rec.pos.x = 144.3f;
        rec.pos.y = -12.5f;
        rec.pos.z = 73.0f;
        rec.spread.x = 1.6f;
        rec.spread.y = 0.8f;
        rec.spread.z = 1.6f;
        Cutscene_FindFreeMissile(&rec);
        break;
    default:
        break;
    }
}

static inline void find_free_missile(CsMissile_u21 *rec) {
    extern void c_memcpy(void *, const void *, u32);
    extern CsMissile_u21 ovl2_D_800a1ce0[0x40];

    u32 k;
    for (k = 0; k < 0x40; k++) {
        if (ovl2_D_800a1ce0[k].state == 0) {
            c_memcpy(&ovl2_D_800a1ce0[k], rec, sizeof(CsMissile_u21));
            return;
        }
    }
}

static const char s_ovl2_67e8[] = "i_missile";
static const Vec3 s_ovl2_67f4 = {0.0f, -1.0f, 0.0f};

void Cutscene_UpdateMissiles(HalView_u21 *view, f32 dt) {
    extern void mem_fill_byte_fast(void *, s32, u32);
    extern void vec3_add_inplace(void *, f32, f32, f32);
    extern void sincos_rotate_buffer_scaled(void *, f32);
    extern void hal_MtxSetScale(void *, f32, f32, f32);
    extern ModelInst_u21 *hob_inst_create(const char *);
    extern void random_cone_dir(Vec3 *, Vec3 *, f32, s32, s32, s32);
    extern void vec3_scale_random_range(Vec3 *, f32, f32);
    extern void Sfx_SpawnDebris(Vec3 *, Vec3 *, f32, f32, f32);
    extern void shockwave_spawn(s32, Vec3 *, Vec3 *, CsFlashColor_u21 *, f32, f32, f32, f32);
    extern void sndAddEmitter(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
    extern CsMissile_u21 ovl2_D_800a1ce0[0x40];

    Vec3 p;
    Vec3 at;
    Vec3 vel;
    Vec3 still;
    CsMissile_u21 rec;
    CsFlashColor_u21 color;
    Vec3 down;
    u32 i;

    mem_fill_byte_fast(&still, 0, sizeof(Vec3));
    for (i = 0; i < 0x40; i++) {
        CsMissile_u21 *m = &ovl2_D_800a1ce0[i];
        if (m->state != 0) {
            m->life -= dt;
            if (m->life < 0.0f) {
                m->life = 0.0f;
                m->state = 0;
            }
        }
        switch (m->state) {
        case 0:
            break;
        case 1:
            if ((func_80003b60() % (s32)m->sub) == 0) {
                p.x = m->pos.x + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / m->spread.x));
                p.y = m->pos.y + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / m->spread.y));
                p.z = m->pos.z + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / m->spread.z));
                ion_spark_spawn(&p, m->scaleBase + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / m->scaleSpread)));
            }
            break;
        case 2: {
            u32 k;
            for (k = 0; k < 3; k++) {
                if (func_80003b60() & 1) {
                    f32 l = (m->life > 1.0f) ? 1.0f : m->life;
                    f32 spin, life, scale;
                    random_cone_dir(&at, &vel, 2.0f, 0x23, 0x60, -2);
                    vec3_scale_random_range(&vel, 2.0f, 8.0f);
                    spin = (((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f) + 14.0f;
                    life = ((((f32)(func_80003b60() & 0x7F) - 64.0f) / 256.0f) + 1.25f) * l;
                    scale = (((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f) + 0.6f;
                    Sfx_SpawnDebris(&m->pos, &vel, spin, life, scale);
                }
            }
            break;
        }
        case 3:
            m->spread.x += dt;
            if (m->spread.x > 0.075f) {
                u32 k;
                color.rgba = s_ovl2_62ac;
                at.x = m->pos.x;
                at.y = m->pos.y;
                at.z = m->pos.z + (((f32)(func_80003b60() & 0x7F) - 64.0f) / 128.0f * 30.0f);
                math_ease_in_out_quad(m->life / 3.5f);
                vel.x = 0.0f;
                vel.y = 1.0f;
                vel.z = 0.0f;
                shockwave_spawn(2, &at, &vel, &color, 0.5f, 3.0f, 1.0f, 0.35f);
                for (k = 0; k < 8; k++) {
                    p.x = at.x + (((f32)(func_80003b60() & 0x7F) - 64.0f) / 42.666668f);
                    p.y = at.y;
                    p.z = at.z + (((f32)(func_80003b60() & 0x7F) - 64.0f) / 25.6f);
                    ion_spark_spawn(&p, (((f32)(func_80003b60() & 0x7F) - 64.0f) / 28.444445f) + 4.0f);
                }
                m->spread.x = 0.0f;
            }
            break;
        case 4:
            switch (m->sub) {
            case 0:
                m->inst = hob_inst_create((char *)s_ovl2_67e8);
                m->t = 0.0f;
                m->sub = 1;
                at.x = m->pos.x;
                at.y = m->pos.y + 1.5f;
                at.z = m->pos.z;
                if (!(func_80003b60() & 1)) {
                    sndAddEmitter(NULL, &at, &still, 24.0f, 0.2f, 0, !(func_80003b60() & 1) ? 0x34 : 0x2F, 0x55, 0);
                }
                /* fallthrough */
            case 1:
                m->t += dt * 1.1f;
                at.x = m->pos.x;
                at.y = m->pos.y + __sinf((1.0f - m->t) * 1.5707964f) * 1.5f;
                at.z = m->pos.z;
                if (m->t > 1.0f) {
                    down = s_ovl2_67f4;
                    Cutscene_UpdateObject(0, 6, &m->pos, &down);
                    if (!(func_80003b60() & 1)) {
                        sndAddEmitter(NULL, &at, &still, 24.0f, 0.2f, 0, 0xB, 0x78, 0);
                    }
                    m->t = 0.0f;
                    m->sub = 2;
                } else {
                    hal_MtxSetScale(m->inst->nodes[0].local, 0.1f, 0.1f, 0.1f);
                    sincos_rotate_buffer_scaled(m->inst->nodes[0].local, 90.0f);
                    vec3_add_inplace(m->inst->nodes[0].local, at.x, at.y, at.z);
                    {
                        CsNode *n = &m->inst->nodes[0];
                        CsNode *oldRoot = view->root;
                        n->next = oldRoot;
                        if (oldRoot != NULL) {
                            m->inst->nodes[0].next->prev = &m->inst->nodes[0];
                        }
                        m->inst->nodes[0].prev = NULL;
                        view->root = &m->inst->nodes[0];
                    }
                }
                break;
            case 2:
                m->t += 1.0f;
                if (m->t > 3.0f) {
                    hob_inst_destroy(m->inst);
                    m->life = 0.0f;
                }
                break;
            }
            break;
        case 5:
            m->t += dt;
            if (m->t > 0.3f) {
                rec.pos.x = m->pos.x + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / m->spread.x));
                rec.pos.y = m->pos.y + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / m->spread.y));
                rec.pos.z = m->pos.z + (((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / m->spread.z));
                rec.sub = 0;
                rec.life = 99.0f;
                rec.t = 0.0f;
                rec.state = 4;
                find_free_missile(&rec);
                m->t = 0.0f;
            }
            break;
        }
    }
}

void Cutscene_InitFire(void) {
    extern u8 *ovl2_D_800a2ac0[4];

    s8 i, j;
    u8 r, g, b, a;

    for (i = 0; i < 3; i++) {
        ovl2_D_800a2ac0[i] = heap_alloc(0x80, 0x10);
        for (j = 0; j < 0x20; j++) {
            r = g = b = 0;
            a = 0xFF;
            if (j & 1) {
                switch (i) {
                case 0:
                    r = g = b = a = (u8)(0xFF - j * 7);
                    break;
                case 1:
                    g = (u8)(0xFF - j * 7);
                    break;
                case 2:
                    r = (u8)(0xFF - j * 7);
                    g = r / 3;
                    break;
                }
            } else {
                switch (i) {
                case 0:
                    r = g = b = a = 0;
                    break;
                case 1:
                    r = g = b = a = 0;
                    break;
                case 2:
                    b = a = 0xC8;
                    r = g = 0x50;
                    break;
                }
            }
            ovl2_D_800a2ac0[i][j * 4 + 0] = r;
            ovl2_D_800a2ac0[i][j * 4 + 1] = g;
            ovl2_D_800a2ac0[i][j * 4 + 2] = b;
            ovl2_D_800a2ac0[i][j * 4 + 3] = a;
        }
    }
}

void Cutscene_UpdateObject(u8 id, u8 kind, Vec3 *pos, Vec3 *out) {
    extern void matrix_scatter_copy_orthonormalize(f32 *, void *);
    extern CsSlot_u23 *ovl2_D_800a28e0;
    extern void *ovl2_D_800a2ac0[3];

    f32 frame[12];
    ParticleEmitterParams p;

    if (pos != NULL && out != NULL) {
        frame[0] = pos->x;
        frame[1] = pos->y;
        frame[2] = pos->z;
        frame[3] = out->x;
        frame[4] = out->y;
        frame[5] = out->z;
        frame[6] = 0.0f;
        frame[7] = 1.0f;
        frame[8] = 0.0f;
        frame[9] = 0.0f;
        frame[10] = 0.0f;
        frame[11] = 0.0f;
    } else {
        matrix_scatter_copy_orthonormalize(frame, ovl2_D_800a28e0[id].world);
    }
    particle_emitter_cfg_init(&p, frame, 0);
    switch (kind) {
    case 0:
        p.frames = D_801217d8 + 0xC;
        p.numFrames = 2;
        p.colors = D_801217d4;
        p.numColors = 0x10;
        p.sizeStart = 0xC;
        p.sizeEnd = 0x55;
        p.unk58 = 1.0f;
        p.flags |= 8;
        p.spreadDir = 0xF;
        p.spreadSide = 0xF;
        p.spawnRadius = 0.01f;
        p.drag = 0.95f;
        p.rate = 20.0f;
        p.rateDecay = 2.5f;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[1] -= 0.1f;
        break;
    case 1:
        p.frames = D_801217d8 + 0xC;
        p.numFrames = 2;
        p.colors = D_801217d4;
        p.numColors = 0x10;
        p.sizeStart = 0xC;
        p.sizeEnd = 0x55;
        p.unk58 = 1.0f;
        p.flags |= 8;
        p.spreadDir = 0xF;
        p.spreadSide = 0xF;
        p.spawnRadius = 0.01f;
        p.drag = 0.95f;
        p.rate = 20.0f;
        p.rateDecay = 2.5f;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[1] -= 0.2;
        p.vel[0] *= 3.5f;
        p.vel[1] *= 3.5f;
        p.vel[2] *= 3.5f;
        break;
    case 2:
        p.frames = D_8012a440;
        p.numFrames = 0xB;
        p.pad6e = 0x1E00;
        p.colors = D_801217d4 + 0x10;
        p.numColors = 0x10;
        p.flags |= 0x18;
        p.sizeStart = 0x40;
        p.sizeEnd = 0x55;
        p.unk58 = 1.0f;
        p.vel[0] = 0.0f;
        p.vel[1] = 0.0f;
        p.vel[2] = 0.0f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.spawnRadius = 0.0f;
        p.drag = 0.8f;
        p.meshFlags |= 0x09000000;
        p.rate = 8.0f;
        p.life = 1.0f;
        p.maxParticles = 0x64;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[0] *= 1.75f;
        p.vel[1] *= 1.75f;
        p.vel[2] *= 1.75f;
        break;
    case 4:
        p.frames = D_8012a440;
        p.numFrames = 0xB;
        p.pad6e = 0x1E00;
        p.colors = D_801217d4 + 0x10;
        p.numColors = 0x10;
        p.flags |= 0x18;
        p.sizeStart = 0x2C0;
        p.sizeEnd = 0xB00;
        p.unk58 = 1.0f;
        p.vel[0] = 0.0f;
        p.vel[1] = 0.0f;
        p.vel[2] = 0.0f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.spawnRadius = 0.0f;
        p.drag = 0.8f;
        p.meshFlags |= 0x09000000;
        p.rate = 8.0f;
        p.life = 1.0f;
        p.maxParticles = 0x64;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[0] *= 1.75f;
        p.vel[1] *= 1.75f;
        p.vel[2] *= 1.75f;
        break;
    case 5:
        p.frames = D_8012a440;
        p.numFrames = 0xB;
        p.pad6e = 0x1E00;
        p.colors = D_801217d4 + 0x10;
        p.numColors = 0x10;
        p.flags |= 0x18;
        p.sizeStart = 0x230;
        p.sizeEnd = 0x8C0;
        p.unk58 = 1.0f;
        p.vel[0] = 0.0f;
        p.vel[1] = 0.0f;
        p.vel[2] = 0.0f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.spawnRadius = 0.0f;
        p.drag = 0.8f;
        p.meshFlags |= 0x09000000;
        p.rate = 5.0f;
        p.life = 1.0f;
        p.maxParticles = 0x96;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[0] *= 2.25f;
        p.vel[1] *= 2.25f;
        p.vel[2] *= 2.25f;
        break;
    case 3:
        p.frames = D_8012a440;
        p.numFrames = 0x14;
        p.pad6e = 0;
        p.colors = NULL;
        p.numColors = 0;
        p.flags |= 8;
        p.sizeStart = 0x40;
        p.sizeEnd = 0x55;
        p.unk58 = 1.0f;
        p.vel[0] = 0.0f;
        p.vel[1] = 0.0f;
        p.vel[2] = 0.0f;
        p.spreadDir = 0;
        p.spreadSide = 0;
        p.spawnRadius = 0.0f;
        p.drag = 0.8f;
        p.meshFlags |= 0x09000000;
        p.rate = 8.0f;
        p.life = 1.0f;
        p.maxParticles = 0x64;
        p.vel[0] = -frame[3];
        p.vel[1] = -frame[4];
        p.vel[2] = -frame[5];
        p.vel[1] -= 0.2;
        p.vel[0] *= 1.5f;
        p.vel[1] *= 1.5f;
        p.vel[2] *= 1.5f;
        break;
    case 6: {
        p.frames = D_801217d8 + 0x10;
        p.numFrames = 1;
        p.pad6e = 0;
        p.colors = ovl2_D_800a2ac0[(s16)(func_80003b60() % 3)];
        p.numColors = 0x20;
        p.flags |= 8;
        p.sizeStart = 0x1E;
        p.sizeEnd = 1;
        p.unk58 = 1.0f;
        p.drag = 0.0f;
        p.meshFlags |= 0x09000000;
        p.rate = 80.0f;
        p.life = 3.0f;
        p.maxParticles = 0x1E;
        p.vel[0] = 0.0f;
        p.vel[1] = -0.25f;
        p.vel[2] = 0.0f;
        p.dir[0] = 1.2f;
        p.dir[1] = 0.0f;
        p.dir[2] = 0.0f;
        p.side[0] = 0.0f;
        p.side[1] = 0.0f;
        p.side[2] = 1.2f;
        p.spreadDir = 0x1C;
        p.spreadSide = 0x1C;
        p.spawnRadius = 0.02f;
        ovl2_D_800a2ad0.accel[0] = 0.0f;
        ovl2_D_800a2ad0.accel[1] = 0.25f;
        ovl2_D_800a2ad0.accel[2] = 0.0f;
        ovl2_D_800a2ad0.isPoint = 0;
        particle_emitter_add_force_field(particle_emitter_create(&p), &ovl2_D_800a2ad0);
        return;
    }
    }

    if (pos == NULL) {
        if (ovl2_D_800a28e0[id].emitters != 0xFFFF) {
            Cutscene_SendListMessage(id);
        }
        ovl2_D_800a28e0[id].emitters = Obj_MakeRef(0xFFFF, particle_emitter_create(&p));
    } else {
        particle_emitter_create(&p);
    }
}

static const char s_ovl2_6954[] = "pl_crafts/xwing";
static const char s_ovl2_6964[] = "pl_crafts/ywing";
static const char s_ovl2_6974[] = "pl_crafts/awing";
static const char s_ovl2_6984[] = "pl_crafts/snowspeeder";
static const char s_ovl2_699c[] = "pl_crafts/falcon";
static const char s_ovl2_69b0[] = "tie_inter";
static const char s_ovl2_69bc[] = "pl_crafts/koelsch";

void Cutscene_LoadCraftModel(CsScript_u24 *script, u8 craft) {

    u32 i;

    for (i = 0; i < script->numEvents; i++) {
        if (script->events[i].kind == 0x15) {
            ovl2_D_800a1b04 = (u16)script->events[i].arg[0];
        }
        if (D_80121708 != 0 && ovl2_D_800a1afe == 0) {
            if (script->events[i].kind == 6 && script->events[i].arg[0] == 0x1B) {
                script->events[i].kind = 7;
            }
            if (script->events[i].kind == 0) {
                script->events[i].kind = 7;
                script->events[i].arg[0] = 0x1B;
            }
        }
        if (script->events[i].kind == 0x12) {
            u32 slot = script->events[i].arg[0];
            if (script->events[i].arg[1] != 0 && craft == 5) {
                slot = script->events[i].arg[1];
                if (slot == 0x63) {
                    return;
                }
            }
            switch (craft) {
            case 0:
                __builtin_memcpy(script->objects[slot].model, (char *)s_ovl2_6954, 16);
                break;
            case 1:
                __builtin_memcpy(script->objects[slot].model, (char *)s_ovl2_6964, 16);
                break;
            case 2:
                __builtin_memcpy(script->objects[slot].model, (char *)s_ovl2_6974, 16);
                break;
            case 3:
                __builtin_memcpy(script->objects[slot].model, (char *)s_ovl2_612c, 16);
                break;
            case 4:
                __builtin_memcpy(script->objects[slot].model, (char *)s_ovl2_6984, 22);
                break;
            case 5:
                __builtin_memcpy(script->objects[slot].model, (char *)s_ovl2_699c, 17);
                break;
            case 6:
                __builtin_memcpy(script->objects[slot].model, (char *)s_ovl2_69b0, 10);
                break;
            case 7:
                __builtin_memcpy(script->objects[slot].model, (char *)s_ovl2_613c, 14);
                break;
            case 8:
                __builtin_memcpy(script->objects[slot].model, (char *)s_ovl2_69bc, 18);
                break;
            }
        }
    }
}

f32 Cutscene_SetFovA(u32 a) {
    extern void World_SetDetail(f32, f32);
    extern void LayerPool_SetVisible(void *, FontLayer *, s32);
    extern void *ovl2_D_800a1ae0;
    extern s32 D_80121720;
    extern u8 D_801279e8[3];

    FontLayer *l;
    f32 speed;

    l = Cutscene_GetBackdropLayer(ovl2_D_800a1aec);
    l->scaleX = ((f32)ovl2_D_800a1992 * 0.34f) / 240.0f;
    l->scaleY = ((f32)ovl2_D_800a1996 * 0.48f) / 240.0f;
    l->x = l->scaleX * -256.0f;
    l->y = (l->scaleY * -48.0f) + 5.0f;
    l->flags |= 0x02400001;
    LayerPool_SetVisible(ovl2_D_800a1ae0, l, a > 0x3E3);

    {
        FontLayer *l2 = Cutscene_GetBackdropLayer(ovl2_D_800a1ae8);
        l2->scaleX = ((f32)ovl2_D_800a1992 * 0.38f) / 240.0f;
        l2->scaleY = ((f32)ovl2_D_800a1996 * 0.47f) / 240.0f;
        l2->x = l2->scaleX * -96.0f;
        l2->y = l2->scaleY * -128.0f;
        l2->flags |= 0x02400001;
        LayerPool_SetVisible(ovl2_D_800a1ae0, l2, a > 0x3E3);
    }

    l = Cutscene_GetBackdropLayer(ovl2_D_800a1ae4);
    l->scaleX = ((f32)ovl2_D_800a1992 * 0.28f) / 240.0f;
    l->scaleY = ((f32)ovl2_D_800a1996 * 0.37f) / 240.0f;
    l->x = l->scaleX * -128.0f;
    l->y = l->scaleY * -128.0f;
    l->flags |= 0x02400000;
    LayerPool_SetVisible(ovl2_D_800a1ae0, l, a < 0x5F);

    if (a >= 0x2E9 && a <= 0x307) {
        f32 x;
        f32 v;
        v = ((f32)a - 745.0f) / 30.0f;
        x = 1.0f;
        x -= v;
        v = math_ease_in_out_quad(x) * 255.0f;
        D_801279e8[0] = (u8)v;
        D_801279e8[1] = (u8)v;
        D_801279e8[2] = (u8)v;
    }
    if (a > 0x12C && a < 0x140) {
        World_SetDetail(19.75f, 19.75f);
    }
    ovl2_D_800a1990 = 0;
    speed = 1.0f;
    if (a < 0x50) {
        speed = 2.0f;
    }
    if (a >= 0x6E && a <= 0x78) {
        speed = (((f32)a - 110.0f) / 10.0f) + 1.0f;
    }
    if (a > 0x78 && a < 0x302) {
        speed = 2.0f;
    }
    if (!(D_80121720 & 1)) {
        if (a >= 0x30C && a <= 0x3E3) {
            D_80129468 |= 0x11;
            D_801294f8 &= ~0x11;
        } else {
            D_80129468 &= ~0x11;
            D_801294f8 |= 0x11;
        }
    }
    return speed;
}

void Cutscene_SetFovB(u32 a, f32 unused1) {
    extern void LayerPool_SetVisible(void *, FontLayer_u26 *, s32);
    extern void *ovl2_D_800a1ae0;
    extern CsSlot_u26 *ovl2_D_800a28e0;

    FontLayer_u26 *l;
    f32 f;

    l = Cutscene_GetBackdropLayer(ovl2_D_800a1af0);
    l->scaleX = ((f32)ovl2_D_800a1992 * 0.8f) / 240.0f;
    l->scaleY = ((f32)ovl2_D_800a1996 * 1.0f) / 240.0f;
    l->x = l->scaleX * -64.0f + 4.0f;
    l->y = l->scaleY * -64.0f + 5.0f;
    l->flags |= 0x02400003;
    LayerPool_SetVisible(ovl2_D_800a1ae0, l, a < (ovl2_D_800a1afe ? 0xC8U : 0x1A4U));

    l->rgba[0] = 0xFF;
    l->rgba[1] = 0xFF;
    l->rgba[2] = 0xFF;
    ovl2_D_800a1b14[0] = 0xFF;
    ovl2_D_800a1b14[1] = 0xFF;
    ovl2_D_800a1b14[2] = 0xFF;
    f = 1.0f;
    ovl2_D_800a1b10 = 1.34f;
    if (a >= 0xAA && a <= 0xC8) {
        f = 1.0 - ((f64)(f32)a - 170.0) / 30.0;
    }
    if (a >= 0x186 && a <= 0x1A4) {
        f = ((f64)(f32)a - 390.0) / 30.0;
    }
    ovl2_D_800a1b14[3] = (u8)((1.0f - f) * 255.0f);
    l->rgba[3] = ovl2_D_800a1afe ? (u8)(f * 255.0f) : 0xFF;
    if (ovl2_D_800a1afe != 0) {
        if ((a >= 0xAA && a <= 0xC8) || (a >= 0x186 && a <= 0x1A4)) {
            ovl2_D_800a1b14[0] = (u8)(ovl2_D_800a06a0[ovl2_D_800a1afe - 1][0] * 255.0f / 1.7f);
            ovl2_D_800a1b14[1] = (u8)(ovl2_D_800a06a0[ovl2_D_800a1afe - 1][1] * 255.0f / 1.7f);
            ovl2_D_800a1b14[2] = (u8)(ovl2_D_800a06a0[ovl2_D_800a1afe - 1][2] * 255.0f / 1.7f);
            hob_inst_tint_vertex_colors(ovl2_D_800a28e0[27].simpleInst, ovl2_D_800a1b14);
        }
        if (a >= 0xAB && a <= 0x1A3) {
            f32 pt[3];
            pt[0] = __cosf((ovl2_D_800a1b0c * 30.0f * 1.1f * 3.1415927f) / 180.0f) * 50.0f;
            pt[1] = __sinf((ovl2_D_800a1b0c * 30.0f * 1.2f * 3.1415927f) / 180.0f) * 50.0f;
            pt[2] = __sinf((ovl2_D_800a1b0c * 30.0f * 1.3f * 3.1415927f) / 180.0f) * 10.0f;
            Cutscene_ProjectPoint(ovl2_D_800a28e0[27].simpleInst + 0x58, ovl2_D_800a28e0[27].world, pt, 0.9f);
        }
    }
    ovl2_D_800a1afd = a < 0x1A4U;
}

void Cutscene_ProjectPoint(HalObject_u27 *a, void *m, f32 *p, f32 scale) {
    extern void hal_VecNormalize(Vec3 *);

    s32 i;
    HalMesh *mesh;
    u32 *dl;
    s32 count;

    for (i = 0; i < 0x40; i++) {
        ovl2_D_800a2b00[i] = 0xFFFF;
    }
    mesh = a->prims;
    dl = mesh->polys;
    count = mesh->numPolys;
    while (count > 0) {
        u32 info = dl[1];
        u16 *vidx = (u16 *)((u8 *)dl + ((info & 0xFC0) >> 4));
        u16 *nidx = (u16 *)((u8 *)dl + ((info & 0xFC0000) >> 16));
        s16 *uv = (s16 *)(dl + (info & 0x3F));
        if (dl[0] & 4) {
            s32 k = (dl[0] & 8) ? 3 : 2;
            while (k >= 0) {
                s32 slot;
                Vec3 *out;
                Vec3 in;
                Vec3 t;
                f32 d;
                i = *vidx++;
                slot = i & 0x3F;
                out = &ovl2_D_800a2b80[slot];

                if (ovl2_D_800a2b00[slot] != i) {
                    s16 *vp;
                    ovl2_D_800a2b00[slot] = i;
                    vp = (s16 *)((u8 *)a->normals + i * 8);
                    in.x = (f32)vp[0];
                    in.y = (f32)vp[1];
                    in.z = (f32)vp[2];
                    func_80013ef4(m, &in, out);
                    hal_VecNormalize(out);
                }
                {
                    s16 *np = (s16 *)((u8 *)a->verts + (*nidx++) * 8);
                    in.x = (f32)np[0] / 256.0f;
                    in.y = (f32)np[1] / 256.0f;
                    in.z = (f32)np[2] / 256.0f;
                }
                func_80013e38(m, &in, &t);
                t.x -= p[0];
                t.y -= p[1];
                t.z -= p[2];
                hal_VecNormalize(&t);
                d = 2.0f * (out->x * t.x + out->y * t.y + out->z * t.z);
                t.x -= d * out->x;
                t.y -= d * out->y;
                t.z -= d * out->z;
                uv[0] = (u32)(scale * (1.0f - t.x) * 4096.0f);
                uv[1] = (u32)(scale * (1.0f - t.z) * 4096.0f);
                uv += 2;
                k--;
            }
        }
        count--;
        dl = (u32 *)((u8 *)dl + ((dl[1] & 0x3F000000) >> 0x16));
    }
}

static const char s_ovl2_6b30[] = "backdrop/%s";
static const char s_ovl2_6b3c[] = "P____";
static const char s_ovl2_6b44[] = "Q_____";
static const char s_ovl2_6b4c[] = "%03ld";

Backdrop *Cutscene_CreateBackdrop(const char *name, u16 w, u16 h, u8 mode) {
    extern s32 name_table_entry_walk(char *, const char *);
    extern s32 mem_fill_byte_fast(void *, s32, u32);
    extern void c_memcpy(void *, const void *, u32);
    extern u32 hal_MaterialCreateAuto(HalMaterial *, HalTexInfo *, s32);

    Backdrop *b;
    FontLayer_u28 *l;
    s32 palEntries;
    u32 i, y;
    u8 *pixels;
    union { char s[8]; u32 w[2]; } matName;
    union { char s[8]; u32 w[2]; } texName;
    char path[0x40];
    HalTexInfo tex_info;
    HalMaterial mat;

    b = heap_alloc(sizeof(Backdrop), 0x10);
    mem_fill_byte_fast(b, 0, sizeof(Backdrop));
    sprintf(path, (char *)s_ovl2_6b30, name);
    b->image = asset_load_file(path);
    b->flags = 0;
    b->tileW = w;
    b->tileH = h;
    b->index = ovl2_D_800a06c4++;
    palEntries = 0x100;
    b->mipCount = 2;
    if ((b->image->kind & 0xF) == 0) {
        b->mipCount = 1;
        palEntries = 0x10;
    }
    if ((b->image->kind & 0xF) == 2) {
        b->mipCount = 4;
    }
    if ((b->image->kind & 0xF) == 3) {
        b->mipCount = 8;
    }
    b->numTiles = ((s32)b->image->width + b->tileW - 1) / (s32)b->tileW;
    b->numTiles *= ((s32)b->image->height + b->tileH - 1) / (s32)b->tileH;
    b->materialIDs = heap_alloc(b->numTiles * 2, 0x10);
    for (i = 0; i < b->numTiles; i++) {
        b->materialIDs[i] = 0xFFFF;
    }
    l = heap_alloc(sizeof(FontLayer_u28), 0x10);
    b->layer = l;
    mem_fill_byte_fast(b->layer, 0, sizeof(FontLayer_u28));
    b->layer->tiles = heap_alloc(b->numTiles * 2, 0x10);
    __builtin_memcpy(matName.w, (char *)s_ovl2_6b3c, 6);
    __builtin_memcpy(texName.w, (char *)s_ovl2_6b44, 7);
    matName.s[1] = 0x41 + b->index;
    texName.s[1] = 0x41 + b->index;
    mem_fill_byte_fast(&mat, 0, sizeof(HalMaterial));
    mem_fill_byte_fast(&tex_info, 0, sizeof(HalTexInfo));
    name_table_entry_walk(mat.name, matName.s);
    tex_info.name = texName.s;
    tex_info.width = b->tileW;
    tex_info.height = b->tileH;
    tex_info.mipCount = 1;
    tex_info.flags = b->image->kind | (mode ? 0x2000 : 0);
    tex_info.palette = b->image->data;
    tex_info.mip[0] = heap_alloc(((s32)b->tileW * (s32)b->tileH * (s32)b->mipCount) / 2, 0x10);
    pixels = b->image->data + (((b->image->kind & 0x8000) ? 4 : 3) * palEntries);
    if ((u16)(b->image->kind & 0xF) == 4 || (u16)(b->image->kind & 0xF) == 5 ||
        (u16)(b->image->kind & 0xF) == 2 || (u16)(b->image->kind & 0xF) == 3) {
        pixels = b->image->data;
    }
    for (i = 0; i < b->numTiles; i++) {
        u32 tilesX;
        u32 col, row, off;

        sprintf(mat.name + 2, (char *)s_ovl2_6b4c, i);
        sprintf(tex_info.name + 2, (char *)s_ovl2_6b4c, i);
        tilesX = (u32)b->image->width / b->tileW;
        col = i % tilesX;
        row = i / tilesX;
        off = col * b->tileW;
        off += row * b->tileH * b->image->width;
        off *= b->mipCount;
        off >>= 1;
        for (y = 0; y < b->tileH; y++) {
            u8 *dst = tex_info.mip[0] + ((y * b->tileW * b->mipCount) >> 1);
            u8 *src = pixels + (off + ((y * b->image->width * b->mipCount) >> 1));
            c_memcpy(dst, src, ((s32)b->tileW * (s32)b->mipCount) / 2);
        }
        b->materialIDs[i] = l->tiles[i] = hal_MaterialCreateAuto(&mat, &tex_info, 1);
    }
    heap_free(tex_info.mip[0]);
    l->cols = b->image->width / b->tileW;
    l->rows = b->image->height / b->tileH;
    l->scaleX = 1.0f;
    l->scaleY = 1.0f;
    l->rgba[0] = 0xFF;
    l->rgba[1] = 0xFF;
    l->rgba[2] = 0xFF;
    l->rgba[3] = 0xFF;
    heap_free(b->image);
    b->image = NULL;
    return b;
}

static const HalMaterial_u29 s_ovl2_6b58 = {{0x00010000, 0x3f800000, 0x3f800000, 0, 0}, "P____"};
static const HalTexInfo s_ovl2_6b7c = {{NULL}, NULL, (char *)s_ovl2_6b3c, 0, 0, 1, 0, 2, 0, 0};

Backdrop_u29 *Cutscene_CreateFadeLayer(s16 xsize, s16 ysize) {
    extern s32 mem_fill_byte_fast(void *, s32, u32);
    extern u32 hal_MaterialCreateAuto(HalMaterial_u29 *, HalTexInfo *, s32);

    HalMaterial_u29 mat;
    HalTexInfo tex_info;
    Backdrop_u29 *b;
    FontLayer_u29 *l;
    s32 blockSize;
    u32 i;

    mat = s_ovl2_6b58;
    tex_info = s_ovl2_6b7c;

    b = heap_alloc(sizeof(Backdrop_u29), 0x10);
    mem_fill_byte_fast(b, 0, sizeof(Backdrop_u29));
    b->tileW = 0x40;
    b->tileH = 0x10;
    b->mipCount = 4;
    b->numTiles = ((s32)xsize + b->tileW - 1) / (s32)b->tileW;
    b->numTiles *= ((s32)ysize + b->tileH - 1) / (s32)b->tileH;
    b->materialIDs = heap_alloc(b->numTiles * 2, 0x10);
    l = heap_alloc(sizeof(FontLayer_u29), 0x10);
    b->layer = l;
    mem_fill_byte_fast(l, 0, sizeof(FontLayer_u29));
    l->tiles = heap_alloc(b->numTiles * 2, 0x10);

    blockSize = ((s32)b->tileW * (s32)b->tileH * (s32)b->mipCount) / 2;
    tex_info.width = b->tileW;
    tex_info.height = b->tileH;
    tex_info.mip[0] = heap_alloc(blockSize, 0x10);
    mem_fill_byte_fast(tex_info.mip[0], 0xFF, blockSize);

    tex_info.name[1] = ovl2_D_800a06c4 + 0x41;
    mat.name[1] = ovl2_D_800a06c4 + 0x41;
    l->tiles[0] = b->materialIDs[0] = hal_MaterialCreateAuto(&mat, &tex_info, 1);
    heap_free(tex_info.mip[0]);

    l->cols = xsize / b->tileW;
    l->rows = ysize / b->tileH;
    l->scaleY = 1.0f;
    l->scaleX = 1.0f;
    for (i = 1; i < b->numTiles; i++) {
        l->tiles[i] = l->tiles[0];
        b->materialIDs[i] = 0xFFFF;
    }
    b->index = ovl2_D_800a06c4++;
    return b;
}

void Cheat_StartMedalCutscene(u8 *arg0, u8 arg1) {
    u8 i;
    u8 bronze = 1;
    u8 silver = 1;
    u8 gold = 1;

    for (i = 0; i < 16; i++) {
        u8 v = arg0[i];
        if (v < 3) {
            gold = 0;
        }
        if (v < 2) {
            silver = 0;
        }
        if (v == 0) {
            bronze = 0;
        }
    }
    ovl2_D_800a1afe = 0;
    if (bronze) {
        ovl2_D_800a1afe = 1;
    }
    if (silver) {
        ovl2_D_800a1afe = 2;
    }
    if (gold) {
        ovl2_D_800a1afe = 3;
    }
    FettMain_FruteLoop(3, 2, arg1);
}

u8 Cutscene_IsPlayable(u8 arg0, u8 arg1) {
    u8 ret = 0;

    if (arg1 == 0) {
        ret = 1;
    }
    if (arg1 == 1) {
        ret = 1;
    }
    if (arg0 >= 16) {
        ret = 0;
    }
    if (arg0 == 3 && arg1 == 2) {
        ret = 1;
    }
    if (arg0 == 19 && arg1 == 2) {
        ret = 1;
    }
    return ret;
}

static const char s_ovl2_6bb4[] = "b_lrsp";
static const char s_ovl2_6bbc[] = "reb_transport";
static const char s_ovl2_6bcc[] = "r_combat";

s32 *Frontend_GetTurretModelName(u8 arg0) {

    u32 temp_v1;

    temp_v1 = arg0;
    switch (temp_v1) {
    case 0x0:
    case 0x14:
    case 0x21:
    case 0x33:
    case 0x44:
    case 0x4A:
    case 0x4B:
        return NULL;
    case 0x42:
        return (char *)s_ovl2_64d4;
    case 0x2A:
        return (char *)s_ovl2_6bb4;
    case 0x2B:
        return (char *)s_ovl2_6bbc;
    case 0x2E:
        return (char *)s_ovl2_6bcc;
    case 0x28:
        return (char *)s_ovl2_64a4;
    case 0x41:
        return (char *)s_ovl2_64bc;
    case 0xD:
        return (char *)s_ovl2_647c;
    default:
        return NULL;
    }
}

s32 Cutscene_NoOp(void) {
    extern s32 ovl2_D_800a29e8;

    return ovl2_D_800a29e8;
}

void Cutscene_UpdateExtraObjects(CsScript_u34 *script) {
    extern void c_memcpy(void *, const void *, u32);

    u16 i, j;
    CsEvent_u34 tmp;

    if (script->numEvents <= 1) {
        return;
    }
    for (i = 0; i < script->numEvents; i++) {
        for (j = i + 1; j < script->numEvents; j++) {
            CsEvent_u34 *a = &script->events[i];
            CsEvent_u34 *b = &script->events[j];
            if (a->frame > b->frame) {
                c_memcpy(&tmp, a, sizeof(CsEvent_u34));
                c_memcpy(a, b, sizeof(CsEvent_u34));
                c_memcpy(b, &tmp, sizeof(CsEvent_u34));
            }
        }
    }
}

void Cutscene_NoOp2(void *unused0) {

}

void Cutscene_ReleaseResources(void) {
    extern s32 c_memcpy();
    extern s32 D_8002e4d0;
    extern s32 ovl2_D_800a1940;

    string_table_free();
    drive_mount_release(D_801288cc);
    c_memcpy(&D_8002e4d0, &ovl2_D_800a1940, 0x50);
}

void Cutscene_ClearSlots(void) {
    extern s32 ovl2_D_800a1ba0;

    s32 temp_v0;
    s32 var_a0;
    void *temp_v1;

    var_a0 = 0;
    do {
        temp_v0 = var_a0 & 0xFFFF;
        var_a0 += 1;
        temp_v1 = (s32 *)((unsigned char *)&ovl2_D_800a1ba0 + (temp_v0 * 0x14));
        (*(s8 *)((s8 *)(temp_v1) + 0x12)) = 0;
        (*(s32 *)(temp_v1)) = 0;
    } while ((u32)(var_a0 & 0xFFFF) < 0x10U);
    Cutscene_StartWingRot();
}

void Cutscene_AllocSlot(u16 arg0, f32 arg1, f32 arg2, f32 arg3) {
    extern WingEntry ovl2_D_800a1ba0[];

    u16 i;

    for (i = 0; i < 16; i++) {
        if (ovl2_D_800a1ba0[i].f12 == 0) {
            ovl2_D_800a1ba0[i].f10 = arg0;
            ovl2_D_800a1ba0[i].f12 = 1;
            ovl2_D_800a1ba0[i].f8 = arg2;
            ovl2_D_800a1ba0[i].fC = arg3;
            ovl2_D_800a1ba0[i].f4 = arg1 - 180.0f;
            return;
        }
    }
}

void hob_node_build_xform_mtx(ModelNode_u39 *nodeA, ModelNode_u39 *nodeB, CsNodeInfo *infoA, CsNodeInfo *infoB, f32 angle) {
    extern void hal_MtxIdentity(void *);
    extern void vec3_add_inplace(void *, f32, f32, f32);
    extern void rot_matrix_angle_fill(void *, f32);
    extern void quat_to_matrix_convert_b(void *, void *);

    u16 i;

    if (!nodeA || !nodeB) {
        return;
    }
    for (i = 0; i < 2; i++) {
        void *m = (i == 0 ? nodeA : nodeB)->local;
        CsNodeInfo *info = (i == 0 ? infoA : infoB);
        f32 a;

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
        a = (i == 0 ? angle : -angle);
        rot_matrix_angle_fill(m, a);
        if ((info->flags & 9) == 9) {
            vec3_add_inplace(m, info->offset.x + info->pivot.x, info->offset.y + info->pivot.y, info->offset.z + info->pivot.z);
        } else if ((info->flags & 9) == 8) {
            vec3_add_inplace(m, info->offset.x, info->offset.y, info->offset.z);
        } else if (info->flags & 1) {
            vec3_add_inplace(m, info->pivot.x, info->pivot.y, info->pivot.z);
        }
    }
}

void Cutscene_ComputeBounds(CsScript_u40 *script, f32 unused1) {
    extern void List_Free(u16);
    extern u16 Ref_GetId(u16);
    extern CsSlot_u40 *ovl2_D_800a28e0;

    u32 i;

    for (i = 0; i < script->numObjects; i++) {
        u16 list = ovl2_D_800a28e0[i].emitters;
        if (list != 0xFFFF) {
            u16 emitter = Ref_GetId(list);
            if (emitter != 0xFFFF) {
                Vec3 local;
                Vec3 world;
                local.x = 0.0f;
                local.y = -0.1f;
                local.z = -0.4f;
                func_80013e38(ovl2_D_800a28e0[i].world, &local, &world);
                particle_emitter_set_pos(emitter, &world);
            } else {
                List_Free(list);
                ovl2_D_800a28e0[i].emitters = 0xFFFF;
            }
        }
    }
}

void Cutscene_SendListMessage(u8 arg0) {
    extern void List_Free();
    extern u16 Ref_GetId();
    extern CutObj *ovl2_D_800a28e0;

    u16 list = ovl2_D_800a28e0[arg0].f_0xB8;
    if (list != 0xFFFF) {
        u16 id = Ref_GetId(ovl2_D_800a28e0[arg0].f_0xB8);
        if (id != 0xFFFF) {
            particle_emitter_destroy(id);
        }
        List_Free(list);
        ovl2_D_800a28e0[arg0].f_0xB8 = 0xFFFF;
    }
}

void Cutscene_ClearMissiles(void) {
    extern Ovl2Entry30 ovl2_D_800a1ce0[];

    Ovl2Entry30 *var_v1;
    u32 var_a0;

    var_a0 = 0;
    var_v1 = ovl2_D_800a1ce0;
    do {
        var_v1->f0 = 0;
        var_a0 += 1;
        var_v1 += 1;
    } while (var_a0 < 0x40U);
}

void Cutscene_FindFreeMissile(s32 arg0) {
    extern void c_memcpy();
    extern Ovl2Entry30 ovl2_D_800a1ce0[];

    Ovl2Entry30 *var_a0;
    u32 var_v1;

    var_v1 = 0;
    var_a0 = ovl2_D_800a1ce0;
    do {
        var_v1 += 1;
        if (var_a0->f0 == 0) {
            c_memcpy(var_a0, arg0, 0x30);
            return;
        }
        var_a0 += 1;
    } while (var_v1 < 0x40U);
}

s32 Cutscene_FindGroup(u32 arg0) {
    extern Pair16 ovl2_D_800a0794[];

    u16 ret = 0xFFFF;
    u16 i;

    for (i = 0; i < 94; i++) {
        if (ovl2_D_800a0794[i].key == arg0) {
            ret = ovl2_D_800a0794[i].val;
            break;
        }
    }
    return ret;
}

void Cutscene_FreeList(s32 arg0) {
    extern u16 actor_list_iter_begin();

    s32 sp10;
    s32 temp_a0;

    do {
        temp_a0 = actor_list_iter_begin(D_8012a130[arg0], &sp10) & 0xFFFF;
        if (temp_a0 == 0xFFFF) {
            break;
        }
        actor_destroy(temp_a0);
    } while (1);
}

void Cutscene_CreateObject(u8 arg0, u8 arg1) {
    extern s32 hob_model_load();
    extern s32 hob_inst_create();
    extern s32 ovl2_D_800a1af8;

    s32 temp_a0;

    temp_a0 = arg0;
    ovl2_D_800a1af8 = 0;
    if (((temp_a0 == 4) && (arg1 == 1)) || ((temp_a0 == 7) && !arg1)) {
        hob_model_load((char *)s_ovl2_6528, 0, 1, 0x10000);
        ovl2_D_800a1af8 = hob_inst_create((char *)s_ovl2_6544);
    }
}

void Cutscene_UpdateYWing(f32 *pos, void *rotMtx) {
    extern void hal_MtxSetScale(f32 *, f32, f32, f32);
    extern void rot_matrix_angle_fill(f32 *, f32);
    extern void sincos_rotate_buffer_scaled(f32 *, f32);
    extern void vec3_add_inplace(f32 *, f32, f32, f32);
    extern void quat_to_matrix_convert_b(f32 *, void *);
    extern ModelInst_u47 *ovl2_D_800a1af8;

    ModelInst_u47 *inst = ovl2_D_800a1af8;
    if (inst != 0) {
        f32 *m = inst->mtx;
        hal_MtxSetScale(m, 0.1f, 0.1f, 0.1f);
        rot_matrix_angle_fill(m, __sinf(ovl2_D_800a1b0c * 1.2f) * 4.0f);
        sincos_rotate_buffer_scaled(m, __sinf(ovl2_D_800a1b0c * 2.0f) * 1.5f);
        vec3_add_inplace(m, 0.0f, 0.089999996f, 0.49f);
        quat_to_matrix_convert_b(m, rotMtx);
        vec3_add_inplace(m, pos[0], pos[1], pos[2]);
    }
}

void Cutscene_ShutdownWorld(void) {
    speech_shutdown();
    Subtitles_Shutdown();
    World_Shutdown();
}

u8 Cutscene_BytesDiffer(u8 *arg0, u8 *arg1, u32 arg2) {
    u16 i;

    for (i = 0; i < arg2; i++) {
        if (arg0[i] != arg1[i]) {
            return 1;
        }
    }
    return 0;
}

u8 Cutscene_FindNode(ModelInst_u50 *model, const u8 *name, s32 flag) {
    const u8 *rec = model->def->locators;

    while (*rec != 0) {
        s32 i = 0;
        while (i < 6) {
            if (rec[i] != name[i]) {
                goto next;
            }
            if (rec[i] == 0) {
                break;
            }
            i++;
        }
        if (rec[i] == name[i] && rec[i] == 0) {
            return flag < (s32)rec[7];
        }
next:
        rec = rec + (u32)rec[7] * 0x24 + 8;
    }
    return 0;
}

f32 Cutscene_GetFrameTime(void) {
    HalFrameTiming timing;
    f32 t;
    f32 rem;

    sample_frame_time_ratios(&timing);
    t = timing.flipTime;
    D_8012946c++;
    rem = float_fmod_wrap(t, timing.refreshPeriod);
    if (rem > 0.0f) {
        if ((rem / timing.refreshPeriod) < 0.5f) {
            t -= rem;
        } else {
            t = (t + timing.refreshPeriod) - rem;
        }
    }
    if (t <= 0.0f) {
        t = 0.016666668f;
    }
    return t;
}

void Cutscene_FadeBegin(s32 arg0, HalView_u52 *arg1, f32 arg2) {
    extern void ui_layer_list_insert_sorted(s32, FontLayer_u52 *, s32);
    extern void LayerPool_SetVisible(s32, FontLayer_u52 *, s32);
    extern Backdrop_u52 *ovl2_D_800a1914;

    FontLayer_u52 *l;
    if (ovl2_D_800a1914 == 0) {
        ovl2_D_800a1918 = 0;
        ovl2_D_800a2ec8 = arg2 * 30.0f;
        ovl2_D_800a1914 = Cutscene_CreateFadeLayer(0x40, 0x10);
        l = ovl2_D_800a1914->layer;
        l->scaleX = (f32)arg1->width / 64.0f;
        l->scaleY = (f32)arg1->height / 16.0f;
        l->x = -((f32)arg1->width * 0.5f);
        l->y = -((f32)arg1->height * 0.5f);
        l->fog = -100.0f;
        l->flags |= 0x02400003;
        ui_layer_list_insert_sorted(arg0, l, 0);
        LayerPool_SetVisible(arg0, l, 1);
    }
    if (!(D_8002e514 & 0x80)) {
        attract_state_word_set_b(8);
    }
}

u8 Cutscene_FadeIsActive(void) {
    extern s32 ovl2_D_800a1914;

    return ovl2_D_800a1914 != 0;
}

u8 Cutscene_FadeUpdate(s32 arg0, s32 arg1, f32 arg2) {
    extern Backdrop_u54 *ovl2_D_800a1914;

    if (ovl2_D_800a1914) {
        f32 a = ovl2_D_800a2ec8 * arg2 + (f32)ovl2_D_800a1914->layer->alpha;
        if (a > 255.0f) {
            ovl2_D_800a1914->layer->alpha = 0xFF;
            if (++ovl2_D_800a1918 > 6) {
                return 1;
            }
        } else {
            ovl2_D_800a1914->layer->alpha = (u8)a;
        }
    }
    return 0;
}

void Cutscene_FadeEnd(s32 arg0, void *unused1) {
    extern s32 ovl2_D_800a1914;

    if (ovl2_D_800a1914 != 0) {
        ui_layer_list_remove(arg0, *(s32 *)((s8 *)ovl2_D_800a1914 + 0xC));
        ovl2_D_800a1914 = 0;
        if (!(D_8002e514 & 0x80)) {
            attract_state_word_set_a(8);
        }
    }
}

s32 Cutscene_GetBackdropLayer(void *arg0) {
    return (*(s32 *)((s8 *)(arg0) + (0xC)));
}

f32 Cutscene_GetFadeProgress(void) {
    extern s32 ovl2_D_800a1914;

    f32 var_f4;

    var_f4 = 1.0f;
    if (ovl2_D_800a1914 != 0) {
        var_f4 = 1.0f - ((f32) (s32) (*(u8 *)((s8 *)((*(s32 **)((s8 *)(ovl2_D_800a1914) + (0xC)))) + (0x2F))) / 255.0f);
    }
    return var_f4;
}
