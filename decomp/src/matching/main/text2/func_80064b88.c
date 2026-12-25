/* @rodata_f32 0x43520000=D_80033a10 0x4f000000=D_80033a14 0x45800000=D_80033a18 0x43800000=D_80033a1c,D_80033a20,D_80033a28,D_80033a30 0x3f800000=D_80033a24,D_80033a2c 0x3b000000=D_80033a34 0x3b800000=D_80033a38 */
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
#include "f5_fpu_intrinsics.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    s16 x, y, z, pad;
} Vec3s;

typedef struct {
    Vec3s left;
    Vec3s right;
} TrailPair;

typedef struct {
    u8 r, g, b, a;
} Color4;

typedef struct {
    u8 pad00[0x0C];
    s16 idx[4];
    s16 uv[8];
    Color4 rgba[4];
} TrailPoly; /* size 0x34 */

typedef struct TrailNode {
    struct TrailNode *next;
    struct TrailNode *prev;
    u8 pad08[0x08];
    void *objPtr;
    u8 pad14[0x08];
    f32 mtx[12];
} TrailNode;

typedef struct {
    u16 ownerHandle;     /* 0x00 */
    u16 ownerId;         /* 0x02 */
    u16 count;           /* 0x04 */
    u16 maxSegs;         /* 0x06 */
    u8 dirty;            /* 0x08 */
    u8 detached;         /* 0x09 */
    u8 fadeRate;         /* 0x0A */
    u8 nodeIdx;          /* 0x0B */
    s32 partIdx;         /* 0x0C */
    f32 halfWidth;       /* 0x10 */
    f32 step;            /* 0x14 */
    f32 stepRate;        /* 0x18 */
    Vec3 origin;         /* 0x1C */
    Vec3 offset;         /* 0x28 */
    Color4 color;        /* 0x34 */
    Color4 *colorRamp;   /* 0x38 */
    /* 0x3C: 0x224 bytes copied from D_8012b210 */
    TrailNode *next;     /* 0x3C */
    TrailNode *prev;     /* 0x40 */
    u8 pad44[0x08];
    void *objects;       /* 0x4C */
    u8 pad50[0x08];
    f32 localMtx[12];    /* 0x58 */
    u8 pad88[0x14];
    s32 numVerts;        /* 0x9C */
    u8 padA0[0x08];
    void *prims;         /* 0xA8 */
    void *verts;         /* 0xAC */
    u8 padB0[0x3C];
    void *polysPtr;      /* 0xEC */
    s32 numPolys;        /* 0xF0 */
    TrailPoly polys[7];  /* 0xF4..0x25F */
    Vec3s vertsBuf[16];  /* 0x260..0x2DF */
} TrailData;

typedef struct {
    u32 pad00;
    TrailData *data;
    u8 pad08[0x0E];
    u16 id;
} GameObj;

typedef struct {
    u16 ownerId;         /* 0x00 */
    s16 life;            /* 0x02 */
    u8 nodeIdx;          /* 0x04 */
    u8 pad05[3];
    s32 partIdx;         /* 0x08 */
    f32 halfWidth;       /* 0x0C */
    Vec3 *offset;        /* 0x10 */
    Color4 *color;       /* 0x14 */
    u8 directId;         /* 0x18 */
    u8 useRamp;          /* 0x19 */
} TrailParams;

typedef struct {
    Vec3 pos;
    Vec3 fwd;
} ObjFrame;

extern void *gsys_malloc(s32, s32);
extern void c_memcpy(void *, void *, s32);
extern void func_80013e38(f32 *, Vec3 *, Vec3 *);
extern void func_80013f98(Vec3 *, Vec3 *, Vec3 *);
extern u8 func_8001780c(void *, s32, Vec3 *, f32, s32);
extern void func_800180b0(f32 *, f32, f32, f32);
extern void func_800188d0(Vec3 *);
extern void func_80035a54(u16, GameObj *);
extern void func_80036144(u16);
extern void func_80036498(u16);
extern void *func_8003750c(s32);
extern ObjFrame *func_8003752c(s32);
extern u16 func_80037558(u16, u16);
extern u16 func_800375e8(u16);
extern void func_8004fde0(void *, s32, u8, s32 *, Vec3 *, s32, s32);
extern void func_800513b0(f32 *, ObjFrame *, f32);
extern u16 func_800613c4(s32);

extern u16 D_80128b0c;
extern void *D_801298ec;
extern u16 D_8012a144[1];
extern s32 D_8012b210;
extern s32 D_8012b434;

s32 func_80064b88(GameObj *obj, u16 msg, void *data) {
    TrailData *t = obj->data;
    s32 i;
    f32 fade;

    switch (msg) {
    case 1: {
        TrailPoly *p;

        t = (TrailData *)gsys_malloc(0x2E0, 0);
        obj->data = t;
        t->ownerHandle = (((TrailParams *)data)->directId == 0) ? func_80037558(0xFFFF, ((TrailParams *)data)->ownerId) : 0xFFFF;
        t->ownerId = ((TrailParams *)data)->ownerId;
        c_memcpy(&t->next, &D_8012b210, 0x224);
        t->objects = (u8 *)t + 0x88;
        t->prims = (u8 *)t + 0xE4;
        t->verts = t->vertsBuf;
        t->polysPtr = t->polys;
        if (((TrailParams *)data)->color == NULL) {
            t->color.b = 0xFF;
            t->color.g = 0xFF;
            t->color.r = 0xFF;
            t->color.a = 0x80;
        } else {
            t->color = *((TrailParams *)data)->color;
        }
        p = t->polys;
        for (i = 0; i < 7; i++) {
            p->rgba[0] = t->color;
            p->rgba[1] = t->color;
            p->rgba[2] = t->color;
            p->rgba[3] = t->color;
            p++;
        }
        t->dirty = 0;
        t->detached = 0;
        t->fadeRate = 0;
        t->colorRamp = (((TrailParams *)data)->useRamp != 0) ? ((TrailParams *)data)->color : NULL;
        t->count = 0;
        t->maxSegs = 6;
        t->halfWidth = ((TrailParams *)data)->halfWidth;
        t->partIdx = ((TrailParams *)data)->partIdx;
        t->nodeIdx = ((TrailParams *)data)->nodeIdx;
        if (((TrailParams *)data)->offset != NULL) {
            t->offset = *((TrailParams *)data)->offset;
        }
        t->step = 0.0f;
        t->stepRate = 210.0f / (f32)((TrailParams *)data)->life;
        func_80035a54(D_8012a144[0], obj);
        D_8012b434++;
        break;
    }
    case 2:
        func_80036498(t->ownerHandle);
        D_8012b434--;
        break;
    case 12:
        t->fadeRate = 0x80;
        break;
    case 3:
        if (t->detached != 0 || (t->ownerHandle != 0xFFFF && func_800375e8(t->ownerHandle) == 0xFFFF)) {
            t->maxSegs--;
            if (t->maxSegs == 0) {
                func_80036144(obj->id);
                return 1;
            }
            return 1;
        }
        t->dirty = 1;
        t->step += t->stepRate * *(f32 *)data;
        if (t->fadeRate != 0) {
            fade = (f32)t->fadeRate * 2.0f * *(f32 *)data;
            if ((f32)t->polys[0].rgba[0].a <= fade) {
                func_80036144(obj->id);
                return 1;
            }
            {
                TrailPoly *p = t->polys;
                i = 7;
                do {
                    p->rgba[0].a = (u8)((f32)p->rgba[0].a - fade);
                    p->rgba[1].a = (u8)((f32)p->rgba[1].a - fade);
                    p->rgba[2].a = (u8)((f32)p->rgba[2].a - fade);
                    p->rgba[3].a = (u8)((f32)p->rgba[3].a - fade);
                    i--;
                    p++;
                } while (i > 0);
            }
            return 1;
        }
        break;
    case 4: {
        Vec3 pt[4];
        Vec3s prevL;
        Vec3s prevR;
        f32 posBuf[4];
        f32 sideBuf[4];
        f32 mtx[12];
        Vec3s *vp;
        void *args = data;
        s32 idx;

        if (t->dirty != 0) {
            if (t->ownerHandle == 0xFFFF || func_800375e8(t->ownerHandle) != 0xFFFF) {
                ObjFrame *frame;
                frame = func_8003752c((t->ownerHandle != 0xFFFF) ? (s32)func_800375e8(t->ownerHandle) : (s32)t->ownerId);
                if (frame != NULL) {
                    if (t->count == 0) {
                        t->origin = frame->pos;
                        func_800180b0(t->localMtx, t->origin.x, t->origin.y, t->origin.z);
                    }
                    if (t->partIdx >= 0) {
                        void *owner;
                        void *inst;
                        do { owner = func_8003750c((t->ownerHandle != 0xFFFF) ? (s32)func_800375e8(t->ownerHandle) : (s32)t->ownerId); } while (0);
                        inst = *(void **)((u8 *)owner + 0xC);
                        func_8004fde0(inst, 0, t->nodeIdx, &t->partIdx, pt, 0, 0);
                        func_80013f98((Vec3 *)sideBuf, &pt[1], &pt[2]);
                        *(Vec3 *)posBuf = pt[0];
                    } else {
                        func_800513b0(mtx, frame, 1.0f);
                        func_80013e38(mtx, &t->offset, (Vec3 *)posBuf);
                        sideBuf[0] = posBuf[0] - *(f32 *)((u8 *)D_801298ec + 0x4C);
                        sideBuf[1] = posBuf[1] - *(f32 *)((u8 *)D_801298ec + 0x50);
                        sideBuf[2] = posBuf[2] - *(f32 *)((u8 *)D_801298ec + 0x54);
                        func_80013f98((Vec3 *)sideBuf, &frame->fwd, (Vec3 *)sideBuf);
                        func_800188d0((Vec3 *)sideBuf);
                        if (sideBuf[0] > 0.0f) {
                            sideBuf[0] = -sideBuf[0];
                            sideBuf[1] = -sideBuf[1];
                            sideBuf[2] = -sideBuf[2];
                        }
                    }
                    posBuf[0] -= t->origin.x;
                    posBuf[1] -= t->origin.y;
                    posBuf[2] -= t->origin.z;
                    if (posBuf[0] * posBuf[0] + posBuf[1] * posBuf[1] + posBuf[2] * posBuf[2] > 4096.0f) {
                        pt[0].x = (frame->pos.x - t->origin.x) * 256.0f;
                        pt[0].y = (frame->pos.y - t->origin.y) * 256.0f;
                        pt[0].z = (frame->pos.z - t->origin.z) * 256.0f;
                        posBuf[0] -= frame->pos.x - t->origin.x;
                        posBuf[1] -= frame->pos.y - t->origin.y;
                        posBuf[2] -= frame->pos.z - t->origin.z;
                        vp = &t->vertsBuf[0];
                        t->origin = frame->pos;
                        func_800180b0(t->localMtx, t->origin.x, t->origin.y, t->origin.z);
                        idx = 16;
                        do {
                            vp->x = (s16)(s32)((f32)vp->x - pt[0].x);
                            vp->y = (s16)(s32)((f32)vp->y - pt[0].y);
                            vp->z = (s16)(s32)((f32)vp->z - pt[0].z);
                            idx--;
                            vp++;
                        } while (idx > 0);
                    }
                    sideBuf[0] *= t->halfWidth;
                    sideBuf[1] *= t->halfWidth;
                    sideBuf[2] *= t->halfWidth;
                    if (t->count == 0) {
                        vp = &t->vertsBuf[0];
                        vp[0].x = (s16)(s32)((posBuf[0] - sideBuf[0]) * 256.0f);
                        vp[0].y = (s16)(s32)((posBuf[1] - sideBuf[1]) * 256.0f);
                        vp[0].z = (s16)(s32)((posBuf[2] - sideBuf[2]) * 256.0f);
                        vp[1].x = (s16)(s32)((posBuf[0] + sideBuf[0]) * 256.0f);
                        vp[1].y = (s16)(s32)((posBuf[1] + sideBuf[1]) * 256.0f);
                        vp[1].z = (s16)(s32)((posBuf[2] + sideBuf[2]) * 256.0f);
                        t->step = 0.0f;
                        t->count++;
                    } else if (t->step > 1.0f) {
                        prevL = t->vertsBuf[((t->count - 1) % 8) * 2];
                        prevR = t->vertsBuf[((t->count - 1) % 8) * 2 + 1];
                        pt[1].x = (posBuf[0] - sideBuf[0]) * 256.0f - (f32)prevL.x;
                        pt[1].y = (posBuf[1] - sideBuf[1]) * 256.0f - (f32)prevL.y;
                        pt[1].z = (posBuf[2] - sideBuf[2]) * 256.0f - (f32)prevL.z;
                        pt[2].x = (posBuf[0] + sideBuf[0]) * 256.0f - (f32)prevR.x;
                        pt[2].y = (posBuf[1] + sideBuf[1]) * 256.0f - (f32)prevR.y;
                        pt[2].z = (posBuf[2] + sideBuf[2]) * 256.0f - (f32)prevR.z;
                        fade = 1.0f;
                        while (t->step - fade > 0.0f) {
                            f32 frac = fade / t->step;
                            vp = &t->vertsBuf[(t->count & 7) * 2];
                            vp[0].x = (s16)(s32)((f32)prevL.x + pt[1].x * frac);
                            vp[0].y = (s16)(s32)((f32)prevL.y + pt[1].y * frac);
                            vp[0].z = (s16)(s32)((f32)prevL.z + pt[1].z * frac);
                            vp[1].x = (s16)(s32)((f32)prevR.x + pt[2].x * frac);
                            vp[1].y = (s16)(s32)((f32)prevR.y + pt[2].y * frac);
                            vp[1].z = (s16)(s32)((f32)prevR.z + pt[2].z * frac);
                            fade += 1.0f;
                            t->count++;
                        }
                        t->step -= fade - 1.0f;
                    }
                    if (t->step > 0.0f) {
                        vp = &t->vertsBuf[(t->count & 7) * 2];
                        vp[0].x = (s16)(s32)((posBuf[0] - sideBuf[0]) * 256.0f);
                        vp[0].y = (s16)(s32)((posBuf[1] - sideBuf[1]) * 256.0f);
                        vp[0].z = (s16)(s32)((posBuf[2] - sideBuf[2]) * 256.0f);
                        vp[1].x = (s16)(s32)((posBuf[0] + sideBuf[0]) * 256.0f);
                        vp[1].y = (s16)(s32)((posBuf[1] + sideBuf[1]) * 256.0f);
                        vp[1].z = (s16)(s32)((posBuf[2] + sideBuf[2]) * 256.0f);
                    }
                    t->dirty = 0;
                }
            }
        }
        if (t->count >= 2 || (t->count != 0 && t->step > 0.0f)) {
            u16 nPairs;

            if (t->step > 0.0f) {
                s32 cnt = t->count;
                i = cnt;
                if (i > t->maxSegs + 1) {
                    i = t->maxSegs + 1;
                }
                idx = cnt - i;
                vp = &t->vertsBuf[(cnt & 7) * 2];
                nPairs = cnt;
                if (nPairs > 8) {
                    nPairs = 8;
                }
            } else {
                s32 last = t->count - 1;
                i = last;
                if (i > t->maxSegs) {
                    i = t->maxSegs;
                }
                idx = last - i;
                vp = &t->vertsBuf[(last % 8) * 2];
                nPairs = t->count;
                if (nPairs > 7) {
                    nPairs = 7;
                }
            }
            idx %= 8;
            posBuf[0] = (f32)(t->vertsBuf[idx * 2].x - vp->x) * 0.001953125f;
            posBuf[1] = (f32)(t->vertsBuf[idx * 2].y - vp->y) * 0.001953125f;
            posBuf[2] = (f32)(t->vertsBuf[idx * 2].z - vp->z) * 0.001953125f;
            sideBuf[0] = (f32)vp->x * 0.00390625f + t->origin.x + posBuf[0];
            sideBuf[1] = (f32)vp->y * 0.00390625f + t->origin.y + posBuf[1];
            sideBuf[2] = (f32)vp->z * 0.00390625f + t->origin.z + posBuf[2];
            if (func_8001780c(*(void **)args, 0, (Vec3 *)sideBuf, sqrtf(posBuf[0] * posBuf[0] + posBuf[1] * posBuf[1] + posBuf[2] * posBuf[2]), 0)) {
                u16 du = 0x1000 / i;
                Color4 *ramp = t->colorRamp;
                TrailPoly *poly = t->polys;

                t->numPolys = i;
                t->numVerts = (nPairs + 1) * 2;
                nPairs = 0x1000;
                if (i > 0) {
                    do {
                        poly->idx[0] = idx * 2;
                        poly->idx[1] = idx * 2 + 1;
                        idx = (idx + 1) % 8;
                        poly->idx[3] = idx * 2;
                        poly->idx[2] = idx * 2 + 1;
                        poly->uv[3] = nPairs;
                        poly->uv[1] = nPairs;
                        nPairs -= du;
                        poly->uv[7] = nPairs;
                        poly->uv[5] = nPairs;
                        if (ramp != NULL) {
                            poly->rgba[0].r = poly->rgba[1].r = ramp->r;
                            poly->rgba[0].g = poly->rgba[1].g = ramp->g;
                            poly->rgba[0].b = poly->rgba[1].b = ramp->b;
                            ramp++;
                            poly->rgba[2].r = poly->rgba[3].r = ramp->r;
                            poly->rgba[2].g = poly->rgba[3].g = ramp->g;
                            poly->rgba[2].b = poly->rgba[3].b = ramp->b;
                        }
                        i--;
                        poly++;
                    } while (i > 0);
                }
                {
                    s32 playerId = func_800613c4(0);
                    if ((t->ownerHandle != 0xFFFF ? (s32)func_800375e8(t->ownerHandle) == playerId : (s32)t->ownerId == playerId)) {
                        if ((D_80128b0c & 0x100) || *(u16 *)((u8 *)D_801298ec + 4) == 3) {
                            return 1;
                        }
                    }
                    {
                        TrailNode *head = **(TrailNode ***)args;
                        t->next = head;
                        if (head != NULL) {
                            head->prev = (TrailNode *)&t->next;
                        }
                        **(TrailNode ***)args = (TrailNode *)&t->next;
                        t->prev = NULL;
                    }
                }
            }
        }
        return 1;
    }
    }
    return 1;
}
