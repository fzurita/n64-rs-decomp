/* Merged Pure-C TU: ovl0/rs3d/ai_flight_path (36 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s32 type;
    f32 p0;
    f32 p1;
    s32 nameOff;
} PathBranch_800e4d80;
typedef struct {
    u8 pad0[0x50];
    s32 unk50;
    PathBranch_800e4d80 branches[8];
} PathNode_800e4d80;
typedef struct {
    u8 pad0[0x14];
    f32 unk14;
    u8 pad18[0xC];
    PathNode_800e4d80 *cur;
    PathNode_800e4d80 *next;
    u8 pad2C[8];
    s32 unk34;
    u8 pad38[0xCC];
    f32 unk104;
} PathState_800e4d80;
typedef struct {
    u8 pad0[0x1A5];
    s8 unk1A5;
} Ai_800e4d80;
typedef struct {
    f32 x, y, z;
} Vec3_800e4fcc;
typedef struct {
    f32 x, y, z, w;
} Quat_800e4fcc;
typedef struct {
    Vec3_800e4fcc pos;
    Vec3_800e4fcc fwd;
    Vec3_800e4fcc up;
    Vec3_800e4fcc vel;
} ObjBody_800e4fcc;
typedef struct {
    u8 pad0[0x14];
    f32 anglesZ;
    u8 pad18[0x30];
    f32 speed;
    u8 pad4C[0x14];
    f32 maxVariance;
    f32 overrideVar;
    f32 variance;
    f32 varianceRate;
    f32 varianceTime;
    f32 bobStep;
    f32 rollStep;
    f32 bankScale;
    f32 bob;
    f32 bobGoal;
    f32 bobTimer;
    f32 bobT;
    f32 bobDelta;
    f32 bobFrom;
    f32 roll;
    f32 rollGoal;
    f32 rollTimer;
    f32 rollT;
    f32 rollDelta;
    f32 rollFrom;
    Vec3_800e4fcc prevVel;
    Quat_800e4fcc turn;
    f32 turnLimit;
} AiPath_800e4fcc;
typedef struct {
    u8 pad0[0x24];
    f32 length;
} PathDef_800e57c8;
typedef struct {
    u8 pad0[0x24];
    PathDef_800e57c8 *def;
    u8 pad28[0x04];
    f32 paramRate;
    u8 pad30[0x18];
    f32 speed;
    f32 blendFrom;
    f32 targetSpeed;
    f32 blendDelta;
    f32 blendT;
    f32 blendRate;
    f32 maxVariance;
    u8 pad64[0x0C];
    f32 varianceTime;
    u8 pad74[0x80];
    f32 pitchRate;
    f32 pitch;
} AiPath_800e57c8;
typedef struct {
    u8 pad0[0x08];
    AiPath_800e57c8 path;
    u8 pad104[0x0C];
    u16 moveFlags;
    u8 pad112[0x12];
    f32 targetTimer;
    u8 *targetActorName;
    u8 targetMode1;
    u8 targetMode2;
    u8 pad12E[0x6A];
    u16 myId;
    u8 pad19A[0x0B];
    u8 applyFlags;
    u8 leftByPath;
} AiRec_800e57c8;
typedef struct {
    u16 type;
} ActorHead_800e57c8;
typedef struct {
    u16 type;
    u8 pad2[0x26];
    s32 needFlag;
    s32 needCounter;
    s32 needCount;
    s32 counter;
    s32 delta;
    s32 flag;
    s32 flagTo;
} PathEvBase_800e57c8;
typedef struct {
    PathEvBase_800e57c8 base;
    s32 a0;
    f32 a1;
    f32 a2;
    f32 a3;
    f32 a4;
    f32 a5;
} NoteEv_800e57c8;
typedef struct {
    PathEvBase_800e57c8 base;
    f32 value;
    s32 relative;
    f32 time;
} ChangeEv_800e57c8;
typedef struct {
    PathEvBase_800e57c8 base;
    s32 leaveOutcome;
} LeaveEv_800e57c8;
typedef struct {
    PathEvBase_800e57c8 base;
    s32 mode1;
    s32 mode2;
    s32 actorName;
    s32 weapon;
    union {
        s32 i;
        f32 f;
    } damageScale;
} TargetEv_800e57c8;
typedef struct {
    PathEvBase_800e57c8 base;
    f32 time;
    s32 flag;
    s32 flagTo;
    s32 counter;
    s32 count;
} WaitEv_800e57c8;
typedef struct {
    PathEvBase_800e57c8 base;
    s32 up;
    f32 time;
} PitchEv_800e57c8;
typedef struct {
    PathEvBase_800e57c8 base;
    s32 recordOfs;
} RecordEv_800e57c8;
typedef struct {
    union {
        s32 i;
        f32 f;
        u8 *p;
    } a0;
    union {
        s32 i;
        f32 f;
    } a1;
    union {
        f32 w;
        struct {
            u8 b8;
            u8 b9;
            u8 b10;
            u8 b11;
        } b;
    } a2;
    f32 a3;
    f32 a4;
    f32 a5;
    u8 kind;
} AiMsg_800e57c8;
typedef struct {
    f32 x, y, z;
} Vec3_800e5c24;
typedef struct {
    f32 x, y, z, w;
} Quat_800e5c24;
typedef struct {
    f32 m[12];
} Mat_800e5c24;
typedef struct {
    Vec3_800e5c24 pos;
    Vec3_800e5c24 fwd;
    Vec3_800e5c24 up;
    Vec3_800e5c24 vel;
} ObjBody_800e5c24;
typedef struct {
    u8 pad0[8];
    u16 flags;
} ModelInst_800e5c24;
typedef struct {
    u8 pad0[0xC];
    ModelInst_800e5c24 *inst;
} GameObj_800e5c24;
typedef struct {
    f32 param;
    u16 pad4;
    u16 link;
} PathEvEntry_800e5c24;
typedef struct {
    u16 cat;
    u16 actor;
} ActorLink_800e5c24;
typedef struct {
    u8 pad0[0x10];
    Vec3_800e5c24 pos;
    s32 numPoints;
    u8 *points;
    f32 length;
    s32 numEvents;
    PathEvEntry_800e5c24 *events;
    u8 pad30[0x10];
    s32 endCounter;
    s32 endDelta;
    s32 endFlag;
    s32 endFlagTo;
    s32 reversed;
    u8 pad54[0x84];
    s32 linksOfs;
} PathDef_800e5c24;
typedef struct {
    s32 nPoints;
    u8 *points;
    u8 *pointsEnd;
    Vec3_800e5c24 angles;
    Vec3_800e5c24 groundUp;
    PathDef_800e5c24 *def;
    PathDef_800e5c24 *next;
    f32 paramRate;
    f32 param;
    s32 laps;
    f32 groundHeight;
    s32 eventIdx;
    f32 eventParam;
    f32 tangentSmooth;
    f32 speed;
    f32 blendFrom;
    f32 targetSpeed;
    f32 blendDelta;
    f32 blendT;
    f32 blendRate;
    u8 pad60[0x70];
    Vec3_800e5c24 splinePos;
    f32 liftDist;
    f32 liftRoll;
    f32 offsetAngle;
    f32 offsetLen;
    f32 offsetT;
    f32 offsetRate;
    f32 pitchRate;
    f32 pitch;
    u8 waitFlag;
    u8 waitFlagValue;
    u8 waitCounter;
    u8 padFF;
    s32 waitCount;
    f32 waitTime;
} AiPath_800e5c24;
typedef struct {
    u8 pad0[8];
    AiPath_800e5c24 path;
    u16 moveFlags;
    u8 pad112[0x86];
    u16 myId;
    u8 pad19A[0xA];
    s8 ownsObject;
} AiRec_800e5c24;
typedef struct {
    f32 a0;
    u8 pad4[0x14];
    u8 kind;
} AiMsg_800e5c24;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    s16 type;
    u16 damage;
    void *pos;
} HitMsg_800e5c24;
typedef struct {
    u8 pad0[0x0C];
    Vec3_800e5c24 normal;
    u8 pad18[0x10];
} WorldHit_800e5c24;
typedef struct {
    u8 pad0[0x3C];
    void **zones;
} LevelActors_800e5c24;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800e69c4;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat_800e69c4;
typedef struct {
    Vec3_800e69c4 pos;
    Vec3_800e69c4 fwd;
    Vec3_800e69c4 up;
    Vec3_800e69c4 vel;
} ObjBody_800e69c4;
typedef struct {
    u8 pad0[0x10];
    Vec3_800e69c4 pos;
    f32 radius;
} Area_800e69c4;
typedef struct {
    Vec3_800e69c4 goal;
    f32 turnRate;
    f32 curTurnRate;
    f32 speed;
    f32 timer;
    f32 wanderMin;
    f32 wanderVar;
    f32 waitMin;
    f32 waitVar;
    f32 wanderTurn;
    Area_800e69c4 *area;
    u8 turning;
    u8 aligned;
} AiRoam_800e69c4;
typedef struct {
    u8 pad0[8];
    AiRoam_800e69c4 roam;
    u8 pad40[0xD0];
    u16 moveFlags;
    u8 pad112[0x86];
    u16 myId;
} Ai_800e69c4;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_800e6ef4;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat_800e6ef4;
typedef struct {
    Vec3_800e6ef4 pos;
    Vec3_800e6ef4 fwd;
    Vec3_800e6ef4 up;
    Vec3_800e6ef4 vel;
} ObjBody_800e6ef4;
typedef struct {
    u8 pad0[0x10];
    Vec3_800e6ef4 corner;
    u8 pad1C[0x0C];
    Vec3_800e6ef4 size;
} Area_800e6ef4;
typedef struct {
    Vec3_800e6ef4 goal;
    f32 turnRate;
    f32 curTurnRate;
    f32 speed;
    f32 timer;
    f32 wanderMin;
    f32 wanderVar;
    f32 waitMin;
    f32 waitVar;
    f32 wanderTurn;
    Area_800e6ef4 *area;
    u8 turning;
    u8 aligned;
} AiRoam_800e6ef4;
typedef struct {
    u8 pad0[8];
    AiRoam_800e6ef4 roam;
    u8 pad40[0xD0];
    u16 moveFlags;
    u8 pad112[0x86];
    u16 myId;
} Ai_800e6ef4;
typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    f32 x, y, z;
} Vec3_800e78b4;
typedef struct {
    f32 yawSpread;
    f32 pitchSpread;
    f32 range;
    f32 minClear;
    u8 grid[7][3];
} AiSense_800e78b4;
typedef struct {
    f32 x, y, z;
} Vec3_800e84d4;
typedef struct {
    f32 yawSpread;
    f32 pitchSpread;
    f32 range;
    f32 minClear;
    u8 grid[7][3];
} AiSense_800e84d4;
typedef struct {
    f32 x, y, z;
} Vec3_800e8cb0;
typedef struct {
    f32 x, y, z, w;
} Quat_800e8cb0;
typedef struct {
    f32 m[12];
} Mat_800e8cb0;
typedef struct {
    Vec3_800e8cb0 pos;
    Vec3_800e8cb0 fwd;
    Vec3_800e8cb0 up;
    Vec3_800e8cb0 vel;
} ObjBody_800e8cb0;
typedef struct {
    f32 yawSpread;
    f32 pitchSpread;
    f32 range;
    f32 minClear;
    u8 grid[7][3];
} AiSense_800e8cb0;
typedef struct {
    u8 pad0[0x48];
    AiSense_800e8cb0 sense;
    u8 pad6D[0x80];
    u16 blockerId;
} AiChase_800e8cb0;
typedef struct {
    u8 pad0[8];
    AiChase_800e8cb0 chase;
    u8 padFA[0x14];
    u16 moveFlags;
    u8 pad112[0x86];
    u16 myId;
} AiRec_800e8cb0;
typedef struct {
    f32 yawSpread;
    f32 pitchSpread;
    f32 range;
    f32 minClear;
    u8 grid[7][3];
} AiSense_800e97f4;
typedef struct {
    u8 pad0[0x50];
    AiSense_800e97f4 sense;
} Ai_800e97f4;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_u11;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
typedef struct {
    Vec3_u11 pos;
    Vec3_u11 fwd;
    Vec3_u11 up;
    Vec3_u11 vel;
} ObjBody;
typedef struct {
    u8 pad_0[0x8];
    f32 range;
    f32 minClear;
    u8 pad_10[0xA];
    u8 grid_3_1;
    u8 pad_1b[0x35];
} AiSense;
typedef struct {
    Vec3_u11 targetPos;     /* 0x00 (arg0+0x08) */
    Vec3_u11 goal;          /* 0x0C (arg0+0x14) */
    f32 cruiseSpeed;    /* 0x18 */
    f32 maxTurn;        /* 0x1C */
    f32 speed;          /* 0x20 */
    f32 turnRate;       /* 0x24 */
    f32 targetDist;     /* 0x28 */
    f32 escapeSpeed;    /* 0x2C */
    f32 chaseSpeed;     /* 0x30 */
    f32 skill;          /* 0x34 */
    f32 behindTurn;     /* 0x38 */
    f32 speedGoal;      /* 0x3C */
    f32 speedTime;      /* 0x40 */
    f32 speedRate;      /* 0x44 */
    u8 pad_48[0x28];    /* 0x48..0x6F (sense @ +0x48) */
    Vec3_u11 escapePoint;   /* 0x70 */
    f32 escapeTime;     /* 0x7C */
    f32 escapePitch;    /* 0x80 */
    f32 escapeYaw;      /* 0x84 */
    f32 escapeClear;    /* 0x88 */
    f32 escapeTimer;    /* 0x8C */
    s16 sameDirCount;   /* 0x90 */
    s16 newDirCount;    /* 0x92 */
    s8 escapeDir;       /* 0x94 */
    s8 lastDir;         /* 0x95 */
    u8 escaping;        /* 0x96 */
    u8 pad_97[0x1];     /* 0x97 */
    ObjBody idleTarget; /* 0x98..0xC7 (arg0+0xA0..0xCF) */
    Vec3_u11 areaPos;       /* 0xC8 */
    Vec3_u11 areaCentre;    /* 0xD4 */
    Vec3_u11 areaSize;      /* 0xE0 */
    s16 areaType;       /* 0xEC */
    u8 pad_ee[0x2];     /* 0xEE */
    u16 blockerId;      /* 0xF0 */
    s16 returning;      /* 0xF2 */
    f32 straightTime;   /* 0xF4 */
    f32 lastGoalDist;   /* 0xF8 */
    f32 escapeHold;     /* 0xFC */
    f32 closeTimer;     /* 0x100 */
} AiChase;
typedef struct {
    u8 pad_0[0x8];
    AiChase chase;
    u8 pad_10c[0x8C];
    u16 myId; /* 0x198 */
} AiRec;
typedef struct {
    u8 pad_0[0xC];
    void **inst;
    u8 pad_10[0x4];
    u16 flags; /* 0x14 */
} GameObj;
typedef struct {
    u8 pad_0[0x48];
    f32 radiusSq;
} ModelDef;
typedef struct {
    u16 flags;
    u8 pad_2[0x6];
    s32 slot;
} Camera;
typedef struct {
    u16 sourceId;
    u16 shooterId;
    u16 type;
    u16 damage;
    void *pos;
} ObjHitMsg;
typedef struct {
    u16 a0;
    u16 a2;
    u8 pad[0x14];
    s8 kind;
    u8 pad2[0x3];
} AiNoteMsg;
typedef struct {
    u8 pad0[0x10];
    Vec3 pos;
    s32 numPoints;
    Vec3 *points;
    f32 length;
    s32 numEvents;
    f32 *events;
} PathActor;
typedef struct {
    s32 nPoints;
    Vec3 *points;
    Vec3 *pointsEnd;
    Vec3 angles;
    Vec3 groundUp;
    PathActor *def;
    void *next;
    f32 paramRate;
    f32 param;
    s32 laps;
    f32 groundHeight;
    s32 eventIdx;
    f32 eventParam;
    f32 tangentSmooth;
    f32 speed;
    f32 unk4C;
    f32 targetSpeed;
    u8 pad54[0xC];
    f32 maxVariance;
    f32 varianceOverride;
    f32 variance;
    f32 varianceRate;
    f32 varianceTime;
    f32 bobStep;
    f32 rollStep;
    f32 bobTimer;
    f32 bob;
    f32 bobGoal;
    f32 bobDelta;
    u8 pad8C[4];
    f32 rollTimer;
    u8 pad94[4];
    f32 roll;
    f32 rollGoal;
    f32 rollDelta;
    u8 padA4[4];
    f32 unkA8;
    u8 padAC[4];
    Vec3 prevVel;
    u8 turn[0x10];
    f32 turnLimit;
    Vec3 prevPos;
    f32 liftDist;
    f32 liftRoll;
    u8 padE4[4];
    s32 unkE8;
    u8 padEC[8];
    s32 unkF4;
    s32 unkF8;
    u8 waitFlag;
    u8 padFD;
    u8 waitCounter;
    u8 padFF[5];
    f32 waitTime;
} AiPath;
typedef struct {
    u8 pad0[2];
    u8 type;
    u8 pad3[0xD];
    Vec3 pos;
    f32 radius;
    u8 pad20[8];
    Vec3 size;
} AreaActorFull;
typedef struct {
    f32 yawSpread;
    f32 pitchSpread;
    f32 range;
    f32 minClear;
    u8 grid[7][3];
    u8 pad25[3];
} AiSenseFull;
typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
} ObjBodyFull;
typedef struct {
    Vec3 targetPos;
    Vec3 goal;
    f32 cruiseSpeed;
    f32 maxTurn;
    f32 speed;
    f32 turnRate;
    f32 targetDist;
    f32 escapeSpeed;
    f32 chaseSpeed;
    f32 skill;
    f32 behindTurn;
    f32 speedGoal;
    f32 speedTime;
    f32 speedRate;
    AiSenseFull sense;
    Vec3 escapePoint;
    f32 escapeTime;
    f32 escapePitch;
    f32 escapeYaw;
    f32 escapeClear;
    f32 escapeTimer;
    s16 sameDirCount;
    s16 newDirCount;
    s8 escapeDir;
    s8 lastDir;
    s8 escaping;
    u8 pad97;
    ObjBodyFull idleTarget;
    Vec3 areaPos;
    Vec3 areaCentre;
    Vec3 areaSize;
    s16 areaType;
    u16 padEE;
    u16 blockerId;
    s16 returning;
    f32 straightTime;
    f32 lastGoalDist;
    f32 escapeHold;
    f32 closeTimer;
    u8 pad104[4];
} AiChaseFull;
typedef struct {
    s32 nPoints;
    Vec3 *points;
    Vec3 *pointsEnd;
    Vec3 angles;
    Vec3 groundUp;
    PathActor *def;
    void *next;
    f32 paramRate;
    f32 param;
    s32 laps;
    f32 groundHeight;
    s32 eventIdx;
    f32 eventParam;
    f32 tangentSmooth;
    f32 speed;
    f32 blendFrom;
    f32 targetSpeed;
    f32 blendDelta;
    f32 blendT;
    f32 blendRate;
    f32 maxVariance;
    f32 varianceOverride;
    f32 variance;
    f32 varianceRate;
    f32 varianceTime;
    f32 bobStep;
    f32 rollStep;
    f32 bankScale;
    f32 bob;
    f32 bobGoal;
    f32 bobTimer;
    f32 bobT;
    f32 bobDelta;
    f32 bobFrom;
    f32 roll;
    f32 rollGoal;
    f32 rollTimer;
    f32 rollT;
    f32 rollDelta;
    f32 rollFrom;
    Vec3 prevVel;
    f32 turn[4];
    f32 turnLimit;
    Vec3 splinePos;
    f32 liftDist;
    f32 liftRoll;
    f32 offsetAngle;
    f32 offsetLen;
    f32 offsetT;
    f32 offsetRate;
    f32 pitchRate;
    f32 pitch;
    u8 waitFlag;
    u8 waitFlagValue;
    u8 waitCounter;
    u8 padFF;
    s32 waitCount;
    f32 waitTime;
} AiPathFull;
typedef struct {
    Vec3 goal;
    f32 turnRate;
    f32 curTurnRate;
    f32 speed;
    f32 wanderTimer;
    f32 wanderAngle;
    f32 wanderAngleVar;
    f32 wanderPeriod;
    f32 wanderPeriodVar;
    f32 wanderTurnRate;
    s32 area;
    s8 turning;
    s8 aligned;
    u8 pad36[2];
} AiRoamFull;
typedef struct {
    u8 pad0[8];
    union {
        AiPathFull path;
        AiRoamFull roam;
        AiChaseFull chase;
    } move;
    u16 moveFlags;
    u8 moveMode;
    u8 pad113[0x85];
    u16 myId;
} AiMoveRec;
typedef struct {
    u8 pad0[8];
    AiPath path;
    u8 pad110[2];
    s8 moveMode;
    u8 pad113[0x85];
    u16 myId;
} AiRec_u13;
typedef struct {
    u8 pad0[0x10];
    u8 unk10[0xC];
    s32 unk1C;
    u8 *unk20;
    f32 unk24;
    s32 unk28;
    f32 *unk2C;
} Path_800eb1fc;
typedef struct {
    s32 unk0;
    u8 *unk4;
    u8 *unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    f32 unk1C;
    s32 unk20;
    Path_800eb1fc *unk24;
    s32 unk28;
    f32 unk2C;
    f32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    s32 unk4C;
    f32 unk50;
    u8 pad54[0xA0];
    s32 unkF4;
    s32 unkF8;
    s8 unkFC;
    s8 padFD;
    s8 unkFE;
    s8 padFF;
    u8 pad100[4];
    s32 unk104;
} Sub_800eb1fc;
typedef struct {
    u8 pad0[8];
    Sub_800eb1fc sub;
    u8 pad110[2];
    s8 unk112;
    u8 pad113[0x85];
    u16 unk198;
} Obj_800eb1fc;
typedef struct { f32 m[3][4]; } Mat34;
typedef struct {
    u8 pad0[0x24];
    f32 vx;
    f32 vy;
    f32 vz;
} Inst_800eb8f0;
typedef struct {
    u8 pad0[0x198];
    u16 unk198;
} Obj_800eb8f0;
typedef struct {
    u16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
} Msg5_800eb8f0;
typedef struct {
    s32 ptr;
    char name[0x20];
} Anim24;
typedef struct { s32 f0; u8 pad[0x20]; } ElemBA;
typedef struct {
    void (*cb)(void);
    union {
        f32 timer;
        struct {
            u8 flagIdx;
            u8 flagVal;
            u8 cntIdx;
            u8 cntOp;
        } cond;
    } u;
    s32 cntVal;
    u8 mode;
    u8 suppressed;
    u8 active;
    u8 padF;
} Slot_800ebb90;
typedef struct { u8 pad[0xE]; s8 fE; u8 fF; } ElemCF4;
typedef struct {
    s32 unk0;
    s8 unk4;
    s8 unk5;
    s8 unk6;
    u8 unk7;
    s32 unk8;
    s8 unkC;
    s8 unkD;
    u8 unkE;
    u8 unkF;
} Slot_800ebd1c;
typedef struct {
    s32 f0;
    f32 f4;
    u8 pad[4];
    s8 fC;
    s8 fD;
    u8 fE;
    u8 fF;
} Defer10;

extern s32 g_GameCounters[];
extern u8 g_ScriptFlags[];
extern LevelActors_800e5c24 *g_TrigGrid;
extern Camera *g_ViewCamera;
extern u16 g_ObjListSolid;

extern void Ai_GetChoice(void *, s32, void *);
extern void Ai_GetRandomChoice(void *, void *);
extern float fabsf(float);
extern s32 Rand_Next(void);
extern void quat_slerp_step(Quat_800e4fcc *, Quat_800e4fcc *, f32, Quat_800e4fcc *);
extern f32 float_fmod_wrap(f32, f32);
extern f32 math_acos_via_asin_complement(f32);
extern f32 __cosf(f32);
extern void ai_set_weapon_rate_scale(AiRec_800e57c8 *, s32);
extern f32 math_scalar_util(f32);
extern void sincos_rotate_buffer_scaled(Mat_800e5c24 *, f32);
extern void rot_matrix_angle_neg_call(Mat_800e5c24 *, f32);
extern void hal_MtxSetRotZ(Mat_800e5c24 *, f32);
extern f32 __sinf(f32);
extern void Camera_SplineLookAtEx(AiPath_800e5c24 *, Vec3_800e5c24 *, Vec3_800e5c24 *, Vec3_800e5c24 *, f32, f32, f32);
extern f32 World_GetHeight(f32, f32, void *, void *);
extern f32 World_GetHeightEx(f32, f32, void *, WorldHit_800e5c24 *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern f32 AiMove_AvoidTerrain(Vec3_800e8cb0 *, Vec3_800e8cb0 *, u16, u16 *, f32, f32, f32 *, Vec3_800e8cb0 *, u8, u8 *);
extern void pose_orthonormalize_clamp(ObjBody *);
extern ObjBody *Player_GetFrame(s32);
extern ObjBody *Player_GetFrame2(s32);
extern u16 Player_GetObjId(s32);
extern f32 math_scalar_util_1(f32, f32);
extern s32 Weapon_FindTargetNear(void *, u16, f32, u16, s32, s32);
extern void name_table_entry_walk(char *, const char *);
extern s32 string_compare_strlen_bound(const char *, const char *);
extern s32 asset_load_file(const char *);
extern void asys_Relocate(s32);
extern s32 asys_Init(void);
extern s32 heap_free();

static inline u8 check_flag_800e4d80(Ai_800e4d80 *arg0, s32 idx) {
    extern u8 Ai_ReturnFalse(Ai_800e4d80 *, s32);

    if (idx == 0) {
        return 1;
    }
    if (idx < 0x81) {
        return g_ScriptFlags[idx - 1] != 0;
    }
    return Ai_ReturnFalse(arg0, idx);
}

u8 ai_path_select_next_branch(Ai_800e4d80 *arg0, PathState_800e4d80 *arg1) {
    extern PathNode_800e4d80 *Actor_Find(void *);

    u8 nameBuf[0x40];
    PathBranch_800e4d80 *b;
    s32 i;

    b = arg1->cur->branches;
    i = 0;
    while (i < 8) {
        PathNode_800e4d80 *cur = arg1->cur;
        void *target = (u8 *)cur + b->nameOff;

        switch (b->type) {
        case 1:
            if (arg1->unk34 <= (s32)b->p0) {
                arg1->next = arg1->cur;
                return 1;
            }
            break;
        case 2:
            if (check_flag_800e4d80(arg0, (s32)b->p0) == (u32)(s32)b->p1) {
                Ai_GetChoice(target, 0, nameBuf);
                arg1->next = Actor_Find(nameBuf);
                arg1->unk34 = 0;
                return 1;
            }
            break;
        case 3:
            if ((s32)b->p0 > 0 && g_GameCounters[(s32)b->p0 - 1] >= (s32)b->p1) {
                Ai_GetChoice(target, 0, nameBuf);
                arg1->next = Actor_Find(nameBuf);
                arg1->unk34 = 0;
                return 1;
            }
            break;
        case 4:
            Ai_GetRandomChoice(target, nameBuf);
            arg1->next = Actor_Find(nameBuf);
            arg1->unk34 = 0;
            return 1;
        case 5:
            Ai_GetChoice(target, 0, nameBuf);
            arg1->next = Actor_Find(nameBuf);
            arg1->unk34 = 0;
            return 1;
        case 6:
            if ((s32)b->p0 == 1) {
                arg0->unk1A5 = 1;
            }
            return 0;
        case 7:
            Ai_GetChoice(target, 0, nameBuf);
            arg1->next = Actor_Find(nameBuf);
            arg1->unk34 = 0;
            arg1->unk104 = b->p0;
            if (arg1->next->unk50 == 1) {
                arg1->unk14 += 180.0f;
            }
            return 1;
        default:
            arg1->next = cur;
            return 1;
        }
        b++;
        i++;
    }
    arg1->next = arg1->cur;
    return 1;
}

void ai_path_update_turbulence(void *arg0, AiPath_800e4fcc *p, ObjBody_800e4fcc *body, f32 dt) {
    extern double fabs(double);
    extern void hal_VecCross(Vec3_800e4fcc *, Vec3_800e4fcc *, Vec3_800e4fcc *);
    extern void quat_rotate_vector(Quat_800e4fcc *, Vec3_800e4fcc *, Vec3_800e4fcc *);
    extern void quat_from_cardinal_axis_angle(Quat_800e4fcc *, s32, f32);
    extern void quat_from_unit_axis_angle(Quat_800e4fcc *, Vec3_800e4fcc *, f32);
    extern f32 vec3_length(Vec3_800e4fcc *);
    extern f32 hal_VecNormalize(Vec3_800e4fcc *);
    extern f32 three_component_dot_product(Vec3_800e4fcc *, Vec3_800e4fcc *);
    extern void basis_orthonormalize(ObjBody_800e4fcc *);

    Quat_800e4fcc q;
    Vec3_800e4fcc d;
    Vec3_800e4fcc bob;
    Vec3_800e4fcc dv;
    Vec3_800e4fcc vel;
    f32 goal;

    if (p->maxVariance != 0.0f || p->overrideVar != 0.0f || p->variance != 0.0f) {
        if (p->overrideVar != 0.0f) {
            goal = p->overrideVar;
        } else {
            goal = p->maxVariance;
        }
    if (p->variance != goal) {
        if (p->varianceRate == 0.0f) {
            if (p->varianceTime != 0.0f) {
                p->varianceRate = fabs(goal - p->variance) / p->varianceTime;
            } else {
                p->varianceRate = 100000.0f;
            }
        }
        if (p->variance < goal) {
            p->variance += p->varianceRate * dt;
            if (p->variance > goal - 0.01f) {
                p->variance = goal;
                p->varianceRate = 0.0f;
            }
        } else {
            p->variance -= p->varianceRate * dt;
            if (p->variance < goal + 0.01f) {
                p->variance = goal;
                p->varianceRate = 0.0f;
            }
        }
    }

    p->bobTimer -= dt;
    if (p->bobTimer <= 0.0f) {
        f32 step;
        p->bobTimer = 120.0f;
        step = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 160.0f) + 0.10000000149011612;
        if (p->bobDelta > 0.0f) {
            p->bobGoal -= step;
            if (p->bobGoal < 0.0f) {
                p->bobGoal = 0.0f;
            }
        } else {
            p->bobGoal += step;
            if (p->bobGoal > 1.0f) {
                p->bobGoal = 1.0f;
            }
        }
        p->bobT = 0.0f;
        p->bobFrom = p->bob;
        p->bobDelta = p->bobGoal - p->bobFrom;
    }
    if (p->bob != p->bobGoal) {
        p->bobT += p->bobStep * (p->speed * 0.25f);
        if (p->bobT >= 1.0f) {
            p->bob = p->bobGoal;
            p->bobTimer = 0.0f;
        } else {
            p->bob = p->bobFrom + (1.0f - __cosf(p->bobT * 3.1415927f)) * 0.5f * p->bobDelta;
        }
    } else {
        p->bobTimer = 0.0f;
    }

    p->rollTimer -= dt;
    if (p->rollTimer <= 0.0f) {
        f32 delta;
        f32 end;
        f32 ten = 10.0f;
        p->rollTimer = 120.0f;
        if (p->rollDelta < 0.0f) {
            delta = fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 0.3764706f) + ten;
        } else {
            delta = -(fabs(((f32)(Rand_Next() & 0x7F) - 64.0f) / 0.3764706f) + ten);
        }
        delta *= p->speed * 0.25f;
        p->rollGoal = float_fmod_wrap(p->roll + delta + 360.0f, 360.0f);
        p->rollT = 0.0f;
        p->rollFrom = p->roll;
        delta = fabsf(p->rollGoal - p->rollFrom);
        if (delta > 180.0f) {
            delta = 360.0f - delta;
        }
        end = float_fmod_wrap(p->rollFrom + delta, 360.0f);
        if (end < p->rollGoal - 1.0f || end > p->rollGoal + 1.0f) {
            delta = -delta;
        }
        p->rollDelta = delta;
    }
    if (p->roll != p->rollGoal) {
        p->rollT += p->rollStep;
        if (p->rollT >= 1.0f) {
            p->roll = p->rollGoal;
            p->rollTimer = 0.0f;
        } else {
            p->roll = p->rollFrom + (1.0f - __cosf(p->rollT * 3.1415927f)) * 0.5f * p->rollDelta;
        }
    } else {
        p->rollTimer = 0.0f;
    }
    p->roll = float_fmod_wrap(p->roll, 360.0f);

    bob.x = 0.0f;
    bob.y = __cosf(p->bob * 3.1415927f) * p->variance * 0.25f;
    {
        f32 bank = p->anglesZ * (p->bankScale * (p->speed * 0.25f));
        if (bank < 90.0f) {
            bob.y *= __cosf(bank * 0.017453292f);
        } else {
            bob.y = 0.0f;
        }
    }
    bob.y *= p->speed * 0.25f;
    bob.z = 0.0f;
    quat_from_unit_axis_angle(&q, &body->fwd, -p->roll);
    quat_rotate_vector(&q, &bob, &d);
    body->pos.x += d.x;
    body->pos.y += d.y;
    body->pos.z += d.z;

    vel.x = body->vel.x + d.x;
    vel.y = body->vel.y + d.y;
    vel.z = body->vel.z + d.z;
    dv.x = vel.x - p->prevVel.x;
    dv.y = vel.y - p->prevVel.y;
    dv.z = vel.z - p->prevVel.z;
    p->prevVel.x = vel.x;
    p->prevVel.y = vel.y;
    p->prevVel.z = vel.z;
    if (vec3_length(&vel) > 0.00001f && vec3_length(&dv) > 0.00001f) {
        Vec3_800e4fcc axis;
        Quat_800e4fcc t;
        Quat_800e4fcc s;
        f32 a;

        hal_VecNormalize(&vel);
        hal_VecNormalize(&dv);
        hal_VecCross(&axis, &dv, &body->fwd);
        a = math_acos_via_asin_complement(three_component_dot_product(&vel, &body->fwd)) * 57.29578f;
        a *= p->speed * 0.25f;
        quat_from_unit_axis_angle(&t, &axis, -a);
        if (a > p->turnLimit) {
            quat_slerp_step(&p->turn, &t, p->turnLimit / a, &s);
            t = s;
        }
        p->turn = t;
        quat_rotate_vector(&t, &body->fwd, &dv);
        body->fwd = dv;
        quat_rotate_vector(&t, &body->up, &dv);
        body->up = dv;
        basis_orthonormalize(body);
    }
    } else {
        quat_from_cardinal_axis_angle(&p->turn, 2, 0.0f);
        p->prevVel.x = 0.0f;
        p->prevVel.y = 0.0f;
        p->prevVel.z = 0.0f;
    }
}

static inline u8 test_flag_800e57c8(AiRec_800e57c8 *ai, s32 flag) {
    extern u8 Ai_ReturnFalse(AiRec_800e57c8 *, s32);

    if (flag < 0x81) {
        return g_ScriptFlags[flag - 1] != 0;
    }
    return Ai_ReturnFalse(ai, flag);
}

u8 ai_path_trigger_event(AiRec_800e57c8 *arg0, void *arg1) {
    extern s32 actor_send_msg(u16, s32, AiMsg_800e57c8 *);
    extern AiMsg_800e57c8 g_AiPathEventMsg;

    AiMsg_800e57c8 m;
    PathEvBase_800e57c8 *ev = (PathEvBase_800e57c8 *)arg1;

    if (ev->needFlag != 0 && test_flag_800e57c8(arg0, ev->needFlag) == 0) {
        return 0;
    }
    if (ev->needCounter != 0 && g_GameCounters[ev->needCounter - 1] < ev->needCount) {
        return 0;
    }
    if (ev->flag != 0) {
        g_ScriptFlags[ev->flag - 1] = (u8)ev->flagTo;
    }
    if (ev->counter != 0) {
        g_GameCounters[ev->counter - 1] += ev->delta;
    }

    switch (((ActorHead_800e57c8 *)arg1)->type) {
    case 0x1A: {
        NoteEv_800e57c8 *e = (NoteEv_800e57c8 *)arg1;
        m.kind = 0;
        m.a0.i = e->a0;
        m.a1.f = e->a1;
        m.a2.w = e->a2;
        m.a3 = e->a3;
        m.a4 = e->a4;
        m.a5 = e->a5;
        actor_send_msg(arg0->myId, 9, &m);
        break;
    }
    case 0x1B: {
        ChangeEv_800e57c8 *e = (ChangeEv_800e57c8 *)arg1;
        if (!(arg0->moveFlags & 0x20)) {
            AiPath_800e57c8 *p = &arg0->path;
            if (e->relative != 0) {
                p->targetSpeed = p->speed * e->value;
            } else {
                p->targetSpeed = e->value;
            }
            if (p->targetSpeed <= 0.0f) {
                p->targetSpeed = 0.1f;
            }
            p->blendFrom = p->speed;
            p->blendDelta = p->targetSpeed - p->speed;
            if (p->blendDelta != 0.0f) {
                p->blendT = 0.0f;
                if (e->time > 0.0f) {
                    p->blendRate = 1.0f / e->time;
                } else {
                    p->speed = p->targetSpeed;
                    p->paramRate = p->speed / p->def->length;
                }
            }
        }
        break;
    }
    case 0x1C: {
        if (!(arg0->moveFlags & 0x20)) {
            ChangeEv_800e57c8 *e = (ChangeEv_800e57c8 *)arg1;
            if (e->relative == 0) {
                arg0->path.maxVariance = e->value * 0.25f;
            } else {
                arg0->path.maxVariance *= e->value * 0.25f;
            }
            arg0->path.varianceTime = e->time;
        }
        break;
    }
    case 0x1D: {
        LeaveEv_800e57c8 *e = (LeaveEv_800e57c8 *)arg1;
        if (e->leaveOutcome != 0) {
            arg0->applyFlags = 1;
        }
        arg0->leftByPath = 1;
        break;
    }
    case 0x20: {
        TargetEv_800e57c8 *e = (TargetEv_800e57c8 *)arg1;
        u8 *name;
        arg0->targetMode1 = (u8)e->mode1;
        arg0->targetMode2 = (u8)e->mode2;
        ai_set_weapon_rate_scale(arg0, e->damageScale.i);
        name = (u8 *)((u32)e->actorName + (u32)arg1);
        if (*name == 0 || *name == '-') {
            arg0->targetActorName = NULL;
        } else {
            arg0->targetActorName = name;
        }
        arg0->targetTimer = 0.0f;
        m.kind = 4;
        m.a0.i = e->weapon;
        m.a1.f = e->damageScale.f;
        actor_send_msg(arg0->myId, 9, &m);
        break;
    }
    case 0x22: {
        if (!(arg0->moveFlags & 0x20)) {
            WaitEv_800e57c8 *e = (WaitEv_800e57c8 *)arg1;
            m.kind = 1;
            m.a0.f = e->time;
            if (e->flag != 0 && (s32)g_ScriptFlags[e->flag - 1] == e->flagTo) {
                m.a2.b.b9 = 0;
                m.a2.b.b10 = 0;
            } else {
                m.a2.b.b9 = (u8)e->flag;
                m.a2.b.b10 = (u8)e->flagTo;
            }
            if (e->counter != 0 && g_GameCounters[e->counter - 1] >= e->count) {
                m.a2.b.b8 = 0;
                m.a1.i = 0;
            } else {
                m.a2.b.b8 = (u8)e->counter;
                m.a1.i = e->count;
            }
            if (m.a0.f != 0.0f || m.a2.b.b8 != 0 || m.a2.b.b9 != 0) {
                actor_send_msg(arg0->myId, 9, &m);
            }
        }
        break;
    }
    case 0x23: {
        PitchEv_800e57c8 *e = (PitchEv_800e57c8 *)arg1;
        if (e->up != 0) {
            arg0->path.pitchRate = 1.0f / e->time;
            arg0->path.pitch = 0.0f;
        } else {
            arg0->path.pitchRate = -1.0f / e->time;
            arg0->path.pitch = 1.0f;
        }
        break;
    }
    case 0x4E: {
        RecordEv_800e57c8 *e = (RecordEv_800e57c8 *)arg1;
        g_AiPathEventMsg.kind = 7;
        g_AiPathEventMsg.a0.p = (u8 *)((u32)e->recordOfs + (u32)arg1);
        return 1;
    }
    }
    return 0;
}

#define FOLLOW_GROUND_800E5C24(sp_, body_, normal_, dt_) { \
    Vec3_800e5c24 v_; \
    Quat_800e5c24 q_; \
    f32 a_ = math_acos_via_asin_complement(three_component_dot_product(&(sp_)->groundUp, (normal_))) * 57.29578f; \
    if (a_ > 0.0001f) { \
        f32 limit_ = (dt_) * 30.0f; \
        if (a_ > limit_) { \
            a_ = limit_; \
        } \
        hal_VecCross(&v_, &(sp_)->groundUp, (normal_)); \
        drive_trig_pair_step(&q_, &v_, a_); \
        quat_rotate_vector(&q_, &(sp_)->groundUp, &v_); \
        (sp_)->groundUp = v_; \
    } else { \
        (sp_)->groundUp = *(normal_); \
    } \
    a_ = math_acos_via_asin_complement(three_component_dot_product(&(sp_)->groundUp, &(body_)->up)) * 57.29578f; \
    if (a_ > 0.0001f) { \
        hal_VecCross(&v_, &(body_)->up, &(sp_)->groundUp); \
        drive_trig_pair_step(&q_, &v_, a_); \
        quat_rotate_vector(&q_, &(body_)->fwd, &v_); \
        (body_)->fwd = v_; \
        quat_rotate_vector(&q_, &(body_)->up, &v_); \
        (body_)->up = v_; \
    } \
}
s32 ai_path_update(AiRec_800e5c24 *ai, f32 dt) {
    extern void hal_VecCross(Vec3_800e5c24 *, Vec3_800e5c24 *, Vec3_800e5c24 *);
    extern void quat_rotate_vector(Quat_800e5c24 *, Vec3_800e5c24 *, Vec3_800e5c24 *);
    extern void drive_trig_pair_step(Quat_800e5c24 *, Vec3_800e5c24 *, f32);
    extern void quat_from_unit_axis_angle(Quat_800e5c24 *, Vec3_800e5c24 *, f32);
    extern f32 hal_VecNormalize(Vec3_800e5c24 *);
    extern f32 three_component_dot_product(Vec3_800e5c24 *, Vec3_800e5c24 *);
    extern void actor_send_msg(u16, s32, void *);
    extern GameObj_800e5c24 *Obj_Get(u16);
    extern ObjBody_800e5c24 *Obj_GetFrame(u16);
    extern void Camera_SplineLookAt(AiPath_800e5c24 *, Vec3_800e5c24 *, Vec3_800e5c24 *, Vec3_800e5c24 *, f32);
    extern AiMsg_800e5c24 g_AiPathEventMsg;
    extern s32 g_HeightCache;

    Mat_800e5c24 m;
    Vec3_800e5c24 prev;
    AiMsg_800e5c24 msg;
    AiPath_800e5c24 *sp = &ai->path;
    ObjBody_800e5c24 *body = Obj_GetFrame(ai->myId);
    u8 holding = 0;
    u8 eventFired = 0;

    prev = sp->splinePos;

    if (sp->waitTime != 0.0f || sp->waitFlag != 0 || sp->waitCounter != 0) {
        if (sp->waitTime > 0.0f) {
            sp->waitTime -= dt;
            if (sp->waitTime > 0.0f) {
                holding = 1;
                goto after_advance;
            }
            sp->waitTime = 0.0f;
        }
        if (sp->waitFlag != 0 && g_ScriptFlags[sp->waitFlag - 1] != sp->waitFlagValue) {
            holding = 1;
            goto after_advance;
        }
        if (sp->waitCounter != 0 && g_GameCounters[sp->waitCounter - 1] < sp->waitCount) {
            holding = 1;
            goto after_advance;
        }
        if (ai->moveFlags & 2) {
            sp->waitCounter = 0;
            sp->waitFlag = 0;
            msg.kind = 3;
            actor_send_msg(ai->myId, 9, &msg);
        }
    }

    if (sp->speed != sp->targetSpeed) {
        sp->blendT += sp->blendRate * dt;
        if (sp->blendT >= 1.0f) {
            sp->speed = sp->targetSpeed;
        } else {
            sp->speed = sp->blendFrom + __sinf(sp->blendT * 3.1415927f * 0.5f) * sp->blendDelta;
        }
        sp->paramRate = sp->speed / sp->def->length;
        if (ai->moveFlags & 1) {
            msg.kind = 2;
            msg.a0 = sp->speed;
            actor_send_msg(ai->myId, 9, &msg);
        }
    }

    sp->param += sp->paramRate * dt;
    if (sp->param > 1.0f) {
        PathDef_800e5c24 *def = sp->def;
        f32 roll;
        sp->laps++;
        if (def->endCounter != 0) {
            g_GameCounters[def->endCounter - 1] += def->endDelta;
        }
        if (def->endFlag != 0) {
            g_ScriptFlags[def->endFlag - 1] = (u8)def->endFlagTo;
        }
        if (!ai_path_select_next_branch(ai, sp)) {
            ai->ownsObject = 1;
            return 0;
        }
        sp->param = ((sp->param - 1.0f) / sp->paramRate) * (sp->speed / sp->next->length);
        sp->paramRate = sp->speed / sp->next->length;
        sp->def = sp->next;
        sp->next = NULL;
        sp->nPoints = sp->def->numPoints;
        sp->points = sp->def->points;
        sp->pointsEnd = sp->def->points + sp->nPoints * 0xC;
        roll = sp->angles.z;
        Camera_SplineLookAt(sp, &sp->def->pos, &sp->splinePos, &sp->angles, sp->param);
        sp->angles.z = roll;
        if (Obj_Get(ai->myId) != NULL) {
            ModelInst_800e5c24 *inst = Obj_Get(ai->myId)->inst;
            if (inst != NULL) {
                inst->flags &= 0xFC7F;
            }
        }
        sp->eventIdx = 0;
        if (sp->def->numEvents != 0) {
            sp->eventParam = sp->def->events[0].param;
        } else {
            sp->eventParam = 10.0f;
        }
    }

after_advance:
    Camera_SplineLookAtEx(sp, &sp->def->pos, &sp->splinePos, &sp->angles, sp->tangentSmooth, 1.0f, sp->param);
    body->vel.x = (sp->splinePos.x - prev.x) / dt;
    body->vel.y = (sp->splinePos.y - prev.y) / dt;
    body->vel.z = (sp->splinePos.z - prev.z) / dt;
    hal_MtxSetRotZ(&m, sp->angles.z);
    sincos_rotate_buffer_scaled(&m, sp->angles.x);
    rot_matrix_angle_neg_call(&m, sp->angles.y);
    body->up.x = m.m[1];
    body->up.y = m.m[4];
    body->up.z = m.m[7];
    body->fwd.x = m.m[2];
    body->fwd.y = m.m[5];
    body->fwd.z = m.m[8];

    if (ai->moveFlags & 8) {
        Vec3_800e5c24 v = { 0.0f, 1.0f, 0.0f };
        Vec3_800e5c24 side;
        Vec3_800e5c24 level;
        Quat_800e5c24 q;

        hal_VecCross(&side, &body->up, &body->fwd);
        hal_VecCross(&level, &v, &side);
        hal_VecNormalize(&level);
        hal_VecCross(&v, &side, &level);
        hal_VecNormalize(&v);
        quat_from_unit_axis_angle(&q, &side, math_scalar_util(three_component_dot_product(&body->fwd, &v)) * 57.29578f);
        quat_rotate_vector(&q, &body->up, &v);
        body->up = v;
        quat_rotate_vector(&q, &body->fwd, &v);
        body->fwd = v;
    }

    if (sp->param >= sp->eventParam) {
        ActorLink_800e5c24 *links = (ActorLink_800e5c24 *)((u8 *)sp->def + (sp->def->linksOfs + 0xD4));
        u16 linkIdx = sp->def->events[sp->eventIdx].link;
        eventFired = ai_path_trigger_event(ai, g_TrigGrid->zones[links[linkIdx].actor]);
        sp->eventIdx++;
        if (sp->eventIdx < sp->def->numEvents) {
            sp->eventParam = sp->def->events[sp->eventIdx].param;
        } else {
            sp->eventParam = 10.0f;
        }
    }

    if (sp->liftDist > 0.0f) {
        Vec3_800e5c24 d;
        Vec3_800e5c24 v;
        Quat_800e5c24 q;

        v.x = 0.0f;
        v.y = sp->liftDist * 0.25f;
        v.z = 0.0f;
        quat_from_unit_axis_angle(&q, &body->fwd, -sp->liftRoll);
        quat_rotate_vector(&q, &v, &d);
        body->pos.x = sp->splinePos.x + d.x;
        body->pos.y = sp->splinePos.y + d.y;
        body->pos.z = sp->splinePos.z + d.z;
    } else {
        body->pos = sp->splinePos;
    }

    if (sp->offsetLen > 0.0f) {
        sp->offsetT += dt * sp->offsetRate;
        if (sp->offsetT < 1.0f) {
            Vec3_800e5c24 v;
            Quat_800e5c24 q;

            v.z = 0.0f;
            v.x = 0.0f;
            v.y = -sp->offsetLen * (1.0f - (__cosf(2.0f * sp->offsetT * 3.1415927f) + 1.0f) * 0.5f);
            quat_from_unit_axis_angle(&q, &body->fwd, sp->offsetAngle);
            quat_rotate_vector(&q, &v, &v);
            body->pos.x += v.x;
            body->pos.y += v.y;
            body->pos.z += v.z;
            if (World_GetHeight(body->pos.x, body->pos.z, &g_HeightCache, NULL) < body->pos.y) {
                HitMsg_800e5c24 hit;
                hit.sourceId = 0xFFFF;
                hit.shooterId = 0xFFFF;
                hit.type = 7;
                hit.damage = 0xFFFF;
                hit.pos = NULL;
                actor_send_msg(ai->myId, 5, &hit);
            }
        } else {
            sp->offsetLen = 0.0f;
        }
    }

    if (!holding) {
        ai_path_update_turbulence(ai, sp, body, dt);
    }

    if (sp->pitch != 0.0f || sp->pitchRate != 0.0f) {
        Vec3_800e5c24 v;
        Quat_800e5c24 q;

        if (sp->pitchRate > 0.0f) {
            sp->pitch += sp->pitchRate * dt;
            if (sp->pitch > 1.0f) {
                sp->pitch = 1.0f;
                sp->pitchRate = 0.0f;
            }
        } else if (sp->pitchRate < 0.0f) {
            sp->pitch += sp->pitchRate * dt;
            if (sp->pitch < 0.0f) {
                sp->pitch = 0.0f;
                sp->pitchRate = 0.0f;
            }
        }
        hal_VecCross(&v, &body->up, &body->fwd);
        if (sp->def->reversed == 0) {
            quat_from_unit_axis_angle(&q, &v, math_acos_via_asin_complement(__cosf(sp->pitch * 3.1415927f)) * 57.29578f * 0.5f);
        } else {
            quat_from_unit_axis_angle(&q, &v, -math_acos_via_asin_complement(__cosf(sp->pitch * 3.1415927f)) * 57.29578f * 0.5f);
        }
        quat_rotate_vector(&q, &body->fwd, &v);
        body->fwd = v;
        quat_rotate_vector(&q, &body->up, &v);
        body->up = v;
    }

    if (eventFired != 0) {
        actor_send_msg(ai->myId, 9, &g_AiPathEventMsg);
        return 1;
    }

    if (ai->moveFlags & 4) {
        if (!(ai->moveFlags & 0x10)) {
            body->pos.y = World_GetHeight(body->pos.x, body->pos.z, &g_HeightCache, NULL) - sp->groundHeight * 0.25f;
        } else {
            WorldHit_800e5c24 hit;
            body->pos.y = World_GetHeightEx(body->pos.x, body->pos.z, &g_HeightCache, &hit) - sp->groundHeight * 0.25f;
            FOLLOW_GROUND_800E5C24(sp, body, &hit.normal, dt)
        }
    } else if (ai->moveFlags & 0x10) {
        WorldHit_800e5c24 hit;
        World_GetHeightEx(body->pos.x, body->pos.z, &g_HeightCache, &hit);
        FOLLOW_GROUND_800E5C24(sp, body, &hit.normal, dt)
    }

    return 0;
}

void ai_wander_sphere_update(Ai_800e69c4 *ai, f32 dt) {
    extern double fabs(double);
    extern void hal_VecCross(Vec3_800e69c4 *, Vec3_800e69c4 *, Vec3_800e69c4 *);
    extern void quat_rotate_vector(Quat_800e69c4 *, Vec3_800e69c4 *, Vec3_800e69c4 *);
    extern void drive_trig_pair_step(Quat_800e69c4 *, Vec3_800e69c4 *, f32);
    extern void quat_from_unit_axis_angle(Quat_800e69c4 *, Vec3_800e69c4 *, f32);
    extern f32 vec3_length(Vec3_800e69c4 *);
    extern f32 hal_VecNormalize(Vec3_800e69c4 *);
    extern f32 three_component_dot_product(Vec3_800e69c4 *, Vec3_800e69c4 *);
    extern ObjBody_800e69c4 *Obj_GetFrame(u16);
    extern void basis_orthonormalize(ObjBody_800e69c4 *);
    extern s32 g_HeightCache;

    Vec3_800e69c4 off;
    Vec3_800e69c4 dir;
    Quat_800e69c4 q;
    Vec3_800e69c4 axis;
    AiRoam_800e69c4 *r = &ai->roam;
    ObjBody_800e69c4 *body = Obj_GetFrame(ai->myId);
    f32 len;
    f32 angle;
    f32 maxStep;

    {
        f32 t = 1.0f;
        off.x = (body->pos.x + body->vel.x * t) - r->area->pos.x;
        off.y = (body->pos.y + body->vel.y * t) - r->area->pos.y;
        off.z = (body->pos.z + body->vel.z * t) - r->area->pos.z;
    }
    len = vec3_length(&off);
    if (len == 0.0f) {
        len = 1.0f;
    }
    dir.x = off.x / len;
    dir.y = off.y / len;
    dir.z = off.z / len;
    angle = math_acos_via_asin_complement(three_component_dot_product(&dir, &body->fwd)) * 57.29578f;
    len = vec3_length(&off);
    if (len >= r->area->radius) {
        if (r->turning == 0) {
            if (r->aligned == 0) {
                quat_from_unit_axis_angle(&q, &dir, 180.0f);
                quat_rotate_vector(&q, &body->fwd, &dir);
                r->goal.x = -dir.x;
                r->goal.y = -dir.y;
                r->goal.z = -dir.z;
                r->turning = 1;
                r->aligned = 0;
                r->curTurnRate = r->turnRate;
            } else if (angle < 112.5f) {
                hal_VecCross(&axis, &dir, &body->fwd);
                drive_trig_pair_step(&q, &axis, 180.0f - angle);
                quat_rotate_vector(&q, &body->fwd, &r->goal);
                r->turning = 1;
                r->aligned = 0;
                r->curTurnRate = r->turnRate;
            }
        } else if (len >= r->area->radius + 0.25f) {
            r->turning = 0;
            r->aligned = 0;
        }
    } else {
        if (r->waitMin != 0.0f) {
            r->timer -= dt;
            if (r->turning == 0 && r->timer <= 0.0f) {
                r->timer = r->waitMin + fabs((((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / r->waitVar)));
                angle = r->wanderMin + fabs((((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / r->wanderVar)));
                quat_from_unit_axis_angle(&q, &body->up, (Rand_Next() & 1) ? angle : -angle);
                quat_rotate_vector(&q, &body->fwd, &r->goal);
                r->turning = 1;
                r->curTurnRate = r->wanderTurn;
            }
        }
        r->aligned = 0;
    }

    maxStep = r->curTurnRate * 30.0f * dt;
    if ((ai->moveFlags & 4) != 0) {
        r->goal.y = 0.0f;
        hal_VecNormalize(&r->goal);
    }
    if (r->turning != 0) {
        angle = math_acos_via_asin_complement(three_component_dot_product(&r->goal, &body->fwd)) * 57.29578f;
        if (angle > 0.01f) {
            hal_VecCross(&axis, &body->fwd, &r->goal);
            if (angle > maxStep) {
                angle = maxStep;
            }
            drive_trig_pair_step(&q, &axis, angle);
            quat_rotate_vector(&q, &body->fwd, &dir);
            body->fwd = dir;
            quat_rotate_vector(&q, &body->up, &dir);
            body->up = dir;
            basis_orthonormalize(body);
        } else {
            body->fwd = r->goal;
            r->turning = 0;
            r->aligned = 1;
        }
    }
    body->vel.x = body->fwd.x * r->speed;
    body->vel.y = body->fwd.y * r->speed;
    body->vel.z = body->fwd.z * r->speed;
    body->pos.x += body->vel.x * dt;
    body->pos.y += body->vel.y * dt;
    body->pos.z += body->vel.z * dt;
    if ((ai->moveFlags & 4) != 0) {
        body->pos.y = World_GetHeight(body->pos.x, body->pos.z, &g_HeightCache, NULL);
    }
}

void ai_wander_box_update(Ai_800e6ef4 *ai, f32 dt) {
    extern double fabs(double);
    extern void hal_VecCross(Vec3_800e6ef4 *, Vec3_800e6ef4 *, Vec3_800e6ef4 *);
    extern void quat_rotate_vector(Quat_800e6ef4 *, Vec3_800e6ef4 *, Vec3_800e6ef4 *);
    extern void drive_trig_pair_step(Quat_800e6ef4 *, Vec3_800e6ef4 *, f32);
    extern void quat_from_unit_axis_angle(Quat_800e6ef4 *, Vec3_800e6ef4 *, f32);
    extern f32 hal_VecNormalize(Vec3_800e6ef4 *);
    extern f32 three_component_dot_product(Vec3_800e6ef4 *, Vec3_800e6ef4 *);
    extern ObjBody_800e6ef4 *Obj_GetFrame(u16);
    extern void basis_orthonormalize(ObjBody_800e6ef4 *);
    extern s32 g_HeightCache;

    Vec3_800e6ef4 off;
    Vec3_800e6ef4 dir;
    Vec3_800e6ef4 normal;
    Quat_800e6ef4 q;
    Vec3_800e6ef4 axis;
    AiRoam_800e6ef4 *r = &ai->roam;
    ObjBody_800e6ef4 *body = Obj_GetFrame(ai->myId);
    s32 out;
    f32 angle;
    f32 maxStep;

    {
        f32 t = 1.0f;
        off.x = (body->pos.x + body->vel.x * t) - r->area->corner.x;
        off.y = (body->pos.y + body->vel.y * t) - r->area->corner.y;
        off.z = (body->pos.z + body->vel.z * t) - r->area->corner.z;
    }
    dir.x = body->pos.x - (r->area->corner.x + r->area->size.x * 0.5f);
    dir.y = body->pos.y - (r->area->corner.y + r->area->size.y * 0.5f);
    dir.z = body->pos.z - (r->area->corner.z + r->area->size.z * 0.5f);
    hal_VecNormalize(&dir);

    out = 0;
    if (off.x < 0.0f) {
        out = 1;
    } else if (off.x > r->area->size.x) {
        out = 2;
    }
    if (off.z < 0.0f) {
        out |= 4;
    } else if (off.z > r->area->size.z) {
        out |= 8;
    }

    if (out != 0) {
        normal.y = 0.0f;
        switch (out) {
        case 1:
            normal.z = 0.0f;
            normal.x = 1.0f;
            break;
        case 2:
            normal.z = 0.0f;
            normal.x = -1.0f;
            break;
        case 5:
            normal.z = 0.70710677f;
            normal.x = 0.70710677f;
            break;
        case 6:
            normal.x = -0.70710677f;
            normal.z = 0.70710677f;
            break;
        case 4:
            normal.x = 0.0f;
            normal.z = 1.0f;
            break;
        case 8:
            normal.x = 0.0f;
            normal.z = -1.0f;
            break;
        case 9:
            normal.x = 0.70710677f;
            normal.z = -0.70710677f;
            break;
        case 10:
            normal.z = -0.70710677f;
            normal.x = -0.70710677f;
            break;
        }
        angle = math_acos_via_asin_complement(three_component_dot_product(&dir, &body->fwd)) * 57.29578f;
        if (r->turning == 0) {
            if (r->aligned == 0) {
                quat_from_unit_axis_angle(&q, &normal, 180.0f);
                quat_rotate_vector(&q, &body->fwd, &dir);
                r->goal.x = -dir.x;
                r->goal.y = -dir.y;
                r->goal.z = -dir.z;
                r->turning = 1;
                r->aligned = 0;
                r->curTurnRate = r->turnRate;
            } else if (angle < 112.5f) {
            reaim:
                hal_VecCross(&axis, &dir, &body->fwd);
                drive_trig_pair_step(&q, &axis, 180.0f - angle);
                quat_rotate_vector(&q, &body->fwd, &r->goal);
                r->turning = 1;
                r->aligned = 0;
                r->curTurnRate = r->turnRate;
            }
        } else if (off.x < -0.25f || off.x > r->area->size.x + 0.25f || off.z < -0.25f || off.z > r->area->size.z + 0.25f) {
            goto reaim;
        }
    } else {
        if (r->waitMin != 0.0f) {
            r->timer -= dt;
            if (r->turning == 0 && r->timer <= 0.0f) {
                r->timer = r->waitMin + fabs((((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / r->waitVar)));
                angle = r->wanderMin + fabs((((f32)(Rand_Next() & 0x7F) - 64.0f) / (64.0f / r->wanderVar)));
                quat_from_unit_axis_angle(&q, &body->up, (Rand_Next() & 1) ? angle : -angle);
                quat_rotate_vector(&q, &body->fwd, &r->goal);
                r->turning = 1;
                r->curTurnRate = r->wanderTurn;
            }
        }
        r->aligned = 0;
    }

    maxStep = r->curTurnRate * 30.0f * dt;
    if ((ai->moveFlags & 4) != 0) {
        r->goal.y = 0.0f;
        hal_VecNormalize(&r->goal);
    }
    if (r->turning != 0) {
        angle = math_acos_via_asin_complement(three_component_dot_product(&r->goal, &body->fwd)) * 57.29578f;
        if (angle > 0.01f) {
            hal_VecCross(&axis, &body->fwd, &r->goal);
            if (angle > maxStep) {
                angle = maxStep;
            }
            drive_trig_pair_step(&q, &axis, angle);
            quat_rotate_vector(&q, &body->fwd, &dir);
            body->fwd = dir;
            quat_rotate_vector(&q, &body->up, &dir);
            body->up = dir;
            basis_orthonormalize(body);
        } else {
            body->fwd = r->goal;
            r->turning = 0;
            r->aligned = 1;
        }
    }
    body->vel.x = body->fwd.x * r->speed;
    body->vel.y = body->fwd.y * r->speed;
    body->vel.z = body->fwd.z * r->speed;
    body->pos.x += body->vel.x * dt;
    body->pos.y += body->vel.y * dt;
    body->pos.z += body->vel.z * dt;
    if ((ai->moveFlags & 4) != 0) {
        body->pos.y = World_GetHeight(body->pos.x, body->pos.z, &g_HeightCache, NULL);
    }
}

s32 AiMove_StartFollow(AiMoveRec *arg0, const u8 *arg1, f32 arg2, f32 arg3, s32 arg4) {
    extern Vec3 *Obj_GetFrame(u16);
    extern AreaActorFull *Actor_Find(const char *);

    AiChaseFull *s0 = &arg0->move.chase;
    AiSenseFull *s2 = &arg0->move.chase.sense;
    f32 f20 = arg3;
    f32 scale;
    arg0->moveMode = 4;
    if (*arg1 != 0) {
        AreaActorFull *act = Actor_Find(arg1);
        if (act != NULL) {
            switch (act->type) {
            case 6:
                s0->areaType = 1;
                arg0->move.chase.areaPos = act->pos;
                arg0->move.chase.areaSize = act->size;
                s0->areaCentre.x = act->pos.x + act->size.x * 0.5f;
                s0->areaCentre.y = act->pos.y + act->size.y * 0.5f;
                s0->areaCentre.z = act->pos.z + act->size.z * 0.5f;
                goto done_area;
            case 7:
                s0->areaType = 2;
                arg0->move.chase.areaPos = act->pos;
                s0->areaSize.x = act->radius;
                s0->areaCentre.x = s0->areaPos.x;
                s0->areaCentre.z = s0->areaPos.z;
                s0->areaCentre.y = s0->areaPos.y - s0->areaSize.x * 0.5f;
                goto done_area;
            }
        }
    }
    {
        Vec3 *pos = Obj_GetFrame(arg0->myId);
        s0->areaCentre = *pos;
        s0->areaPos = s0->areaCentre;
        s0->areaType = 0;
    }
done_area:
    s0->idleTarget.pos = s0->areaCentre;
    s0->idleTarget.fwd.x = 0.0f;
    s0->idleTarget.fwd.y = 0.0f;
    s0->idleTarget.up.x = 0.0f;
    s0->idleTarget.up.z = 0.0f;
    s0->idleTarget.vel.x = 0.0f;
    s0->idleTarget.vel.y = 0.0f;
    s0->idleTarget.vel.z = 0.0f;
    s0->escaping = 0;
    s0->cruiseSpeed = arg2;
    s0->speed = arg2;
    s0->speedGoal = arg2;
    s0->escapeSpeed = 0.0f;
    s0->chaseSpeed = 0.0f;
    s0->idleTarget.fwd.z = 1.0f;
    s0->idleTarget.up.y = 1.0f;
    if (f20 < 10.0f) {
        f20 = 10.0f;
    }
    if (f20 > 180.0f) {
        f20 = 180.0f;
    }
    scale = (f32)arg4 / 10.0f;
    s0->maxTurn = f20;
    s0->turnRate = f20;
    s0->skill = 1.0f - scale;
    if (s0->skill < 0.1f) {
        s0->skill = 0.1f;
    }
    s0->lastGoalDist = 10000000.0f;
    s0->targetDist = 10000000.0f;
    s0->straightTime = 0.0f;
    s0->returning = 0;
    s0->behindTurn = scale + 1.0f;
    s2->yawSpread = 11.25f;
    s2->pitchSpread = 22.5f;
    s2->range = s0->skill * 5.0f;
    if (s2->range < 1.8f) {
        s2->range = 1.0f;
    }
    s2->minClear = s0->skill + s0->skill;
    if (s2->minClear < 1.0f) {
        s2->minClear = 0.4f;
    }
    s0->closeTimer = 0.0f;
    mem_fill_byte_fast(s2->grid, 0xFF, 0x15);
    return 1;
}

void AiMove_SenseHit(s32 probe, Vec3_800e78b4 *n, f32 dist, AiSense_800e78b4 *s) {
    f32 dirs[8];
    f32 range = s->range;
    f32 toByte = 255.0f / range;
    f32 k;

    k = (1.0f - (math_scalar_util(n->z) / 1.5707964f)) * dist;
    dirs[0] = dist + k;
    if (dirs[0] < 0.0f) {
        dirs[0] = 0.0f;
    }
    if (dirs[0] > range) {
        dirs[0] = range;
    }
    dirs[4] = dist - k;
    if (dirs[4] < 0.0f) {
        dirs[4] = 0.0f;
    }
    if (dirs[4] > range) {
        dirs[4] = range;
    }
    k = (math_scalar_util(n->x) / 1.5707964f) * (range - dist);
    dirs[6] = dist + k;
    dirs[2] = dist - k;

    switch (probe) {
    case 0:
        s->grid[3][0] = (u8)(dirs[0] * toByte);
        s->grid[3][2] = (u8)(dirs[4] * toByte);
        if (s->grid[1][1] == 0xFF) {
            s->grid[2][1] = (u8)(dirs[6] * toByte);
        } else {
            s->grid[2][1] = (u8)(((f32)s->grid[1][1] + (f32)s->grid[3][1]) * 0.5f);
        }
        if (s->grid[5][1] == 0xFF) {
            s->grid[4][1] = (u8)(dirs[2] * toByte);
        } else {
            s->grid[4][1] = (u8)(((f32)s->grid[5][1] + (f32)s->grid[3][1]) * 0.5f);
        }
        dirs[7] = dirs[0] * (dirs[6] / dist);
        if (dirs[7] > range) {
            dirs[7] = range;
        }
        s->grid[2][0] = (u8)(dirs[7] * toByte);
        dirs[1] = dirs[0] * (dirs[2] / dist);
        if (dirs[1] > range) {
            dirs[1] = range;
        }
        s->grid[4][0] = (u8)(dirs[1] * toByte);
        dirs[5] = dirs[4] * (dirs[6] / dist);
        if (dirs[5] > range) {
            dirs[5] = range;
        }
        s->grid[2][2] = (u8)(dirs[5] * toByte);
        dirs[3] = dirs[4] * (dirs[2] / dist);
        if (dirs[3] > range) {
            dirs[3] = range;
        }
        s->grid[4][2] = (u8)(dirs[3] * toByte);
        break;
    case 1:
        s->grid[1][0] = (u8)(dirs[0] * toByte);
        s->grid[1][2] = (u8)(dirs[4] * toByte);
        if (s->grid[3][1] == 0xFF) {
            s->grid[2][1] = (u8)(dirs[2] * toByte);
        } else {
            s->grid[2][1] = (u8)(((f32)s->grid[3][1] + (f32)s->grid[1][1]) * 0.5f);
        }
        s->grid[0][1] = (u8)(dirs[6] * toByte);
        if (s->grid[2][0] == 0xFF) {
            dirs[1] = dirs[0] * (dirs[2] / dist);
            if (dirs[1] > range) {
                dirs[1] = range;
            }
            s->grid[2][0] = (u8)(dirs[1] * toByte);
        } else {
            s->grid[2][0] = (u8)(((f32)s->grid[1][0] + (f32)s->grid[3][0]) * 0.5f);
        }
        if (s->grid[2][2] == 0xFF) {
            dirs[3] = dirs[4] * (dirs[2] / dist);
            if (dirs[3] > range) {
                dirs[3] = range;
            }
            s->grid[2][2] = (u8)(dirs[3] * toByte);
        } else {
            s->grid[2][2] = (u8)(((f32)s->grid[1][2] + (f32)s->grid[3][2]) * 0.5f);
        }
        dirs[7] = dirs[0] * (dirs[6] / dist);
        if (dirs[7] > range) {
            dirs[7] = range;
        }
        s->grid[0][0] = (u8)(dirs[7] * toByte);
        dirs[5] = dirs[4] * (dirs[6] / dist);
        if (dirs[5] > range) {
            dirs[5] = range;
        }
        s->grid[0][2] = (u8)(dirs[5] * toByte);
        break;
    case 2:
        s->grid[5][0] = (u8)(dirs[0] * toByte);
        s->grid[5][2] = (u8)(dirs[4] * toByte);
        if (s->grid[3][1] == 0xFF) {
            s->grid[4][1] = (u8)(dirs[6] * toByte);
        } else {
            s->grid[4][1] = (u8)(((f32)s->grid[3][1] + (f32)s->grid[5][1]) * 0.5f);
        }
        s->grid[6][1] = (u8)(dirs[2] * toByte);
        if (s->grid[4][0] == 0xFF) {
            dirs[7] = dirs[0] * (dirs[6] / dist);
            if (dirs[7] > range) {
                dirs[7] = range;
            }
            s->grid[4][0] = (u8)(dirs[7] * toByte);
        } else {
            s->grid[4][0] = (u8)(((f32)s->grid[5][0] + (f32)s->grid[3][0]) * 0.5f);
        }
        if (s->grid[4][2] == 0xFF) {
            dirs[5] = dirs[4] * (dirs[6] / dist);
            if (dirs[5] > range) {
                dirs[5] = range;
            }
            s->grid[4][2] = (u8)(dirs[5] * toByte);
        } else {
            s->grid[4][2] = (u8)(((f32)s->grid[5][2] + (f32)s->grid[3][2]) * 0.5f);
        }
        dirs[1] = dirs[0] * (dirs[2] / dist);
        if (dirs[1] > range) {
            dirs[1] = range;
        }
        s->grid[6][0] = (u8)(dirs[1] * toByte);
        dirs[3] = dirs[4] * (dirs[2] / dist);
        if (dirs[3] > range) {
            dirs[3] = range;
        }
        s->grid[6][2] = (u8)(dirs[3] * toByte);
        break;
    }
}

void AiMove_SenseHitLow(s32 probe, Vec3_800e84d4 *n, f32 dist, AiSense_800e84d4 *s) {
    f32 dirs[8];
    f32 range = s->range;
    f32 toByte = 255.0f / range;
    f32 k;

    k = (1.0f - (math_scalar_util(n->z) / 1.5707964f)) * dist;
    dirs[0] = dist + k;
    if (dirs[0] < 0.0f) {
        dirs[0] = 0.0f;
    }
    if (dirs[0] > range) {
        dirs[0] = range;
    }
    dirs[4] = dist - k;
    if (dirs[4] < 0.0f) {
        dirs[4] = 0.0f;
    }
    if (dirs[4] > range) {
        dirs[4] = range;
    }
    k = (math_scalar_util(n->x) / 1.5707964f) * (range - dist);
    dirs[6] = dist + k;
    dirs[2] = dist - k;

    switch (probe) {
    case 0:
        s->grid[3][1] = (u8)(dirs[0] * toByte);
        s->grid[2][2] = (u8)(dirs[6] * toByte);
        s->grid[4][2] = (u8)(dirs[2] * toByte);
        dirs[7] = dirs[0] * (dirs[6] / dist);
        if (dirs[7] > range) {
            dirs[7] = range;
        }
        s->grid[2][1] = (u8)(dirs[7] * toByte);
        dirs[1] = dirs[0] * (dirs[2] / dist);
        if (dirs[1] > range) {
            dirs[1] = range;
        }
        s->grid[4][1] = (u8)(dirs[1] * toByte);
        break;
    case 1:
        s->grid[1][1] = (u8)(dirs[0] * toByte);
        if (s->grid[3][1] == 0xFF) {
            s->grid[2][2] = (u8)(dirs[2] * toByte);
            dirs[1] = dirs[0] * (dirs[2] / dist);
            if (dirs[1] > range) {
                dirs[1] = range;
            }
            s->grid[2][1] = (u8)(dirs[1] * toByte);
        } else {
            s->grid[2][1] = (u8)(((f32)s->grid[3][1] + (f32)s->grid[1][1]) * 0.5f);
            s->grid[2][2] = (u8)(((f32)s->grid[3][2] + (f32)s->grid[1][2]) * 0.5f);
        }
        s->grid[0][2] = (u8)(dirs[6] * toByte);
        dirs[7] = dirs[0] * (dirs[6] / dist);
        if (dirs[7] > range) {
            dirs[7] = range;
        }
        s->grid[0][1] = (u8)(dirs[7] * toByte);
        break;
    case 2:
        s->grid[5][1] = (u8)(dirs[0] * toByte);
        if (s->grid[3][1] == 0xFF) {
            s->grid[4][2] = (u8)(dirs[6] * toByte);
            dirs[7] = dirs[0] * (dirs[6] / dist);
            if (dirs[7] > range) {
                dirs[7] = range;
            }
            s->grid[4][1] = (u8)(dirs[7] * toByte);
        } else {
            s->grid[4][1] = (u8)(((f32)s->grid[3][1] + (f32)s->grid[5][1]) * 0.5f);
            s->grid[4][2] = (u8)(((f32)s->grid[3][2] + (f32)s->grid[5][2]) * 0.5f);
        }
        s->grid[6][2] = (u8)(dirs[2] * toByte);
        dirs[1] = dirs[0] * (dirs[2] / dist);
        if (dirs[1] > range) {
            dirs[1] = range;
        }
        s->grid[6][1] = (u8)(dirs[1] * toByte);
        break;
    }
}

void AiMove_Sense(AiRec_800e8cb0 *ai, f32 dt) {
    extern void hal_MtxRotateVector(Mat_800e8cb0 *, Vec3_800e8cb0 *, Vec3_800e8cb0 *);
    extern void hal_VecCross(Vec3_800e8cb0 *, Vec3_800e8cb0 *, Vec3_800e8cb0 *);
    extern void hal_MtxInverse(Mat_800e8cb0 *, Mat_800e8cb0 *);
    extern void quat_rotate_vector(Quat_800e8cb0 *, Vec3_800e8cb0 *, Vec3_800e8cb0 *);
    extern void quat_from_unit_axis_angle(Quat_800e8cb0 *, Vec3_800e8cb0 *, f32);
    extern void hal_QuatMul(Quat_800e8cb0 *, Quat_800e8cb0 *, Quat_800e8cb0 *);
    extern ObjBody_800e8cb0 *Obj_GetFrame(u16);
    extern void pose_to_mtx34_scaled(Mat_800e8cb0 *, ObjBody_800e8cb0 *, f32);

    Mat_800e8cb0 m;
    Mat_800e8cb0 inv;
    Quat_800e8cb0 qLeft;
    Quat_800e8cb0 qRight;
    Quat_800e8cb0 qDown;
    Quat_800e8cb0 q;
    Vec3_800e8cb0 normals[3];
    Vec3_800e8cb0 dir;
    Vec3_800e8cb0 side;
    ObjBody_800e8cb0 b;
    ObjBody_800e8cb0 *bp;
    f32 dists[3];
    u8 hits[3];
    u16 hitId;
    AiChase_800e8cb0 *c = &ai->chase;
    AiSense_800e8cb0 *s = &c->sense;
    u8 haveSide = 0;
    s32 i;
    u8 ptype;

    { ObjBody_800e8cb0 *src = Obj_GetFrame(ai->myId); bp = &b; *bp = *src; }
    pose_to_mtx34_scaled(&m, bp, 1.0f);
    hal_MtxInverse(&inv, &m);
    mem_fill_byte_fast(s->grid, 0xFF, 0x15);

    if (!(ai->moveFlags & 0x40)) {
        ptype = 1;
        s->grid[3][1] = (u8)(AiMove_AvoidTerrain(&bp->pos, &bp->fwd, ai->myId, &hitId, s->range, 0.0f, &dists[0], &normals[0], ptype, &hits[0]) * (255.0f / s->range));
        quat_from_unit_axis_angle(&qLeft, &bp->up, s->yawSpread * -0.6666667f);
        quat_rotate_vector(&qLeft, &bp->fwd, &dir);
        s->grid[1][1] = (u8)(AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[1], &normals[1], ptype, &hits[1]) * (255.0f / s->range));
        quat_from_unit_axis_angle(&qRight, &bp->up, s->yawSpread * 0.6666667f);
        quat_rotate_vector(&qRight, &bp->fwd, &dir);
        s->grid[5][1] = (u8)(AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[2], &normals[2], ptype, &hits[2]) * (255.0f / s->range));

        for (i = 0; i < 3; i++) {
            { u8 _h; do { do { _h = hits[i]; } while (0); } while (0); if (_h & 1) {
                { Vec3_800e8cb0 *_np1 = &normals[i]; do { hal_MtxRotateVector(&inv, _np1, _np1); } while (0); { f32 _d1; do { do { _d1 = dists[i]; } while (0); } while (0); AiMove_SenseHit(i, _np1, _d1, s); } }
            } else {
                switch (i) {
                case 0:
                    if (!haveSide) {
                        haveSide = 1;
                        hal_VecCross(&side, &bp->up, &bp->fwd);
                        quat_from_unit_axis_angle(&qDown, &side, -s->pitchSpread);
                    }
                    quat_rotate_vector(&qDown, &bp->fwd, &dir);
                    s->grid[3][2] = (u8)(AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[0], &normals[0], ptype, &hits[0]) * (255.0f / s->range));
                    break;
                case 1:
                    if (!haveSide) {
                        haveSide = 1;
                        hal_VecCross(&side, &bp->up, &bp->fwd);
                        quat_from_unit_axis_angle(&qDown, &side, -s->pitchSpread);
                    }
                    hal_QuatMul(&qLeft, &qDown, &q);
                    quat_rotate_vector(&q, &bp->fwd, &dir);
                    s->grid[1][2] = (u8)(AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[1], &normals[1], ptype, &hits[1]) * (255.0f / s->range));
                    break;
                case 2:
                    if (!haveSide) {
                        haveSide = 1;
                        hal_VecCross(&side, &bp->up, &bp->fwd);
                        quat_from_unit_axis_angle(&qDown, &side, -s->pitchSpread);
                    }
                    hal_QuatMul(&qRight, &qDown, &q);
                    quat_rotate_vector(&q, &bp->fwd, &dir);
                    s->grid[5][2] = (u8)(AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, s->range, 0.0f, &dists[2], &normals[2], ptype, &hits[2]) * (255.0f / s->range));
                    break;
                default:
                    continue;
                }
                { u8 _h; do { do { _h = hits[i]; } while (0); } while (0); if (_h & 1) {
                    { Vec3_800e8cb0 *_np2 = &normals[i]; do { hal_MtxRotateVector(&inv, _np2, _np2); } while (0); { f32 _d2; do { do { _d2 = dists[i]; } while (0); } while (0); AiMove_SenseHitLow(i, _np2, _d2, s); } }
                } }
            } }
        }
    }

    if (!(ai->moveFlags & 0x80)) {
        f32 d;
        if (!haveSide) {
            hal_VecCross(&side, &bp->up, &bp->fwd);
        }
        d = AiMove_AvoidTerrain(&bp->pos, &bp->fwd, ai->myId, &hitId, (f32)s->grid[3][1] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[3][1] = (u8)(d * (255.0f / s->range));
            c->blockerId = hitId;
        } else {
            c->blockerId = 0xFFFF;
        }
        quat_from_unit_axis_angle(&q, &side, s->pitchSpread);
        quat_rotate_vector(&q, &bp->fwd, &dir);
        d = AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, (f32)s->grid[3][0] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[3][0] = (u8)(d * (255.0f / s->range));
        }
        quat_from_unit_axis_angle(&q, &side, -s->pitchSpread);
        quat_rotate_vector(&q, &bp->fwd, &dir);
        d = AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, (f32)s->grid[3][2] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[3][2] = (u8)(d * (255.0f / s->range));
        }
        quat_from_unit_axis_angle(&q, &bp->up, s->yawSpread * -0.33333334f);
        quat_rotate_vector(&q, &bp->fwd, &dir);
        d = AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, (f32)s->grid[2][1] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[2][1] = (u8)(d * (255.0f / s->range));
        }
        quat_from_unit_axis_angle(&q, &bp->up, s->yawSpread * 0.33333334f);
        quat_rotate_vector(&q, &bp->fwd, &dir);
        d = AiMove_AvoidTerrain(&bp->pos, &dir, ai->myId, &hitId, (f32)s->grid[4][1] * (s->range / 255.0f), 0.0f, NULL, NULL, 2, &hits[0]);
        if (hits[0] & 2) {
            s->grid[4][1] = (u8)(d * (255.0f / s->range));
        }
    }
}

s32 AiMove_PickDirection(Ai_800e97f4 *ai, f32 dt, f32 *outPitch, f32 *outYaw) {
    AiSense_800e97f4 *s = &ai->sense;
    s32 row = 0;
    s32 pitchSign = 0;
    f32 pitch = 0.0f;
    f32 yaw = 0.0f;
    s32 code = 8;
    f32 ahead;

    if (s->grid[3][1] != 0xFF && (ahead = ((f32)s->grid[3][1] / 255.0f) * s->range) < s->minClear) {
        f32 bestLV[3];
        f32 bestRV[3];
        f32 firstLV[3];
        f32 firstRV[3];
        s32 bestL[3];
        s32 bestR[3];
        s32 firstL[3];
        s32 firstR[3];
        s32 i, j;
        f32 best;

        for (i = 0; i < 3; i++) {
            bestR[i] = 3;
            bestL[i] = 3;
            firstR[i] = -1;
            firstL[i] = -1;
        }
        bestLV[1] = bestRV[1] = firstLV[1] = firstRV[1] = ahead;
        bestLV[0] = bestRV[0] = firstLV[0] = firstRV[0] = ((f32)s->grid[3][0] / 255.0f) * s->range;
        bestLV[2] = bestRV[2] = firstLV[2] = firstRV[2] = ((f32)s->grid[3][2] / 255.0f) * s->range;

        for (i = 2; i >= 0; i--) {
            for (j = 0; j < 3; j++) {
                f32 v = ((f32)s->grid[i][j] / 255.0f) * s->range;
                if (v > s->minClear && firstL[j] == -1) {
                    firstL[j] = i;
                    firstLV[j] = v;
                }
                if (v > bestLV[j]) {
                    bestLV[j] = v;
                    bestL[j] = i;
                }
                v = ((f32)s->grid[6 - i][j] / 255.0f) * s->range;
                if (v > s->minClear && firstR[j] == -1) {
                    firstR[j] = 6 - i;
                    firstRV[j] = v;
                }
                if (v > bestRV[j]) {
                    bestRV[j] = v;
                    bestR[j] = 6 - i;
                }
            }
        }

        if (firstL[1] != -1 || firstR[1] != -1 || firstL[0] != -1 || firstR[0] != -1) {
            best = -1.0f;
            if (firstL[1] != -1 && firstLV[1] > best) {
                row = firstL[1];
                best = firstLV[1];
                pitchSign = 0;
            }
            if (firstR[1] != -1 && (firstRV[1] > best || (firstRV[1] == best && (Rand_Next() & 1)))) {
                row = firstR[1];
                best = firstRV[1];
                pitchSign = 0;
            }
            if (firstL[0] != -1 && (firstLV[0] > best || (firstLV[0] == best && (Rand_Next() & 1)))) {
                row = firstL[0];
                best = firstLV[0];
                pitchSign = 1;
            }
            if (firstR[0] != -1 && (firstRV[0] > best || (firstRV[0] == best && (Rand_Next() & 1)))) {
                row = firstR[0];
                best = firstRV[0];
                pitchSign = 1;
            }
        } else {
            best = -1.0f;
            if (bestLV[1] > best) {
                row = bestL[1];
                best = bestLV[1];
                pitchSign = 0;
            }
            if (bestRV[1] > best || (bestRV[1] == best && (Rand_Next() & 1))) {
                row = bestR[1];
                best = bestRV[1];
                pitchSign = 0;
            }
            if (bestLV[0] > best || (bestLV[0] == best && (Rand_Next() & 1))) {
                row = bestL[0];
                best = bestLV[0];
                pitchSign = 1;
            }
            if (bestRV[0] > best || (bestRV[0] == best && (Rand_Next() & 1))) {
                row = bestR[0];
                best = bestRV[0];
                pitchSign = 1;
            }
            if (best < s->minClear) {
                if (firstL[2] != -1 && firstLV[2] > best) {
                    row = firstL[2];
                    best = firstLV[2];
                    pitchSign = -1;
                }
                if (firstR[2] != -1 && (firstRV[2] > best || (firstRV[2] == best && (Rand_Next() & 1)))) {
                    row = firstR[2];
                    best = firstRV[2];
                    pitchSign = -1;
                }
                if (best < s->minClear) {
                    if (bestLV[2] > best || (bestLV[2] == best && (Rand_Next() & 1))) {
                        row = bestL[2];
                        best = bestLV[2];
                        pitchSign = -1;
                    }
                    if (bestRV[2] > best || (bestRV[2] == best && (Rand_Next() & 1))) {
                        row = bestR[2];
                        best = bestRV[2];
                        pitchSign = -1;
                    }
                }
            }
        }

        yaw = (s->yawSpread / 3.0f) * (f32)(row - 3);
        pitch = s->pitchSpread * (f32)pitchSign;
        if (pitch == 0.0f) {
            if (yaw == 0.0f) {
                code = 8;
            } else if (yaw < 0.0f) {
                code = 6;
            } else {
                code = 2;
            }
        } else if (pitch > 0.0f) {
            if (yaw == 0.0f) {
                code = 0;
            } else if (yaw < 0.0f) {
                code = 7;
            } else {
                code = 1;
            }
        } else {
            if (yaw == 0.0f) {
                code = 4;
            } else if (yaw < 0.0f) {
                code = 5;
            } else {
                code = 3;
            }
        }
    }
    *outPitch = pitch;
    *outYaw = yaw;
    return code;
}

#define NULL ((void *)0)
void AiMove_UpdateFollow(AiRec *ai, f32 dt) {
    extern u8 g_HeightCache;
    extern void hal_VecCross(Vec3_u11 *, Vec3_u11 *, Vec3_u11 *);
    extern void quat_rotate_vector(Quat *, Vec3_u11 *, Vec3_u11 *);
    extern void drive_trig_pair_step(Quat *, Vec3_u11 *, f32);
    extern void quat_from_unit_axis_angle(Quat *, Vec3_u11 *, f32);
    extern void hal_QuatMul(Quat *, Quat *, Quat *);
    extern f32 vec3_length(Vec3_u11 *);
    extern void hal_VecNormalize(Vec3_u11 *);
    extern f32 three_component_dot_product(Vec3_u11 *, Vec3_u11 *);
    extern void actor_send_msg(u16, s32, void *);
    extern GameObj *Obj_Get(u16);
    extern ObjBody *Obj_GetFrame(u16);
    extern f64 fabs(f64);

    Vec3_u11 v1;
    Vec3_u11 v2;
    Vec3_u11 v3;
    Vec3_u11 v4;
    Quat q;
    Quat qy;
    Quat qp;
    AiNoteMsg noteMsg;
    ObjHitMsg hitMsg;
    f32 pitch;
    f32 yaw;
    u8 haveTarget;
    AiChase *c = &ai->chase;
    AiSense *s = (AiSense *)((u8 *)ai + 0x50);
    ObjBody *f = Obj_GetFrame(ai->myId);
    ObjBody *target;
    s32 dir;
    f32 tmp1;
    f32 tmp2;
    f32 dodgeScale;
    f32 ground;
    f32 turnK;

    if ((Obj_Get(Player_GetObjId(0))->flags & 0x10) == 0) {
        c->targetPos = Player_GetFrame(0)->pos;
        target = Player_GetFrame2(0);
        haveTarget = 1;
    } else {
        target = &c->idleTarget;
        c->targetPos = c->idleTarget.pos;
        haveTarget = 0;
    }

    AiMove_Sense(ai, dt);
    dir = AiMove_PickDirection(ai, dt, &pitch, &yaw);
    dodgeScale = c->skill * 0.4f;
    c->turnRate = c->maxTurn;

    if (dir >= 0 && dir <= 7) {
        if (c->escaping == 0) {
do_dodge:
            c->escaping = 1;
            c->lastDir = (s8)dir;
            c->escapeDir = (s8)dir;
            c->sameDirCount = 1;
            c->newDirCount = 0;
            c->escapeClear = (f32)s->grid_3_1 * (s->range / 255.0f);
            if (c->escapeClear < s->minClear) {
                c->escapeSpeed = c->speed / 3.0f;
            }
            c->escapeTime = 0.0f;
            c->escapeTimer = 0.2f;
            c->escapePitch = pitch;
            c->escapeYaw = yaw;
            hal_VecCross(&v4, &f->up, &f->fwd);
            quat_from_unit_axis_angle(&qp, &v4, pitch);
            quat_from_unit_axis_angle(&qy, &f->up, yaw);
            hal_QuatMul(&qy, &qp, &q);
            quat_rotate_vector(&q, &f->fwd, &v3);
            c->escapePoint.x = f->pos.x + v3.x * c->speed * dodgeScale * c->skill;
            c->escapePoint.y = f->pos.y + v3.y * c->speed * dodgeScale * c->skill;
            c->escapePoint.z = f->pos.z + v3.z * c->speed * dodgeScale * c->skill;
            c->goal = c->escapePoint;
            c->escapeHold = s->range / c->speed;
        } else {
            c->escapeTime = c->escapeTime + dt;
            tmp2 = (f32)s->grid_3_1 * (s->range / 255.0f);
            if (dir == c->escapeDir) {
                c->sameDirCount++;
                c->escapeTimer = c->escapeTimer - dt;
                if (c->escapeTimer <= 0.0f) {
                    c->escapeTimer = 0.2f;
                    if (tmp2 > c->escapeClear) {
                        dodgeScale = c->skill * 0.4f;
                    } else {
                        dodgeScale = c->skill;
                        c->turnRate = 100.0f;
                    }
                    goto do_dodge;
                } else {
                    c->newDirCount = 0;
                    c->lastDir = c->escapeDir;
                }
            } else if (dir == c->lastDir) {
                c->newDirCount++;
                if (c->newDirCount >= 20 || tmp2 < 1.0f) {
                    goto do_dodge;
                }
            } else {
                c->lastDir = (s8)dir;
                c->newDirCount = 1;
            }
        }
    } else {
        if (c->escaping != 0) {
            c->escapeHold = c->escapeHold - dt;
            if (c->escapeHold > 0.0f) {
                c->escapePoint.x = f->pos.x + f->fwd.x * c->speed * dodgeScale * c->skill;
                c->escapePoint.y = f->pos.y + f->fwd.y * c->speed * dodgeScale * c->skill;
                c->escapePoint.z = f->pos.z + f->fwd.z * c->speed * dodgeScale * c->skill;
                c->goal = c->escapePoint;
            } else {
                c->escaping = 0;
            }
        } else {
            c->goal = c->targetPos;
        }
        c->escapeSpeed = 0.0f;
    }

    ground = World_GetHeight(f->pos.x, f->pos.z, &g_HeightCache, NULL);
    if (f->pos.y + 0.5f >= ground) {
        c->goal.x = f->pos.x;
        c->goal.y = ground - 10.0f;
        c->goal.z = f->pos.z;
        c->turnRate = 100.0f;
    }

    if (c->areaType != 0) {
        if (c->areaType != 1) {
            if (c->areaType == 2) {
                v3.x = f->pos.x - c->areaPos.x;
                v3.y = f->pos.y - c->areaPos.y;
                v3.z = f->pos.z - c->areaPos.z;
                tmp2 = vec3_length(&v3);
                if (c->returning == 1) {
                    tmp1 = c->areaSize.x - 4.0f;
                    if (tmp1 <= 0.0f) {
                        tmp1 = 0.5f;
                    }
                    if (tmp2 < tmp1) {
                        c->returning = 0;
                    } else {
                        c->goal = c->areaCentre;
                    }
                } else if (tmp2 >= c->areaSize.x) {
                    c->returning = 1;
                    c->goal = c->areaCentre;
                }
            }
        } else {
            if (c->returning == 1) {
                f32 hx = c->areaSize.x * 0.5f - 4.0f;
                f32 hy;
                f32 hz;
                if (hx <= 0.0f) {
                    hx = 0.5f;
                }
                hy = c->areaSize.y * 0.5f - 4.0f;
                if (hy <= 0.0f) {
                    hy = 0.5f;
                }
                hz = c->areaSize.z * 0.5f - 4.0f;
                if (hz <= 0.0f) {
                    hz = 0.5f;
                }
                if (c->areaCentre.x - hx < f->pos.x && c->areaCentre.x + hx > f->pos.x &&
                    c->areaCentre.y - hy < f->pos.y && c->areaCentre.y + hy > f->pos.y &&
                    c->areaCentre.z - hz < f->pos.z && c->areaCentre.z + hz > f->pos.z) {
                    c->returning = 0;
                } else {
                    c->goal = c->areaCentre;
                }
            } else if (f->pos.x < c->areaPos.x || c->areaPos.x + c->areaSize.x < f->pos.x ||
                       f->pos.y < c->areaPos.y || c->areaPos.y + c->areaSize.y < f->pos.y ||
                       f->pos.z < c->areaPos.z || c->areaPos.z + c->areaSize.z < f->pos.z) {
                c->returning = 1;
                c->goal = c->areaCentre;
            }
        }
    }

    v1.x = c->targetPos.x - f->pos.x;
    v1.y = c->targetPos.y - f->pos.y;
    v1.z = c->targetPos.z - f->pos.z;
    if (c->closeTimer > 0.0f) {
        c->closeTimer = c->closeTimer - dt;
        if (c->closeTimer < 0.0f) {
            c->closeTimer = 0.0f;
        }
    }

    if (haveTarget) {
        c->targetDist = vec3_length(&v1);
        if (three_component_dot_product(&v1, &f->fwd) >= 0.0f) {
            u8 watched;
            turnK = 1.0f;
            tmp1 = s->range + 0.1f;
            watched = (g_ViewCamera->slot >= 4 || (g_ViewCamera->flags & 0x10) != 0) ? 1 : 0;
            if (watched) {
                if (tmp1 < 3.0f) {
                    tmp1 = 3.0f;
                }
                if (c->targetDist <= tmp1) {
                    c->chaseSpeed = vec3_length(&target->vel);
                    if (c->cruiseSpeed + 1.0f < c->chaseSpeed) {
                        c->chaseSpeed = c->cruiseSpeed + 1.0f;
                    }
                } else if (c->targetDist >= 18.0f) {
                    c->chaseSpeed = c->cruiseSpeed + 1.0f;
                } else {
                    c->chaseSpeed = 0.0f;
                }
            } else {
                tmp2 = c->closeTimer > 0.0f ? 4.0f + c->skill : 3.0f;
                if (tmp1 < tmp2) {
                    tmp1 = tmp2;
                }
                if (c->targetDist <= tmp1) {
                    c->chaseSpeed = vec3_length(&target->vel);
                    if (c->closeTimer > 0.0f) {
                        c->chaseSpeed = c->chaseSpeed - c->chaseSpeed / 0.075f;
                    } else {
                        c->closeTimer = 2.0f + c->skill;
                    }
                    if (c->cruiseSpeed + 1.0f < c->chaseSpeed) {
                        c->chaseSpeed = c->cruiseSpeed + 1.0f;
                    }
                } else if (c->targetDist >= 18.0f) {
                    c->chaseSpeed = c->cruiseSpeed + 1.0f;
                } else if (c->closeTimer == 0.0f) {
                    c->chaseSpeed = 0.0f;
                } else {
                    c->closeTimer = 0.0f;
                }
            }
        } else {
            turnK = c->behindTurn;
            c->chaseSpeed = 0.0f;
        }
    } else {
        turnK = 1.0f;
        c->targetDist = 1000000.0f;
        c->chaseSpeed = 0.0f;
    }

    if (c->speed != c->speedGoal) {
        c->speedTime = c->speedTime - dt;
        if (c->speedTime > 0.0f) {
            c->speed = c->speed + c->speedRate * dt;
        } else {
            c->speed = c->speedGoal;
        }
    } else {
        if (c->chaseSpeed == 0.0f && c->escapeSpeed == 0.0f) {
            tmp2 = 0.0f;
        } else if (c->chaseSpeed == 0.0f && c->escapeSpeed != 0.0f) {
            tmp2 = c->escapeSpeed;
        } else if (c->chaseSpeed != 0.0f && c->escapeSpeed == 0.0f) {
            tmp2 = c->chaseSpeed;
        } else {
            tmp2 = c->escapeSpeed > c->chaseSpeed ? c->escapeSpeed : c->chaseSpeed;
        }
        if (tmp2 != 0.0f) {
            c->speedGoal = tmp2;
            if (tmp2 < 1.0f) {
                c->speedGoal = 1.0f;
            }
            if (c->speedGoal > c->speed) {
                c->speedTime = 2.0f * c->skill * 0.5f;
            } else {
                c->speedTime = 1.0f * c->skill * 0.5f;
            }
            c->speedRate = (c->speedGoal - c->speed) / c->speedTime;
        } else if (c->speedGoal != c->cruiseSpeed) {
            c->speedGoal = c->cruiseSpeed;
            if (c->speedGoal < 1.0f) {
                c->speedGoal = 1.0f;
            }
            if (c->speedGoal > c->speed) {
                c->speedTime = 2.0f * c->skill * 0.5f;
            } else {
                c->speedTime = 1.8f * c->skill * 0.5f;
            }
            c->speedRate = (c->speedGoal - c->speed) / c->speedTime;
        } else {
            c->speed = c->speedGoal;
        }
    }

    v1.x = c->goal.x - f->pos.x;
    v1.y = c->goal.y - f->pos.y;
    v1.z = c->goal.z - f->pos.z;
    tmp2 = vec3_length(&v1);
    if (tmp2 != 0.0f) {
        hal_VecNormalize(&v1);
        tmp1 = math_acos_via_asin_complement(three_component_dot_product(&v1, &f->fwd)) * 57.29578f;
        if (tmp1 != 0.0f) {
            if (c->turnRate * turnK * dt < tmp1) {
                tmp1 = c->turnRate * turnK * dt;
            }
            hal_VecCross(&v2, &f->fwd, &v1);
            drive_trig_pair_step(&q, &v2, tmp1);
            quat_rotate_vector(&q, &f->fwd, &v2);
            f->fwd = v2;
            quat_rotate_vector(&q, &f->up, &v2);
            f->up = v2;
            pose_orthonormalize_clamp(f);
            c->straightTime = 0.0f;
            c->lastGoalDist = tmp2;
        } else {
            c->straightTime = c->straightTime + dt;
            if (tmp2 > c->lastGoalDist && c->straightTime > 0.5f) {
                f32 r = (f32)(Rand_Next() & 0x7f) - 64.0f;
                quat_from_unit_axis_angle(&q, &f->up, r / (64.0f / (c->turnRate * dt)));
                quat_rotate_vector(&q, &f->fwd, &v2);
                f->fwd = v2;
                quat_rotate_vector(&q, &f->up, &v2);
                f->up = v2;
                pose_orthonormalize_clamp(f);
            }
            c->lastGoalDist = tmp2;
        }
    }

    f->vel.x = f->fwd.x * c->speed;
    f->vel.y = f->fwd.y * c->speed;
    f->vel.z = f->fwd.z * c->speed;
    f->pos.x = f->pos.x + f->vel.x * dt;
    f->pos.y = f->pos.y + f->vel.y * dt;
    f->pos.z = f->pos.z + f->vel.z * dt;

    v1.x = 0.0f;
    v1.y = 1.0f;
    v1.z = 0.0f;
    hal_VecCross(&v3, &f->up, &f->fwd);
    hal_VecCross(&v4, &v1, &f->fwd);
    tmp2 = vec3_length(&v4);
    if (tmp2 > 0.000001f) {
        f32 maxRoll;
        v4.x = v4.x / tmp2;
        v4.y = v4.y / tmp2;
        v4.z = v4.z / tmp2;
        hal_VecCross(&v1, &f->fwd, &v4);
        hal_VecNormalize(&v1);
        tmp1 = -math_scalar_util(three_component_dot_product(&v3, &v1)) * 57.29578f;
        maxRoll = c->turnRate * dt;
        if (fabs((f64)tmp1) > (f64)maxRoll) {
            tmp1 = maxRoll * (tmp1 < 0.0f ? -1.0f : 1.0f);
        }
        quat_from_unit_axis_angle(&q, &f->fwd, tmp1);
        quat_rotate_vector(&q, &f->up, &v4);
        f->up = v4;
    }

    if (ground <= f->pos.y) {
crash:
        noteMsg.kind = 6;
        noteMsg.a0 = 0xFFFF;
        noteMsg.a2 = 0xFFFF;
        actor_send_msg(ai->myId, 9, &noteMsg);
    } else if (s->grid_3_1 == 0 && c->blockerId != 0xFFFF) {
        GameObj *hit = Obj_Get(c->blockerId);
        ModelDef **inst = (ModelDef **)hit->inst;
        if (inst != NULL) {
            tmp2 = 3.0f - (*inst)->radiusSq;
            if (tmp2 > 0.0f) {
                hitMsg.sourceId = 0xFFFF;
                hitMsg.shooterId = 0xFFFF;
                hitMsg.type = 0;
                hitMsg.damage = (u16)(u32)(66.666664f * tmp2);
                hitMsg.pos = NULL;
                actor_send_msg(c->blockerId, 5, &hitMsg);
            }
        }
        goto crash;
    }
}

void ai_movement_stop(void *arg0) {
    (*(s8 *)((s8 *)(arg0) + (0x112))) = 0;
}

s32 ai_path_attach_ex(AiRec_u13 *ai, PathActor *def, f32 speed, f32 startFrac, f32 liftDist, f32 liftRoll, f32 tangentSmooth) {
    extern void quat_from_cardinal_axis_angle(void *, s32, f32);
    extern Vec3 *Obj_GetFrame(u16);
    extern void Camera_SplineLookAt(AiPath *, Vec3 *, Vec3 *, Vec3 *, f32);

    AiPath *p = &ai->path;
    Vec3 *pos;
    ai->moveMode = 1;
    p->def = def;
    p->next = NULL;
    p->nPoints = def->numPoints;
    p->points = def->points;
    p->pointsEnd = def->points + def->numPoints;
    p->angles.z = 0.0f;
    p->angles.y = 0.0f;
    p->angles.x = 0.0f;
    p->laps = 0;
    p->groundUp.z = 0.0f;
    p->groundUp.x = 0.0f;
    p->groundUp.y = 1.0f;
    p->speed = speed;
    p->targetSpeed = speed;
    p->paramRate = speed / def->length;
    p->waitTime = 0.0f;
    p->waitFlag = 0;
    p->waitCounter = 0;
    p->param = startFrac * p->paramRate;
    if (p->param > 1.0f) {
        p->param = 0.0f;
    }
    if (def->numEvents != 0) {
        p->eventParam = *def->events;
    } else {
        p->eventParam = 10.0f;
    }
    p->eventIdx = 0;
    p->tangentSmooth = tangentSmooth;
    p->groundHeight = 0.0f;
    pos = Obj_GetFrame(ai->myId);
    Camera_SplineLookAt(p, &def->pos, pos, &p->angles, p->param);
    p->unkA8 = 0.0f;
    p->maxVariance = 0.0f;
    p->varianceOverride = 0.0f;
    p->variance = 0.0f;
    p->varianceRate = 0.0f;
    p->bobDelta = 0.0f;
    p->roll = 0.0f;
    p->rollGoal = 0.0f;
    p->rollDelta = 0.0f;
    p->rollTimer = 0.0f;
    p->varianceTime = 2.0f;
    p->bobStep = 0.05f;
    p->rollStep = 0.022f;
    p->bob = 0.5f;
    p->bobGoal = 0.5f;
    quat_from_cardinal_axis_angle(p->turn, 2, p->unkA8);
    p->prevVel.x = 0.0f;
    p->prevVel.y = 0.0f;
    p->prevVel.z = 0.0f;
    p->bobTimer = 0.0f;
    p->liftDist = liftDist;
    p->turnLimit = 360.0f;
    p->liftRoll = liftRoll;
    p->prevPos = *pos;
    p->unkE8 = 0;
    p->unkF4 = 0;
    p->unkF8 = 0;
    return 1;
}

s32 ai_path_attach_keep_state(Obj_800eb1fc *arg0, Path_800eb1fc *arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5, f32 arg6) {
    extern void *Obj_GetFrame(u16);
    extern void Camera_SplineLookAt(void *, void *, void *, void *, f32);

    Sub_800eb1fc *s0 = &arg0->sub;
    f32 f;

    arg0->unk112 = 1;
    s0->unk24 = arg1;
    s0->unk28 = 0;
    s0->unk0 = arg1->unk1C;
    s0->unk4 = arg1->unk20;
    s0->unk8 = arg1->unk20 + arg1->unk1C * 12;
    s0->unk14 = 0;
    s0->unk10 = 0;
    s0->unkC = 0;
    s0->unk34 = 0;
    s0->unk20 = 0;
    s0->unk18 = 0;
    s0->unk1C = 1.0f;
    s0->unk48 = arg2;
    s0->unk50 = arg2;
    s0->unk2C = arg2 / arg1->unk24;
    s0->unk104 = 0;
    s0->unkFC = 0;
    s0->unkFE = 0;
    s0->unk30 = arg3 * s0->unk2C;
    if (s0->unk30 > 1.0f) {
        s0->unk30 = 0.0f;
    }
    if (arg1->unk28 != 0) {
        s0->unk40 = *arg1->unk2C;
    } else {
        s0->unk40 = 10.0f;
    }
    s0->unk3C = 0;
    s0->unk44 = arg6;
    s0->unk38 = 0;
    Camera_SplineLookAt(s0, arg1->unk10, Obj_GetFrame(arg0->unk198), &s0->unkC, s0->unk30);
    s0->unkF4 = 0;
    s0->unkF8 = 0;
    return 1;
}

s32 ai_path_set_turbulence(AiMoveRec *arg0, f32 arg1, f32 arg2, f32 arg3) {
    if (arg0->moveMode == 1) {
        AiPathFull *p = &arg0->move.path;
        p->bankScale = arg2;
        p->turnLimit = arg3;
        p->maxVariance = arg1 * 0.25f;
        return 1;
    }
    return 0;
}

f32 ai_path_set_hover_height(AiMoveRec *arg0, f32 arg1) {
    f32 var_f0;

    var_f0 = 0.0f;
    if (arg0->moveMode == 1) {
        var_f0 = arg0->move.path.groundHeight;
        arg0->move.path.groundHeight = arg1;
    }
    return var_f0;
}

s32 ai_wander_sphere_init(AiMoveRec *arg0, s32 arg1, f32 arg2, f32 arg3) {
    extern ObjBodyFull *Obj_GetFrame(u16);

    f32 temp_f0;
    AiRoamFull *temp_s0;
    ObjBodyFull *temp_v0;

    temp_s0 = &arg0->move.roam;
    arg0->moveMode = 2;
    temp_v0 = Obj_GetFrame(arg0->myId);
    arg0->move.roam.goal = temp_v0->fwd;
    temp_s0->wanderTimer = 0.0f;
    temp_f0 = temp_s0->wanderTimer;
    temp_s0->curTurnRate = arg3;
    temp_s0->turnRate = arg3;
    temp_s0->speed = arg2;
    temp_s0->area = arg1;
    temp_s0->aligned = 0;
    temp_s0->turning = 0;
    temp_s0->wanderPeriodVar = temp_f0;
    temp_s0->wanderPeriod = temp_f0;
    temp_s0->wanderAngleVar = temp_f0;
    temp_s0->wanderAngle = temp_f0;
    temp_s0->wanderTurnRate = temp_f0;
    return 1;
}

s32 ai_wander_sphere_set_random(AiMoveRec *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    if (arg0->moveMode == 2) {
        AiRoamFull *p = &arg0->move.roam;
        p->wanderTimer = 0.0f;
        p->wanderPeriod = arg1;
        p->wanderPeriodVar = arg2;
        p->wanderAngle = arg3;
        p->wanderAngleVar = arg4;
        p->wanderTurnRate = arg5;
        return 1;
    }
    return 0;
}

s32 ai_wander_box_init(AiMoveRec *arg0, s32 arg1, f32 arg2, f32 arg3) {
    extern ObjBodyFull *Obj_GetFrame(u16);

    f32 temp_f0;
    AiRoamFull *temp_s0;
    ObjBodyFull *temp_v0;

    temp_s0 = &arg0->move.roam;
    arg0->moveMode = 3;
    temp_v0 = Obj_GetFrame(arg0->myId);
    arg0->move.roam.goal = temp_v0->fwd;
    temp_s0->wanderTimer = 0.0f;
    temp_f0 = temp_s0->wanderTimer;
    temp_s0->curTurnRate = arg3;
    temp_s0->turnRate = arg3;
    temp_s0->speed = arg2;
    temp_s0->area = arg1;
    temp_s0->aligned = 0;
    temp_s0->turning = 0;
    temp_s0->wanderPeriodVar = temp_f0;
    temp_s0->wanderPeriod = temp_f0;
    temp_s0->wanderAngleVar = temp_f0;
    temp_s0->wanderAngle = temp_f0;
    temp_s0->wanderTurnRate = temp_f0;
    return 1;
}

s32 ai_wander_box_set_random(AiMoveRec *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    if (arg0->moveMode == 3) {
        AiRoamFull *p = &arg0->move.roam;
        p->wanderTimer = 0.0f;
        p->wanderPeriod = arg1;
        p->wanderPeriodVar = arg2;
        p->wanderAngle = arg3;
        p->wanderAngleVar = arg4;
        p->wanderTurnRate = arg5;
        return 1;
    }
    return 0;
}

void AiMove_Update(AiMoveRec *arg0, f32 arg1) {
    u8 temp_v1;

    temp_v1 = arg0->moveMode;
    switch (temp_v1) {
    case 1:
        ai_path_update(arg0, arg1);
        return;
    case 2:
        ai_wander_sphere_update(arg0, arg1);
        return;
    case 3:
        ai_wander_box_update(arg0, arg1);
        return;
    case 4:
        AiMove_UpdateFollow(arg0, arg1);
        return;
    }
}

s32 ai_path_set_trail_params(AiMoveRec *arg0, f32 arg1, u8 arg2, u8 arg3, u8 arg4, s32 arg5) {
    if (arg0->moveMode == 1) {
        arg0->move.path.waitTime = arg1;
        arg0->move.path.waitFlag = arg2;
        arg0->move.path.waitFlagValue = arg3;
        arg0->move.path.waitCounter = arg4;
        arg0->move.path.waitCount = arg5;
        return 1;
    }
    return 0;
}

void ai_path_update_flags(AiMoveRec *arg0, s32 arg1, s32 arg2) {
    arg0->moveFlags = (u16) ((arg0->moveFlags | arg1) & ~arg2);
}

void ai_path_trigger_pitch_up(AiMoveRec *arg0) {
    if (arg0->moveMode == 1) {
        arg0->move.path.pitchRate = 0.0f;
        arg0->move.path.pitch = 1.0f;
    }
}

void ai_path_set_speed(AiMoveRec *arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4) {
    f32 temp_f0;
    f32 temp_f0_2;
    u8 temp_v1;
    AiPathFull *temp_a0;

    temp_v1 = arg0->moveMode;
    if (temp_v1 == 1) {
        temp_a0 = &arg0->move.path;
        if (arg4 == temp_v1) {
            temp_a0->targetSpeed = temp_a0->speed * arg1;
        } else {
            temp_a0->targetSpeed = arg1;
        }
        if (temp_a0->targetSpeed < arg2) {
            temp_a0->targetSpeed = arg2;
        }
        temp_f0 = temp_a0->targetSpeed - temp_a0->speed;
        temp_a0->blendFrom = temp_a0->speed;
        temp_a0->blendDelta = temp_f0;
        if (temp_f0 != 0.0f) {
            temp_a0->blendT = 0.0f;
            if (arg3 > 0.0f) {
                temp_a0->blendRate = 1.0f / arg3;
                return;
            }
            temp_f0_2 = temp_a0->targetSpeed;
            temp_a0->speed = temp_f0_2;
            temp_a0->paramRate = temp_f0_2 / temp_a0->def->length;
        }
    }
}

f32 ai_path_get_speed(AiMoveRec *arg0) {
    u8 temp_v1;

    temp_v1 = arg0->moveMode;
    switch (temp_v1) {                              
    case 1:
        return arg0->move.path.speed;
    case 4:
        return arg0->move.chase.speed;
    default:
        return 0.0f;
    }
}

void ai_path_apply_impulse(AiMoveRec *arg0, void *arg1) {
    extern void hal_MtxRotateVector(Mat34 *, void *, Vec3 *);
    extern void hal_MtxInverse(Mat34 *, Mat34 *);
    extern f32 vec3_length(void *);
    extern void hal_VecNormalize(Vec3 *);
    extern void *Obj_GetFrame(u16);
    extern void pose_to_mtx34_scaled(Mat34 *, void *, f32);

    if (arg0->moveMode == 1) {
        AiPathFull *sub = &arg0->move.path;
        if (sub->offsetLen == 0.0f) {
            Mat34 m1, m2;
            Vec3 v;
            pose_to_mtx34_scaled(&m1, Obj_GetFrame(arg0->myId), 1.0f);
            hal_MtxInverse(&m2, &m1);
            hal_MtxRotateVector(&m2, arg1, &v);
            if (v.x != 0.0f || v.y != 0.0f) {
                f32 ang, s;
                hal_VecNormalize(&v);
                ang = math_scalar_util_1(v.x, v.y);
                s = __sinf(ang + ang) * 45.0f;
                sub->offsetAngle = ang * 57.29578f;
                sub->offsetLen = vec3_length(arg1);
                sub->offsetT = 0.0f;
                sub->offsetRate = 0.5f;
                sub->angles.z += s;
            }
        }
    }
}

s32 Ai_FindTargetNear(Obj_800eb8f0 *arg0, f32 arg1, s32 arg2) {
    extern s32 actor_send_msg(s32, s32, void *);
    extern Inst_800eb8f0 *Obj_GetFrame(u16);

    Msg5_800eb8f0 sp18;
    u16 sp28;
    Inst_800eb8f0 *inst;
    u16 id;
    s32 ret;

    inst = Obj_GetFrame(arg0->unk198);
    if ((inst->vx * inst->vx) + (inst->vy * inst->vy) + (inst->vz * inst->vz) <= 0.0f) {
        return 0;
    }
    ret = 0;
    id = Weapon_FindTargetNear(inst, arg0->unk198, arg1, 0xFFFF, g_ObjListSolid, 0);
    if (id != 0xFFFF) {
        sp28 = arg0->unk198;
        actor_send_msg(id, 6, &sp28);
        if (arg2 != 0) {
            sp18.unk0 = 0xFFFF;
            sp18.unk2 = 0xFFFF;
            sp18.unk4 = 7;
            sp18.unk6 = arg2;
            sp18.unk8 = 0;
            actor_send_msg(id, 5, &sp18);
        }
        ret = 1;
    }
    return ret;
}

s32 AnimSystem_Load(const char *arg0) {
    extern Anim24 g_AnimHandles[16];

    s32 i;
    s32 slot;
    i = 0;
    slot = -1;
    for (; i < 16; i++) {
        if (g_AnimHandles[i].ptr != 0) {
            if (string_compare_strlen_bound(g_AnimHandles[i].name, arg0) == 0) {
                return g_AnimHandles[i].ptr;
            }
        } else {
            slot = i;
        }
    }
    if (slot == -1) {
        return 0;
    }
    name_table_entry_walk(g_AnimHandles[slot].name, arg0);
    g_AnimHandles[slot].ptr = asset_load_file(arg0);
    asys_Relocate(g_AnimHandles[slot].ptr);
    return g_AnimHandles[slot].ptr;
}

s32 AnimSystem_Init(void) {
    extern ElemBA g_AnimHandles[];

    s32 i;
    asys_Init();
    for (i = 0xF; i >= 0; i--) {
        g_AnimHandles[i].f0 = 0;
    }
    return 1;
}

s32 AnimSystem_Shutdown(void) {
    extern s32 g_AnimHandles;

    s32 *var_s0;
    s32 temp_a0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = &g_AnimHandles;
    do {
        temp_a0 = *var_s0;
        if (temp_a0 != 0) {
            heap_free(temp_a0);
        }
        *var_s0 = 0;
        var_s1 += 1;
        var_s0 += 9;
    } while (var_s1 < 0x10);
    asys_Init();
    return 1;
}

s32 GameEvents_Update(f32 arg0) {
    extern Slot_800ebb90 g_DeferredCalls[];

    s32 i;
    Slot_800ebb90 *p;
    for (i = 0, p = g_DeferredCalls; i < 48; i++, p++) {
        if (p->active == 1) {
            switch (p->mode) {
            case 0:
                if (p->u.cond.flagIdx != 0 && g_ScriptFlags[p->u.cond.flagIdx - 1] != p->u.cond.flagVal) {
                    continue;
                }
                if (p->u.cond.cntIdx != 0) {
                    if (p->u.cond.cntOp == 0 && g_GameCounters[p->u.cond.cntIdx - 1] < p->cntVal) {
                        continue;
                    }
                    if (p->u.cond.cntOp == 1 && g_GameCounters[p->u.cond.cntIdx - 1] >= p->cntVal) {
                        continue;
                    }
                }
                break;
            case 1:
                p->u.timer -= arg0;
                if (p->u.timer > 0.0f) {
                    continue;
                }
                break;
            default:
                continue;
            }
            p->active = 0;
            if (p->suppressed == 0) {
                p->cb();
            }
        }
    }
    return 1;
}

s32 GameEvents_Reset(void) {
    extern ElemCF4 g_DeferredCalls[];

    s32 i;
    for (i = 0x2F; i >= 0; i--) {
        g_DeferredCalls[i].fE = 0;
    }
    return 1;
}

s32 GameEvents_Add(s32 arg0, s8 arg1, s8 arg2, s8 arg3, s32 arg4, u8 arg5) {
    extern Slot_800ebd1c g_DeferredCalls[48];

    s32 i;

    for (i = 0; i < 48; i++) {
        if (g_DeferredCalls[i].unkE == 0) {
            break;
        }
    }
    if (i == 48) {
        return 0;
    }
    g_DeferredCalls[i].unkE = 1;
    g_DeferredCalls[i].unkD = 0;
    g_DeferredCalls[i].unkC = 0;
    g_DeferredCalls[i].unk0 = arg0;
    g_DeferredCalls[i].unk4 = arg1;
    g_DeferredCalls[i].unk5 = arg2;
    g_DeferredCalls[i].unk6 = arg3;
    g_DeferredCalls[i].unk8 = arg4;
    g_DeferredCalls[i].unk7 = arg5;
    return 1;
}

s32 GameLoop_AddDeferredCall(s32 arg0, f32 arg1) {
    extern Defer10 g_DeferredCalls[];

    s32 i;
    for (i = 0; i < 0x30; i++) {
        if (g_DeferredCalls[i].fE == 0) {
            break;
        }
    }
    if (i == 0x30) {
        return 0;
    }
    g_DeferredCalls[i].fE = 1;
    g_DeferredCalls[i].fD = 0;
    g_DeferredCalls[i].fC = 1;
    g_DeferredCalls[i].f0 = arg0;
    g_DeferredCalls[i].f4 = arg1;
    return 1;
}
