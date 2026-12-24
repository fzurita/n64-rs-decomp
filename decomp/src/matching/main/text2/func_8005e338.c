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
    u8 pad_0[2];
    u8 flags;
    u8 pad_3[2];
    s8 heights[5][5];
} Tile;

typedef struct {
    u16 *grid;
    Tile *tiles;
    u8 pad_8[0x18];
    f32 f_0x20;
    f32 f_0x24;
    u8 pad_28[4];
    f32 f_0x2c;
    f32 f_0x30;
    u8 pad_34[4];
    u16 width;
} World;

extern World D_80127990;
extern s32 D_80128190;

s32 func_8005e338(f32 x, f32 z) {
    s32 ix, iz, subx, subz;
    Tile *tile;
    x -= D_80127990.f_0x20;
    if (x < 0.0f) {
        x = (x - (f32)(s32)(x * 0.5f) * 2.0f) + 2.0f;
    } else if (x >= D_80127990.f_0x24) {
        x -= (f32)(s32)(x * 0.5f) * 2.0f;
    }
    x *= 2.0f;
    ix = (s32)x;
    subx = ix % 4;
    ix /= 4;

    z -= D_80127990.f_0x2c;
    if (z < 0.0f) {
        z = (z - (f32)(s32)(z * 0.5f) * 2.0f) + 2.0f;
    } else if (z >= D_80127990.f_0x30) {
        z -= (f32)(s32)(z * 0.5f) * 2.0f;
    }
    z *= 2.0f;
    iz = (s32)z;
    subz = iz % 4;
    iz /= 4;

    tile = &D_80127990.tiles[D_80127990.grid[ix + iz * D_80127990.width] & 0x1FFF];
    if ((tile->flags & 8) || ((tile->flags & 0x10) && tile->heights[subz][subx] >= D_80128190)) {
        return 1;
    }
    return 0;
}
