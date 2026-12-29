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

#endif /* RS_TYPES_H */
