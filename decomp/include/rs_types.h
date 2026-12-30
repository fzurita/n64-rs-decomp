/* rs_types.h - Canonical Rogue Squadron engine and gameplay structs. */
#ifndef RS_TYPES_H
#define RS_TYPES_H

#include "types.h"
#include "rs_math.h"

/* Object spatial frame (position, forward, up, velocity) */
typedef struct ObjFrame {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f fwd;
    /* 0x18 */ Vec3f up;
    /* 0x24 */ Vec3f vel;
} ObjFrame; /* sizeof == 0x30 */

/* HOB 3D model scene-graph node */
typedef struct ModelNode {
    /* 0x00 */ F5_PTR_CELL(struct ModelNode) next;
    /* 0x04 */ F5_PTR_CELL(struct ModelNode) prev;
    /* 0x08 */ F5_PTR_CELL(struct ModelNode) parent;
    /* 0x0C */ F5_PTR_CELL(struct ModelNode) child;
    /* 0x10 */ F5_PTR_CELL(void) objects;
    /* 0x14 */ u32 nodeFlags;
    /* 0x18 */ u32 glowFlags;
    /* 0x1C */ f32 local[12];
} ModelNode; /* sizeof == 0x4C */

/* HOB 3D model definition */
typedef struct ModelDef {
    /* 0x00 */ u8 name[16];
    /* 0x10 */ F5_PTR_CELL(void) root;
    /* 0x14 */ F5_PTR_CELL(void) skeleton;
    /* 0x18 */ F5_PTR_CELL(void) lod[4];
    /* 0x28 */ F5_PTR_CELL(void) nodeNames;
    /* 0x2C */ F5_PTR_CELL(void) namedObjs;
    /* 0x30 */ F5_PTR_CELL(void) locators;
    /* 0x34 */ f32 boundingRadius;
    /* 0x38 */ u16 flags;
    /* 0x3A */ s16 refCount;
    /* 0x3C */ s32 blinkFrame;
    /* 0x40 */ u32 reserved40;
    /* 0x44 */ f32 boundRadius;
    /* 0x48 */ f32 radiusSq;
    /* 0x4C */ Vec3f center;
    /* 0x58 */ F5_PTR_CELL(void) shapes;
    /* 0x5C */ Vec3f minB;
    /* 0x68 */ Vec3f maxB;
} ModelDef; /* sizeof == 0x74 */

/* HOB 3D model instance (header + embedded root ModelNode fields + node1 tail) */
typedef struct ModelInst {
    /* 0x00 */ F5_PTR_CELL(ModelDef) def;
    /* 0x04 */ F5_PTR_CELL(void) lodDist;
    /* 0x08 */ u16 flags;
    /* 0x0A */ u8 lod;
    /* 0x0B */ u8 sphereSlot;
    /* 0x0C */ F5_PTR_CELL(void) drawNext;
    /* 0x10 */ F5_PTR_CELL(void) drawPrev;
    /* 0x14 */ F5_PTR_CELL(ModelNode) rootParent;
    /* 0x18 */ F5_PTR_CELL(void) rootNode;
    /* 0x1C */ F5_PTR_CELL(void) rootObjects;
    /* 0x20 */ u32 rootNodeFlags;
    /* 0x24 */ u32 rootGlowFlags;
    /* 0x28 */ f32 local[12];
    /* 0x58 */ u8 node1[0x0C];
    /* 0x64 */ u32 nodeFlags;
} ModelInst; /* sizeof == 0x68 */

/* Core game object record */
typedef struct GameObj {
    /* 0x00 */ u32 handler;
    /* 0x04 */ F5_PTR_CELL(void) data;
    /* 0x08 */ F5_PTR_CELL(void) frame;
    /* 0x0C */ F5_PTR_CELL(void) inst;
    /* 0x10 */ F5_PTR_CELL(void) ai;
    /* 0x14 */ u16 flags;
    /* 0x16 */ u16 id;
    /* 0x18 */ s8 memSlot;
    /* 0x19 */ s8 priority;
} GameObj; /* sizeof == 0x1C */

/* Viewport / camera rendering context */
typedef struct HalView {
    /* 0x00 */ F5_PTR_CELL(void) root;
    /* 0x04 */ F5_PTR_CELL(void) lights;
    /* 0x08 */ F5_PTR_CELL(void) bitmaps;
    /* 0x0C */ F5_PTR_CELL(void) backBitmaps;
    /* 0x10 */ s32 width;
    /* 0x14 */ s32 height;
    /* 0x18 */ s32 centerX;
    /* 0x1C */ s32 centerY;
    /* 0x20 */ f32 fovDeg;
    /* 0x24 */ f32 zNear;
    /* 0x28 */ f32 zFar;
    /* 0x2C */ f32 matrix[12];
} HalView; /* sizeof == 0x5C */

/* OBJ_MSG_DRAW argument block */
typedef struct DrawMsgArgs {
    /* 0x00 */ F5_PTR_CELL(HalView) view;
    /* 0x04 */ F5_PTR_CELL(void) drawList[4];
    /* 0x14 */ F5_PTR_CELL(void) clear;
    /* 0x18 */ Vec3f camPos;
    /* 0x24 */ Vec3f camFwd;
    /* 0x30 */ u8 pad30[0x18];
    /* 0x48 */ F5_PTR_CELL(ModelInst) overlay;
} DrawMsgArgs; /* sizeof == 0x4C */

/* OBJ_MSG_HIT damage message */
typedef struct HitMsg {
    /* 0x00 */ u16 sourceId;
    /* 0x02 */ u16 shooterId;
    /* 0x04 */ u16 type;
    /* 0x06 */ u16 damage;
    /* 0x08 */ F5_PTR_CELL(void) pos;
} HitMsg; /* sizeof == 0x0C */

/* Raycast / collision hit result */
typedef struct WorldHit {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f normal;
    /* 0x18 */ f32 frac;
    /* 0x1C */ f32 dist;
    /* 0x20 */ f32 impact;
    /* 0x24 */ F5_PTR_CELL(const char) partName;
} WorldHit; /* sizeof == 0x28 */

/* Controller state snapshot */
typedef struct PadState {
    /* 0x00 */ u16 buttons;
    /* 0x02 */ s8 stickX;
    /* 0x03 */ s8 stickY;
    /* 0x04 */ u16 status;
} PadState; /* sizeof == 0x06 */

/* Camera mode header */
typedef struct CamMode {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u16 mode;
} CamMode; /* sizeof == 0x08 */

/* Per-player viewport slot */
typedef struct PlayerView {
    /* 0x00 */ s32 flags;
    /* 0x04 */ F5_PTR_CELL(CamMode) cam;
    /* 0x08 */ u8 pad08[0x13C];
} PlayerView; /* sizeof == 0x144 */

/* Global game / mission / save configuration (g_GameInfo) */
typedef struct GameInfo {
    /* 0x00 */ u8 level;
    /* 0x01 */ u8 craft;
    /* 0x02 */ u8 difficulty;
    /* 0x03 */ u8 secondaryWeapon;
    /* 0x04 */ u8 saveSlot;
    /* 0x05 */ u8 controlScheme;
    /* 0x06 */ u8 language;
    /* 0x07 */ char pilotName[4];
    /* 0x0C */ s32 cheatFlags;
    /* 0x10 */ s32 flags;
    /* 0x14 */ u8 demoIndex;
    /* 0x15 */ u8 demoSet;
    /* 0x16 */ u8 inputLocked;
    /* 0x18 */ s32 progressFlags[2];
    /* 0x20 */ u8 volume[3];
    /* 0x23 */ u8 expansionPak;
    /* 0x24 */ u8 rank;
    /* 0x25 */ u8 pad25[0x0B];
    /* 0x30 */ s32 currentLevel;
    /* 0x34 */ u32 reserved34;
    /* 0x38 */ s32 completionTime;
    /* 0x3C */ s32 shotsFired;
    /* 0x40 */ s32 hitCount;
    /* 0x44 */ s16 kills;
    /* 0x46 */ s8 techPickups;
    /* 0x47 */ s8 bonusCount;
} GameInfo; /* sizeof == 0x48 */

/* Player craft runtime state (0x29C B; sits at +0x04 inside 0x2A0-byte PlayerEntry) */
typedef struct CraftVars {
    /* 0x000 */ F5_PTR_CELL(ModelInst) inst;
    /* 0x004 */ Vec3f pos;
    /* 0x010 */ Vec3f fwd;
    /* 0x01C */ Vec3f up;
    /* 0x028 */ Vec3f vel;
    /* 0x034 */ u8 zones[0x80];
    /* 0x0B4 */ u16 craftType;
    /* 0x0B6 */ u16 objId;
    /* 0x0B8 */ s32 player;
    /* 0x0BC */ F5_PTR_CELL(void) shadow;
    /* 0x0C0 */ f32 health;
    /* 0x0C4 */ f32 maxHealth;
    /* 0x0C8 */ f32 crashGrace;
    /* 0x0CC */ f32 yaw;
    /* 0x0D0 */ f32 pitch;
    /* 0x0D4 */ f32 roll;
    /* 0x0D8 */ f32 yawRate;
    /* 0x0DC */ f32 pitchRate;
    /* 0x0E0 */ f32 rollRate;
    /* 0x0E4 */ f32 flipPitchRate;
    /* 0x0E8 */ f32 speed;
    /* 0x0EC */ f32 targetSpeed;
    /* 0x0F0 */ f32 accelStep;
    /* 0x0F4 */ f32 decelStep;
    /* 0x0F8 */ f32 turnScale;
    /* 0x0FC */ f32 bankTurnGain;
    /* 0x100 */ f32 altitude;
    /* 0x104 */ f32 altCeiling;
    /* 0x108 */ f32 hoverHeight;
    /* 0x10C */ f32 hoverSlope;
    /* 0x110 */ f32 rollGain;
    /* 0x114 */ f32 pitchGain;
    /* 0x118 */ f32 yawGain;
    /* 0x11C */ f32 yawImpulse;
    /* 0x120 */ f32 bankLimit;
    /* 0x124 */ f32 pitchLimit;
    /* 0x128 */ f32 deadzoneX;
    /* 0x12C */ f32 deadzoneY;
    /* 0x130 */ f32 pitchRecoverRate;
    /* 0x134 */ f32 levelRate;
    /* 0x138 */ f32 hitRollKick;
    /* 0x13C */ f32 rollImpulse;
    /* 0x140 */ f32 rollImpulseDecay;
    /* 0x144 */ f32 rollImpulseLimit;
    /* 0x148 */ f32 hitPitchKick;
    /* 0x14C */ f32 pitchImpulse;
    /* 0x150 */ f32 pitchImpulseDecay;
    /* 0x154 */ f32 pitchImpulseLimit;
    /* 0x158 */ u16 gunIndex;
    /* 0x15C */ s32 fireMode;
    /* 0x160 */ f32 refireTimer;
    /* 0x164 */ f32 refireDelay;
    /* 0x168 */ f32 refireDelayMulti;
    /* 0x16C */ f32 damageScale;
    /* 0x170 */ f32 secRefireTimer;
    /* 0x174 */ f32 secRefireDelay;
    /* 0x178 */ s32 secondaryType;
    /* 0x17C */ f32 secChargeTimer;
    /* 0x180 */ u16 statusFlags;
    /* 0x184 */ f32 invulnTimer;
    /* 0x188 */ f32 damageTimer;
    /* 0x18C */ f32 explodeTimer;
    /* 0x190 */ f32 boostTimer;
    /* 0x194 */ u32 groundType;
    /* 0x198 */ Vec3f impulse;
    /* 0x1A4 */ Vec3f groundNormal[2];
    /* 0x1BC */ u8 groundNormalValid;
    /* 0x1C0 */ s32 ffHandle;
    /* 0x1C4 */ s32 ffPrio;
    /* 0x1C8 */ s32 cameraMode;
    /* 0x1CC */ u16 attachedList;
    /* 0x1CE */ u8 pad1CE[0x3A];
    /* 0x208 */ u8 scrapeEmitter[0x44];
    /* 0x24C */ u8 scrapeActive;
    /* 0x250 */ f32 orient[12];
    /* 0x280 */ f32 eulerCopy[3];
    /* 0x28C */ u16 reserved28C;
    /* 0x28E */ u16 cockpitId;
    /* 0x290 */ u32 craftSel;
    /* 0x294 */ s32 ctrlSlot;
    /* 0x298 */ s32 ctrlConfig;
} CraftVars; /* sizeof == 0x29C */

/* Active player slot in g_Players[] */
typedef struct PlayerEntry {
    /* 0x000 */ u8 active;
    /* 0x002 */ u16 playerObjId;
    /* 0x004 */ CraftVars craft;
} PlayerEntry; /* sizeof == 0x2A0 */

/* Common header of level .dat actor records (type-specific fields follow at +0x28) */
typedef struct LevelActor {
    /* 0x00 */ u16 baseType;
    /* 0x02 */ u8 noHealth;
    /* 0x03 */ u8 reserved03;
    /* 0x04 */ u16 index;
    /* 0x06 */ u16 objId;
    /* 0x08 */ u32 reserved08;
    /* 0x0C */ u32 reserved0C;
    /* 0x10 */ Vec3f pos;
    /* 0x1C */ Vec3f euler;
} LevelActor; /* sizeof == 0x28 */

/* Named model node rest-pose descriptor returned alongside ModelNode by Model_FindNode */
typedef struct ModelNodeInfo {
    /* 0x00 */ ModelNode node;
    /* 0x4C */ u32 flags;
    /* 0x50 */ Vec3f pivot;
    /* 0x5C */ Vec3f scale;
    /* 0x68 */ f32 rot[4];
    /* 0x78 */ Vec3f offset;
} ModelNodeInfo; /* sizeof == 0x84 */

/* Terrain-projected ground shadow state */
typedef struct Shadow {
    /* 0x000 */ f32 offsSide;
    /* 0x004 */ f32 offsFwd;
    /* 0x008 */ f32 halfWidth;
    /* 0x00C */ f32 halfLength;
    /* 0x010 */ f32 heightShift;
    /* 0x014 */ f32 fadeHeight;
    /* 0x018 */ f32 maxAlpha;
    /* 0x01C */ s16 losTimer;
    /* 0x01E */ s16 alpha;
    /* 0x020 */ u8 hal[0xA8];
    /* 0x0C8 */ u8 prims[0x10];
    /* 0x0D8 */ u8 polys[0xA0];
    /* 0x178 */ f32 verts[9][3];
} Shadow; /* sizeof == 0x1E4 */

/* HAL material slot (g_halMaterials[]) */
typedef struct HalMaterial {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 texture;
    /* 0x04 */ f32 scaleU;
    /* 0x08 */ f32 scaleV;
    /* 0x0C */ u32 blend;
    /* 0x10 */ u32 reserved10;
    /* 0x14 */ char name[16];
} HalMaterial; /* sizeof == 0x24 */

/* HAL texture descriptor */
typedef struct HalTexInfo {
    /* 0x00 */ F5_PTR_CELL(void) mip[8];
    /* 0x20 */ F5_PTR_CELL(void) palette;
    /* 0x24 */ F5_PTR_CELL(char) name;
    /* 0x28 */ u16 width;
    /* 0x2A */ u16 height;
    /* 0x2C */ u8 mipCount;
    /* 0x2D */ u8 alphaPlaneShift;
    /* 0x2E */ u16 flags;
    /* 0x30 */ u32 colourKey;
} HalTexInfo; /* sizeof == 0x34 */

/* 2D font / HUD sprite layer */
typedef struct FontLayer {
    /* 0x00 */ F5_PTR_CELL(struct FontLayer) next;
    /* 0x04 */ F5_PTR_CELL(struct FontLayer) prev;
    /* 0x08 */ u16 cols;
    /* 0x0A */ u16 rows;
    /* 0x0C */ F5_PTR_CELL(u16) tiles;
    /* 0x10 */ F5_PTR_CELL(s16) positions;
    /* 0x14 */ u32 flags;
    /* 0x18 */ f32 x;
    /* 0x1C */ f32 y;
    /* 0x20 */ f32 fog;
    /* 0x24 */ f32 scaleX;
    /* 0x28 */ f32 scaleY;
    /* 0x2C */ u8 rgba[4];
} FontLayer; /* sizeof == 0x30 */

/* Global HAL / display-list / VI context (coldtbl_ptr) */
typedef struct HalCtx {
    /* 0x00 */ s32 width;
    /* 0x04 */ s32 height;
    /* 0x08 */ f32 aspect;
    /* 0x0C */ s32 modeHeight;
    /* 0x10 */ s16 bpp;
    /* 0x14 */ s32 depthBuf;
    /* 0x18 */ s32 mtxBufBase;
    /* 0x1C */ s32 mtxBufEnd;
    /* 0x20 */ s32 maxRingEntries;
    /* 0x24 */ s32 frameFlags;
    /* 0x28 */ u8 aaMode;
    /* 0x29 */ u8 aaModeSaved;
    /* 0x2A */ u8 fbSlotSel;
    /* 0x2B */ u8 interlaceEn;
    /* 0x2C */ u8 dupFbFlag;
    /* 0x2D */ u8 modeCode;
    /* 0x2E */ u8 ditherFilter;
    /* 0x2F */ u8 divotEnable;
    /* 0x30 */ u8 gammaEnable;
    /* 0x31 */ u8 pad31[3];
    /* 0x34 */ u8 clearR;
    /* 0x35 */ u8 clearG;
    /* 0x36 */ u8 clearB;
    /* 0x37 */ u8 pad37;
    /* 0x38 */ u8 clearEn;
    /* 0x39 */ u8 clearColor;
    /* 0x3A */ u8 clearDepth;
    /* 0x3B */ u8 fogR;
    /* 0x3C */ u8 fogG;
    /* 0x3D */ u8 fogB;
    /* 0x40 */ f32 fogNear;
    /* 0x44 */ f32 fogFar;
    /* 0x48 */ s16 clipX0;
    /* 0x4A */ s16 clipY0;
    /* 0x4C */ s16 clipX1;
    /* 0x4E */ s16 clipY1;
    /* 0x50 */ u8 clipR;
    /* 0x51 */ u8 clipG;
    /* 0x52 */ u8 clipB;
    /* 0x53 */ u8 pad53;
    /* 0x54 */ u8 clipRectEnabled;
    /* 0x55 */ u8 clipRectMode;
    /* 0x56 */ u8 clipRectCount;
    /* 0x58 */ s32 frameCount;
    /* 0x5C */ u32 reserved5C;
    /* 0x60 */ u8 curFbIndex;
    /* 0x61 */ u8 ringBank;
    /* 0x62 */ u8 taskWaitState;
    /* 0x63 */ volatile u8 rdpBusy;
    /* 0x64 */ volatile u8 rspTaskActive;
    /* 0x65 */ volatile u8 gfxTaskActive;
    /* 0x66 */ volatile u8 gfxTaskPending;
    /* 0x67 */ volatile u8 rspTaskState;
    /* 0x68 */ u32 reserved68;
    /* 0x6C */ F5_PTR_CELL(void) slots[4];
    /* 0x7C */ u16 maxMat;
    /* 0x80 */ u32 texBuckets;
    /* 0x84 */ s32 sortPoolScale;
    /* 0x88 */ volatile s32 mtxRingAddrs[2];
    /* 0x90 */ volatile u8 sealedFrameReady;
    /* 0x91 */ u8 sealedFrameArmed;
} HalCtx; /* sizeof == 0x94 */

/* Core AI controller record attached at GameObj.ai */
typedef struct AiRec {
    /* 0x000 */ F5_PTR_CELL(void) allocPage;
    /* 0x004 */ u8 allocCount;
    /* 0x005 */ u8 allocSlot;
    /* 0x008 */ u32 moveRaw[0x42];
    /* 0x110 */ s16 moveFlags;
    /* 0x112 */ u8 moveMode;
    /* 0x113 */ u8 reserved113;
    /* 0x114 */ u8 targetRaw[0x24];
    /* 0x138 */ u8 gunsRaw[0x58];
    /* 0x190 */ s32 health;
    /* 0x194 */ s32 maxHealth;
    /* 0x198 */ u16 myId;
    /* 0x19A */ s16 mode;
    /* 0x19C */ F5_PTR_CELL(s32) groupCount;
    /* 0x1A0 */ F5_PTR_CELL(s32) groupCount2;
    /* 0x1A4 */ u8 ownsObject;
    /* 0x1A5 */ u8 applyFlags;
    /* 0x1A6 */ u8 leftByPath;
    /* 0x1A7 */ u8 healthIsValue;
    /* 0x1A8 */ F5_PTR_CELL(void) vars;
} AiRec; /* sizeof == 0x1AC */

/* End-of-mission statistics block (mirrors GameInfo +0x38..+0x47) */
typedef struct MissionStats {
    /* 0x00 */ s32 completionTime;
    /* 0x04 */ s32 shotsFired;
    /* 0x08 */ s32 hitCount;
    /* 0x0C */ s16 kills;
    /* 0x0E */ s8 techPickups;
    /* 0x0F */ s8 bonusCount;
} MissionStats; /* sizeof == 0x10 */

/* Loaded level .dat root directory table (g_LevelActors) */
typedef struct LevelActors {
    /* 0x00 */ u32 numActors;
    /* 0x04 */ F5_PTR_CELL(F5Ptr32) actors;
    /* 0x08 */ u32 numLights;
    /* 0x0C */ F5_PTR_CELL(F5Ptr32) lights;
    /* 0x10 */ u32 numPoints;
    /* 0x14 */ F5_PTR_CELL(F5Ptr32) points;
    /* 0x18 */ u32 numPaths;
    /* 0x1C */ F5_PTR_CELL(F5Ptr32) paths;
    /* 0x20 */ u32 numEvents;
    /* 0x24 */ F5_PTR_CELL(F5Ptr32) events;
    /* 0x28 */ u32 numCameras;
    /* 0x2C */ F5_PTR_CELL(F5Ptr32) cameras;
    /* 0x30 */ u32 numAreas;
    /* 0x34 */ F5_PTR_CELL(F5Ptr32) areas;
    /* 0x38 */ u32 numZones;
    /* 0x3C */ F5_PTR_CELL(F5Ptr32) zones;
    /* 0x40 */ u32 reserved40;
    /* 0x44 */ F5_PTR_CELL(F5Ptr32) names;
} LevelActors; /* sizeof == 0x48 */

/* HAL polygon mesh list node */
typedef struct HalMesh {
    /* 0x00 */ F5_PTR_CELL(struct HalMesh) next;
    /* 0x04 */ F5_PTR_CELL(struct HalMesh) prev;
    /* 0x08 */ F5_PTR_CELL(void) polys;
    /* 0x0C */ u32 numPolys;
} HalMesh; /* sizeof == 0x10 */

/* Renderable HAL object (mesh / sprite list / heightmap, 0x5C B on N64) */
typedef struct HalObject {
    /* 0x00 */ F5_PTR_CELL(struct HalObject) next;
    /* 0x04 */ F5_PTR_CELL(struct HalObject) prev;
    /* 0x08 */ F5_PTR_CELL(struct HalObject) source;
    /* 0x0C */ u32 flags;
    /* 0x10 */ F5_PTR_CELL(void) lights;
    /* 0x14 */ u32 numVerts;
    /* 0x18 */ u32 numNormals;
    /* 0x1C */ f32 fogDist;
    /* 0x20 */ F5_PTR_CELL(void) prims;
    /* 0x24 */ F5_PTR_CELL(void) verts;
    /* 0x28 */ F5_PTR_CELL(void) normals;
    /* 0x2C */ u32 flags2;
    /* 0x30 */ u32 viewStamp;
    /* 0x34 */ F5_PTR_CELL(void) solidDL;
    /* 0x38 */ F5_PTR_CELL(void) transDL;
    /* 0x3C */ s32 dlHead;
    /* 0x40 */ s32 dlTail;
    /* 0x44 */ s32 vtxHead0;
    /* 0x48 */ s32 vtxHead1;
    /* 0x4C */ s32 colHead0;
    /* 0x50 */ s32 colHead1;
    /* 0x54 */ s32 polyHead;
    /* 0x58 */ s32 patchHead;
} HalObject; /* sizeof == 0x5C */

/* Active camera controller record (g_Cameras[viewport][slot]) */
typedef struct Camera {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 type;
    /* 0x04 */ u16 mode;
    /* 0x08 */ s32 slot;
    /* 0x0C */ s32 viewport;
    /* 0x10 */ Vec3f pos;
    /* 0x1C */ f32 euler[3];
    /* 0x28 */ Mat3x4 view;
    /* 0x58 */ Vec3f offset;
    /* 0x64 */ Vec3f offsetAlt;
    /* 0x70 */ F5_PTR_CELL(Mat3x4) follow;
    /* 0x74 */ F5_PTR_CELL(Mat3x4) targetMatrix;
    /* 0x78 */ Vec3f targetOffset;
    /* 0x84 */ Vec3f lerpFrom;
    /* 0x90 */ F5_PTR_CELL(f32) eulerSrc;
    /* 0x94 */ f32 restDist;
    /* 0x98 */ f32 speed;
    /* 0x9C */ f32 maxSpeed;
    /* 0xA0 */ f32 baseSpeed;
    /* 0xA4 */ f32 minDt;
    /* 0xA8 */ f32 blendTimer;
    /* 0xAC */ f32 rollRate;
    /* 0xB0 */ f32 reservedB0;
    /* 0xB4 */ f32 blockedTimer;
    /* 0xB8 */ f32 groundClearance;
    /* 0xBC */ F5_PTR_CELL(struct Camera) blendA;
    /* 0xC0 */ F5_PTR_CELL(struct Camera) blendB;
    /* 0xC4 */ f32 blendTime;
    /* 0xC8 */ f32 blendDuration;
    /* 0xCC */ f32 blendDelay;
    /* 0xD0 */ f32 lookYaw;
    /* 0xD4 */ f32 lookYawMax;
    /* 0xD8 */ f32 orbitYawRate;
    /* 0xDC */ f32 orbitDistRate;
    /* 0xE0 */ f32 lookPitch;
    /* 0xE4 */ f32 lookPitchMin;
    /* 0xE8 */ f32 lookPitchMax;
    /* 0xEC */ f32 respawnTimer;
    /* 0xF0 */ F5_PTR_CELL(const char) respawnRef;
    /* 0xF4 */ u16 targetRef;
} Camera; /* sizeof == 0xF8 */

/* Loaded heightmap world descriptor (world_hmap) */
typedef struct WorldMap {
    /* 0x00 */ F5_PTR_CELL(u16) tileGrid;
    /* 0x04 */ F5_PTR_CELL(void) tiles;
    /* 0x08 */ F5_PTR_CELL(u16) cellHeads;
    /* 0x0C */ F5_PTR_CELL(u16) texTable;
    /* 0x10 */ f32 heightScale;
    /* 0x14 */ Vec3f origin;
    /* 0x20 */ f32 minX;
    /* 0x24 */ f32 maxX;
    /* 0x28 */ f32 sizeX;
    /* 0x2C */ f32 minZ;
    /* 0x30 */ f32 maxZ;
    /* 0x34 */ f32 sizeZ;
    /* 0x38 */ u16 width;
    /* 0x3A */ u16 height;
    /* 0x3C */ Vec3f ambColor;
    /* 0x48 */ F5_PTR_CELL(void) dirLights[4];
} WorldMap; /* sizeof == 0x58 */

/* Frame timing snapshot returned by sample_frame_time_ratios */
typedef struct HalFrameTiming {
    /* 0x00 */ f32 samples[7];
    /* 0x1C */ f32 frameStep;
    /* 0x20 */ f32 sinceLastCall;
    /* 0x24 */ u32 reserved24;
} HalFrameTiming; /* sizeof == 0x28 */

/* Actor query / notification messages */
typedef struct ActorQuery {
    /* 0x00 */ u16 reserved00;
    /* 0x02 */ u16 type;
    /* 0x04 */ s32 health;
} ActorQuery; /* sizeof == 0x08 */

typedef struct ActorNote {
    /* 0x00 */ s32 side;
    /* 0x04 */ u8 pad04[0x14];
    /* 0x18 */ u8 kind;
} ActorNote; /* sizeof == 0x1C */

/* 32-byte craft / wingman event message */
typedef struct CraftEventMsg {
    /* 0x00 */ u8 pad00[0x18];
    /* 0x18 */ s8 kind;
    /* 0x19 */ u8 pad19[7];
} CraftEventMsg; /* sizeof == 0x20 */

#endif /* RS_TYPES_H */
