/* @rodata_f32 0x3f800000=ovl0_D_80099edc 0x42652ee1=ovl0_D_80099ee0,ovl0_D_80099ef8 0x42e10000=ovl0_D_80099ee4 0x43340000=ovl0_D_80099ee8 0x3e800000=ovl0_D_80099eec 0x42800000=ovl0_D_80099ef0 0x41f00000=ovl0_D_80099ef4 0x3c23d70a=ovl0_D_80099efc */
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

extern double fabs(double);
extern s32 func_80003b60(void);
extern void func_80013f98(Vec3_800e69c4 *, Vec3_800e69c4 *, Vec3_800e69c4 *);
extern void func_8001721c(Quat_800e69c4 *, Vec3_800e69c4 *, Vec3_800e69c4 *);
extern f32 func_80017de4(f32);
extern void func_800183d4(Quat_800e69c4 *, Vec3_800e69c4 *, f32);
extern void func_800184c0(Quat_800e69c4 *, Vec3_800e69c4 *, f32);
extern f32 func_800188a4(Vec3_800e69c4 *);
extern f32 func_800188d0(Vec3_800e69c4 *);
extern f32 func_80018960(Vec3_800e69c4 *, Vec3_800e69c4 *);
extern ObjBody_800e69c4 *func_8003752c(u16);
extern void func_80051770(ObjBody_800e69c4 *);
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern s32 D_80128c28;

void ovl0_func_800e69c4(Ai_800e69c4 *ai, f32 dt) {
    Vec3_800e69c4 off;
    Vec3_800e69c4 dir;
    Quat_800e69c4 q;
    Vec3_800e69c4 axis;
    AiRoam_800e69c4 *r = &ai->roam;
    ObjBody_800e69c4 *body = func_8003752c(ai->myId);
    f32 len;
    f32 angle;
    f32 maxStep;

    {
        f32 t = 1.0f;
        off.x = (body->pos.x + body->vel.x * t) - r->area->pos.x;
        off.y = (body->pos.y + body->vel.y * t) - r->area->pos.y;
        off.z = (body->pos.z + body->vel.z * t) - r->area->pos.z;
    }
    len = func_800188a4(&off);
    if (len == 0.0f) {
        len = 1.0f;
    }
    dir.x = off.x / len;
    dir.y = off.y / len;
    dir.z = off.z / len;
    angle = func_80017de4(func_80018960(&dir, &body->fwd)) * 57.29578f;
    len = func_800188a4(&off);
    if (len >= r->area->radius) {
        if (r->turning == 0) {
            if (r->aligned == 0) {
                func_800184c0(&q, &dir, 180.0f);
                func_8001721c(&q, &body->fwd, &dir);
                r->goal.x = -dir.x;
                r->goal.y = -dir.y;
                r->goal.z = -dir.z;
                r->turning = 1;
                r->aligned = 0;
                r->curTurnRate = r->turnRate;
            } else if (angle < 112.5f) {
                func_80013f98(&axis, &dir, &body->fwd);
                func_800183d4(&q, &axis, 180.0f - angle);
                func_8001721c(&q, &body->fwd, &r->goal);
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
                r->timer = r->waitMin + fabs((((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / r->waitVar)));
                angle = r->wanderMin + fabs((((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / r->wanderVar)));
                func_800184c0(&q, &body->up, (func_80003b60() & 1) ? angle : -angle);
                func_8001721c(&q, &body->fwd, &r->goal);
                r->turning = 1;
                r->curTurnRate = r->wanderTurn;
            }
        }
        r->aligned = 0;
    }

    maxStep = r->curTurnRate * 30.0f * dt;
    if ((ai->moveFlags & 4) != 0) {
        r->goal.y = 0.0f;
        func_800188d0(&r->goal);
    }
    if (r->turning != 0) {
        angle = func_80017de4(func_80018960(&r->goal, &body->fwd)) * 57.29578f;
        if (angle > 0.01f) {
            func_80013f98(&axis, &body->fwd, &r->goal);
            if (angle > maxStep) {
                angle = maxStep;
            }
            func_800183d4(&q, &axis, angle);
            func_8001721c(&q, &body->fwd, &dir);
            body->fwd = dir;
            func_8001721c(&q, &body->up, &dir);
            body->up = dir;
            func_80051770(body);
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
        body->pos.y = func_8005c7e0(body->pos.x, body->pos.z, &D_80128c28, NULL);
    }
}
