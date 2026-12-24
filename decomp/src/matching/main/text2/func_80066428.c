/* @rodata_f32 0x3f733333=D_80033a64 0x3f19999a=D_80033a68 0x3f800000=D_80033a6c 0x3b800000=D_80033a70,D_80033a74 0x4f000000=D_80033a78 0x43340000=D_80033a7c 0x43800000=D_80033a80 */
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
    f32 x, y, z;
} Vec3f;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    f32 pad18[6];
} ObjFrame;

typedef struct SprPrim SprPrim;
struct SprPrim {
    SprPrim *next;
    SprPrim *prev;
    s16 pos[3];
    u8 pad0E[0x0E];
    f32 angle;
    u8 pad20[0x0C];
    u8 rgba[4];
};

typedef struct SfxGlow SfxGlow;
struct SfxGlow {
    u8 type;
    u8 animPhase;
    s16 animCounter;
    u8 count;
    u8 sub;
    u8 frameSlot;
    u8 pad07;
    union {
        SfxGlow *more;
        SprPrim spr;
    } u;
};

typedef struct {
    u8 pad00[0x08];
    u16 flags;
} ModelInst;

typedef struct {
    u8 pad00[0x20];
    SprPrim *prims;
} HalObject;

typedef struct {
    u8 pad00[0x18];
    Vec3f camPos;
    Vec3f camFwd;
    u8 pad30[0x18];
    HalObject *overlay;
} DrawMsgArgs;

extern void func_80018918(Vec3f *, Vec3f *);
extern void func_8004fde0(ModelInst *, void *, u8, s32 *, ObjFrame *, void *, s32);

extern u8 D_80093d38[][4];
extern f32 D_80093dd0[];
extern u8 D_8012b438;
extern u8 *D_8012b43c;
extern ObjFrame *D_8012b440;

void func_80066428(SfxGlow *glow, ModelInst *inst, DrawMsgArgs *draw) {
    ObjFrame local;
    ObjFrame *fr;
    Vec3f nrm;
    Vec3f d;
    s32 idx = glow->count;
    f32 a;
    f32 s;

    if (glow->type & 0x80) {
        for (idx = 0; idx < glow->count; idx++) {
            func_80066428(&glow->u.more[idx], inst, draw);
        }
        return;
    }

    if (glow->frameSlot > 0) {
        fr = &D_8012b440[glow->frameSlot];
    } else if ((inst->flags & 0x20) && D_8012b438 > 0) {
        glow->frameSlot = D_8012b43c[--D_8012b438];
        fr = &D_8012b440[glow->frameSlot];
        func_8004fde0(inst, NULL, glow->sub, &idx, fr, NULL, 0);
    } else {
        fr = &local;
        func_8004fde0(inst, NULL, glow->sub, &idx, fr, NULL, 0);
    }

    d.x = fr->pos.x - draw->camPos.x;
    d.y = fr->pos.y - draw->camPos.y;
    d.z = fr->pos.z - draw->camPos.z;
    func_80018918(&nrm, &d);

    a = -(fr->fwd.x * nrm.x + fr->fwd.y * nrm.y + fr->fwd.z * nrm.z);
    if (!(glow->type & 0x40)) {
        a = a + 0.6f;
    } else {
        a = a + 0.95f;
    }
    if (a < 0.0f) {
        a = 0.0f;
    } else if (a > 1.0f) {
        a = 1.0f;
    }

    switch (glow->animPhase) {
    case 0:
        break;
    case 1:
        a = (f32)(0x100 - glow->animCounter) * 0.00390625f * a;
        break;
    case 2:
        a = 0.0f;
        break;
    case 3:
        a = (f32)glow->animCounter * 0.00390625f * a;
        break;
    }

    glow->u.spr.rgba[3] = (u8)(u32)((f32)D_80093d38[glow->type & 0x1F][3] * a);
    if (glow->u.spr.rgba[3] < 4) {
        return;
    }

    a = nrm.x * draw->camFwd.x + nrm.y * draw->camFwd.y + nrm.z * draw->camFwd.z;
    glow->u.spr.angle = a * 180.0f;
    s = D_80093dd0[glow->type & 0x1F];
    glow->u.spr.pos[0] = (s16)(s32)((d.x - nrm.x * s) * 256.0f);
    glow->u.spr.pos[1] = (s16)(s32)((d.y - nrm.y * s) * 256.0f);
    glow->u.spr.pos[2] = (s16)(s32)((d.z - nrm.z * s) * 256.0f);

    glow->u.spr.next = draw->overlay->prims;
    if (glow->u.spr.next != NULL) {
        glow->u.spr.next->prev = &glow->u.spr;
    }
    glow->u.spr.prev = NULL;
    draw->overlay->prims = &glow->u.spr;
}
