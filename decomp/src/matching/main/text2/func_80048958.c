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
    f32 m[3][3];
    Vec3f pos;
} Mtx3x4;

typedef struct {
    u16 flags;
    s16 type;
    s16 mode;
    u16 pad6;
    s32 slot;
    s32 fC;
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
    u8 pad0[4];
    ShipObj *cam;
    u8 pad8[0x13C];
} Slot144;

typedef struct {
    u8 pad0[0xB8];
    s32 player;
    u8 padBC[0x198];
    Mtx3x4 orient;
    u8 pad284[0x1C];
} Craft2A0;

extern s16 func_80003b60(void);
extern void func_80017e0c(Mtx3x4 *);
extern void func_800440d0(ShipObj *);
extern void func_80044468(ShipObj *, f32);
extern void func_80046450(s32, s32, s32);
extern double fabs(double);

extern s32 D_80092ce4;
extern Craft2A0 D_80128988[];
extern ShipObj D_80128e38[1][6];
extern ShipObj D_80129500[1][4];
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
    cam->targetRef = 0xFFFF;
    cam->groundClearance = 0.3515625f;
    cam->fE4 = -45.0f;
    cam->fE8 = 45.0f;
    cam->fA4 = 1.0f / 30.0f;
    cam->fA8 = 0.0f;
    cam->rollRate = 0.075f;
    cam->fB0 = 10.0f;
    cam->respawnTimer = 0.0f;
    cam->respawnRef = NULL;
    cam->timer = 0.0f;
}

void func_80048958(Craft2A0 *arg0) {
    Vec3f fwd;
    s32 vp = arg0->player;
    ShipObj *cam = &D_80129500[vp][1];
    Mtx3x4 *orient = &D_80128988[vp].orient;

    Camera_ResetState(cam);
    cam->flags = 0x53;
    cam->restDist = 1.0f;
    cam->groundClearance = 1.5f;
    fwd.x = orient->m[0][2];
    fwd.y = orient->m[1][2];
    fwd.z = orient->m[2][2];
    cam->type = 2;
    cam->mode = 0;
    cam->maxSpeed = 0.0f;
    cam->speed = 0.0f;
    cam->restDist = (f32)((fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 6.4f) + 10.0) * 0.25);
    cam->orbitDistRate = 0.0f;
    cam->rollRate = 0.075f;
    cam->lookYaw = (f32)fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 0.17777778f);
    cam->orbitYawRate = 0.0f;
    cam->lookPitch = (f32)fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) / 1.0666667f);
    cam->offset.x = 0.0f;
    cam->offset.y = 0.0f;
    cam->offset.z = 0.0f;
    cam->offsetAlt = cam->offset;
    cam->view = D_801298e8[arg0->player].cam->view;
    cam->pos.x = cam->view.pos.x;
    cam->pos.y = cam->view.pos.y;
    cam->pos.z = cam->view.pos.z;
    func_800440d0(cam);
    cam->follow = orient;
    cam->targetMtx = orient;
    cam->targetOffset.x = 0.0f;
    cam->targetOffset.y = 0.0f;
    cam->targetOffset.z = 0.0f;
    cam->lerpFrom.x = 0.0f;
    cam->lerpFrom.y = 0.0f;
    cam->lerpFrom.z = 0.0f;
    func_80044468(cam, 1.0f / 30.0f);
    func_80046450(arg0->player, 1, 0);
}
