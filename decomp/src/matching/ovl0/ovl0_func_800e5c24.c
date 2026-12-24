/* @rodata_f32 0x3f800000=ovl0_D_80099e64,ovl0_D_80099e70,ovl0_D_80099e78,ovl0_D_80099e88,ovl0_D_80099e94 0x40490fdb=ovl0_D_80099e68,ovl0_D_80099e8c,ovl0_D_80099e98,ovl0_D_80099ea0 0x3f000000=ovl0_D_80099e6c,ovl0_D_80099e90,ovl0_D_80099ea8 0x41200000=ovl0_D_80099e74,ovl0_D_80099e80 0x42652ee1=ovl0_D_80099e7c,ovl0_D_80099e9c,ovl0_D_80099ea4,ovl0_D_80099eb4,ovl0_D_80099ec0,ovl0_D_80099ec8,ovl0_D_80099ed4 0x3e800000=ovl0_D_80099e84,ovl0_D_80099eac,ovl0_D_80099eb0 0x38d1b717=ovl0_D_80099eb8,ovl0_D_80099ec4,ovl0_D_80099ecc,ovl0_D_80099ed8 0x41f00000=ovl0_D_80099ebc,ovl0_D_80099ed0 */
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

extern void func_80013f98(Vec3_800e5c24 *, Vec3_800e5c24 *, Vec3_800e5c24 *);
extern f32 func_80016ce0(f32);
extern void func_8001721c(Quat_800e5c24 *, Vec3_800e5c24 *, Vec3_800e5c24 *);
extern f32 func_80017de4(f32);
extern void func_80017edc(Mat_800e5c24 *, f32);
extern void func_80017f78(Mat_800e5c24 *, f32);
extern void func_80018240(Mat_800e5c24 *, f32);
extern void func_800183d4(Quat_800e5c24 *, Vec3_800e5c24 *, f32);
extern void func_800184c0(Quat_800e5c24 *, Vec3_800e5c24 *, f32);
extern f32 func_800188d0(Vec3_800e5c24 *);
extern f32 func_80018960(Vec3_800e5c24 *, Vec3_800e5c24 *);
extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern void func_80035cac(u16, s32, void *);
extern GameObj_800e5c24 *func_8003750c(u16);
extern ObjBody_800e5c24 *func_8003752c(u16);
extern void func_8005a480(AiPath_800e5c24 *, Vec3_800e5c24 *, Vec3_800e5c24 *, Vec3_800e5c24 *, f32, f32, f32);
extern void func_8005acf4(AiPath_800e5c24 *, Vec3_800e5c24 *, Vec3_800e5c24 *, Vec3_800e5c24 *, f32);
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern f32 func_8005cbd0(f32, f32, void *, WorldHit_800e5c24 *);
extern u8 ovl0_func_800e4d80(AiRec_800e5c24 *, AiPath_800e5c24 *);
extern void ovl0_func_800e4fcc(AiRec_800e5c24 *, AiPath_800e5c24 *, ObjBody_800e5c24 *, f32);
extern u8 ovl0_func_800e57c8(AiRec_800e5c24 *, void *);

extern AiMsg_800e5c24 ovl0_D_800fe070;
extern LevelActors_800e5c24 *D_801281a8;
extern s32 D_80128c28;
extern s32 D_80128c30[];
extern u8 D_80129470[];

#define FOLLOW_GROUND_800E5C24(sp_, body_, normal_, dt_) { \
    Vec3_800e5c24 v_; \
    Quat_800e5c24 q_; \
    f32 a_ = func_80017de4(func_80018960(&(sp_)->groundUp, (normal_))) * 57.29578f; \
    if (a_ > 0.0001f) { \
        f32 limit_ = (dt_) * 30.0f; \
        if (a_ > limit_) { \
            a_ = limit_; \
        } \
        func_80013f98(&v_, &(sp_)->groundUp, (normal_)); \
        func_800183d4(&q_, &v_, a_); \
        func_8001721c(&q_, &(sp_)->groundUp, &v_); \
        (sp_)->groundUp = v_; \
    } else { \
        (sp_)->groundUp = *(normal_); \
    } \
    a_ = func_80017de4(func_80018960(&(sp_)->groundUp, &(body_)->up)) * 57.29578f; \
    if (a_ > 0.0001f) { \
        func_80013f98(&v_, &(body_)->up, &(sp_)->groundUp); \
        func_800183d4(&q_, &v_, a_); \
        func_8001721c(&q_, &(body_)->fwd, &v_); \
        (body_)->fwd = v_; \
        func_8001721c(&q_, &(body_)->up, &v_); \
        (body_)->up = v_; \
    } \
}

s32 ovl0_func_800e5c24(AiRec_800e5c24 *ai, f32 dt) {
    Mat_800e5c24 m;
    Vec3_800e5c24 prev;
    AiMsg_800e5c24 msg;
    AiPath_800e5c24 *sp = &ai->path;
    ObjBody_800e5c24 *body = func_8003752c(ai->myId);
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
        if (sp->waitFlag != 0 && D_80129470[sp->waitFlag - 1] != sp->waitFlagValue) {
            holding = 1;
            goto after_advance;
        }
        if (sp->waitCounter != 0 && D_80128c30[sp->waitCounter - 1] < sp->waitCount) {
            holding = 1;
            goto after_advance;
        }
        if (ai->moveFlags & 2) {
            sp->waitCounter = 0;
            sp->waitFlag = 0;
            msg.kind = 3;
            func_80035cac(ai->myId, 9, &msg);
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
            func_80035cac(ai->myId, 9, &msg);
        }
    }

    sp->param += sp->paramRate * dt;
    if (sp->param > 1.0f) {
        PathDef_800e5c24 *def = sp->def;
        f32 roll;
        sp->laps++;
        if (def->endCounter != 0) {
            D_80128c30[def->endCounter - 1] += def->endDelta;
        }
        if (def->endFlag != 0) {
            D_80129470[def->endFlag - 1] = (u8)def->endFlagTo;
        }
        if (!ovl0_func_800e4d80(ai, sp)) {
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
        func_8005acf4(sp, &sp->def->pos, &sp->splinePos, &sp->angles, sp->param);
        sp->angles.z = roll;
        if (func_8003750c(ai->myId) != NULL) {
            ModelInst_800e5c24 *inst = func_8003750c(ai->myId)->inst;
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
    func_8005a480(sp, &sp->def->pos, &sp->splinePos, &sp->angles, sp->tangentSmooth, 1.0f, sp->param);
    body->vel.x = (sp->splinePos.x - prev.x) / dt;
    body->vel.y = (sp->splinePos.y - prev.y) / dt;
    body->vel.z = (sp->splinePos.z - prev.z) / dt;
    func_80018240(&m, sp->angles.z);
    func_80017edc(&m, sp->angles.x);
    func_80017f78(&m, sp->angles.y);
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

        func_80013f98(&side, &body->up, &body->fwd);
        func_80013f98(&level, &v, &side);
        func_800188d0(&level);
        func_80013f98(&v, &side, &level);
        func_800188d0(&v);
        func_800184c0(&q, &side, func_80016ce0(func_80018960(&body->fwd, &v)) * 57.29578f);
        func_8001721c(&q, &body->up, &v);
        body->up = v;
        func_8001721c(&q, &body->fwd, &v);
        body->fwd = v;
    }

    if (sp->param >= sp->eventParam) {
        ActorLink_800e5c24 *links = (ActorLink_800e5c24 *)((u8 *)sp->def + (sp->def->linksOfs + 0xD4));
        u16 linkIdx = sp->def->events[sp->eventIdx].link;
        eventFired = ovl0_func_800e57c8(ai, D_801281a8->zones[links[linkIdx].actor]);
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
        func_800184c0(&q, &body->fwd, -sp->liftRoll);
        func_8001721c(&q, &v, &d);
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
            func_800184c0(&q, &body->fwd, sp->offsetAngle);
            func_8001721c(&q, &v, &v);
            body->pos.x += v.x;
            body->pos.y += v.y;
            body->pos.z += v.z;
            if (func_8005c7e0(body->pos.x, body->pos.z, &D_80128c28, NULL) < body->pos.y) {
                HitMsg_800e5c24 hit;
                hit.sourceId = 0xFFFF;
                hit.shooterId = 0xFFFF;
                hit.type = 7;
                hit.damage = 0xFFFF;
                hit.pos = NULL;
                func_80035cac(ai->myId, 5, &hit);
            }
        } else {
            sp->offsetLen = 0.0f;
        }
    }

    if (!holding) {
        ovl0_func_800e4fcc(ai, sp, body, dt);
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
        func_80013f98(&v, &body->up, &body->fwd);
        if (sp->def->reversed == 0) {
            func_800184c0(&q, &v, func_80017de4(__cosf(sp->pitch * 3.1415927f)) * 57.29578f * 0.5f);
        } else {
            func_800184c0(&q, &v, -func_80017de4(__cosf(sp->pitch * 3.1415927f)) * 57.29578f * 0.5f);
        }
        func_8001721c(&q, &body->fwd, &v);
        body->fwd = v;
        func_8001721c(&q, &body->up, &v);
        body->up = v;
    }

    if (eventFired != 0) {
        func_80035cac(ai->myId, 9, &ovl0_D_800fe070);
        return 1;
    }

    if (ai->moveFlags & 4) {
        if (!(ai->moveFlags & 0x10)) {
            body->pos.y = func_8005c7e0(body->pos.x, body->pos.z, &D_80128c28, NULL) - sp->groundHeight * 0.25f;
        } else {
            WorldHit_800e5c24 hit;
            body->pos.y = func_8005cbd0(body->pos.x, body->pos.z, &D_80128c28, &hit) - sp->groundHeight * 0.25f;
            FOLLOW_GROUND_800E5C24(sp, body, &hit.normal, dt)
        }
    } else if (ai->moveFlags & 0x10) {
        WorldHit_800e5c24 hit;
        func_8005cbd0(body->pos.x, body->pos.z, &D_80128c28, &hit);
        FOLLOW_GROUND_800E5C24(sp, body, &hit.normal, dt)
    }

    return 0;
}
