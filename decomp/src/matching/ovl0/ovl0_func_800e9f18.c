typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define NULL ((void *)0)

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;

typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    Vec3 vel;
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
    Vec3 targetPos;     /* 0x00 (arg0+0x08) */
    Vec3 goal;          /* 0x0C (arg0+0x14) */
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
    Vec3 escapePoint;   /* 0x70 */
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
    Vec3 areaPos;       /* 0xC8 */
    Vec3 areaCentre;    /* 0xD4 */
    Vec3 areaSize;      /* 0xE0 */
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

extern Camera *D_801298ec;
extern u8 D_80128c28;

extern s32 func_80003b60(void);
extern void func_80013f98(Vec3 *, Vec3 *, Vec3 *);
extern f32 func_80016ce0(f32);
extern void func_8001721c(Quat *, Vec3 *, Vec3 *);
extern f32 func_80017de4(f32);
extern void func_800183d4(Quat *, Vec3 *, f32);
extern void func_800184c0(Quat *, Vec3 *, f32);
extern void func_8001853c(Quat *, Quat *, Quat *);
extern f32 func_800188a4(Vec3 *);
extern void func_800188d0(Vec3 *);
extern f32 func_80018960(Vec3 *, Vec3 *);
extern void func_80035cac(u16, s32, void *);
extern GameObj *func_8003750c(u16);
extern ObjBody *func_8003752c(u16);
extern void func_800517d0(ObjBody *);
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern ObjBody *func_80061320(s32);
extern ObjBody *func_80061348(s32);
extern u16 func_800613c4(s32);
extern void ovl0_func_800e8cb0(AiRec *, f32);
extern s32 ovl0_func_800e97f4(AiRec *, f32, f32 *, f32 *);
extern f64 fabs(f64);

void ovl0_func_800e9f18(AiRec *ai, f32 dt) {
    Vec3 v1;
    Vec3 v2;
    Vec3 v3;
    Vec3 v4;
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
    ObjBody *f = func_8003752c(ai->myId);
    ObjBody *target;
    s32 dir;
    f32 tmp1;
    f32 tmp2;
    f32 dodgeScale;
    f32 ground;
    f32 turnK;

    if ((func_8003750c(func_800613c4(0))->flags & 0x10) == 0) {
        c->targetPos = func_80061320(0)->pos;
        target = func_80061348(0);
        haveTarget = 1;
    } else {
        target = &c->idleTarget;
        c->targetPos = c->idleTarget.pos;
        haveTarget = 0;
    }

    ovl0_func_800e8cb0(ai, dt);
    dir = ovl0_func_800e97f4(ai, dt, &pitch, &yaw);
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
            func_80013f98(&v4, &f->up, &f->fwd);
            func_800184c0(&qp, &v4, pitch);
            func_800184c0(&qy, &f->up, yaw);
            func_8001853c(&qy, &qp, &q);
            func_8001721c(&q, &f->fwd, &v3);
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

    ground = func_8005c7e0(f->pos.x, f->pos.z, &D_80128c28, NULL);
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
                tmp2 = func_800188a4(&v3);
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
        c->targetDist = func_800188a4(&v1);
        if (func_80018960(&v1, &f->fwd) >= 0.0f) {
            u8 watched;
            turnK = 1.0f;
            tmp1 = s->range + 0.1f;
            watched = (D_801298ec->slot >= 4 || (D_801298ec->flags & 0x10) != 0) ? 1 : 0;
            if (watched) {
                if (tmp1 < 3.0f) {
                    tmp1 = 3.0f;
                }
                if (c->targetDist <= tmp1) {
                    c->chaseSpeed = func_800188a4(&target->vel);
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
                    c->chaseSpeed = func_800188a4(&target->vel);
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
    tmp2 = func_800188a4(&v1);
    if (tmp2 != 0.0f) {
        func_800188d0(&v1);
        tmp1 = func_80017de4(func_80018960(&v1, &f->fwd)) * 57.29578f;
        if (tmp1 != 0.0f) {
            if (c->turnRate * turnK * dt < tmp1) {
                tmp1 = c->turnRate * turnK * dt;
            }
            func_80013f98(&v2, &f->fwd, &v1);
            func_800183d4(&q, &v2, tmp1);
            func_8001721c(&q, &f->fwd, &v2);
            f->fwd = v2;
            func_8001721c(&q, &f->up, &v2);
            f->up = v2;
            func_800517d0(f);
            c->straightTime = 0.0f;
            c->lastGoalDist = tmp2;
        } else {
            c->straightTime = c->straightTime + dt;
            if (tmp2 > c->lastGoalDist && c->straightTime > 0.5f) {
                f32 r = (f32)(func_80003b60() & 0x7f) - 64.0f;
                func_800184c0(&q, &f->up, r / (64.0f / (c->turnRate * dt)));
                func_8001721c(&q, &f->fwd, &v2);
                f->fwd = v2;
                func_8001721c(&q, &f->up, &v2);
                f->up = v2;
                func_800517d0(f);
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
    func_80013f98(&v3, &f->up, &f->fwd);
    func_80013f98(&v4, &v1, &f->fwd);
    tmp2 = func_800188a4(&v4);
    if (tmp2 > 0.000001f) {
        f32 maxRoll;
        v4.x = v4.x / tmp2;
        v4.y = v4.y / tmp2;
        v4.z = v4.z / tmp2;
        func_80013f98(&v1, &f->fwd, &v4);
        func_800188d0(&v1);
        tmp1 = -func_80016ce0(func_80018960(&v3, &v1)) * 57.29578f;
        maxRoll = c->turnRate * dt;
        if (fabs((f64)tmp1) > (f64)maxRoll) {
            tmp1 = maxRoll * (tmp1 < 0.0f ? -1.0f : 1.0f);
        }
        func_800184c0(&q, &f->fwd, tmp1);
        func_8001721c(&q, &f->up, &v4);
        f->up = v4;
    }

    if (ground <= f->pos.y) {
crash:
        noteMsg.kind = 6;
        noteMsg.a0 = 0xFFFF;
        noteMsg.a2 = 0xFFFF;
        func_80035cac(ai->myId, 9, &noteMsg);
    } else if (s->grid_3_1 == 0 && c->blockerId != 0xFFFF) {
        GameObj *hit = func_8003750c(c->blockerId);
        ModelDef **inst = (ModelDef **)hit->inst;
        if (inst != NULL) {
            tmp2 = 3.0f - (*inst)->radiusSq;
            if (tmp2 > 0.0f) {
                hitMsg.sourceId = 0xFFFF;
                hitMsg.shooterId = 0xFFFF;
                hitMsg.type = 0;
                hitMsg.damage = (u16)(u32)(66.666664f * tmp2);
                hitMsg.pos = NULL;
                func_80035cac(c->blockerId, 5, &hitMsg);
            }
        }
        goto crash;
    }
}