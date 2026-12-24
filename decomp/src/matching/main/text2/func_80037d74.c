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
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;

typedef struct {
    u8 r, g, b, a;
} Color4;

typedef struct HalSprite HalSprite;
struct HalSprite {
    HalSprite *next;
    HalSprite *prev;
    s16 pos[3];
    u16 padE;
    u16 flags;
    u16 material;
    u8 pad14[0xC];
    f32 width;
    f32 height;
    u32 pad28;
    Color4 rgba;
};

typedef struct {
    u16 prev;
    u16 next;
    Vec3f pos;
    Vec3f vel;
    f32 life;
    u16 flags;
    u16 pad22;
    u16 frameCount;
    u16 framePos;
    union {
        f32 lifeCopy;
        struct {
            u16 frameSpeed;
            u16 colorCount;
        } s;
    } u;
    u16 colorPos;
    u16 colorSpeed;
    s16 sizeSpeed;
    u16 pad32;
    HalSprite spr;
    u16 *frames;
    Color4 *colors;
} Particle;

typedef struct {
    u8 pad0[0x10];
    Vec3f vel;
    f32 speedVar;
    Vec3f dir;
    Vec3f side;
    f32 spawnRadius;
    s16 spreadDir;
    s16 spreadSide;
    u8 pad40[0xC];
    f32 life;
    f32 lifeVar;
    u8 pad54[0xC];
    void *childHandler;
    u16 *frames;
    Color4 *colors;
    u8 numFrames;
    u8 numColors;
    u16 fixedFrameSpeed;
    u16 sizeStart;
    u16 sizeEnd;
    u8 pad74[8];
    u16 flags;
} ParticleEmitter;

typedef struct {
    ParticleEmitter *em;
    Particle *pt;
    u32 zero0;
    u32 zero1;
} ChildCreateMsg;

extern s16 func_80003b60(void);
extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern void func_8001721c(Quat *, Vec3f *, Vec3f *);
extern void func_800182cc(Quat *, s32, f32);
extern void func_800183d4(Quat *, Vec3f *, f32);
extern void func_800184c0(Quat *, Vec3f *, f32);
extern void func_8001853c(Quat *, Quat *, Quat *);
extern u16 func_800373bc(void *, ChildCreateMsg *, s32, s32);
extern u16 func_80037558(u16, u16);

extern s32 D_80121798;
extern Particle *D_801217a0;
extern u16 D_801217a4;

u16 func_80037d74(ParticleEmitter *arg0, Vec3f *arg1, u16 *arg2, Vec3f *arg3) {
    u16 idx = D_801217a4;
    Particle *pt;
    Vec3f v;
    Quat qDir;
    Quat qSide;
    Quat qSpread;
    ChildCreateMsg msg;

    if (idx == 0xFFFF) {
        return 0xFFFF;
    }
    if ((arg0->flags & 0x40) && D_80121798 < 4) {
        return 0xFFFF;
    }

    pt = &D_801217a0[idx];
    D_801217a4 = pt->next;
    if (D_801217a4 != 0xFFFF) {
        D_801217a0[D_801217a4].prev = 0xFFFF;
    }
    if (arg2 != NULL) {
        pt->next = *arg2;
        if (pt->next != 0xFFFF) {
            D_801217a0[pt->next].prev = idx;
        }
        pt->prev = 0xFFFF;
        *arg2 = idx;
    }

    pt->flags = arg0->flags;

    if (arg0->spawnRadius != 0.0f) {
        f32 r;
        func_80013f98(&v, &arg0->dir, &arg0->side);
        func_800183d4(&qDir, &v, (f32)(s16)(func_80003b60() % 360));
        func_8001721c(&qDir, &arg0->dir, &v);
        r = (arg0->spawnRadius * (f32)(s16)(func_80003b60() % 100)) / 100.0f;
        pt->pos.x = r * v.x + arg3->x;
        pt->pos.y = r * v.y + arg3->y;
        pt->pos.z = r * v.z + arg3->z;
    } else {
        pt->pos = *arg3;
    }

    if (arg0->spreadDir != 0) {
        s16 m = (u16)func_80003b60() % arg0->spreadDir;
        func_800184c0(&qDir, &arg0->dir, (f32)(m - arg0->spreadDir / 2));
    } else {
        func_800182cc(&qDir, 0, 0.0f);
    }

    if (arg0->spreadSide != 0) {
        s16 m = (u16)func_80003b60() % arg0->spreadSide;
        func_800184c0(&qSide, &arg0->side, (f32)(m - arg0->spreadSide / 2));
    } else {
        func_800182cc(&qSide, 0, 0.0f);
    }

    func_8001853c(&qDir, &qSide, &qSpread);

    if (arg0->speedVar != 0.0f) {
        f32 scale = ((arg0->speedVar * (f32)(s16)(func_80003b60() % 100)) / 100.0f + 1.0f) - (arg0->speedVar * 0.5f);
        func_8001721c(&qSpread, &arg0->vel, &v);
        pt->vel.x = v.x * scale;
        pt->vel.y = v.y * scale;
        pt->vel.z = v.z * scale;
    } else {
        func_8001721c(&qSpread, &arg0->vel, &pt->vel);
    }

    if (arg1 != NULL) {
        pt->vel.x += arg1->x;
    }
    pt->vel.y += arg1->y;
    pt->vel.z += arg1->z;

    pt->life = arg0->life + (arg0->lifeVar * (f32)(s16)(func_80003b60() % 100)) / 100.0f;

    if (arg0->flags & 0x40) {
        pt->u.lifeCopy = pt->life;
        msg.em = arg0;
        msg.pt = pt;
        msg.zero0 = 0;
        msg.zero1 = 0;
        pt->frameCount = func_800373bc(arg0->childHandler, &msg, (arg0->flags & 0x80) ? 2 : 1, 0xF);
        pt->framePos = func_80037558(0xFFFF, pt->frameCount);
        return idx;
    }

    pt->spr.flags = 0;
    if (arg0->flags & 8) {
        pt->spr.flags |= func_80003b60() & 0x1C00;
    }

    pt->frames = arg0->frames;
    if (arg0->numFrames >= 2) {
        pt->frameCount = arg0->numFrames << 8;
        pt->u.s.frameSpeed = (arg0->flags & 0x30) ? (u16)(f32)arg0->fixedFrameSpeed : (u16)((f32)pt->frameCount / pt->life);
    } else {
        pt->frameCount = 0x100;
        pt->u.s.frameSpeed = 0;
    }
    pt->framePos = 0;
    pt->spr.material = pt->frames[0];

    pt->colors = arg0->colors;
    if (arg0->numColors != 0) {
        pt->u.s.colorCount = arg0->numColors << 8;
        pt->colorSpeed = (u16)((f32)pt->u.s.colorCount / pt->life);
        pt->spr.flags |= 0x200;
        pt->spr.rgba = pt->colors[0];
        pt->colorPos = 0;
    } else {
        pt->u.s.colorCount = 0x100;
        pt->colorSpeed = 0;
        pt->colorPos = 0;
    }

    pt->spr.width = pt->spr.height = (f32)arg0->sizeStart * 0.00390625f;
    if (arg0->sizeEnd != 0 && arg0->sizeEnd != arg0->sizeStart) {
        pt->sizeSpeed = (s16)((f32)(arg0->sizeEnd - arg0->sizeStart) / pt->life);
    } else {
        pt->sizeSpeed = 0;
    }
    if (arg0->flags & 1) {
        pt->spr.flags |= 0x100;
    }
    return idx;
}
