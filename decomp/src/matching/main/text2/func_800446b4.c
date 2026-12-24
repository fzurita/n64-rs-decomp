typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif
#include "f5_fpu_intrinsics.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 m[3][3];
    Vec3f t;
} Matrix;

typedef struct Camera Camera;
struct Camera {
    union {
        u32 allFlags;
        struct {
            u16 flags;
            u16 mode;
        } s;
    } u;
    u16 aimMode;
    u16 pad6;
    u32 pad8;
    s32 player;
    Vec3f pos;
    Vec3f euler;
    Matrix mtx;
    Vec3f offset;
    u8 pad64[0xC];
    Matrix *targetMtx;
    Matrix *lookMtx;
    Vec3f lookOffset;
    u8 pad84[0xC];
    Vec3f *eulerSrc;
    f32 followDist;
    f32 speed;
    f32 maxSpeed;
    u32 padA0;
    f32 prevDt;
    u8 padA8[0x14];
    Camera *blendA;
    Camera *blendB;
    f32 blendT;
    f32 blendDur;
    f32 blendDelay;
};

typedef struct {
    u32 pad0;
    Camera *cam;
    u8 pad8[0x13C];
} Viewport;

extern void func_80013e38(Matrix *, Vec3f *, Vec3f *);
extern f32 func_800188a4(Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_800440d0(Camera *);
extern void func_80044468(Camera *, f32);
extern void func_8005b4a0(void);
extern void func_8009ae20(Matrix *, Vec3f *, Vec3f *);
extern void func_8009b110(Matrix *, Vec3f *, Vec3f *);
extern void func_8009b62c(Vec3f *);
extern void func_8009b6bc(Vec3f *, Vec3f *, f32, Vec3f *);

extern u8 D_801288c4;
extern u8 D_80129408;
extern Viewport D_801298e8[];

void func_800446b4(Camera *arg0, f32 arg1) {
    Vec3f v1;
    Vec3f v2;
    Vec3f v3;
    Matrix tmpMtx;
    Vec3f diff;
    Vec3f bA;
    Vec3f bB;
    Vec3f oldPos;
    f32 desiredSpeed = 0.0f;

    if (D_801288c4 != 0) {
        return;
    }
    if (D_80129408 != 0 && arg0->u.s.mode != 4) {
        return;
    }

    oldPos = arg0->pos;

    switch (arg0->u.s.mode) {
        case 0:
            func_8009b110(&arg0->mtx, &arg0->pos, &arg0->euler);
            break;

        case 2:
            v1 = arg0->offset;
            func_8009b110(&arg0->mtx, &arg0->pos, &arg0->euler);
            if (v1.x != 0.0f || v1.y != 0.0f || v1.z != 0.0f) {
                func_80013e38(&arg0->mtx, &v1, &v2);
                arg0->mtx.t.x = v2.x;
                arg0->mtx.t.y = v2.y;
                arg0->mtx.t.z = v2.z;
            }
            break;

        case 1:
            if (arg0->u.s.flags & 0x200) {
                func_8009ae20(arg0->targetMtx, &arg0->pos, &arg0->euler);
                arg0->euler.y = 0.0f;
                arg0->euler.z = 0.0f;
                func_8009b110(&arg0->mtx, &arg0->pos, &arg0->euler);
            } else {
                arg0->mtx = *arg0->targetMtx;
            }
            if (arg0->eulerSrc != NULL) {
                arg0->euler = *arg0->eulerSrc;
                arg0->pos.x = arg0->targetMtx->t.x;
                arg0->pos.y = arg0->targetMtx->t.y;
                arg0->pos.z = arg0->targetMtx->t.z;
            } else {
                func_8009ae20(&arg0->mtx, &arg0->pos, &arg0->euler);
            }
            v1 = arg0->offset;
            if (v1.x != 0.0f || v1.y != 0.0f || v1.z != 0.0f) {
                func_80013e38(&arg0->mtx, &v1, &v2);
                arg0->mtx.t.x = v2.x;
                arg0->mtx.t.y = v2.y;
                arg0->mtx.t.z = v2.z;
            }
            break;

        case 3: {
            f32 dist;
            tmpMtx = *arg0->targetMtx;
            v1 = arg0->offset;
            if (v1.x != 0.0f || v1.y != 0.0f || v1.z != 0.0f) {
                func_80013e38(&tmpMtx, &v1, &v2);
                tmpMtx.t.x = v2.x;
                tmpMtx.t.y = v2.y;
                tmpMtx.t.z = v2.z;
            } else {
                v2.x = tmpMtx.t.x;
                v2.y = tmpMtx.t.y;
                v2.z = tmpMtx.t.z;
            }
            if (arg0->prevDt < arg1 && arg0->prevDt != 0.0f) {
                v1.x = v2.x - arg0->pos.x;
                v1.y = v2.y - arg0->pos.y;
                v1.z = v2.z - arg0->pos.z;
                func_8009b62c(&v1);
                arg0->pos.x += arg0->speed * (arg1 - arg0->prevDt) * v1.x;
                arg0->pos.y += arg0->speed * (arg1 - arg0->prevDt) * v1.y;
                arg0->pos.z += arg0->speed * (arg1 - arg0->prevDt) * v1.z;
                arg1 = arg0->prevDt;
                arg0->mtx.t.y = arg0->pos.y;
                arg0->mtx.t.x = arg0->pos.x;
                arg0->mtx.t.z = arg0->pos.z;
            }
            arg0->prevDt = arg1;
            diff.x = v2.x - arg0->pos.x;
            diff.y = v2.y - arg0->pos.y;
            diff.z = v2.z - arg0->pos.z;
            dist = func_800188a4(&diff);
            if (dist > 0.01f) {
                f32 ratio = fabsf(dist - arg0->followDist);
                f32 dv;
                f32 step;
                f32 absStep;

                if (ratio > 1.0f) {
                    ratio = 1.0f;
                }
                desiredSpeed = ratio * arg0->maxSpeed;
                dv = desiredSpeed - arg0->speed;
                step = arg0->maxSpeed * arg1;
                absStep = (f32)(fabs((f64)dv) * (f64)arg1);
                if (absStep < step) {
                    step = absStep;
                }
                if (step < 0.01f) {
                    step = 0.0f;
                }
                if (dv > 0.0f) {
                    arg0->speed += step;
                } else {
                    arg0->speed -= step;
                }
                if (desiredSpeed < arg0->speed) {
                    arg0->speed = desiredSpeed;
                }
                func_8009b62c(&diff);
                arg0->pos.x += arg0->speed * arg1 * diff.x;
                arg0->pos.y += arg0->speed * arg1 * diff.y;
                arg0->pos.z += arg0->speed * arg1 * diff.z;
                arg0->mtx.t.y = arg0->pos.y;
                arg0->mtx.t.x = arg0->pos.x;
                arg0->mtx.t.z = arg0->pos.z;
            } else {
                arg0->mtx.t.x = tmpMtx.t.x;
                arg0->mtx.t.y = tmpMtx.t.y;
                arg0->mtx.t.z = tmpMtx.t.z;
                arg0->pos.y = arg0->mtx.t.y;
                arg0->pos.x = arg0->mtx.t.x;
                arg0->pos.z = arg0->mtx.t.z;
            }
            if (D_801298e8[arg0->player].cam->u.s.mode == 4 && D_801298e8[arg0->player].cam->blendB == arg0) {
                arg0->speed = desiredSpeed;
            }
            break;
        }

        case 4:
            if (arg0->blendDelay > 0.0f) {
                break;
            }
            {
                f32 t = arg0->blendT / arg0->blendDur;
                if ((f64)t > 1.0) {
                    t = 1.0f;
                }
                bA.x = arg0->blendA->mtx.t.x;
                bA.y = arg0->blendA->mtx.t.y;
                bA.z = arg0->blendA->mtx.t.z;
                bB.x = arg0->blendB->mtx.t.x;
                bB.y = arg0->blendB->mtx.t.y;
                bB.z = arg0->blendB->mtx.t.z;
                arg0->pos.x = bB.x - bA.x;
                arg0->pos.y = bB.y - bA.y;
                arg0->pos.z = bB.z - bA.z;
                func_8009b6bc(&arg0->pos, &bA, t, &arg0->pos);
                arg0->mtx.t.x = arg0->pos.x;
                arg0->mtx.t.y = arg0->pos.y;
                arg0->mtx.t.z = arg0->pos.z;
                if (arg0 == D_801298e8[arg0->player].cam) {
                    func_8005b4a0();
                }
            }
            break;
    }

    if (arg0->aimMode == 4) {
        func_80044468(arg0, arg1);
    }

    if (arg0->u.s.flags & 8) {
        v1.x = arg0->lookMtx->m[0][2];
        v1.y = arg0->lookMtx->m[1][2];
        v1.z = arg0->lookMtx->m[2][2];
        v1.y = 0.0f;
        func_8009b62c(&v1);
        v3.x = arg0->mtx.m[0][2];
        v3.y = arg0->mtx.m[1][2];
        v3.z = arg0->mtx.m[2][2];
        v3.y = 0.0f;
        func_8009b62c(&v3);
        if (func_80018960(&v1, &v3) < 0.0f) {
            arg0->pos = oldPos;
            arg0->mtx.t.x = arg0->pos.x;
            arg0->mtx.t.y = arg0->pos.y;
            arg0->mtx.t.z = arg0->pos.z;
        } else {
            func_80013e38(arg0->lookMtx, &arg0->lookOffset, &v2);
            diff.x = arg0->pos.x - v2.x;
            diff.y = arg0->pos.y - v2.y;
            diff.z = arg0->pos.z - v2.z;
            if (diff.x != 0.0f || diff.y != 0.0f || diff.z != 0.0f) {
                if (func_800188a4(&diff) >= 2.5f) {
                    func_8009b62c(&diff);
                    func_8009b6bc(&arg0->pos, &v2, 2.5f, &diff);
                    arg0->mtx.t.x = arg0->pos.x;
                    arg0->mtx.t.y = arg0->pos.y;
                    arg0->mtx.t.z = arg0->pos.z;
                }
            }
        }
    }

    if (arg0->aimMode == 0 && !(arg0->u.allFlags & 0x04100000)) {
        func_80013e38(arg0->lookMtx, &arg0->lookOffset, &v2);
        diff.x = arg0->pos.x - v2.x;
        diff.y = arg0->pos.y - v2.y;
        diff.z = arg0->pos.z - v2.z;
        if (diff.x != 0.0f || diff.y != 0.0f || diff.z != 0.0f) {
            if (func_800188a4(&diff) >= 8.75f) {
                arg0->mtx = *arg0->lookMtx;
                arg0->pos.x = arg0->mtx.t.x;
                arg0->pos.y = arg0->mtx.t.y;
                arg0->pos.z = arg0->mtx.t.z;
                func_8005b4a0();
            }
        }
    }

    func_800440d0(arg0);
}
