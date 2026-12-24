/* @rodata_f32 0x400ccccd=ovl0_D_8009a784 0x4f000000=ovl0_D_8009a788 0x42b40000=ovl0_D_8009a78c */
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
} Vec3_800f1d88;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat_800f1d88;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} GlowVert_800f1d88;

typedef struct {
    f32 minSpeed;
    f32 maxSpeed;
    f32 baseScale;
    f32 scaleRange;
    f32 accelGain;
    f32 decelGain;
    f32 growRate;
    f32 shrinkRate;
    f32 maxAccel;
} GlowTuning_800f1d88;

typedef struct {
    void *entries[4];
    u8 count;
    u8 quads;
    u8 pad12[2];
    GlowVert_800f1d88 *verts[4][4];
    GlowVert_800f1d88 rest[4][4];
    GlowVert_800f1d88 center[4];
    f32 prevSpeed;
    f32 glowScale;
} GlowState_800f1d88;

typedef struct {
    u8 pad0[0x1C];
    Vec3_800f1d88 up;
    u8 pad28[0x8C];
    u16 craftType;
    u8 padB6[0x32];
    f32 speed;
} CraftVars_800f1d88;

extern void func_80013f98(Vec3_800f1d88 *, Vec3_800f1d88 *, Vec3_800f1d88 *);
extern s32 func_8001721c(Quat_800f1d88 *, Vec3_800f1d88 *, Vec3_800f1d88 *);
extern void func_800183d4(Quat_800f1d88 *, Vec3_800f1d88 *, f32);
extern f32 func_80018960(Vec3_800f1d88 *, Vec3_800f1d88 *);
extern GlowTuning_800f1d88 ovl0_D_800fd124[];
extern Vec3_800f1d88 ovl0_D_800fd268;
extern GlowState_800f1d88 ovl0_D_800feb28;

void ovl0_func_800f1d88(CraftVars_800f1d88 *cv, f32 dt) {
    Quat_800f1d88 rot;
    Vec3_800f1d88 off[4];
    Vec3_800f1d88 tmp;
    GlowTuning_800f1d88 *k;
    f32 base;
    f32 target;
    u32 q;
    u32 v;

    if (ovl0_D_800feb28.quads == 0) {
        return;
    }
    k = &ovl0_D_800fd124[cv->craftType];
    base = k->baseScale + (k->scaleRange * (cv->speed - k->minSpeed)) / (k->maxSpeed - k->minSpeed);
    if (ovl0_D_800feb28.prevSpeed < cv->speed) {
        f32 accel = (cv->speed - ovl0_D_800feb28.prevSpeed) / dt;
        if (accel > k->maxAccel) {
            accel = k->maxAccel;
        }
        target = base + accel * (k->accelGain / k->maxAccel);
    } else if (cv->speed < ovl0_D_800feb28.prevSpeed) {
        f32 decel = (ovl0_D_800feb28.prevSpeed - cv->speed) / dt;
        if (decel > k->maxAccel) {
            decel = k->maxAccel;
        }
        target = base - decel * (k->decelGain / k->maxAccel);
    } else {
        target = base;
    }

    if (ovl0_D_800feb28.glowScale < target) {
        ovl0_D_800feb28.glowScale += k->growRate * dt;
        if (ovl0_D_800feb28.glowScale > target) {
            ovl0_D_800feb28.glowScale = target;
        }
    } else {
        ovl0_D_800feb28.glowScale -= k->shrinkRate * dt;
        if (ovl0_D_800feb28.glowScale < target) {
            ovl0_D_800feb28.glowScale = target;
        }
    }
    target = (ovl0_D_800feb28.glowScale < 2.2f) ? ovl0_D_800feb28.glowScale : 2.2f;

    for (q = 0; q < ovl0_D_800feb28.quads; q++) {
        GlowVert_800f1d88 *c = &ovl0_D_800feb28.center[q];
        f32 angle;
        for (v = 0; v < 4; v++) {
            off[v].x = (f32)(ovl0_D_800feb28.rest[q][v].x - c->x) * target;
            off[v].y = (f32)(ovl0_D_800feb28.rest[q][v].y - c->y) * target;
            off[v].z = (f32)(ovl0_D_800feb28.rest[q][v].z - c->z) * target;
        }
        angle = func_80018960(&ovl0_D_800fd268, &cv->up) * 90.0f;
        func_80013f98(&tmp, &off[0], &off[1]);
        func_800183d4(&rot, &tmp, angle);
        for (v = 0; v < 4; v++) {
            func_8001721c(&rot, &off[v], &tmp);
            ovl0_D_800feb28.verts[q][v]->x = c->x + (u16)(u32)tmp.x;
            ovl0_D_800feb28.verts[q][v]->y = c->y + (u16)(u32)tmp.y;
            ovl0_D_800feb28.verts[q][v]->z = c->z + (u16)(u32)tmp.z;
        }
    }
    ovl0_D_800feb28.prevSpeed = cv->speed;
}
