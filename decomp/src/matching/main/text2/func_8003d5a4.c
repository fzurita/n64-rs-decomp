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
    u8 r, g, b, a;
} ColorRGBA;

typedef struct {
    u8 pad0[5];
    s8 vals[25];
} TileInfo;

typedef struct {
    u16 *map;
    TileInfo *tiles;
    u8 pad8[0x30];
    u16 stride;
} MapState;

typedef struct {
    u8 pad0[0x14];
    u16 flags;
    u16 pad16;
    u16 tx;
    u16 tz;
    u8 pad1C[0x38];
    ColorRGBA data[25];
} PatchB8;

extern MapState D_80127990;
extern PatchB8 D_80127d40[4];
extern s32 D_80128190[1];

ColorRGBA *func_8003d5a4(PatchB8 *arg0) {
    u16 tz = arg0->tz;
    u16 tx = arg0->tx;
    ColorRGBA *src = D_80127d40[(tz & 1) * 2 + (tx & 1)].data;
    s8 *mask;
    s32 i;

    if (arg0->flags & 0x40) {
        return src;
    }
    mask = D_80127990.tiles[D_80127990.map[(s16)tx + (s16)tz * D_80127990.stride] & 0x1FFF].vals;
    for (i = 0; i < 25; i++) {
        if (mask[i] >= D_80128190[0]) {
            arg0->data[i] = src[i];
        }
    }
    arg0->data[0].a = 1;
    return arg0->data;
}
