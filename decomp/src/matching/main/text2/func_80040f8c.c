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
    u8 pad0[5];
    s8 h[25];
} TileInfo;

typedef struct {
    u16 *grid;
    TileInfo *tiles;
    u8 pad8[8];
    f32 scaleY;
    u8 pad14[0x24];
    u16 width;
    u16 height;
} WorldMap;

typedef struct {
    u8 pad0[0xC];
    u16 normSlot;
    u8 padE[6];
    u16 flags;
    u16 pad16;
    s16 tx;
    s16 tz;
} CacheTile;

extern s32 func_80040ad0(void);
extern u16 *D_8012861c;
extern Vec3f *D_80128624;
extern u16 D_80128628;

void func_80040f8c(CacheTile *arg0, WorldMap *arg1) {
    s32 cellIdx = arg0->tx + arg0->tz * arg1->width;
    s8 *center = arg1->tiles[arg1->grid[cellIdx] & 0x1FFF].h;
    f32 dy = 256.0f / arg1->scaleY;
    Vec3f *out;
    s8 *left;
    s8 *right;
    s8 *up;
    s8 *down;
    f32 dy2;
    f32 nx;
    f32 nz;
    f32 len;

    if (arg0->normSlot == 0) {
        if (D_80128628 == 0 && func_80040ad0() == 0) {
            return;
        }
        arg0->normSlot = D_8012861c[--D_80128628];
    }

    out = &D_80128624[arg0->normSlot];
    if (arg0->tx > 0) {
        left = arg1->tiles[arg1->grid[cellIdx - 1] & 0x1FFF].h;
    } else {
        left = arg1->tiles[arg1->grid[cellIdx] & 0x1FFF].h;
    }
    if (arg0->tx < arg1->width - 1) {
        right = arg1->tiles[arg1->grid[cellIdx + 1] & 0x1FFF].h;
    } else {
        right = arg1->tiles[arg1->grid[cellIdx] & 0x1FFF].h;
    }
    if (arg0->tz > 0) {
        up = arg1->tiles[arg1->grid[cellIdx - arg1->width] & 0x1FFF].h;
    } else {
        up = arg1->tiles[arg1->grid[cellIdx] & 0x1FFF].h;
    }
    if (arg0->tz < arg1->height - 1) {
        down = arg1->tiles[arg1->grid[cellIdx + arg1->width] & 0x1FFF].h;
    } else {
        down = arg1->tiles[arg1->grid[cellIdx] & 0x1FFF].h;
    }

    dy2 = dy * dy;

    nx = (f32)(center[1] - center[3]);
    nz = (f32)(up[17] - center[7]);
    len = sqrtf(nx * nx + dy2 + nz * nz);
    out[0].x = nx / len;
    out[0].y = dy / len;
    out[0].z = nz / len;

    nx = (f32)(left[13] - center[11]);
    nz = (f32)(center[5] - center[15]);
    len = sqrtf(nx * nx + dy2 + nz * nz);
    out[1].x = nx / len;
    out[1].y = dy / len;
    out[1].z = nz / len;

    nx = (f32)(center[11] - center[13]);
    nz = (f32)(center[7] - center[17]);
    len = sqrtf(nx * nx + dy2 + nz * nz);
    out[2].x = nx / len;
    out[2].y = dy / len;
    out[2].z = nz / len;

    nx = (f32)(center[13] - right[11]);
    nz = (f32)(center[9] - center[19]);
    len = sqrtf(nx * nx + dy2 + nz * nz);
    out[3].x = nx / len;
    out[3].y = dy / len;
    out[3].z = nz / len;

    nx = (f32)(center[21] - center[23]);
    nz = (f32)(center[17] - down[7]);
    len = sqrtf(nx * nx + dy2 + nz * nz);
    out[4].x = nx / len;
    out[4].y = dy / len;
    out[4].z = nz / len;

    arg0->flags = (arg0->flags & 0xFFFC) | 1;
}
