/* @rodata_f32 0x3f000000=D_8003163c */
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
    u8 pad0[2];
    u8 flags;
    u8 pad3[0x1E - 3];
} TileInfo;

typedef struct {
    u16 *map;
    TileInfo *tiles;
    u8 pad8[0x18];
    f32 originX;
    f32 unk24;
    f32 unk28;
    f32 originZ;
    u8 pad30[8];
    u16 width;
    u16 height;
} MapState;

extern MapState D_80127990;

void func_8003aebc(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    s32 x0 = (s32)((arg0 - D_80127990.originX) * 0.5f);
    s32 x1;
    s32 z0;
    s32 z1;
    s32 x;

    if (x0 < 0) {
        x0 = 0;
    }
    x1 = (s32)((arg1 - D_80127990.originX) * 0.5f);
    if (x1 >= D_80127990.width) {
        x1 = D_80127990.width - 1;
    }
    z0 = (s32)((arg2 - D_80127990.originZ) * 0.5f);
    if (z0 < 0) {
        z0 = 0;
    }
    z1 = (s32)((arg3 - D_80127990.originZ) * 0.5f);
    if (z1 >= D_80127990.height) {
        z1 = D_80127990.height - 1;
    }
    for (; z0 <= z1; z0++) {
        for (x = x0; x <= x1; x++) {
            D_80127990.map[x + z0 * D_80127990.width] |= 0x8000;
            D_80127990.tiles[D_80127990.map[x + z0 * D_80127990.width] & 0x1FFF].flags |= 1;
        }
    }
}
