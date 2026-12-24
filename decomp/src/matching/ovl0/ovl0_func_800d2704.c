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
    u8 pad0[0x8];
    f32 trackingSpeed;
    u8 padC[0x1C];
    u8 sfxHandle[0x88];
    u8 sfxActive;
} SfxData;

typedef struct {
    u8 pad0[0x1A8];
    SfxData *sfx;
} AiRec;

typedef struct {
    u8 pad0[0x24];
    Vec3 pos;
    u8 pad30[0x8];
    AiRec *ai;
    u8 pad3C[0x4C];
    f32 scale;
    f32 yaw[3];
    f32 pitch[3];
    u8 padA4[0xE];
    u8 kind;
} Obj;

typedef struct {
    u8 pad0[0x24];
    Vec3 aimOfs[3];
    u8 pad48[0x24];
    f32 pitchMax[3];
    f32 pitchMin[3];
    u8 pad84[0xC];
} TurretTable;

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
extern void func_800866c0(void *, Obj *, Vec3 *, f32, f32, s32, s32, s32, s32, s32);
extern void func_800868bc(void *);
extern u8 ovl0_func_800e217c(AiRec *);
extern u8 ovl0_func_800e2468(AiRec *);
extern Vec3 *ovl0_func_800e4474(AiRec *, Mat34 *);
extern Vec3 ovl0_D_800fc6f8;
extern TurretTable ovl0_D_800fc880[];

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

void ovl0_func_800d2704(Obj *arg0, f32 arg1) {
    s32 i;
    SfxData *sfx;

    Mat34 m0;
    Mat34 m1;
    Vec3 dir;
    Vec3 cur;
    Mat34 tgtFrame;

    sfx = arg0->ai->sfx;
    for (i = 0; ; i++) {
        if (arg0->kind == 0) { if (i >= 2) break; } else { if (i >= 3) break; }

        func_800513b0(&m0, arg0, 1.0f);
        func_8001700c(&m1, &m0);
        if (ovl0_func_800e217c(arg0->ai) == 1 && ovl0_func_800e2468(arg0->ai) == 1) {
            f32 angle;

            func_80013e38(&m1, ovl0_func_800e4474(arg0->ai, &tgtFrame), &cur);
            cur.x = 0.0f;
            cur.y += ovl0_D_800fc880[arg0->kind].aimOfs[i].y * arg0->scale;
            cur.z += ovl0_D_800fc880[arg0->kind].aimOfs[i].z * arg0->scale;
            func_80018918(&dir, &cur);
            func_80018128(&m0, arg0->pitch[i]);
            func_80017f78(&m0, arg0->yaw[i]);
            func_80013e38(&m0, &ovl0_D_800fc6f8, &cur);
            angle = func_80017de4(func_80018960(&cur, &dir)) * 57.29578f;
            if (angle > 0.001f) {
                u8 startSfx;
                f32 maxTurn;
                Vec3 axis;
                Quat q;

                startSfx = 0;
                if (angle > 10.0f) {
                    do { startSfx = 1; } while (0);
                }
                maxTurn = sfx->trackingSpeed * (arg1 * 30.0f);
                if (maxTurn < angle) {
                    angle = maxTurn;
                }
                func_80013f98(&axis, &cur, &dir);
                func_800188d0(&axis);
                func_800184c0(&q, &axis, angle);
                func_8001721c(&q, &cur, &dir);
                { u32 _p = (u32)arg0; if ((_p << 1) & 1U) { do { do { func_800188d0(&cur); func_800188d0(&dir); } while (0); } while (0); } }
                arg0->yaw[i] = 0.0f;
                {
                    f32 val = SignedAnglePitch(&ovl0_D_800fc6f8, &dir);
                    Obj *op = (Obj *)((u32)((u8 *)arg0 + i * 4) | ((((u32)((u8 *)arg0 + i * 4)) << 1) & 1U));
                    op->pitch[0] = val;
                    if (val > ovl0_D_800fc880[arg0->kind].pitchMax[i]) {
                        op->pitch[0] = ovl0_D_800fc880[arg0->kind].pitchMax[i];
                        startSfx = 0;
                    } else if (val < ovl0_D_800fc880[arg0->kind].pitchMin[i]) {
                        arg0->pitch[i] = ovl0_D_800fc880[arg0->kind].pitchMin[i];
                        startSfx = 0;
                    }
                }
                if (startSfx != 0) {
                    SfxData *s = arg0->ai->sfx;
                    if (s->sfxActive == 0) {
                        s->sfxActive = 1;
                        func_800866c0(s->sfxHandle, arg0, &arg0->pos, 8.0f, 0.1f, 7, 0x26, 1, 0x6E, 0x28);
                    }
                }
            } else {
                SfxData *s = arg0->ai->sfx;
                if (s->sfxActive == 1) {
                    s->sfxActive = 0;
                    func_800868bc(s->sfxHandle);
                }
            }
        } else {
            Vec3 dir2;
            Vec3 cur2;
            Mat34 m2;
            f32 angle;

            func_80018128(&m2, arg0->pitch[i]);
            func_80017f78(&m2, arg0->yaw[i]);
            func_80013e38(&m2, &ovl0_D_800fc6f8, &cur2);
            angle = func_80017de4(func_80018960(&ovl0_D_800fc6f8, &cur2)) * 57.29578f;
            if (angle > 0.001f) {
                f32 maxTurn;
                Vec3 axis;
                Quat q;
                f32 yaw;

                if (angle > 10.0f) {
                    SfxData *s = arg0->ai->sfx;
                    if (s->sfxActive == 0) {
                        s->sfxActive = 1;
                        func_800866c0(s->sfxHandle, arg0, &arg0->pos, 8.0f, 0.1f, 7, 0x26, 1, 0x6E, 0x28);
                    }
                }
                maxTurn = sfx->trackingSpeed * (arg1 * 30.0f);
                if (maxTurn < angle) {
                    angle = maxTurn;
                }
                func_80013f98(&axis, &cur2, &ovl0_D_800fc6f8);
                func_800188d0(&axis);
                func_800184c0(&q, &axis, angle);
                func_8001721c(&q, &cur2, &dir2);
                axis.x = dir2.x;
                axis.y = 0.0f;
                axis.z = dir2.z;
                yaw = SignedAngleXZ(&ovl0_D_800fc6f8, &axis);
                func_800181b4(&m2, -yaw);
                func_80013e38(&m2, &dir2, &axis);
                axis.x = 0.0f;
                arg0->yaw[i] = yaw;
                arg0->pitch[i] = SignedAnglePitch(&ovl0_D_800fc6f8, &axis);
            } else {
                SfxData *s = arg0->ai->sfx;
                if (s->sfxActive == 1) {
                    s->sfxActive = 0;
                    func_800868bc(s->sfxHandle);
                }
            }
        }
    }
}