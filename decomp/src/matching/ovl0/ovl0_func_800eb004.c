/* @rodata_f32 0x3f800000=ovl0_D_8009a1cc 0x41200000=ovl0_D_8009a1d0 0x40000000=ovl0_D_8009a1d4 0x3d4ccccd=ovl0_D_8009a1d8 0x3cb43958=ovl0_D_8009a1dc 0x3f000000=ovl0_D_8009a1e0 0x43b40000=ovl0_D_8009a1e4 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct { f32 x, y, z; } Vec3;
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
    u8 pad0[8];
    AiPath path;
    u8 pad110[2];
    s8 moveMode;
    u8 pad113[0x85];
    u16 myId;
} AiRec;

extern void func_800182cc(void *, s32, f32);
extern Vec3 *func_8003752c(u16);
extern void func_8005acf4(AiPath *, Vec3 *, Vec3 *, Vec3 *, f32);

s32 ovl0_func_800eb004(AiRec *ai, PathActor *def, f32 speed, f32 startFrac, f32 liftDist, f32 liftRoll, f32 tangentSmooth) {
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
    pos = func_8003752c(ai->myId);
    func_8005acf4(p, &def->pos, pos, &p->angles, p->param);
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
    func_800182cc(p->turn, 2, p->unkA8);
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
