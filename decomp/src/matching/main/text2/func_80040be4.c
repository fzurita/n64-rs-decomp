typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#include "f5_fpu_intrinsics.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u16 f0;
    u8 flags;
    s8 minH;
    s8 maxH;
    s8 h[25];
} Tile1E;

typedef struct {
    u8 pad0[0xA];
    u16 normIdx;
    u8 padC[8];
    u16 flags;
    u16 f16;
    s16 tx;
    s16 ty;
} ThingB8;

typedef struct {
    u16 *map;
    Tile1E *tiles;
    u8 pad8[8];
    f32 scale;
    u8 pad14[0x24];
    u16 width;
    u16 height;
} MapState;

extern s32 func_80040ad0(void);

extern u16 *D_8012861c;
extern Vec3f *D_80128624;
extern u16 D_80128628;

void func_80040be4(ThingB8 *arg0, MapState *arg1) {
    s32 cell = arg0->tx + arg0->ty * arg1->width;
    s8 *center = arg1->tiles[arg1->map[cell] & 0x1FFF].h;
    f32 ny = 256.0f / arg1->scale;

    if (arg0->normIdx == 0) {
        if (D_80128628 == 0 && !func_80040ad0()) {
            return;
        }
        arg0->normIdx = D_8012861c[--D_80128628];
    }

    {
        Vec3f *out = &D_80128624[arg0->normIdx];
        s8 *left;
        s8 *right;
        s8 *up;
        s8 *down;
        f32 ny2;
        f32 dx;
        f32 dz;
        f32 len;

        if (arg0->tx > 0) {
            left = arg1->tiles[arg1->map[cell - 1] & 0x1FFF].h;
        } else {
            left = arg1->tiles[arg1->map[cell] & 0x1FFF].h;
        }
        if (arg0->tx < arg1->width - 1) {
            right = arg1->tiles[arg1->map[cell + 1] & 0x1FFF].h;
        } else {
            right = arg1->tiles[arg1->map[cell] & 0x1FFF].h;
        }
        if (arg0->ty > 0) {
            up = arg1->tiles[arg1->map[cell - arg1->width] & 0x1FFF].h;
        } else {
            up = arg1->tiles[arg1->map[cell] & 0x1FFF].h;
        }
        if (arg0->ty < arg1->height - 1) {
            down = arg1->tiles[arg1->map[cell + arg1->width] & 0x1FFF].h;
        } else {
            down = arg1->tiles[arg1->map[cell] & 0x1FFF].h;
        }

        ny2 = ny * ny;

        dx = (f32)(left[3] - center[1]);
        dz = (f32)(up[15] - center[5]);
        len = sqrtf(dx * dx + ny2 + dz * dz);
        out[0].x = dx / len;
        out[0].y = ny / len;
        out[0].z = dz / len;

        dx = (f32)(center[3] - right[1]);
        dz = (f32)(up[19] - center[9]);
        len = sqrtf(dx * dx + ny2 + dz * dz);
        out[1].x = dx / len;
        out[1].y = ny / len;
        out[1].z = dz / len;

        dx = (f32)(left[23] - center[21]);
        dz = (f32)(center[15] - down[5]);
        len = sqrtf(dx * dx + ny2 + dz * dz);
        out[2].x = dx / len;
        out[2].y = ny / len;
        out[2].z = dz / len;

        dx = (f32)(center[23] - right[21]);
        dz = (f32)(center[19] - down[9]);
        len = sqrtf(dx * dx + ny2 + dz * dz);
        out[3].x = dx / len;
        out[3].y = ny / len;
        out[3].z = dz / len;

        arg0->flags = (arg0->flags & ~3) | 2;
    }
}
