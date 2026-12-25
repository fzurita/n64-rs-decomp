/* @rodata_f32 0x3f800000=D_80031a88,D_80031aac,D_80031ab4,D_80031abc 0x447a0000=D_80031a8c 0x42652ee1=D_80031a90,D_80031ab0,D_80031ac0 0x42b40000=D_80031a94 0x38d1b717=D_80031aa8,D_80031ab8 */
/* @rodata_f64 0x3ff0000000000000=D_80031a80 0x3f847ae140000000=D_80031a98,D_80031aa0 */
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
} Vec3;

typedef struct {
    f32 x, y, z, w;
} Quat;

typedef struct {
    f32 m[3][3];
    Vec3 t;
} Mtx34; /* 0x30 bytes */

typedef struct Camera Camera;
struct Camera {
    u16 flags;          /* +0x00 */
    u16 type;           /* +0x02 */
    u16 mode;           /* +0x04 */
    u16 pad06;
    s32 slot;           /* +0x08 */
    s32 viewport;       /* +0x0C */
    Vec3 pos;           /* +0x10 */
    f32 euler[3];       /* +0x1C */
    Mtx34 view;         /* +0x28 */
    Vec3 offset;        /* +0x58 */
    Vec3 offsetAlt;     /* +0x64 */
    Mtx34 *follow;      /* +0x70 */
    Mtx34 *targetMtx;   /* +0x74 */
    Vec3 targetOffset;  /* +0x78 */
    Vec3 lerpFrom;      /* +0x84 */
    f32 *eulerSrc;      /* +0x90 */
    f32 restDist;       /* +0x94 */
    f32 speed;          /* +0x98 */
    f32 maxSpeed;       /* +0x9C */
    f32 baseSpeed;      /* +0xA0 */
    f32 minDt;          /* +0xA4 */
    f32 blendTimer;     /* +0xA8 */
    f32 rollRate;       /* +0xAC */
    f32 unkB0;          /* +0xB0 */
    f32 blockedTimer;   /* +0xB4 */
    f32 groundClearance;/* +0xB8 */
    Camera *blendA;     /* +0xBC */
    Camera *blendB;     /* +0xC0 */
    f32 blendTime;      /* +0xC4 */
    f32 blendDuration;  /* +0xC8 */
    f32 blendDelay;     /* +0xCC */
    f32 lookYaw;        /* +0xD0 */
    f32 lookYawMax;     /* +0xD4 */
    f32 orbitYawRate;   /* +0xD8 */
    f32 orbitDistRate;  /* +0xDC */
    f32 lookPitch;      /* +0xE0 */
    f32 lookPitchMin;   /* +0xE4 */
    f32 lookPitchMax;   /* +0xE8 */
    f32 respawnTimer;   /* +0xEC */
    void *respawnRef;   /* +0xF0 */
    u16 targetRef;      /* +0xF4 */
    u16 padF6;
};

typedef struct {
    u32 pad00;
    Camera *camera;
} Viewport;

typedef struct {
    u16 mask;
    u16 pad02;
    u16 pad04;
} CtrlMap; /* stride 6 */

typedef struct {
    u8 pad00[0x20];
    u16 buttons;
    u16 pad22;
} CtrlState; /* stride 0x24 */

typedef struct {
    u8 pad00[0x184];
    u16 statusFlags;
    u8 pad186[0x11A];
} PlayerCraft; /* stride 0x2A0 */

extern double fabs(double);
extern void func_80013c14(Mtx34 *, Mtx34 *, Mtx34 *);
extern void func_80013e38(Mtx34 *, Vec3 *, Vec3 *);
extern void func_80013f98(Vec3 *, Vec3 *, Vec3 *);
extern f32 func_80016ce0(f32);
extern f32 func_80016e8c(f32, f32);
extern void func_8001721c(Quat *, Vec3 *, Vec3 *);
extern void func_800183d4(Quat *, Vec3 *, f32);
extern void hal_QuatToMtx(Quat *, Mtx34 *);
extern f32 func_800188a4(Vec3 *);
extern f32 func_80018960(Vec3 *, Vec3 *);
extern void func_80036498(u16);
extern void func_800452d0(Camera *, f32);
extern void func_8004a23c(s32, void *);
extern void func_8009ae20(Mtx34 *, Vec3 *, f32 *);
extern void func_8009b110(Mtx34 *, Vec3 *, f32 *);
extern void func_8009b26c(f32 *, f32 *, f32, f32 *);
extern void func_8009b62c(Vec3 *);
extern void func_8009b700(Mtx34 *, f32, f32, f32);

typedef struct {
    u32 pad00[3];
    u32 ctrlFlags[4];
} GameCfg;

extern u8 D_80092c8c;
extern CtrlState D_800fda08[];
extern GameCfg D_80121710;
extern CtrlMap D_80121758[];
extern u8 D_801288c4;
extern PlayerCraft D_80128988[];
extern u8 D_80129408;
extern u8 D_801294f5;
extern u8 D_801294f6;

static __inline__ void Camera_LookAt(Mtx34 *view, Mtx34 *target, f32 *euler, f32 roll) {
    Vec3 diff;
    f32 len;

    diff.x = target->t.x - view->t.x;
    diff.y = target->t.y - view->t.y;
    diff.z = target->t.z - view->t.z;
    len = func_800188a4(&diff);
    euler[2] = roll;
    if (len > 0.0001f) {
        f32 inv = 1.0f / len;
        diff.x = inv * diff.x;
        diff.y = inv * diff.y;
        diff.z = inv * diff.z;
        euler[1] = func_80016ce0(diff.y) * 57.29578f;
        euler[0] = func_80016e8c(-diff.x, diff.z) * 57.29578f;
    }
}

void func_800455c8(Viewport *mv, Camera *cam, f32 dt) {
    Mtx34 m;
    Mtx34 r;
    Vec3 v1;
    Vec3 v2;
    Vec3 v3;
    Vec3 tpos;
    f32 te[3];
    f32 ea[3];
    f32 eb[3];
    Quat q;
    f32 blendT;

    if (D_801288c4 != 0) {
        return;
    }

    blendT = cam->blendTime / cam->blendDuration;
    if ((f64)blendT > 1.0) {
        blendT = 1.0f;
    }

    if (cam->flags & 0x20) {
        cam->respawnTimer -= dt;
        if (cam->respawnTimer <= 0.0f) {
            if (D_80092c8c != 0 && cam->slot == 3) {
                D_80092c8c = 0;
                func_8004a23c(cam->viewport, NULL);
            } else {
                func_8004a23c(cam->viewport, cam->respawnRef);
            }
            cam->respawnTimer = 1000.0f;
        }
    }

    if ((D_801294f5 != 0 || D_801294f6 != 0) && D_80129408 != 0 && (cam->flags & 0x80)) {
        func_800452d0(cam, dt);
        return;
    }

    switch (cam->type) {
    case 2:
    case 3:
        m = *cam->targetMtx;
        v1 = cam->targetOffset;
        func_80013e38(&m, &v1, &v2);
        m.t.x = v2.x;
        m.t.y = v2.y;
        m.t.z = v2.z;
        if (cam->mode == 1) {
            f32 angle;

            v1.x = cam->view.m[0][2];
            v1.y = cam->view.m[1][2];
            v1.z = cam->view.m[2][2];
            func_8009b62c(&v1);
            v2.x = cam->view.t.x;
            v2.y = cam->view.t.y;
            v2.z = cam->view.t.z;
            v3.x = m.t.x;
            v3.y = m.t.y;
            v3.z = m.t.z;
            v2.x = m.t.x - v2.x;
            v2.y = m.t.y - v2.y;
            v2.z = m.t.z - v2.z;
            func_8009b62c(&v2);
            func_80013f98(&v3, &v1, &v2);
            func_8009b62c(&v3);
            angle = 90.0f - func_80016ce0(func_80018960(&v1, &v2)) * 57.29578f;
            if (fabs((f64)angle) > (f64)0.01f) {
                func_800183d4(&q, &v3, angle);
                hal_QuatToMtx(&q, &r);
                r.t.x = 0.0f;
                r.t.y = 0.0f;
                r.t.z = 0.0f;
                v1.x = cam->view.t.x;
                v1.y = cam->view.t.y;
                v1.z = cam->view.t.z;
                func_80013c14(&r, &cam->view, &cam->view);
                cam->view.t.x = v1.x;
                cam->view.t.y = v1.y;
                cam->view.t.z = v1.z;
            }

            v1.x = cam->view.m[0][2];
            v1.y = cam->view.m[1][2];
            v1.z = cam->view.m[2][2];
            func_8009b62c(&v1);
            v2.x = m.m[0][2];
            v2.y = m.m[1][2];
            v2.z = m.m[2][2];
            func_8009b62c(&v2);
            func_80013f98(&v3, &v2, &v1);
            func_8009b62c(&v3);
            angle = 90.0f - func_80016ce0(func_80018960(&v1, &v2)) * 57.29578f;
            func_800183d4(&q, &v3, -angle);

            v2.x = cam->view.m[0][1];
            v2.y = cam->view.m[1][1];
            v2.z = cam->view.m[2][1];
            func_8009b62c(&v2);
            func_8001721c(&q, &v2, &v1);
            func_8009b62c(&v1);
            v2.x = m.m[0][1];
            v2.y = m.m[1][1];
            v2.z = m.m[2][1];
            func_8009b62c(&v2);
            angle = 90.0f - func_80016ce0(func_80018960(&v1, &v2)) * 57.29578f;
            func_80013f98(&v1, &v1, &v2);
            v2.x = m.m[0][2];
            v2.y = m.m[1][2];
            v2.z = m.m[2][2];
            func_8009b62c(&v2);
            if (func_80018960(&v1, &v2) < 0.0f) {
                angle = -angle;
            }

            if (!(D_80121710.ctrlFlags[cam->viewport] & 0x01000000) ||
                (!(D_80121758[cam->viewport].mask & D_800fda08[cam->viewport].buttons) && cam->blendTimer == 0.0f)) {
                angle *= cam->rollRate;
            }
            if ((D_80121710.ctrlFlags[cam->viewport] & 0x01000000) &&
                (D_80121758[cam->viewport].mask & D_800fda08[cam->viewport].buttons) &&
                cam->blendTimer != 0.0f &&
                !(D_80128988[cam->viewport].statusFlags & 2)) {
                angle *= cam->blendTimer;
            }

            if (fabs((f64)angle) > (f64)0.01f) {
                v3.x = cam->view.m[0][2];
                v3.y = cam->view.m[1][2];
                v3.z = cam->view.m[2][2];
                func_8009b62c(&v3);
                func_800183d4(&q, &v3, angle);
                hal_QuatToMtx(&q, &m);
                m.t.x = 0.0f;
                m.t.y = 0.0f;
                m.t.z = 0.0f;
                v1.x = cam->view.t.x;
                v1.y = cam->view.t.y;
                v1.z = cam->view.t.z;
                func_80013c14(&m, &cam->view, &cam->view);
                cam->view.t.x = v1.x;
                cam->view.t.y = v1.y;
                cam->view.t.z = v1.z;
            }
        } else {
            Camera_LookAt(&cam->view, &m, cam->euler, 0.0f);
            func_8009b700(&cam->view, cam->euler[0], cam->euler[1], 0.0f);
        }
        if (cam->eulerSrc != NULL && cam->mode == 2) {
            cam->view.m[0][0] = m.m[0][0];
            cam->view.m[0][1] = m.m[0][1];
            cam->view.m[0][2] = m.m[0][2];
            cam->view.m[1][0] = m.m[1][0];
            cam->view.m[1][1] = m.m[1][1];
            cam->view.m[1][2] = m.m[1][2];
            cam->view.m[2][0] = m.m[2][0];
            cam->view.m[2][1] = m.m[2][1];
            cam->view.m[2][2] = m.m[2][2];
            func_8009ae20(&cam->view, &cam->pos, cam->euler);
        }
        break;
    case 1:
        if (cam->targetMtx != NULL) {
            m = *cam->targetMtx;
            v1 = cam->targetOffset;
            if (v1.x != 0.0f || v1.y != 0.0f || v1.z != 0.0f) {
                func_80013e38(&m, &v1, &v2);
                m.t.x = v2.x;
                m.t.y = v2.y;
                m.t.z = v2.z;
            }
            func_8009ae20(&m, &tpos, te);
            Camera_LookAt(&cam->view, &m, cam->euler, te[2]);
            func_8009b700(&cam->view, cam->euler[0], cam->euler[1], cam->euler[2]);
        }
        break;
    case 4:
        if (cam->blendDelay > 0.0f) {
            cam->view = cam->blendA->view;
        } else if (blendT >= 1.0f) {
            cam->flags &= ~1;
            if (cam->targetRef != 0xFFFF) {
                func_80036498(cam->targetRef);
                cam->targetRef = 0xFFFF;
            }
            mv->camera = cam->blendB;
            cam->blendA->flags &= ~1;
            {
                Camera *a = cam->blendA;
                if (a->targetRef != 0xFFFF) {
                    func_80036498(a->targetRef);
                    a->targetRef = 0xFFFF;
                }
            }
        } else if (cam->blendA->type == 2 && cam->blendB->type == 2 && cam->blendA->targetMtx == cam->blendB->targetMtx) {
            m = *cam->blendA->targetMtx;
            v1 = cam->blendA->targetOffset;
            if (v1.x != 0.0f || v1.y != 0.0f || v1.z != 0.0f) {
                func_80013e38(&m, &v1, &v2);
                m.t.x = v2.x;
                m.t.y = v2.y;
                m.t.z = v2.z;
            }
            Camera_LookAt(&cam->view, &m, cam->euler, cam->euler[2]);
            func_8009b700(&cam->view, cam->euler[0], cam->euler[1], cam->euler[2]);
        } else {
            func_8009ae20(&cam->blendA->view, &v1, ea);
            func_8009ae20(&cam->blendB->view, &v1, eb);
            func_8009b26c(ea, eb, blendT, cam->euler);
            func_8009b700(&cam->view, cam->euler[0], cam->euler[1], cam->euler[2]);
        }
        break;
    default:
        func_8009b110(&cam->view, &cam->pos, cam->euler);
        break;
    }

    func_8009ae20(&cam->view, &cam->pos, cam->euler);
    if ((cam->flags & 2) ||
        ((D_80121710.ctrlFlags[cam->viewport] & 0x20) && cam->mode != 3 && cam->slot < 5)) {
        cam->euler[2] = 0.0f;
        func_8009b700(&cam->view, cam->euler[0], cam->euler[1], cam->euler[2]);
    }
}
