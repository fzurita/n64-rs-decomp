typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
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
    u8 pad0[4];
    ShipObj *cam;
    u8 pad8[0x13C];
} Slot144;

extern void func_80017e0c(Mtx3x4 *);
extern void func_8005b4a0(void);

extern u8 D_80092c8c;
extern u16 D_80092c94;
extern s32 D_80092ce4;
extern Mtx3x4 D_80128650;
extern ShipObj D_80128e38[][6];
extern ShipObj D_80129500[][4];
extern Slot144 D_801298e8[];

static inline void Camera_ResetState(ShipObj *cam) {
    cam->type = 0;
    cam->mode = 0;
    cam->flags = 0;
    func_80017e0c(&cam->view);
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
    cam->follow = &D_80092ce4;
    cam->targetMtx = &D_80092ce4;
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

void func_80047f7c(s32 arg0) {
    s32 i;

    D_801298e8[arg0].cam = &D_80128e38[arg0][2];
    for (i = 0; i < 6; i++) {
        ShipObj *cam = &D_80128e38[arg0][i];
        cam->slot = i;
        cam->vp = arg0;
        Camera_ResetState(cam);
    }
    for (i = 0; i < 4; i++) {
        ShipObj *cam = &D_80129500[arg0][i];
        cam->slot = i;
        cam->vp = arg0;
        Camera_ResetState(cam);
        cam->flags = 0x10;
    }
    func_8005b4a0();
    D_80092c8c = 0;
    D_80092c94 = 0xFFFF;
    func_80017e0c(&D_80128650);
}
