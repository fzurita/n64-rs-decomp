typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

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
    f32 m[12];
} Mat34;

typedef struct {
    u8 pad0[0xC];
    Vec3 fwd;
    u8 pad18[0x20];
    s32 ai;
    u8 pad3C[0x34];
    f32 scale;
    f32 yaw[2];
    f32 pitch[2];
    u8 pad84[0x15];
    u8 kind;
    u8 pad9A[2];
    f32 trackingSpeed;
} Obj;

typedef struct {
    u8 pad0[0x18];
    s32 leadMode[2];
} TrainLeadTable;

typedef struct {
    u8 pad0[0x18];
    Vec3 aimOfs[2];
    f32 baseAngle[2];
    f32 yawMax[2];
    f32 yawMin[2];
    f32 pitchMax[2];
    f32 pitchMin[2];
    u8 pad58[0x8];
} TrainTurretTable;

extern void func_80013e38(Mat34 *, Vec3 *, Vec3 *);
extern void func_80013f98(Vec3 *, Vec3 *, Vec3 *);
extern void func_8001700c(Mat34 *, Mat34 *);
extern void func_8001721c(Quat *, Vec3 *, Vec3 *);
extern f32 func_80017de4(f32);
extern void func_80017f78(Mat34 *, f32);
extern void func_80018128(Mat34 *, f32);
extern void func_800181b4(Mat34 *, f32);
extern void func_800184c0(Quat *, Vec3 *, f32);
extern f32 func_800188a4(Vec3 *);
extern void func_800188d0(Vec3 *);
extern f32 func_80018918(Vec3 *, Vec3 *);
extern f32 func_80018960(Vec3 *, Vec3 *);
extern void func_800513b0(Mat34 *, Obj *, f32);
extern u8 ovl0_func_800e217c(s32);
extern u8 ovl0_func_800e2468(s32);
extern Vec3 *ovl0_func_800e4474(s32, Mat34 *);
extern void ovl0_func_800e45b0(Obj *, Vec3 *, s32, Vec3 *);
extern Vec3 ovl0_D_800fcb5c;
extern TrainLeadTable ovl0_D_800fcba0[];
extern TrainTurretTable ovl0_D_800fcbe0[];

static inline f32 SignedAngleXZ(Vec3 *v1, Vec3 *v2) {
    f32 angle;
    Vec3 cross;
    Vec3 a;
    Vec3 b;

    angle = func_80017de4(func_80018960(v1, v2) / (func_800188a4(v1) * func_800188a4(v2))) * 57.29578f;
    a = *v1;
    a.y = 0.0f;
    b = *v2;
    b.y = 0.0f;
    func_80013f98(&cross, &a, &b);
    if (!(cross.y >= 0.0f)) {
        angle = -angle;
    }
    return angle;
}

static inline f32 SignedAnglePitch(Vec3 *v1, Vec3 *v2) {
    f32 angle;

    angle = func_80017de4(func_80018960(v1, v2) / (func_800188a4(v1) * func_800188a4(v2))) * 57.29578f;
    if (!(v2->y <= 0.0f)) {
        angle = -angle;
    }
    return angle;
}

void ovl0_func_800d6810(Obj *arg0, f32 arg1) {
    s32 i;
    Mat34 m0;
    Mat34 m1;
    Vec3 dir;
    Vec3 cur;
    Vec3 leadPos;
    Mat34 tgtFrame;

    for (i = 0; i < 2; i++) {
        u8 hasTarget;

        func_800513b0(&m0, arg0, 1.0f);
        func_8001700c(&m1, &m0);
        if (arg0->kind != 0) {
            hasTarget = 0;
            if (ovl0_func_800e217c(arg0->ai) == 1) {
                hasTarget = (ovl0_func_800e2468(arg0->ai) == 1);
            }
        } else {
            switch (i) {
                case 0:
                    hasTarget = 0;
                    if (ovl0_func_800e217c(arg0->ai) == 1) {
                        hasTarget = (ovl0_func_800e2468(arg0->ai) == 1);
                    }
                    break;
                case 1:
                    hasTarget = 0;
                    dir = arg0->fwd;
                    arg0->fwd.x = -arg0->fwd.x;
                    arg0->fwd.y = -arg0->fwd.y;
                    arg0->fwd.z = -arg0->fwd.z;
                    if (ovl0_func_800e217c(arg0->ai) == 1) {
                        hasTarget = (ovl0_func_800e2468(arg0->ai) == 1);
                    }
                    arg0->fwd = dir;
                    break;
                default:
                    continue;
            }
        }
        if (hasTarget == 1) {
            f32 angle;

            ovl0_func_800e45b0(arg0, ovl0_func_800e4474(arg0->ai, &tgtFrame), ovl0_D_800fcba0[arg0->kind].leadMode[i], &leadPos);
            func_80013e38(&m1, &leadPos, &cur);
            cur.x += ovl0_D_800fcbe0[arg0->kind].aimOfs[i].x * arg0->scale;
            cur.y += ovl0_D_800fcbe0[arg0->kind].aimOfs[i].y * arg0->scale;
            cur.z += ovl0_D_800fcbe0[arg0->kind].aimOfs[i].z * arg0->scale;
            func_80018918(&dir, &cur);
            func_80018128(&m0, arg0->pitch[i] + ovl0_D_800fcbe0[arg0->kind].baseAngle[i]);
            func_80017f78(&m0, arg0->yaw[i]);
            func_80013e38(&m0, &ovl0_D_800fcb5c, &cur);
            angle = func_80017de4(func_80018960(&cur, &dir)) * 57.29578f;
            if (angle > 0.001f) {
                f32 maxTurn;
                Vec3 axis;
                Quat q;
                f32 yaw;
                f32 pitch;

                maxTurn = arg0->trackingSpeed * (arg1 * 30.0f);
                if (maxTurn < angle) {
                    angle = maxTurn;
                }
                func_80013f98(&axis, &cur, &dir);
                func_800188d0(&axis);
                func_800184c0(&q, &axis, angle);
                func_8001721c(&q, &cur, &dir);
                axis.y = 0.0f;
                axis.x = dir.x;
                axis.z = dir.z;
                yaw = SignedAngleXZ(&ovl0_D_800fcb5c, &axis);
                func_800181b4(&m0, -yaw + ovl0_D_800fcbe0[arg0->kind].baseAngle[i]);
                func_80013e38(&m0, &dir, &axis);
                *(s32 *)&axis.x = 0;
                arg0->yaw[i] = yaw + ovl0_D_800fcbe0[arg0->kind].baseAngle[i];
                pitch = SignedAnglePitch(&ovl0_D_800fcb5c, &axis);
                arg0->pitch[i] = pitch + ovl0_D_800fcbe0[arg0->kind].baseAngle[i];
                if (ovl0_D_800fcbe0[arg0->kind].baseAngle[i] == 0.0f) {
                    if (arg0->yaw[i] > ovl0_D_800fcbe0[arg0->kind].yawMax[i]) {
                        arg0->yaw[i] = ovl0_D_800fcbe0[arg0->kind].yawMax[i];
                    } else if (arg0->yaw[i] < ovl0_D_800fcbe0[arg0->kind].yawMin[i]) {
                        arg0->yaw[i] = ovl0_D_800fcbe0[arg0->kind].yawMin[i];
                    }
                    if (arg0->pitch[i] > ovl0_D_800fcbe0[arg0->kind].pitchMax[i]) {
                        arg0->pitch[i] = ovl0_D_800fcbe0[arg0->kind].pitchMax[i];
                    } else if (arg0->pitch[i] < ovl0_D_800fcbe0[arg0->kind].pitchMin[i]) {
                        arg0->pitch[i] = ovl0_D_800fcbe0[arg0->kind].pitchMin[i];
                    }
                } else {
                    if (arg0->yaw[i] > 180.0f) {
                        if (360.0f - arg0->yaw[i] > ovl0_D_800fcbe0[arg0->kind].yawMax[i]) {
                            arg0->yaw[i] = 360.0f - ovl0_D_800fcbe0[arg0->kind].yawMax[i];
                        }
                    } else {
                        if (arg0->yaw[i] > ovl0_D_800fcbe0[arg0->kind].yawMax[i]) {
                            arg0->yaw[i] = ovl0_D_800fcbe0[arg0->kind].yawMax[i];
                        }
                    }
                    if (arg0->pitch[i] > 180.0f) {
                        if (360.0f - arg0->pitch[i] > ovl0_D_800fcbe0[arg0->kind].pitchMax[i]) {
                            arg0->pitch[i] = 360.0f - ovl0_D_800fcbe0[arg0->kind].pitchMax[i];
                        }
                    } else {
                        if (-arg0->pitch[i] < ovl0_D_800fcbe0[arg0->kind].pitchMin[i]) {
                            arg0->pitch[i] = -ovl0_D_800fcbe0[arg0->kind].pitchMin[i];
                        }
                    }
                }
            }
        } else {
            Mat34 m2;
            Vec3 dir2;
            Vec3 cur2;
            f32 angle;

            func_80018128(&m2, arg0->pitch[i]);
            func_80017f78(&m2, arg0->yaw[i]);
            func_80013e38(&m2, &ovl0_D_800fcb5c, &cur2);
            angle = func_80017de4(func_80018960(&ovl0_D_800fcb5c, &cur2)) * 57.29578f;
            if (angle > 0.001f) {
                f32 maxTurn;
                Vec3 axis;
                Quat q;
                f32 yaw;

                maxTurn = arg0->trackingSpeed * (arg1 * 30.0f);
                if (maxTurn < angle) {
                    angle = maxTurn;
                }
                func_80013f98(&axis, &cur2, &ovl0_D_800fcb5c);
                func_800188d0(&axis);
                func_800184c0(&q, &axis, angle);
                do {
                func_8001721c(&q, &cur2, &dir2);
                axis.y = 0.0f;
                axis.x = dir2.x;
                axis.z = dir2.z;
                yaw = SignedAngleXZ(&ovl0_D_800fcb5c, &axis);
                } while (0);
                func_800181b4(&m2, -yaw);
                func_80013e38(&m2, &dir2, &axis);
                *(s32 *)&axis.x = 0;
                arg0->yaw[i] = yaw;
                arg0->pitch[i] = SignedAnglePitch(&ovl0_D_800fcb5c, &axis);
            }
        }
    }
}
