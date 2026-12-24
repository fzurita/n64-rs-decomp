/* @rodata_f32 0x3f000000=D_80033550,D_80033558,D_8003355c,D_80033564 0x40000000=D_80033554,D_80033560 0x3f800000=D_80033568,D_80033570,D_80033574,D_80033578 0x3b800000=D_8003356c */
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
} Vec3f;

typedef struct {
    Vec3f pos;
    Vec3f normal;
} WorldHit;

typedef struct {
    u8 pad[5];
    s8 h[25];
} TileRec;

typedef struct {
    u16 *tileMap;
    TileRec *tileRecords;
    u32 f08;
    u32 f0C;
    f32 heightScale;
    u32 f14;
    f32 heightBase;
    u32 f1C;
    f32 minX;
    f32 maxX;
    u32 f28;
    f32 minZ;
    f32 maxZ;
    u32 f34;
    u16 mapWidth;
    u16 mapHeight;
} WorldMap;

extern WorldMap D_80127990;

f32 func_8005c7e0(f32 x, f32 z, s32 cache, WorldHit *out) {
    f32 fx, fz;
    s32 ix, iz;
    s32 qx, qz;
    TileRec *rec;
    f32 scale;
    f32 h;
    WorldMap *wm;
    s32 base, dx, dz;

    fx = x - D_80127990.minX;
    if (fx < 0.0f) {
        fx = fx - (f32)(s32)(fx * 0.5f) * 2.0f + 2.0f;
    } else if (fx >= D_80127990.maxX) {
        fx = fx - (f32)(s32)(fx * 0.5f) * 2.0f;
    }
    fx *= 2.0f;
    ix = (s32)fx;
    fx -= (f32)ix;
    qx = ix % 4;
    ix /= 4;

    fz = z - D_80127990.minZ;
    if (fz < 0.0f) {
        fz = fz - (f32)(s32)(fz * 0.5f) * 2.0f + 2.0f;
    } else if (fz >= D_80127990.maxZ) {
        fz = fz - (f32)(s32)(fz * 0.5f) * 2.0f;
    }
    fz *= 2.0f;
    iz = (s32)fz;
    fz -= (f32)iz;
    qz = iz % 4;
    iz /= 4;

    if (ix < 0) goto oob;
    wm = &D_80127990;
    if (ix >= (s32)wm->mapWidth || iz < 0 || iz >= (s32)wm->mapHeight) {
        if ((((u32)out) << 1) & 1U) {
            s32 a, b;
            do { do { do { do { do { do { out->pos.x = wm->heightScale; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
            rec = (TileRec *)out;
            do { do { do { do { do { do { out->pos.z = (f32)rec->h[0]; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
            base = *(s32 *)&out->pos.x;
            do { do { do { *(s32 *)&out->pos.y = base; } while (0); } while (0); } while (0);
            a = *(s32 *)&out->pos.x;
            b = *(s32 *)&out->pos.z;
            dx = *(s32 *)&out->normal.x;
            dz = *(s32 *)&out->normal.z;
            *(s32 *)&out->pos.y = a + dx + dz;
            *(s32 *)&out->pos.z = b + dx - dz;
        }
    oob:
        if (out != NULL) {
            out->pos.x = x;
            out->pos.y = 0.0f;
            out->pos.z = z;
            out->normal.x = 0.0f;
            out->normal.y = 1.0f;
            out->normal.z = 0.0f;
        }
        return 0.0f;
    }

    scale = wm->heightScale * 0.00390625f;
    rec = &wm->tileRecords[D_80127990.tileMap[ix + iz * wm->mapWidth] & 0x1FFF];
    if (fx - fz >= 0.0f) {
        s32 r0 = qz * 5;
        s32 r0p1 = r0 + 1;
        s32 r1p1;
        base = rec->h[qx + r0p1];
        dx = rec->h[qx + r0] - base;
        r1p1 = (qz + 1) * 5 + 1;
        dz = rec->h[qx + r1p1] - base;
        h = (1.0f - fx) * (f32)dx;
        h += fz * (f32)dz;
        h += (f32)base;
        if (out != NULL) {
            out->normal.x = (f32)dx * scale;
            out->normal.y = 1.0f;
            out->normal.z = (f32)(-dz) * scale;
        }
    } else {
        s32 r1 = (qz + 1) * 5;
        s32 r1p1 = r1 + 1;
        base = rec->h[qx + r1];
        dx = rec->h[qx + r1p1] - base;
        dz = rec->h[qx + qz * 5] - base;
        h = fx * (f32)dx;
        h += (1.0f - fz) * (f32)dz;
        h += (f32)base;
        if (out != NULL) {
            out->normal.x = (f32)(-dx) * scale;
            out->normal.y = 1.0f;
            out->normal.z = (f32)dz * scale;
        }
    }
    h *= scale;
    h += D_80127990.heightBase;
    if (out != NULL) {
        out->pos.x = x;
        out->pos.y = h;
        out->pos.z = z;
        scale = sqrtf(out->normal.x * out->normal.x + 1.0f + out->normal.z * out->normal.z);
        out->normal.x /= scale;
        out->normal.y /= scale;
        out->normal.z /= scale;
    }
    return h;
}
