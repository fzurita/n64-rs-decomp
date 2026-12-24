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
    u8 pad0[0xA];
    u16 items[5];
    u16 flags;
    u16 pad16;
    s16 tx;
    s16 tz;
    u8 pad1C[0x28];
    u8 *unk44;
    u8 pad48[0xB8 - 0x48];
} PatchB8;

extern s32 D_80091f90;
extern MapState D_80127990;
extern u8 *D_80127d18[];
extern u8 D_80127d21;
extern s32 D_80127d38;
extern PatchB8 D_80127d40[4];
extern TileInfo D_801280a0[2][4];
extern s32 D_80128190[1];

void func_8003d3c0(PatchB8 *arg0) {
    s32 i;
    u8 *dst;
    s8 *src;
    s8 *ov;

    if (arg0->flags & 0x40) {
        s32 idx = (arg0->tz & 1) * 2 + (arg0->tx & 1);
        arg0->unk44 = (u8 *)D_801280a0[D_80127d21][idx].vals;
        arg0->items[0] = D_80127d40[idx].items[0];
        arg0->items[1] = D_80127d40[idx].items[1];
        arg0->items[2] = D_80127d40[idx].items[2];
        arg0->items[3] = D_80127d40[idx].items[3];
        arg0->items[4] = D_80127d40[idx].items[4];
        return;
    }
    dst = D_80127d18[D_80127d21] + D_80127d38 * 25;
    src = D_80127990.tiles[D_80127990.map[arg0->tx + arg0->tz * D_80127990.stride] & 0x1FFF].vals;
    ov = D_801280a0[D_80127d21][(arg0->tz & 1) * 2 + (arg0->tx & 1)].vals;
    for (i = 0; i < 25; i++) {
        dst[i] = (src[i] >= D_80128190[0]) ? ov[i] : src[i];
    }
    arg0->unk44 = dst;
    D_80127d38++;
    if (D_80091f90 < D_80127d38) {
        D_80091f90 = D_80127d38;
    }
}
