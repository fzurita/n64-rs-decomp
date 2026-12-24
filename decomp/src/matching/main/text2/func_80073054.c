#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    f32 w, x, y, z;
} Quat;

typedef struct {
    u8 pad_0x00[0x28];
    u8 mtx[0x30];
} ModelInst;

typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
    u8 pad_0x24[0x0c];
    ModelInst *model;
    f32 size;
    f32 sizeRate;
    Vec3 rotAxis;
    f32 rotSpeed;
} DebrisObj;

typedef struct {
    u32 f_0x00;
    DebrisObj *obj;
} ActorArg;

typedef struct {
    u8 pad_0x00[4];
    Vec3 pos;
    u8 pad_0x10[0x60];
    u16 sizeStart;
    u16 sizeEnd;
} EmitterInfo;

typedef struct {
    u8 pad_0x00[4];
    Vec3 offset;
    u8 pad_0x10[0x0c];
    f32 life;
} PartInfo;

typedef struct {
    EmitterInfo *em;
    PartInfo *pt;
    f32 dt;
    void **view;
} DebrisMsg;

extern ModelInst *func_8004e714(char *);
extern void func_8004f000(ModelInst *);
extern s32 func_80003b60(void);
extern f32 func_800188a4(Vec3 *);
extern void func_800188d0(Vec3 *);
extern void func_800184c0(Quat *, Vec3 *, f32);
extern void func_8001721c(Quat *, Vec3 *, Vec3 *);
extern void func_800513b0(void *, DebrisObj *, f32);
extern void func_8004f4f0(void *, ModelInst *, DebrisObj *, f32);

s32 func_80073054(ActorArg *arg0, u16 msg, DebrisMsg *arg2) {
    DebrisObj *obj = arg0->obj;
    Quat q;

    switch (msg) {
        case 1: {
            f32 s0, s1;
            obj->model = func_8004e714("debris1");
            obj->pos.x = arg2->em->pos.x + arg2->pt->offset.x;
            obj->pos.y = arg2->em->pos.y + arg2->pt->offset.y;
            obj->pos.z = arg2->em->pos.z + arg2->pt->offset.z;
            obj->fwd.x = 0.0f;
            obj->fwd.y = 0.0f;
            obj->fwd.z = 1.0f;
            obj->up.x = 0.0f;
            obj->up.y = 1.0f;
            obj->up.z = 0.0f;

            s0 = (f32)arg2->em->sizeStart * (1.0f / 256.0f) * 0.2f;
            obj->size = s0;
            s1 = (f32)arg2->em->sizeEnd * (1.0f / 256.0f) * 0.2f;
            {
                f32 diff = s1 - s0;
                if (arg2->pt->life != 0.0f) {
                    obj->sizeRate = diff / arg2->pt->life;
                    if ((((u32)obj) << 1) & 1U) { obj->size = diff; }
                } else {
                    obj->sizeRate = 0.0f;
                }
            }

            do {
                obj->rotAxis.x = ((f32)(func_80003b60() & 0x7F) - 64.0f) * (1.0f / 64.0f);
                obj->rotAxis.y = ((f32)(func_80003b60() & 0x7F) - 64.0f) * (1.0f / 64.0f);
                obj->rotAxis.z = ((f32)(func_80003b60() & 0x7F) - 64.0f) * (1.0f / 64.0f);
            } while (func_800188a4(&obj->rotAxis) == 0.0f);
            func_800188d0(&obj->rotAxis);
            obj->rotSpeed = ((f32)(func_80003b60() & 0x7F) - 64.0f) / (64.0f / 180.0f);
            break;
        }
        case 2:
            func_8004f000(obj->model);
            break;
        case 4: {
            f32 dt = arg2->dt;
            f32 sz;
            obj->pos.x = arg2->em->pos.x + arg2->pt->offset.x;
            obj->pos.y = arg2->em->pos.y + arg2->pt->offset.y;
            obj->pos.z = arg2->em->pos.z + arg2->pt->offset.z;
            func_800184c0(&q, &obj->rotAxis, obj->rotSpeed * dt);
            func_8001721c(&q, &obj->fwd, &obj->fwd);
            func_8001721c(&q, &obj->up, &obj->up);
            sz = obj->size + obj->sizeRate * dt;
            if (sz != 0.0f) {
                func_800513b0(obj->model->mtx, obj, sz);
                func_8004f4f0(*arg2->view, obj->model, obj, 1.0f);
            }
            break;
        }
    }
    return 1;
}
