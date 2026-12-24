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
    u8 pad0[6];
    u16 objHandle;
    u8 pad8[8];
    Vec3f pos;
    f32 rx;
    f32 ry;
    f32 rz;
    u8 pad28[0x38];
    f32 duration;
    s32 targetOff;
} CutsceneActor;

typedef struct {
    u8 pad0[0xC];
    u8 *inst;
} ObjNode;

extern void func_80017e0c(Mtx3x4 *);
extern void func_80017edc(Mtx3x4 *, f32);
extern void func_80017f78(Mtx3x4 *, f32);
extern void func_80018014(Mtx3x4 *, f32);
extern ObjNode *func_8003750c(u16);
extern u16 func_80037558(u16, u16);
extern CutsceneActor *func_8003eed8(char *);
extern void func_800440d0(ShipObj *);
extern void func_80046450(s32, s32, s32);
extern void func_80049c1c(s32, ShipObj *);
extern void func_8009ae20(Mtx3x4 *, Vec3f *, Vec3f *);
extern void func_8009b84c(Mtx3x4 *, f32, f32, f32);
extern void func_800edcc8(void);

extern u8 D_80092c8c;
extern s32 D_80092ce4;
extern s32 D_800fe610;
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
    cam->targetRef = 0xFFFF;
    cam->groundClearance = 0.3515625f;
    cam->fD4 = 80.0f;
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

void func_80049f00(s32 arg0, char *arg1) {
    Vec3f unusedPos;
    ShipObj *cam;

    func_800edcc8();
    if (D_800fe610 != 0 && D_800fe610 != 7) {
        return;
    }

    cam = &D_80129500[arg0][2];
    if (D_801298e8[arg0].cam->flags & 0x20) {
        D_80092c8c = 0;
    }

    Camera_ResetState(cam);
    cam->flags = 0x33;

    if (D_80092c8c == 0) {
        CutsceneActor *actor = func_8003eed8(arg1);
        u8 *targetName;

        cam->pos = actor->pos;
        func_8009b84c(&cam->view, 0.0f, 0.0f, 0.0f);
        func_80017edc(&cam->view, actor->rx);
        func_80017f78(&cam->view, actor->ry);
        func_80018014(&cam->view, actor->rz);
        cam->view.pos.x = cam->pos.x;
        cam->view.pos.y = cam->pos.y;
        cam->view.pos.z = cam->pos.z;
        func_8009ae20(&cam->view, &unusedPos, &cam->euler);
        func_800440d0(cam);
        cam->respawnTimer = actor->duration;

        targetName = (u8 *)(actor->targetOff + (u32)actor);
        if (*targetName != '-') {
            CutsceneActor *tgt = func_8003eed8((char *)targetName);
            if (tgt != NULL) {
                u16 handle = tgt->objHandle;
                if (handle != 0xFFFF) {
                    u8 *inst = func_8003750c(handle)->inst;
                    if (inst != NULL) {
                        cam->targetMtx = inst + 0x28;
                        cam->offset.x = 0.0f;
                        cam->offset.y = 0.0f;
                        cam->offset.z = 0.0f;
                        cam->targetOffset.x = 0.0f;
                        cam->targetOffset.y = 0.0f;
                        cam->targetOffset.z = 0.0f;
                        cam->lerpFrom.x = 0.0f;
                        cam->lerpFrom.y = 0.0f;
                        cam->lerpFrom.z = 0.0f;
                        cam->type = 2;
                        cam->mode = 0;
                        cam->targetRef = func_80037558(0xFFFF, handle);
                    }
                }
            }
        }
    } else {
        func_80049c1c(arg0, cam);
    }

    func_80046450(arg0, 2, 0);
    cam->respawnRef = arg1;
}
