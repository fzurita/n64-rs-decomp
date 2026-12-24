/* @rodata_f32 0x42652ee1=D_800344e4 0x3a83126f=D_800344e8 */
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
} Vec3f;

typedef struct {
    f32 x, y, z, w;
} Quat;

typedef struct {
    f32 m[3][3];
    Vec3f t;
} Mtx;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} ObjBody;

typedef struct {
    ObjBody body;
    u8 pad30[8];
    void *ai;
    u8 pad3C[0x48];
    f32 scale;
    u32 pad88;
    f32 yaw;
    f32 pitch;
    f32 turnRate;
    u8 pad98[0x0C];
    s16 type;
} TurretVars;

typedef struct {
    u8 pad00[0x0C];
    Vec3f offset;
    u8 pad18[0x0C];
    s32 speed;
    f32 minYaw;
    f32 maxYaw;
    f32 minPitch;
    f32 maxPitch;
    u8 pad38[4];
} TurretSpec;

extern void func_80013e38(Mtx *, Vec3f *, Vec3f *);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_8001700c(Mtx *, Mtx *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern f32 func_80017de4(f32);
extern void func_80017f78(Mtx *, f32);
extern void func_80018128(Mtx *, f32);
extern void func_800181b4(Mtx *, f32);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern f32 func_800188a4(Vec3f *);
extern f32 func_800188d0(Vec3f *);
extern f32 func_80018918(Vec3f *, Vec3f *);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_800513b0(Mtx *, TurretVars *, f32);
extern u8 func_800e217c(void *);
extern u8 func_800e2468(void *);
extern void *func_800e4474(void *, ObjBody *);
extern void func_800e4510(void *);
extern void func_800e45b0(TurretVars *, void *, s32, Vec3f *);

extern Vec3f D_80093f90;
extern TurretSpec D_80093f9c[];

void func_800718d4(TurretVars *t, f32 dt) {
    Mtx m1;
    Mtx m2;
    Vec3f dir;
    Vec3f curDir;
    Vec3f lead;
    ObjBody targetBody;
    Vec3f axis;
    Quat q;
    Vec3f cross;
    Vec3f a;
    Vec3f b;

    if (func_800e217c(t->ai) == 1 && func_800e2468(t->ai) == 1) {
        f32 ang;

        func_800e45b0(t, func_800e4474(t->ai, &targetBody), D_80093f9c[t->type].speed, &lead);
        func_800513b0(&m1, t, 1.0f);
        func_8001700c(&m2, &m1);
        func_80013e38(&m2, &lead, &curDir);
        curDir.x += D_80093f9c[t->type].offset.x * t->scale;
        curDir.y += D_80093f9c[t->type].offset.y * t->scale;
        curDir.z += D_80093f9c[t->type].offset.z * t->scale;
        func_80018918(&dir, &curDir);
        func_80018128(&m1, t->pitch);
        func_80017f78(&m1, t->yaw);
        func_80013e38(&m1, &D_80093f90, &curDir);
        ang = func_80017de4(func_80018960(&curDir, &dir)) * 57.29578f;
        if (ang > 0.001f) {
            f32 maxStep = t->turnRate * dt;
            f32 yaw;
            f32 pitch;

            if (maxStep < ang) {
                ang = maxStep;
            }
            func_80013f98(&axis, &curDir, &dir);
            func_800188d0(&axis);
            func_800184c0(&q, &axis, ang);
            func_8001721c(&q, &curDir, &dir);
            axis.x = dir.x;
            axis.y = 0.0f;
            axis.z = dir.z;
            yaw = func_80017de4(func_80018960(&D_80093f90, &axis) / (func_800188a4(&D_80093f90) * func_800188a4(&axis))) * 57.29578f;
            a = D_80093f90;
            a.y = 0.0f;
            b = axis;
            b.y = 0.0f;
            func_80013f98(&cross, &a, &b);
            if (!(cross.y >= 0.0f)) {
                yaw = -yaw;
            }
            func_800181b4(&m1, -yaw);
            func_80013e38(&m1, &dir, &axis);
            axis.x = 0.0f;
            t->yaw = yaw;
            pitch = func_80017de4(func_80018960(&D_80093f90, &axis) / (func_800188a4(&D_80093f90) * func_800188a4(&axis))) * 57.29578f;
            if (!(axis.y <= 0.0f)) {
                pitch = -pitch;
            }
            t->pitch = pitch;
            if (t->yaw > D_80093f9c[t->type].maxYaw) {
                t->yaw = D_80093f9c[t->type].maxYaw;
            } else if (t->yaw < D_80093f9c[t->type].minYaw) {
                t->yaw = D_80093f9c[t->type].minYaw;
            }
            if (t->pitch > D_80093f9c[t->type].maxPitch) {
                t->pitch = D_80093f9c[t->type].maxPitch;
            } else if (t->pitch < D_80093f9c[t->type].minPitch) {
                t->pitch = D_80093f9c[t->type].minPitch;
            }
        }
    } else {
        func_800e4510(t->ai);
    }
}
