/* @rodata_base_mod8 4 */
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
    u8 pad58[0x18];
    void *follow;
    void *targetMtx;
    Vec3f targetOffset;
    Vec3f lerpFrom;
    void *eulerSrc;
    f32 f94;
    f32 speed;
    f32 maxSpeed;
    u8 padA0[0x4C];
    f32 respawnTimer;
    u8 padF0[4];
    u16 targetRef;
    u16 padF6;
} ShipObj;

typedef struct {
    u8 pad0[4];
    ShipObj *cam;
    u8 pad8[0x13C];
} Slot144;

typedef struct {
    u8 pad0[0x28];
    Mtx3x4 mtx;
} ModelInst;

typedef struct {
    u8 pad0[0xC];
    ModelInst *inst;
} ObjNode;

extern s16 func_80003b60(void);
extern void func_80013e38(void *, Vec3f *, Vec3f *);
extern ObjNode *func_8003750c(u16);
extern void func_800440d0(ShipObj *);
extern double fabs(double);

extern u8 D_80092c8c;
extern u16 D_80092c94;
extern Slot144 D_801298e8[];

void func_80049c1c(s32 arg0, ShipObj *arg1) {
    Vec3f local;
    f32 side;
    ShipObj *active;

    active = D_801298e8[arg0].cam;
    if ((active->flags & 0x10) && active->slot != 3) {
        D_80092c8c = 0;
        return;
    }

    *arg1 = *D_801298e8[arg0].cam;
    D_801298e8[arg0].cam->targetRef = 0xFFFF;
    arg1->slot = 2;
    arg1->type = 2;
    arg1->mode = 0;
    arg1->respawnTimer = 7.0f;
    arg1->speed = 0.0f;
    arg1->maxSpeed = 0.0f;

    if (fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f) > 0.5) {
        side = 37.5f;
        if (fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f) > 0.5) {
            side = -37.5f;
        }
        local.x = side;
        local.y = -100.0f;
        local.z = 150.0f;
        arg1->targetOffset.x = 0.0f;
        arg1->targetOffset.y = 0.0f;
        arg1->targetOffset.z = 0.0f;
    } else {
        side = 50.0f;
        if (fabs(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.015625f) > 0.5) {
            side = -50.0f;
        }
        local.x = side;
        local.y = 0.0f;
        local.z = 112.5f;
        arg1->targetOffset.x = 0.0f;
        arg1->targetOffset.y = -12.5f;
        arg1->targetOffset.z = 50.0f;
    }

    if (D_80092c94 != 0xFFFF) {
        ModelInst *inst = func_8003750c(D_80092c94)->inst;
        if (inst != NULL) {
            arg1->flags = 0x33;
            arg1->targetMtx = &inst->mtx;
            func_80013e38(arg1->targetMtx, &local, &arg1->pos);
            arg1->lerpFrom = arg1->targetOffset;
            arg1->follow = NULL;
            arg1->eulerSrc = NULL;
            arg1->view.pos.x = arg1->pos.x;
            arg1->view.pos.y = arg1->pos.y;
            arg1->view.pos.z = arg1->pos.z;
            func_800440d0(arg1);
        }
    }
}
