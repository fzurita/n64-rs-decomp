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
    u8 pad0[0xC];
    u8 *inst;
} ObjNode;

extern void func_80017e0c(Mtx3x4 *);
extern ObjNode *func_8003750c(u16);
extern u16 func_80037558(u16, u16);
extern void func_80046450(s32, s32, s32);
extern void func_80049590(s32, f32);
extern void func_8005b4a0(void);
extern void func_8009ae20(Mtx3x4 *, Vec3f *, Vec3f *);

extern u8 D_80092c8c;
extern u16 D_80092c94;
extern s32 D_80092ce4;
extern Mtx3x4 D_80128650;
extern s32 D_80128e30;
extern ShipObj D_80128e38[1][6];
extern Slot144 *D_80129464;
extern ShipObj D_80129500[1][4];
extern Slot144 D_801298e8[];

static inline void Camera_ResetState(ShipObj *cam) {
    cam->type = 0;
    cam->mode = 0;
    cam->flags = 0;
    func_80017e0c(&cam->view);
    cam->follow = &D_80092ce4;
    cam->targetMtx = &D_80092ce4;
    cam->blendA = &D_80128e38[0][0];
    cam->blendB = &D_80128e38[0][0];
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

static inline void Camera_HandOff(s32 v, ShipObj *src, ShipObj *dst, void *m, f32 duration, f32 delay) {
    ShipObj *hand;

    if (src == dst) {
        return;
    }
    hand = &D_80129500[v][0];
    hand->type = 4;
    hand->blendA = src;
    hand->blendB = dst;
    hand->blendTime = 0.0f;
    hand->blendDelay = delay;
    hand->targetMtx = m;
    hand->flags |= 1;
    hand->blendDur = duration;
    if (D_80128e30 == 1) {
        D_80129464->cam = hand;
        D_801298e8[v].cam = hand;
    } else {
        D_801298e8[v].cam = hand;
    }
    hand->view = src->view;
    hand->pos = src->pos;
    hand->euler = src->euler;
    src->flags |= 1;
    dst->flags |= 1;
    dst->view = src->view;
    dst->pos.x = dst->view.pos.x;
    dst->pos.y = dst->view.pos.y;
    dst->pos.z = dst->view.pos.z;
    dst->speed = dst->baseSpeed;
    dst->maxSpeed = dst->baseSpeed;
    D_801298e8[v].cam = hand;
    func_8005b4a0();
}

void func_8004975c(s32 arg0, u16 arg1) {
    ShipObj *cam = &D_80129500[arg0][3];
    u8 *inst;

    Camera_ResetState(cam);
    inst = func_8003750c(arg1)->inst;
    if (inst != NULL) {
        cam->targetRef = func_80037558(0xFFFF, arg1);
        cam->flags = 0x13;
        cam->targetMtx = inst + 0x28;
        cam->follow = &D_80128650;
        cam->offset.x = 0.0f;
        cam->offset.y = 0.0f;
        cam->offset.z = 0.0f;
        cam->offsetAlt = cam->offset;
        cam->targetOffset.x = 0.0f;
        cam->targetOffset.y = -7.5f;
        cam->targetOffset.z = 0.0f;
        cam->lerpFrom = cam->targetOffset;
        cam->eulerSrc = NULL;
        cam->fA8 = 0.0f;
        cam->fA4 = 0.0f;
        cam->respawnTimer = 0.0f;
        D_80092c8c = 0;
        D_80092c94 = arg1;
        func_80049590(arg0, 0.0f);
        cam->type = 3;
        cam->mode = 1;
        cam->orbitDistRate = 0.0f;
        cam->speed = 0.0f;
        cam->groundClearance = 0.3515625f;
        cam->restDist = 0.5f;
        cam->maxSpeed = 3.5f;
        cam->baseSpeed = 3.5f;
        cam->view = D_801298e8[arg0].cam->view;
        func_8009ae20(&cam->view, &cam->pos, &cam->euler);

        if (D_801298e8[arg0].cam->type == 4) {
            func_80046450(arg0, 3, 1);
        } else {
            Camera_HandOff(arg0, D_801298e8[arg0].cam, cam, NULL, 1.0f, 0.0f);
        }
    }
}
