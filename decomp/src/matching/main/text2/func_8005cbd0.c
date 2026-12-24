/* @rodata_f32 0x43800000=D_8003357c 0x3f000000=D_80033580,D_80033588,D_8003358c,D_80033594 0x40000000=D_80033584,D_80033590 0x3f800000=D_80033598,D_800335a0,D_800335a4 0x3b800000=D_8003359c */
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
    u8 pad[5];
    s8 h[5][5];
} TerrainTile;

typedef struct {
    u16 *grid;          /* 0x00 */
    TerrainTile *tiles; /* 0x04 */
    u8 pad08[0x08];
    f32 heightScale;    /* 0x10 */
    u8 pad14[0x04];
    f32 baseHeight;     /* 0x18 */
    u8 pad1C[0x04];
    f32 minX;           /* 0x20 */
    f32 sizeX;          /* 0x24 */
    u8 pad28[0x04];
    f32 minZ;           /* 0x2C */
    f32 sizeZ;          /* 0x30 */
    u8 pad34[0x04];
    u16 width;          /* 0x38 */
    u16 height;         /* 0x3A */
} WorldMap;

typedef struct {
    Vec3 pos;
    Vec3 normal;
} WorldHit;

extern WorldMap D_80127990;

f32 func_8005cbd0(const f32 x, const f32 z, s32 cache, WorldHit *out) {
        s8 h[4][4];
    Vec3 n[3];
    f32 rx, rz, scaleY, invScale, invScaleSq;
    s32 tx, tz, subX, subZ;
    TerrainTile *tile;
    TerrainTile *adj;
    s32 h12, h21;
    f32 ht;
    f32 dx, dz, len, w;

    rx = x - D_80127990.minX;
    invScale = 256.0f / D_80127990.heightScale;
    if (rx < 0.0f) {
        rx = (rx - 2.0f * (f32)(s32)(rx * 0.5f)) + 2.0f;
    } else if (rx >= D_80127990.sizeX) {
        rx -= 2.0f * (f32)(s32)(rx * 0.5f);
    }
    rx *= 2.0f;
    tx = (s32)rx;
    rx -= (f32)tx;
    subX = tx % 4;
    tx /= 4;

    rz = z - D_80127990.minZ;
    if (rz < 0.0f) {
        rz = (rz - 2.0f * (f32)(s32)(rz * 0.5f)) + 2.0f;
    } else if (rz >= D_80127990.sizeZ) {
        rz -= 2.0f * (f32)(s32)(rz * 0.5f);
    }
    rz *= 2.0f;
    tz = (s32)rz;
    rz -= (f32)tz;
    subZ = tz % 4;
    tz /= 4;

    if (tx < 0 || tx >= D_80127990.width || tz < 0 || tz >= D_80127990.height) {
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

    tile = &D_80127990.tiles[D_80127990.grid[tx + tz * D_80127990.width] & 0x1FFF];
    h[1][1] = tile->h[subZ][subX];
    h[1][2] = tile->h[subZ][subX + 1];
    h[2][1] = tile->h[subZ + 1][subX];
    h[2][2] = tile->h[subZ + 1][subX + 1];
    scaleY = D_80127990.heightScale * 0.00390625f;

    if (subX == 0) {
        adj = (tx > 0) ? &D_80127990.tiles[D_80127990.grid[tz * D_80127990.width + tx - 1] & 0x1FFF] : tile;
        h[1][0] = adj->h[subZ][2];
        h[2][0] = adj->h[subZ + 1][2];
    } else {
        h[1][0] = tile->h[subZ][subX - 1];
        h[2][0] = tile->h[subZ + 1][subX - 1];
    }
    if (subX == 3) {
        adj = (tx < D_80127990.width - 1) ? &D_80127990.tiles[D_80127990.grid[tz * D_80127990.width + tx + 1] & 0x1FFF] : tile;
        h[1][3] = adj->h[subZ][1];
        h[2][3] = adj->h[subZ + 1][1];
    } else {
        h[1][3] = tile->h[subZ][subX + 2];
        h[2][3] = tile->h[subZ + 1][subX + 2];
    }
    if (subZ == 0) {
        adj = (tz > 0) ? &D_80127990.tiles[D_80127990.grid[tx + (tz - 1) * D_80127990.width] & 0x1FFF] : tile;
        h[0][1] = adj->h[2][subX];
        h[0][2] = adj->h[2][subX + 1];
    } else {
        h[0][1] = tile->h[subZ - 1][subX];
        h[0][2] = tile->h[subZ - 1][subX + 1];
    }
    if (subZ == 3) {
        adj = (tz < D_80127990.height - 1) ? &D_80127990.tiles[D_80127990.grid[tx + (tz + 1) * D_80127990.width] & 0x1FFF] : tile;
        h[3][1] = adj->h[1][subX];
        h[3][2] = adj->h[1][subX + 1];
    } else {
        h[3][1] = tile->h[subZ + 2][subX];
        h[3][2] = tile->h[subZ + 2][subX + 1];
    }

    do { dx = (f32)(h[1][0] - (h12 = h[1][2])); h21 = h[2][1]; invScaleSq = invScale * invScale; } while (0);
    dz = (f32)(h[0][1] - h21);
    len = sqrtf(dx * dx + invScaleSq + dz * dz);
    n[1].x = dx / len;
    n[1].y = invScale / len;
    n[1].z = dz / len;

    dx = (f32)(h21 - h[2][3]);
    dz = (f32)(h12 - h[3][2]);
    len = sqrtf(dx * dx + invScaleSq + dz * dz);
    n[2].x = dx / len;
    n[2].y = invScale / len;
    n[2].z = dz / len;

    if (rx - rz >= 0.0f) {
        w = 1.0f - rx;
        tx = h[1][1] - h12;
        ht = w * (f32)tx;
        tz = h[2][2] - h12;
        ht += rz * (f32)tz;
        ht += (f32)h12;
        if (out != NULL) {
            dx = (f32)(h[1][1] - h[1][3]);
            dz = (f32)(h[0][2] - h[2][2]);
            len = sqrtf(dx * dx + invScaleSq + dz * dz);
            n[0].x = dx / len;
            n[0].y = invScale / len;
            n[0].z = dz / len;
            out->normal.x = n[0].x + (n[1].x - n[0].x) * w + (n[2].x - n[0].x) * rz;
            out->normal.y = n[0].y + (n[1].y - n[0].y) * w + (n[2].y - n[0].y) * rz;
            out->normal.z = n[0].z + (n[1].z - n[0].z) * w + (n[2].z - n[0].z) * rz;
            len = 1.0f / sqrtf(out->normal.x * out->normal.x + out->normal.y * out->normal.y + out->normal.z * out->normal.z);
            out->normal.x *= len;
            out->normal.y *= len;
            out->normal.z *= len;
        }
    } else {
        tx = h[2][2] - h21;
        ht = rx * (f32)tx;
        w = 1.0f - rz;
        tz = h[1][1] - h21;
        ht += w * (f32)tz;
        ht += (f32)h21;
        if (out != NULL) {
            dx = (f32)(h[2][0] - h[2][2]);
            dz = (f32)(h[1][1] - h[3][1]);
            len = sqrtf(dx * dx + invScaleSq + dz * dz);
            n[0].x = dx / len;
            n[0].y = invScale / len;
            n[0].z = dz / len;
            out->normal.x = n[0].x + (n[2].x - n[0].x) * rx + (n[1].x - n[0].x) * w;
            out->normal.y = n[0].y + (n[2].y - n[0].y) * rx + (n[1].y - n[0].y) * w;
            out->normal.z = n[0].z + (n[2].z - n[0].z) * rx + (n[1].z - n[0].z) * w;
            len = 1.0f / sqrtf(out->normal.x * out->normal.x + out->normal.y * out->normal.y + out->normal.z * out->normal.z);
            out->normal.x *= len;
            out->normal.y *= len;
            out->normal.z *= len;
        }
    }

    ht *= scaleY;
    ht += D_80127990.baseHeight;
    if (out != NULL) {
        out->pos.x = x;
        out->pos.y = ht;
        out->pos.z = z;
    }
    return ht;
}
