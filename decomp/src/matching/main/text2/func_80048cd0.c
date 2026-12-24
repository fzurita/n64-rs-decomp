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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;

typedef struct {
    f32 m[3][3];
    Vec3f pos;
} Mtx3x4;

typedef struct {
    u16 flags;
    u16 type;
    u16 mode;
    u16 pad6;
    s32 slot;
    s32 vp;
    Vec3f pos;
    Vec3f euler;
    Mtx3x4 view;
    Vec3f offset;
    Vec3f offsetAlt;
    void *follow;
    void *targetMtx;
    Vec3f targetOffset;
    Vec3f lerpFrom;
    void *eulerSrc;
    f32 restDist;
    f32 speed;
    f32 maxSpeed;
    f32 baseSpeed;
    f32 fA4;
    f32 fA8;
    f32 rollRate;
    f32 fB0;
    f32 timer;
    f32 groundClearance;
    void *blendA;
    void *blendB;
    f32 blendTime;
    f32 blendDur;
    f32 blendDelay;
    f32 lookYaw;
    f32 fD4;
    f32 orbitYawRate;
    f32 orbitDistRate;
    f32 lookPitch;
    f32 fE4;
    f32 fE8;
    f32 respawnTimer;
    char *respawnRef;
    u16 targetRef;
    u16 padF6;
} ShipObj;

typedef struct {
    u8 pad0[0xB8];
    s32 player;
    u8 padBC[0x2C];
    f32 speed;
    u8 padEC[0x168];
    Mtx3x4 orient;
    u8 pad284[0x1C];
} CraftVars;

typedef struct {
    u8 pad0[4];
    ShipObj *cam;
    u8 pad8[0x13C];
} Slot144;

extern f64 fabs(f64);
extern f32 fabsf(f32);
extern s32 func_80003b60(void);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern void func_80017e0c(Mtx3x4 *);
extern void func_800182cc(Quat *, u8, f32);
extern void func_800440d0(ShipObj *);
extern void func_80046450(s32, s32, s32);
extern void func_8009b62c(Vec3f *);
extern void func_8009b690(Vec3f *, f32, Vec3f *);

extern s32 D_80092ce4;
extern CraftVars D_80128988[];
extern ShipObj D_80128e38[][6];
extern ShipObj D_80129500[][4];
extern Slot144 D_801298e8[];

static inline void Camera_ResetState(ShipObj *cam) {
    cam->type = 0;
    cam->mode = 0;
    cam->flags = 0;
    func_80017e0c(&cam->view);
    cam->follow = &D_80092ce4;
    cam->targetMtx = &D_80092ce4;
    cam->offset.x = 0.0f;
    cam->offset.y = 0.0f;
    cam->offset.z = 0.0f;
    cam->offsetAlt.x = 0.0f;
    cam->offsetAlt.y = 0.0f;
    cam->offsetAlt.z = 0.0f;
    cam->targetOffset.x = 0.0f;
    cam->targetOffset.y = 0.0f;
    cam->targetOffset.z = 0.0f;
    cam->lerpFrom.x = 0.0f;
    cam->lerpFrom.y = 0.0f;
    cam->lerpFrom.z = 0.0f;
    cam->pos.x = 0.0f;
    cam->pos.y = 0.0f;
    cam->pos.z = 0.0f;
    cam->euler.x = 0.0f;
    cam->euler.y = 0.0f;
    cam->euler.z = 0.0f;
    cam->eulerSrc = NULL;
    cam->restDist = 0.0f;
    cam->speed = 0.0f;
    cam->maxSpeed = 0.0f;
    cam->baseSpeed = 0.0f;
    cam->blendA = &D_80128e38[0][0];
    cam->blendB = &D_80128e38[0][0];
    cam->blendTime = 0.0f;
    cam->blendDelay = 0.0f;
    cam->lookYaw = 0.0f;
    cam->orbitYawRate = 0.0f;
    cam->lookPitch = 0.0f;
    cam->blendDur = 1.0f;
    cam->orbitDistRate = 0.0f;
    cam->fD4 = 80.0f;
    cam->fE4 = -45.0f;
    cam->fE8 = 45.0f;
    cam->fA4 = 1.0f / 30.0f;
    cam->fA8 = 0.0f;
    cam->rollRate = 0.075f;
    cam->fB0 = 10.0f;
    cam->respawnTimer = 0.0f;
    cam->targetRef = 0xFFFF;
    cam->respawnRef = NULL;
    cam->timer = 0.0f;
    cam->groundClearance = 0.3515625f;
}

void func_80048cd0(CraftVars *arg0) {
    Mtx3x4 *orient;
    ShipObj *cam;
    u16 kind;
    Vec3f dir;
    Vec3f p;
    Vec3f d;
    Quat q;

    if (D_801298e8[arg0->player].cam->mode == 3 && (func_80003b60() & 3) != 0) {
        return;
    }

    cam = &D_80129500[arg0->player][1];
    orient = &D_80128988[arg0->player].orient;
    Camera_ResetState(cam);
    cam->flags |= 0x53;
    cam->restDist = 1.0f;
    cam->groundClearance = 1.5f;

    kind = (u16)(func_80003b60() & 3);
    if (D_801298e8[arg0->player].cam->mode == 2) {
        kind = 3;
    }

    dir.x = orient->m[0][2];
    dir.y = orient->m[1][2];
    dir.z = orient->m[2][2];

    switch (kind) {
        case 0:
        default:
            cam->type = 2;
            cam->mode = 0;
            cam->flags |= 0x48;
            cam->view = *orient;
            cam->targetOffset.x = 0.0f;
            cam->targetOffset.y = 0.0f;
            cam->targetOffset.z = 0.0f;
            dir.y = 0.0f;
            func_8009b62c(&dir);
            func_8009b690(&d, 2.0f * arg0->speed, &dir);
            p.x = orient->pos.x;
            p.y = orient->pos.y;
            p.z = orient->pos.z;
            p.x = d.x + p.x;
            p.y = d.y + p.y;
            p.z = d.z + p.z;
            func_800182cc(&q, 1, ((f32)(func_80003b60() & 0x7F) - 64.0f) / 0.7111111f);
            dir.y = 0.0f;
            func_8009b62c(&dir);
            func_8009b690(&dir, (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f)) + 1.0), &dir);
            func_8001721c(&q, &dir, &d);
            p.x = d.x + p.x;
            p.y = d.y + p.y;
            p.z = d.z + p.z;
            cam->view.pos.x = p.x;
            cam->view.pos.y = p.y;
            cam->view.pos.z = p.z;
            func_800440d0(cam);
            break;
        case 1:
            cam->type = 2;
            cam->mode = 4;
            cam->restDist = (f32)((fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 6.4f)) + 10.0) * 0.25);
            cam->orbitDistRate = -0.125f;
            cam->lookYaw = fabsf(((f32)(func_80003b60() & 0x7F) - 64.0f) / 0.17777778f);
            if (fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f)) < 0.5) {
                cam->orbitYawRate = 45.0f;
            } else {
                cam->orbitYawRate = -45.0f;
            }
            cam->lookPitch = 45.0f;
            cam->offset.x = 0.0f;
            cam->offset.y = 0.0f;
            cam->offset.z = 0.0f;
            cam->view = D_801298e8[arg0->player].cam->view;
            break;
        case 2:
            cam->type = 2;
            cam->mode = 4;
            cam->maxSpeed = 5.0f;
            cam->speed = 5.0f;
            cam->restDist = (f32)((fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 6.4f)) + 10.0) * 0.25);
            cam->orbitDistRate = 0.0f;
            cam->rollRate = 0.075f;
            cam->flags |= 0x40;
            cam->lookYaw = fabsf(((f32)(func_80003b60() & 0x7F) - 64.0f) / 0.17777778f);
            cam->orbitYawRate = 0.0f;
            if (fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f)) < 0.5) {
                cam->lookYaw = -cam->lookYaw;
            }
            cam->lookPitch = fabsf(((f32)(func_80003b60() & 0x7F) - 64.0f) / 1.0666667f);
            cam->offset.x = 0.0f;
            cam->offset.y = 0.0f;
            cam->offset.z = 0.0f;
            cam->view = D_801298e8[arg0->player].cam->view;
            break;
        case 3:
            cam->type = 3;
            cam->mode = 1;
            cam->maxSpeed = 6.0f;
            cam->speed = 6.0f;
            cam->restDist = 0.625f;
            cam->orbitDistRate = 0.0f;
            cam->offset.x = (((f32)(func_80003b60() & 0x7F) - 64.0f) / 21.333334f) * 0.25f;
            cam->offset.y = -0.375f;
            cam->offset.z = -0.75f;
            cam->rollRate = 0.05f;
            cam->view = D_801298e8[arg0->player].cam->view;
            break;
    }

    if (D_801298e8[arg0->player].cam->mode == 3) {
        cam->pos.x = cam->view.pos.x;
        cam->pos.y = cam->view.pos.y;
        cam->pos.z = cam->view.pos.z;
    } else if (D_801298e8[arg0->player].cam->mode == 2) {
        cam->pos.x = cam->view.pos.x;
        cam->pos.y = cam->view.pos.y;
        cam->pos.z = cam->view.pos.z;
    } else {
        cam->pos.x = cam->view.pos.x;
        cam->pos.y = cam->view.pos.y;
        cam->pos.z = cam->view.pos.z;
    }
    cam->offsetAlt = cam->offset;
    func_800440d0(cam);
    cam->follow = orient;
    cam->targetMtx = orient;
    cam->targetOffset.x = 0.0f;
    cam->targetOffset.y = 0.0f;
    cam->targetOffset.z = 0.0f;
    cam->lerpFrom.x = 0.0f;
    cam->lerpFrom.y = 0.0f;
    cam->lerpFrom.z = 0.0f;
    cam->eulerSrc = NULL;
    cam->fA4 = 0.0f;
    cam->groundClearance = 0.3515625f;
    cam->baseSpeed = cam->maxSpeed;
    func_80046450(arg0->player, 1, 0);
}
