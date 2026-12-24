/* @rodata_f32 0x47c35000=ovl0_D_80099ce0 0x3c23d70a=ovl0_D_80099ce4,ovl0_D_80099ce8 0x42f00000=ovl0_D_80099cec,ovl0_D_80099d14 0x42800000=ovl0_D_80099cf0,ovl0_D_80099d1c,ovl0_D_80099d24 0x43200000=ovl0_D_80099cf4 0x3f800000=ovl0_D_80099d00,ovl0_D_80099d08,ovl0_D_80099d38,ovl0_D_80099d3c 0x3e800000=ovl0_D_80099d04,ovl0_D_80099d2c,ovl0_D_80099d50,ovl0_D_80099d5c 0x40490fdb=ovl0_D_80099d0c,ovl0_D_80099d40,ovl0_D_80099d4c 0x3f000000=ovl0_D_80099d10,ovl0_D_80099d44 0x41200000=ovl0_D_80099d18 0x3ec0c0c1=ovl0_D_80099d20,ovl0_D_80099d28 0x43b40000=ovl0_D_80099d30,ovl0_D_80099d48 0x43340000=ovl0_D_80099d34 0x42b40000=ovl0_D_80099d54 0x3c8efa35=ovl0_D_80099d58 0x3727c5ac=ovl0_D_80099d60 0x42652ee1=ovl0_D_80099d64 */
/* @rodata_f64 0x3fb99999a0000000=ovl0_D_80099cf8 */
extern float fabsf(float);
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

extern double fabs(double);
extern s32 func_80003b60(void);
extern void func_80013f98(Vec3_800e4fcc *, Vec3_800e4fcc *, Vec3_800e4fcc *);
extern void func_8001721c(Quat_800e4fcc *, Vec3_800e4fcc *, Vec3_800e4fcc *);
extern void func_80017578(Quat_800e4fcc *, Quat_800e4fcc *, f32, Quat_800e4fcc *);
extern f32 func_80017dc0(f32, f32);
extern f32 func_80017de4(f32);
extern void func_800182cc(Quat_800e4fcc *, s32, f32);
extern void func_800184c0(Quat_800e4fcc *, Vec3_800e4fcc *, f32);
extern f32 func_800188a4(Vec3_800e4fcc *);
extern f32 func_800188d0(Vec3_800e4fcc *);
extern f32 func_80018960(Vec3_800e4fcc *, Vec3_800e4fcc *);
extern f32 __cosf(f32);
extern void func_80051770(ObjBody_800e4fcc *);

void ovl0_func_800e4fcc(void *arg0, AiPath_800e4fcc *p, ObjBody_800e4fcc *body, f32 dt) {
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
        step = fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 160.0f) + 0.10000000149011612;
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
            delta = fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 0.3764706f) + ten;
        } else {
            delta = -(fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 0.3764706f) + ten);
        }
        delta *= p->speed * 0.25f;
        p->rollGoal = func_80017dc0(p->roll + delta + 360.0f, 360.0f);
        p->rollT = 0.0f;
        p->rollFrom = p->roll;
        delta = fabsf(p->rollGoal - p->rollFrom);
        if (delta > 180.0f) {
            delta = 360.0f - delta;
        }
        end = func_80017dc0(p->rollFrom + delta, 360.0f);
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
    p->roll = func_80017dc0(p->roll, 360.0f);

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
    func_800184c0(&q, &body->fwd, -p->roll);
    func_8001721c(&q, &bob, &d);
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
    if (func_800188a4(&vel) > 0.00001f && func_800188a4(&dv) > 0.00001f) {
        Vec3_800e4fcc axis;
        Quat_800e4fcc t;
        Quat_800e4fcc s;
        f32 a;

        func_800188d0(&vel);
        func_800188d0(&dv);
        func_80013f98(&axis, &dv, &body->fwd);
        a = func_80017de4(func_80018960(&vel, &body->fwd)) * 57.29578f;
        a *= p->speed * 0.25f;
        func_800184c0(&t, &axis, -a);
        if (a > p->turnLimit) {
            func_80017578(&p->turn, &t, p->turnLimit / a, &s);
            t = s;
        }
        p->turn = t;
        func_8001721c(&t, &body->fwd, &dv);
        body->fwd = dv;
        func_8001721c(&t, &body->up, &dv);
        body->up = dv;
        func_80051770(body);
    }
    } else {
        func_800182cc(&p->turn, 2, 0.0f);
        p->prevVel.x = 0.0f;
        p->prevVel.y = 0.0f;
        p->prevVel.z = 0.0f;
    }
}
