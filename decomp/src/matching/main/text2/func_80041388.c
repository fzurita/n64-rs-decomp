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
    u8 pad0[0xA];
    u16 normSlot[5];
    u16 flags;
    u16 pad16;
    s16 tx;
    s16 tz;
} CacheTile;

extern s32 func_80040ad0(void);
extern u16 *D_8012861c;
extern Vec3f *D_80128624;
extern u16 D_80128628;

void func_80041388(CacheTile *arg0, WorldMap *arg1) {
    s32 cellIdx = arg0->tx + arg0->tz * arg1->width;
    s8 *center = arg1->tiles[arg1->grid[cellIdx] & 0x1FFF].h;
    f32 dy = 256.0f / arg1->scaleY;
    s8 *left;
    s8 *right;
    s8 *up;
    s8 *down;
    Vec3f *out;
    s32 i;
    f32 nx;
    f32 nz;
    f32 len;

    if (arg0->normSlot[2] == 0) {
        if (D_80128628 < 3 && func_80040ad0() == 0) {
            return;
        }
        arg0->normSlot[2] = D_8012861c[--D_80128628];
        arg0->normSlot[3] = D_8012861c[--D_80128628];
        arg0->normSlot[4] = D_8012861c[--D_80128628];
    }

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

    out = &D_80128624[arg0->normSlot[2]];
    nx = (f32)(left[8] - center[6]);
    nz = (f32)(center[0] - center[10]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[0].x = nx / len;
    out[0].y = dy / len;
    out[0].z = nz / len;

    for (i = 1; i < 4; i++) {
        nx = (f32)(center[i + 4] - center[i + 6]);
        nz = (f32)(center[i] - center[i + 10]);
        len = sqrtf(nx * nx + dy * dy + nz * nz);
        out[i].x = nx / len;
        out[i].y = dy / len;
        out[i].z = nz / len;
    }

    nx = (f32)(center[8] - right[6]);
    nz = (f32)(center[4] - center[14]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[4].x = nx / len;
    out[4].y = dy / len;
    out[4].z = nz / len;

    out = &D_80128624[arg0->normSlot[3]];
    nx = (f32)(left[18] - center[16]);
    nz = (f32)(center[10] - center[20]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[0].x = nx / len;
    out[0].y = dy / len;
    out[0].z = nz / len;

    for (i = 1; i < 4; i++) {
        nx = (f32)(center[i + 14] - center[i + 16]);
        nz = (f32)(center[i + 10] - center[i + 20]);
        len = sqrtf(nx * nx + dy * dy + nz * nz);
        out[i].x = nx / len;
        out[i].y = dy / len;
        out[i].z = nz / len;
    }

    nx = (f32)(center[18] - right[16]);
    nz = (f32)(center[14] - center[24]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[4].x = nx / len;
    out[4].y = dy / len;
    out[4].z = nz / len;

    out = &D_80128624[arg0->normSlot[4]];
    nx = (f32)(center[0] - center[2]);
    nz = (f32)(up[16] - center[6]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[0].x = nx / len;
    out[0].y = dy / len;
    out[0].z = nz / len;

    nx = (f32)(center[2] - center[4]);
    nz = (f32)(up[18] - center[8]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[1].x = nx / len;
    out[1].y = dy / len;
    out[1].z = nz / len;

    nx = (f32)(center[10] - center[12]);
    nz = (f32)(center[6] - center[16]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[2].x = nx / len;
    out[2].y = dy / len;
    out[2].z = nz / len;

    nx = (f32)(center[12] - center[14]);
    nz = (f32)(center[8] - center[18]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[3].x = nx / len;
    out[3].y = dy / len;
    out[3].z = nz / len;

    nx = (f32)(center[20] - center[22]);
    nz = (f32)(center[16] - down[6]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[4].x = nx / len;
    out[4].y = dy / len;
    out[4].z = nz / len;

    out = &D_80128624[arg0->normSlot[0]];
    nx = (f32)(center[22] - center[24]);
    nz = (f32)(center[18] - down[8]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[4].x = nx / len;
    out[4].y = dy / len;
    out[4].z = nz / len;

    arg0->flags &= 0xFFFC;
}
