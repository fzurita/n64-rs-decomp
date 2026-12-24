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
#include "f5_fpu_intrinsics.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    Vec3f pos;
    Vec3f accel;
    f32 radiusSq;
    f32 strength;
    u8 isPoint;
    u8 pad21[3];
} ParticleForce;

typedef struct {
    u8 r, g, b, a;
} Color4;

typedef struct HalSprite HalSprite;
struct HalSprite {
    HalSprite *next;
    HalSprite *prev;
    s16 pos[3];
    u16 padE;
    u16 pad10;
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
    u16 frameSpeed;
    u16 pad2A;
    u16 colorPos;
    u16 colorSpeed;
    s16 sizeSpeed;
    u16 pad32;
    HalSprite spr;
    u16 *frames;
    Color4 *colors;
} Particle;

typedef struct {
    u8 pad0[4];
    Vec3f pos;
    u8 pad10[0x44];
    f32 drag;
    u8 pad58[0xD8];
    u16 particles;
    u16 pad132;
    ParticleForce *forces[1];
} ParticleEmitter;

typedef struct {
    ParticleEmitter *em;
    Particle *pt;
    f32 dt;
    void *drawCtx;
} ChildDrawMsg;

extern void func_80035cac(u16, s32, ChildDrawMsg *);
extern void func_80036144(u16);
extern void func_80036498(u16);
extern u16 func_800375e8(u16);

extern Particle *D_801217a0;
extern u16 D_801217a4;

void func_8003855c(ParticleEmitter *arg0, f32 arg1, Vec3f *arg2, HalSprite **arg3, void *arg4) {
    f32 dGravity[3];
    ChildDrawMsg msg;
    f32 drag = arg0->drag;
    ParticleForce **forces = arg0->forces;
    f32 gx;
    f32 gy;
    f32 gz;
    u16 numPoint = 0;
    u16 idx = 0;
    u16 j;

    gx = gy = gz = 0.0f;

    for (idx = 0; forces[idx] != NULL; idx++) {
        if (forces[idx]->isPoint == 0) {
            gx += forces[idx]->accel.x;
            gy += forces[idx]->accel.y;
            gz += forces[idx]->accel.z;
        } else {
            numPoint++;
        }
    }
    dGravity[0] = gx * arg1;
    dGravity[1] = gy * arg1;
    dGravity[2] = gz * arg1;
    if (numPoint == 0) {
        forces = NULL;
    }

    for (idx = arg0->particles; idx != 0xFFFF; idx = numPoint) {
        Particle *pt = &D_801217a0[idx];

        numPoint = pt->next;
        pt->life -= arg1;

        if (pt->life < 0.0f || ((pt->flags & 0x40) && func_800375e8(pt->framePos) == 0xFFFF)) {
            if (pt->flags & 0x40) {
                if (func_800375e8(pt->framePos) != 0xFFFF) {
                    func_80036144(pt->frameCount);
                }
                func_80036498(pt->framePos);
            }
            if (pt->prev != 0xFFFF) {
                D_801217a0[pt->prev].next = numPoint;
                if (numPoint != 0xFFFF) {
                    D_801217a0[numPoint].prev = pt->prev;
                }
            } else {
                arg0->particles = numPoint;
                if (numPoint != 0xFFFF) {
                    D_801217a0[numPoint].prev = 0xFFFF;
                }
            }
            pt->next = D_801217a4;
            if (D_801217a4 != 0xFFFF) {
                D_801217a0[D_801217a4].prev = idx;
            }
            pt->prev = 0xFFFF;
            D_801217a4 = idx;
            continue;
        }

        gx = dGravity[0];
        gy = dGravity[1];
        gz = dGravity[2];
        if (forces != NULL) {
            for (j = 0; forces[j] != NULL; j++) {
                ParticleForce *f = forces[j];
                if (f->isPoint != 0) {
                    f32 tmp;
                    f32 xx;
                    f32 yy;
                    f32 distSq;

                    tmp = (pt->pos.x + arg0->pos.x) - f->pos.x;
                    xx = tmp * tmp;
                    tmp = (pt->pos.y + arg0->pos.y) - f->pos.y;
                    yy = tmp * tmp;
                    tmp = (pt->pos.z + arg0->pos.z) - f->pos.z;
                    distSq = xx + yy + tmp * tmp;
                    if (distSq < f->radiusSq) {
                        f32 dist = sqrtf(distSq);
                        distSq = (1.0f - distSq / f->radiusSq) * arg1;
                        tmp = (f->strength * distSq) / dist;
                        if (tmp != 0.0f) {
                            gx += ((f->pos.x - pt->pos.x) - arg0->pos.x) * tmp;
                            gy += ((f->pos.y - pt->pos.y) - arg0->pos.y) * tmp;
                            gz += ((f->pos.z - pt->pos.z) - arg0->pos.z) * tmp;
                        }
                        gx += f->accel.x * distSq;
                        gy += f->accel.y * distSq;
                        gz += f->accel.z * distSq;
                    }
                }
            }
        }

        pt->vel.x += gx;
        gx = pt->vel.x * arg1;
        pt->vel.y += gy;
        gy = pt->vel.y * arg1;
        pt->vel.z += gz;
        gz = pt->vel.z * arg1;
        if (drag != 0.0f) {
            gx -= gx * drag;
            gy -= gy * drag;
            gz -= gz * drag;
        }
        pt->pos.x += gx + arg2->x;
        pt->pos.y += gy + arg2->y;
        pt->pos.z += gz + arg2->z;

        if (pt->flags & 0x40) {
            if (func_800375e8(pt->framePos) != 0xFFFF) {
                msg.em = arg0;
                msg.pt = pt;
                msg.dt = arg1;
                msg.drawCtx = arg4;
                func_80035cac(pt->frameCount, 4, &msg);
            }
            continue;
        }

        pt->spr.pos[0] = (s16)(s32)(pt->pos.x * 256.0f * 4.0f);
        pt->spr.pos[1] = (s16)(s32)(pt->pos.y * 256.0f * 4.0f);
        pt->spr.pos[2] = (s16)(s32)(pt->pos.z * 256.0f * 4.0f);

        j = pt->framePos & 0xFF00;
        pt->framePos = (u16)((f32)pt->framePos + (f32)pt->frameSpeed * arg1);
        if ((pt->framePos & 0xFF00) != j) {
            if (pt->framePos >= pt->frameCount) {
                if (pt->flags & 0x10) {
                    pt->framePos = pt->frameCount - 0x100;
                    pt->frameSpeed = 0;
                } else {
                    pt->framePos -= pt->frameCount;
                }
            }
            pt->spr.material = pt->frames[pt->framePos >> 8];
        }

        j = pt->colorPos & 0xFF00;
        pt->colorPos = (u16)((f32)pt->colorPos + (f32)pt->colorSpeed * arg1);
        if ((pt->colorPos & 0xFF00) != j) {
            pt->spr.rgba = pt->colors[pt->colorPos >> 8];
        }

        pt->spr.width += ((f32)pt->sizeSpeed * 0.00390625f) * arg1;
        if (pt->spr.width < 0.0001f) {
            pt->spr.width = 0.0001f;
        }
        pt->spr.height = pt->spr.width;

        if (arg3 != NULL) {
            HalSprite *head = *arg3;
            pt->spr.next = head;
            if (head != NULL) {
                head->prev = &pt->spr;
            }
            pt->spr.prev = NULL;
            *arg3 = &pt->spr;
        }
    }
}
