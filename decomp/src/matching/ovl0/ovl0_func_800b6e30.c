#include "f5_fpu_intrinsics.h"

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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad0[6];
    u16 objId;
    u8 pad8[8];
    Vec3f pos;
} LevelActor;

typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    u8 pad1C[0x10];
    LevelActor *link;
    s32 flagOn;
    s32 cntOn;
    s32 cntOnVal;
    s32 flagOff;
    s32 cntOff;
    s32 cntOffVal;
} MarkerActor;

typedef struct {
    u8 pad0[0xDBC];
    f32 markerAngle;
    f32 markerSpread;
    f32 markerAlpha;
    s16 marker;
    u16 padDCA;
    f32 markerFade;
} Radar;

extern Vec3f *func_8003752c(u16);
extern f32 func_80016e8c(f32, f32);

extern s16 ovl0_D_800fdc70;
extern MarkerActor *ovl0_D_800fdbf0[];
extern u8 D_80129470[];
extern s32 D_80128c30[];

void ovl0_func_800b6e30(Radar *r, Vec3f *pos, Vec3f *fwd, f32 alpha) {
    s32 best = -1;
    f32 bestD;
    f32 d;
    s32 i;
    Vec3f diff;

    for (i = 0; i < ovl0_D_800fdc70; i++) {
        MarkerActor *a = ovl0_D_800fdbf0[i];
        s32 active = 1;

        if (a->flagOn > 0) {
            if (!D_80129470[a->flagOn - 1]) {
                active = 0;
            }
        }
        if (a->cntOn > 0) {
            if (D_80128c30[a->cntOn - 1] < a->cntOnVal) {
                active = 0;
            }
        }
        if (a->flagOff > 0) {
            if (D_80129470[a->flagOff - 1]) {
                active = 0;
            }
        }
        if (a->cntOff > 0) {
            if (D_80128c30[a->cntOff - 1] >= a->cntOffVal) {
                active = 0;
            }
        }

        if (active) {
            LevelActor *link = a->link;
            if (link != NULL) {
                if (link->objId != 0xFFFF) {
                    Vec3f *f = func_8003752c(link->objId);
                    if (f != NULL) {
                        a->pos = *f;
                    } else {
                        a->pos = link->pos;
                    }
                } else {
                    a->pos = link->pos;
                }
            }
            diff.x = a->pos.x - pos->x;
            diff.z = a->pos.z - pos->z;
            d = diff.x * diff.x + diff.z * diff.z;
            if (best < 0 || d < bestD) {
                best = i;
                bestD = d;
            }
        } else if (i == r->marker) {
            r->marker = -1;
        }
    }

    if (r->marker >= 0 && best != r->marker) {
        diff.x = ovl0_D_800fdbf0[r->marker]->pos.x - pos->x;
        diff.z = ovl0_D_800fdbf0[r->marker]->pos.z - pos->z;
        d = diff.x * diff.x + diff.z * diff.z;
        d *= 1.5625f;
        if (best >= 0 && bestD < d) {
            r->marker = best;
            r->markerFade = 0.0f;
        }
    } else if (r->marker < 0 || best < 0) {
        r->marker = best;
        r->markerFade = 0.0f;
    } else {
        goto have_marker;
    }
    if (r->marker < 0) {
        r->markerAlpha = 0.0f;
        return;
    }
have_marker:

    diff.x = ovl0_D_800fdbf0[r->marker]->pos.x - pos->x;
    diff.z = ovl0_D_800fdbf0[r->marker]->pos.z - pos->z;
    d = sqrtf(diff.x * diff.x + diff.z * diff.z);
    if (d > 8.0f) {
        if (d > 20.0f) {
            d = 20.0f;
        }
        d = 1.0f - (d - 8.0f) / 12.0f;
        r->markerAngle = func_80016e8c(diff.x, diff.z) * 57.29578f;
        r->markerSpread = 145.0f * d + 15.0f;
        r->markerAlpha = (1.0f - d) * alpha;
    } else {
        r->markerAlpha = 0.0f;
    }
}
