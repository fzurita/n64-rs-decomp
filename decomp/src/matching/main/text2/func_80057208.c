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
#include "f5_fpu_intrinsics.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} ObjFrame;

typedef struct {
    ObjFrame frame;
    Vec3 vel;
} ObjBody; /* 0x30 bytes */

typedef struct {
    u8 pad00[0x48];
    f32 radiusSq;
} ModelDef;

typedef struct {
    ModelDef *def;
    void *lodDist;
    u8 pad08[0x20];
    f32 mtx[12]; /* +0x28 */
} ModelInst;

typedef struct {
    u32 pad00;
    void *data;      /* +0x04 */
    ObjFrame *frame; /* +0x08 */
    ModelInst *inst; /* +0x0C */
    u8 pad10[0x06];
    u16 id;          /* +0x16 */
    u8 flags;        /* +0x18 */
    s8 priority;     /* +0x19 */
} GameObj;

typedef struct {
    Vec3 size;       /* +0x00 */
    ObjFrame *frame; /* +0x0C */
    f32 speed;       /* +0x10 */
    s32 type;        /* +0x14 */
    u16 ownerId;     /* +0x18 */
    u16 pad1A;
    u16 damage;      /* +0x1C */
} ProjectileParams;

typedef struct {
    Vec3 pos;        /* +0x00 */
    f32 radius;      /* +0x0C */
    s16 flags;       /* +0x10 */
    u16 pad12;
    void *palette;   /* +0x14 */
    u8 colour;       /* +0x18 */
    u8 colour2;      /* +0x19 */
    u16 pad1A;
    f32 rate;        /* +0x1C */
} DLightParams; /* 0x20 bytes */

typedef struct {
    u8 raw[0x28];
} WorldHit;

typedef struct {
    u16 sourceId;    /* +0x00 */
    u16 shooterId;   /* +0x02 */
    u16 type;        /* +0x04 */
    u16 damage;      /* +0x06 */
    void *pos;       /* +0x08 */
    u32 pad0C;
} ObjHitMsg; /* 0x10 bytes */

typedef struct {
    s16 kind;          /* +0x00 */
    u16 targetId;      /* +0x02 */
    f32 steerInterval; /* +0x04 */
    f32 maxActiveTime; /* +0x08 */
    f32 maxSpeed;      /* +0x0C */
    f32 turnRate;      /* +0x10 */
    u8 mode;           /* +0x14 */
    u8 pad15[3];
    f32 value;         /* +0x18 */
} MissileModifyMsg;

typedef struct {
    u8 raw[0x44];
} SndEmitter;

typedef struct {
    ModelInst *inst;   /* +0x00 */
    ObjBody body;      /* +0x04..0x33 */
    Vec3 scale;        /* +0x34..0x3F */
    f32 age;           /* +0x40 */
    u16 ownerId;       /* +0x44 */
    u16 lightId;       /* +0x46 */
    u16 damage;        /* +0x48 */
    s16 type;          /* +0x4A */
    u16 targetList;    /* +0x4C */
    u16 targetNode;    /* +0x4E */
    u8 homing;         /* +0x50 */
    u8 hasTarget;      /* +0x51 */
    u8 burnedOut;      /* +0x52 */
    u8 avoidGround;    /* +0x53 */
    f32 burnTime;      /* +0x54 */
    f32 speed;         /* +0x58 */
    f32 accel;         /* +0x5C */
    f32 steerTimer;    /* +0x60 */
    f32 steerInterval; /* +0x64 */
    f32 turnRate;      /* +0x68 */
    f32 maxSpeed;      /* +0x6C */
    f32 homeDelay;     /* +0x70 */
    f32 soundTimer;    /* +0x74 */
    u16 trailId;       /* +0x78 */
    u8 targetIsPlayer; /* +0x7A */
    u8 soundOn;        /* +0x7B */
    SndEmitter emitter;/* +0x7C..0xBF */
    u8 soundSlot;      /* +0xC0 */
    u8 splits;         /* +0xC1 */
    u8 unkC2;          /* +0xC2 */
    u8 passTarget;     /* +0xC3 */
} MissileVars;

extern f32 func_800188a4(Vec3 *);
extern u16 func_800359c8(GameObj *);
extern u16 func_80035a54(u16, GameObj *);
extern void func_80035ba0(u16, GameObj *);
extern void func_80035cac(u16, s32, void *);
extern void func_80036144(u16);
extern u16 func_80036ff8(u16, void *);
extern u16 func_800373bc(void *, void *, s32, s32);
extern GameObj *func_8003750c(u16);
extern void func_80043a9c(void);
extern ModelInst *func_8004e714(void *);
extern void func_8004f000(ModelInst *);
extern void func_8004f4f0(void *, ModelInst *, ObjFrame *, f32);
extern void func_80051484(f32 *, ObjFrame *, Vec3 *);
extern u16 func_800562fc(ObjBody *, u16, f32, u16, u16, WorldHit *);
extern void func_80056438(Vec3 *);
extern void func_800566d0(MissileVars *, ObjBody *, f32);
extern void func_80056ce0(MissileVars *, f32);
extern void func_80056f0c(MissileVars *, f32);
extern void func_80058b64(Vec3 *);
extern void func_80058ba0(void *, f32);
extern f32 func_8005c7e0(f32, f32, void *, s32);
extern void func_8005f6bc(ModelInst *, Vec3 *);
extern s32 func_80061370(s32);
extern u16 func_800613c4(s32);
extern u16 func_80067370(u16, f32, s32, Vec3 *, u8 *, s32, s32);
extern void func_800675cc(u16);
extern void func_800864bc(void *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32);
extern void func_800866c0(SndEmitter *, Vec3 *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(SndEmitter *);
extern void func_80086958(SndEmitter *, Vec3 *, Vec3 *, s32);

extern u8 D_80092dc0[];
extern void *D_80092dd0[];
extern s32 D_80092e30;
extern u8 D_80121709;
extern s32 D_80121748[];
extern u8 *D_801217d4;
extern s32 D_80128c28;
extern u16 D_8012a136;
extern u16 D_8012a138;
extern u16 D_8012a14c;
extern void *D_8012a310;
extern SndEmitter D_8012a320[];
extern u8 D_8012a430;
extern u8 D_8012a434[];
extern Vec3 D_8012a6f8;

s32 func_80057208(GameObj *obj, u16 msg, void *data) {
    MissileVars *v = (MissileVars *)obj->data;
    DLightParams lp;
    Vec3 offset;
    WorldHit hit;
    ObjHitMsg m;
    ObjBody aim;

    switch (msg) {
    case 1: {
        ObjFrame *src;
        f32 ahead;
        u8 *colours;

        v->inst = func_8004e714(D_80092dd0[((ProjectileParams *)data)->type]);
        v->inst->lodDist = &D_80092e30;
        obj->frame = &v->body.frame;
        obj->inst = v->inst;
        src = ((ProjectileParams *)data)->frame;
        v->scale = ((ProjectileParams *)data)->size;
        v->body.frame.fwd = src->fwd;
        v->body.frame.up = src->up;
        v->body.vel.x = src->fwd.x * ((ProjectileParams *)data)->speed;
        v->body.vel.y = src->fwd.y * ((ProjectileParams *)data)->speed;
        v->body.vel.z = src->fwd.z * ((ProjectileParams *)data)->speed;
        ahead = sqrtf(v->inst->def->radiusSq) * v->scale.z;
        v->body.frame.pos.x = src->pos.x + src->fwd.x * ahead + v->body.vel.x / 30.0f;
        v->body.frame.pos.y = src->pos.y + src->fwd.y * ahead + v->body.vel.y / 30.0f;
        v->body.frame.pos.z = src->pos.z + src->fwd.z * ahead + v->body.vel.z / 30.0f;
        v->speed = func_800188a4(&v->body.vel);
        v->accel = 0.0f;
        v->damage = ((ProjectileParams *)data)->damage;
        v->ownerId = ((ProjectileParams *)data)->ownerId;
        v->age = 0.0f;
        v->homeDelay = 0.2f;
        v->type = (s16)((ProjectileParams *)data)->type;
        v->hasTarget = 0;
        v->homing = 0;
        v->targetList = 0xFFFF;
        v->burnedOut = 0;
        v->steerTimer = 0.0f;
        v->steerInterval = 0.0f;
        v->avoidGround = 1;
        if (v->type == 14) {
            v->burnTime = 0.2f;
            v->splits = 1;
        } else {
            v->splits = 0;
            v->burnTime = 3.0f;
        }
        if (D_80121709 != 0) {
            v->burnTime = 0.8f;
        }
        v->unkC2 = 0;
        v->passTarget = 0;
        v->targetIsPlayer = 0;
        v->soundSlot = 0xFF;
        v->soundOn = 0;
        v->soundTimer = 0.0f;
        v->turnRate = 5.0f;
        v->maxSpeed = 5.0f;

        lp.pos.x = v->body.frame.pos.x;
        lp.pos.y = v->body.frame.pos.y;
        lp.pos.z = v->body.frame.pos.z;
        lp.radius = 1.3f;
        lp.palette = D_8012a310;
        lp.colour = D_80092dc0[v->type];
        lp.colour2 = D_80092dc0[v->type] + 0x10;
        lp.rate = 60.0f;
        lp.flags = 0x100;
        v->lightId = func_800373bc((void *)func_80043a9c, &lp, 2, (u8)(obj->priority + 10));
        switch (v->type) {
        case 10:
        case 14:
            colours = D_801217d4 + 0x140;
            func_80035a54(D_8012a136, obj);
            break;
        case 13:
            colours = D_801217d4 + 0x180;
            func_80035a54(D_8012a136, obj);
            if (((ProjectileParams *)data)->ownerId == func_800613c4(0) && func_80061370(0) == 8) {
                colours = D_801217d4 + 0x1A0;
                if (v->lightId != 0xFFFF) {
                    lp.colour = 0x30;
                    lp.colour2 = 0x40;
                    lp.rate = 60.0f;
                    lp.flags = 0x102;
                    lp.palette = D_8012a310;
                    func_80035cac(v->lightId, 0x1000, &lp);
                }
            }
            break;
        default:
            colours = D_801217d4 + 0x160;
            func_80035a54(D_8012a138, obj);
            break;
        }
        func_80035a54(D_8012a14c, obj);
        {
            f32 z = 0.0f;
            offset.y = z;
            offset.x = z;
            offset.z = -0.1f;
        }
        v->trailId = func_80067370(obj->id, 0.03f, 0xC, &offset, colours, 0, 1);
        return 1;
    }
    case 2:
        if (v->lightId != 0xFFFF) {
            func_80036144(v->lightId);
        }
        if (v->soundOn == 1) {
            v->soundOn = 0;
            func_800868bc(&v->emitter);
        }
        if (v->soundSlot != 0xFF) {
            func_800868bc(&D_8012a320[v->soundSlot]);
            D_8012a434[D_8012a430++] = v->soundSlot;
        }
        if (v->homing == 1 && v->targetList != 0xFFFF && func_80036ff8(v->targetList, NULL) != 0xFFFF) {
            func_80035ba0(v->targetNode, func_8003750c(v->targetNode));
        }
        func_8004f000(v->inst);
        return 1;
    case 3: {
        f32 dt = *(f32 *)data;
        f32 h;
        f32 d, distSq;

        v->age += dt;
        if (v->age >= v->homeDelay && v->hasTarget == 1) {
            v->homing = 1;
        }
        if (v->burnedOut == 0) {
            u16 ignore;
            u16 hitId;

            if (v->age >= v->burnTime) {
                v->burnedOut = 1;
                v->accel = 0.0f;
                if (v->soundOn == 1) {
                    v->soundOn = 0;
                    func_800868bc(&v->emitter);
                }
                if (v->trailId != 0xFFFF) {
                    func_800675cc(v->trailId);
                }
                if (v->splits != 0) {
                    func_80056f0c(v, dt);
                    goto delete_self;
                }
            }
            if (v->homing == 0 || v->targetList == 0xFFFF) {
straight:
                v->body.frame.pos.x += v->body.vel.x * dt;
                v->body.frame.pos.y += v->body.vel.y * dt;
                v->body.frame.pos.z += v->body.vel.z * dt;
            } else {
                u16 id = func_80036ff8(v->targetList, NULL);
                if (id != 0xFFFF) {
                    GameObj *target = func_8003750c(id);
                    if (target->inst != NULL) {
                        aim = *(ObjBody *)target->frame;
                        func_8005f6bc(target->inst, &aim.frame.pos);
                        func_800566d0(v, &aim, dt);
                    } else {
                        func_800566d0(v, (ObjBody *)target->frame, dt);
                    }
                } else {
                    v->homing = 0;
                    goto straight;
                }
            }
            hitId = func_800562fc(&v->body, obj->id, dt, (v->age < 1.0f) ? v->ownerId : 0xFFFF, D_8012a14c, &hit);
            if (hitId != 0xFFFF) {
                if (v->ownerId == func_800613c4(0)) {
                    D_80121748[2]++;
                }
                m.sourceId = obj->id;
                m.shooterId = v->ownerId;
                m.type = (u16)v->type;
                m.damage = v->damage;
                m.pos = &hit;
                func_80035cac(hitId, 5, &m);
                if (m.sourceId == 0xFFFF) {
                    goto explode;
                }
            }
        } else {
            func_80056ce0(v, dt);
        }
        h = func_8005c7e0(v->body.frame.pos.x, v->body.frame.pos.z, &D_80128c28, 0);
        if (h <= v->body.frame.pos.y) {
            v->body.frame.pos.y = h;
explode:
            aim.frame.pos.x = 0.0f;
            aim.frame.pos.y = 0.0f;
            aim.frame.pos.z = 0.0f;
            func_80058b64(&v->body.frame.pos);
            func_800864bc(NULL, &v->body.frame.pos, &aim.frame.pos, 24.0f, 0.5f, 0, 0x20, 0x7D, 0x50);
            func_80056438(&v->body.frame.pos);
            goto delete_self;
        }
        if (v->lightId != 0xFFFF) {
            lp.pos.x = v->body.frame.pos.x;
            lp.pos.y = v->body.frame.pos.y;
            lp.pos.z = v->body.frame.pos.z;
            lp.radius = 1.3f;
            lp.flags = 1;
            func_80035cac(v->lightId, 0x1000, &lp);
        }
        d = v->body.frame.pos.x - D_8012a6f8.x;
        distSq = d * d;
        d = v->body.frame.pos.y - D_8012a6f8.y;
        distSq += d * d;
        d = v->body.frame.pos.z - D_8012a6f8.z;
        distSq += d * d;
        if (v->soundSlot != 0xFF) {
            if (distSq > 2.25f) {
                func_800868bc(&D_8012a320[v->soundSlot]);
                D_8012a434[D_8012a430++] = v->soundSlot;
                v->soundSlot = 0xFF;
            } else {
                func_80086958(&D_8012a320[v->soundSlot], &v->body.frame.pos, &v->body.vel, 0x50);
            }
        } else if (D_8012a430 != 0 && distSq < 2.25f) {
            v->soundSlot = D_8012a434[--D_8012a430];
            func_800866c0(&D_8012a320[v->soundSlot], &v->body.frame.pos, &v->body.vel, 1.5f, 0.5f, 0xF, 0x32, 0xA, 0x50, 0x14);
        }
        return 1;
    }
    case 4:
        func_80051484(v->inst->mtx, &v->body.frame, &v->scale);
        func_8004f4f0(*(void **)data, v->inst, &v->body.frame, 1.0f);
        if (v->soundOn != 0) {
            func_80086958(&v->emitter, &v->body.frame.pos, &v->body.vel, 0x28);
        }
        return 1;
    case 10: {
        MissileModifyMsg *mc = (MissileModifyMsg *)data;
        switch (mc->kind) {
        case 0:
            if (v->type == 14) {
                v->passTarget = 1;
            } else if (mc->targetId != 0xFFFF && (v->targetList != 0xFFFF || (v->targetList = func_800359c8(obj)) != 0xFFFF)) {
                v->targetNode = func_80035a54(v->targetList, func_8003750c(mc->targetId));
                if (v->targetNode != 0xFFFF) {
                    v->hasTarget = 1;
                    v->steerInterval = mc->steerInterval;
                    if (mc->maxActiveTime != 0.0f) {
                        v->burnTime = mc->maxActiveTime;
                    } else {
                        v->burnTime = 12.0f;
                    }
                    if (mc->mode < 2) {
                        v->avoidGround = mc->mode;
                    } else {
                        v->avoidGround = 1;
                    }
                    if (mc->maxSpeed > 0.0f) {
                        v->maxSpeed = mc->maxSpeed;
                    }
                    if (mc->turnRate >= 0.0f) {
                        v->turnRate = mc->turnRate;
                    }
                    if (mc->targetId == func_800613c4(0)) {
                        v->targetIsPlayer = 1;
                    }
                }
            }
            break;
        case 3:
            v->maxSpeed = mc->value;
        case 1: {
            f32 dmg = (f32)v->damage * mc->value;
            if (dmg > 65535.0f) {
                dmg = 65535.0f;
            }
            v->damage = (u16)(u32)dmg;
            break;
        }
        case 4:
            v->homeDelay = mc->value;
            break;
        case 5:
            v->unkC2 = 1;
            break;
        }
        return 1;
    }
    case 5:
        if (v->type == 11) {
            ObjHitMsg *hitMsg = (ObjHitMsg *)data;
            if (hitMsg->pos != NULL) {
                func_80058ba0(hitMsg->pos, 0.4f);
            }
            func_800864bc(NULL, &v->body.frame.pos, &v->body.frame.pos, 20.0f, 0.4f, 0, 0x21, 0x78, 0x50);
            if (hitMsg->sourceId != 0xFFFF) {
                func_80036144(hitMsg->sourceId);
            }
delete_self:
            func_80036144(obj->id);
            return 1;
        }
        return 1;
    case 11: {
        u16 *reply = (u16 *)data;
        switch (v->type) {
        case 10:
        case 11:
            reply[1] = 0x1002;
            break;
        case 13:
            reply[1] = 0x1003;
            break;
        case 14:
            reply[1] = 0x1004;
            break;
        }
        return 1;
    }
    }
    return 1;
}
