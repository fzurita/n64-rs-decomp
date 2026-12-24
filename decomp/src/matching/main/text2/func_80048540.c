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
    u16 mode;
    u16 type;
    u16 flags;
    u16 pad6;
    f32 speed;
    Vec3f pos;
    Vec3f euler;
    Vec3f offset;
    Vec3f targetOffset;
} CameraDef;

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
    u8 pad0[0xB8];
    u16 craftType;
    u8 padBA[0x19A];
    Mtx3x4 orient;
    Vec3f eulerCopy;
    u8 pad290[0x10];
} CraftVars;

typedef struct {
    f32 yawMax;
    f32 pitchMin;
    f32 f8;
} LookLimit;

extern void func_80013e38(Mtx3x4 *, Vec3f *, Vec3f *);
extern void func_80017e0c(Mtx3x4 *);
extern void func_800440d0(ShipObj *);
extern void func_80047f7c(s32);
extern void func_800482dc(s32);
extern void func_8005b4a0(void);
extern void func_8009b690(Vec3f *, f32, Vec3f *);

extern u8 D_80092c8c;
extern u16 D_80092c94;
extern Mtx3x4 D_80092ce4;
extern LookLimit D_800fbd34[];
extern Mtx3x4 D_80128650;
extern CraftVars D_80128988[];
extern ShipObj D_80128e38[][6];

void func_80048540(CameraDef *arg0, s32 arg1, void *arg2, f32 arg3) {
    s32 i;
    ShipObj *cam;
    Vec3f local;
    Vec3f p;

    func_80047f7c(arg1);
    for (i = 0; i < 6; i++) {
        cam = &D_80128e38[arg1][i];
        cam->mode = arg0->mode;
        cam->type = arg0->type;
        cam->flags = arg0->flags;
        cam->maxSpeed = arg0->speed;
        cam->baseSpeed = arg0->speed;
        cam->speed = arg0->speed;
        func_8009b690(&cam->pos, arg3, &arg0->pos);
        cam->view.pos.x = cam->pos.x;
        cam->view.pos.y = cam->pos.y;
        cam->view.pos.z = cam->pos.z;
        func_8009b690(&cam->euler, arg3, &arg0->euler);
        func_8009b690(&cam->offset, arg3, &arg0->offset);
        func_8009b690(&cam->offsetAlt, arg3, &arg0->offset);
        func_8009b690(&cam->targetOffset, arg3, &arg0->targetOffset);
        func_8009b690(&cam->lerpFrom, arg3, &arg0->targetOffset);
        switch (cam->type) {
            case 1:
                cam->follow = &D_80128988[arg1].orient;
                if (cam->mode != 3) {
                    cam->targetMtx = &D_80128988[arg1].orient;
                } else {
                    cam->targetMtx = NULL;
                    cam->fD4 = D_800fbd34[D_80128988[arg1].craftType].yawMax;
                    cam->fE4 = D_800fbd34[D_80128988[arg1].craftType].pitchMin;
                    cam->fE8 = 5.0f;
                }
                cam->eulerSrc = &D_80128988[arg1].eulerCopy;
                cam->view = *(Mtx3x4 *)cam->follow;
                local = cam->offset;
                func_80013e38(&cam->view, &local, &p);
                cam->view.pos.x = p.x;
                cam->view.pos.y = p.y;
                cam->view.pos.z = p.z;
                cam->pos = p;
                break;
            case 2:
            case 3:
                if (cam->mode == 2) {
                    cam->eulerSrc = &D_80128988[arg1].eulerCopy;
                }
                cam->speed = cam->maxSpeed;
                cam->follow = &D_80128988[arg1].orient;
                cam->targetMtx = &D_80128988[arg1].orient;
                cam->view = *(Mtx3x4 *)cam->targetMtx;
                func_8009b690(&local, 0.25f, &arg0->pos);
                func_80013e38(&cam->view, &local, &p);
                cam->view.pos.x = p.x;
                cam->view.pos.y = p.y;
                cam->view.pos.z = p.z;
                cam->pos = p;
                break;
            default:
                cam->targetMtx = &D_80092ce4;
                break;
        }
        switch (D_80128988[arg1].craftType) {
            case 4:
                cam->rollRate = 0.065f;
                break;
            case 3:
                cam->rollRate = 0.05f;
                break;
            default:
                cam->rollRate = 0.075f;
                break;
        }
        func_800440d0(cam);
        arg0++;
    }
    func_800482dc(arg1);
    func_8005b4a0();
    D_80092c8c = 0;
    D_80092c94 = 0xFFFF;
    func_80017e0c(&D_80128650);
}
