/* @rodata_f32 0x3f000000=ovl0_D_80099f00 0x3f800000=ovl0_D_80099f30,ovl0_D_80099f44 0xbf800000=ovl0_D_80099f34,ovl0_D_80099f48 0x3f3504f3=ovl0_D_80099f38,ovl0_D_80099f40,ovl0_D_80099f4c 0xbf3504f3=ovl0_D_80099f3c,ovl0_D_80099f50,ovl0_D_80099f54 0x42652ee1=ovl0_D_80099f58,ovl0_D_80099f74 0x42e10000=ovl0_D_80099f5c 0x43340000=ovl0_D_80099f60 0xbe800000=ovl0_D_80099f64 0x3e800000=ovl0_D_80099f68 0x42800000=ovl0_D_80099f6c 0x41f00000=ovl0_D_80099f70 0x3c23d70a=ovl0_D_80099f78 */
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

extern double fabs(double);
extern s32 func_80003b60(void);
extern void func_80013f98(Vec3_800e6ef4 *, Vec3_800e6ef4 *, Vec3_800e6ef4 *);
extern void func_8001721c(Quat_800e6ef4 *, Vec3_800e6ef4 *, Vec3_800e6ef4 *);
extern f32 func_80017de4(f32);
extern void func_800183d4(Quat_800e6ef4 *, Vec3_800e6ef4 *, f32);
extern void func_800184c0(Quat_800e6ef4 *, Vec3_800e6ef4 *, f32);
extern f32 func_800188d0(Vec3_800e6ef4 *);
extern f32 func_80018960(Vec3_800e6ef4 *, Vec3_800e6ef4 *);
extern ObjBody_800e6ef4 *func_8003752c(u16);
extern void func_80051770(ObjBody_800e6ef4 *);
extern f32 func_8005c7e0(f32, f32, void *, void *);
extern s32 D_80128c28;

void ovl0_func_800e6ef4(Ai_800e6ef4 *ai, f32 dt) {
    Vec3_800e6ef4 off;
    Vec3_800e6ef4 dir;
    Vec3_800e6ef4 normal;
    Quat_800e6ef4 q;
    Vec3_800e6ef4 axis;
    AiRoam_800e6ef4 *r = &ai->roam;
    ObjBody_800e6ef4 *body = func_8003752c(ai->myId);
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
    func_800188d0(&dir);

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
        angle = func_80017de4(func_80018960(&dir, &body->fwd)) * 57.29578f;
        if (r->turning == 0) {
            if (r->aligned == 0) {
                func_800184c0(&q, &normal, 180.0f);
                func_8001721c(&q, &body->fwd, &dir);
                r->goal.x = -dir.x;
                r->goal.y = -dir.y;
                r->goal.z = -dir.z;
                r->turning = 1;
                r->aligned = 0;
                r->curTurnRate = r->turnRate;
            } else if (angle < 112.5f) {
            reaim:
                func_80013f98(&axis, &dir, &body->fwd);
                func_800183d4(&q, &axis, 180.0f - angle);
                func_8001721c(&q, &body->fwd, &r->goal);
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
