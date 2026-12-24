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

typedef struct {
    u8 pad0[2];
    u8 flags;
    s8 minY;
    s8 maxY;
    s8 h[25];
} TileInfo;

typedef struct {
    u16 *grid;
    TileInfo *tiles;
    u8 pad8[0x30];
    u16 width;
    u16 height;
} WorldMap;

typedef struct {
    u8 pad0[0x18];
    u16 numTiles;
} WorldHeader;

extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern void func_80007ff0(void *, s32, s32);

extern WorldMap D_80127990;
extern WorldHeader *D_80127b94;

void func_8003bf74(void) {
    u8 *mask;
    u16 *gridPtr;
    s32 x;
    s32 z;
    s32 m;
    s32 i;
    TileInfo *tile;

    mask = func_800020c0(D_80127b94->numTiles, 0);
    func_80007ff0(mask, 0xFF, D_80127b94->numTiles);

    gridPtr = D_80127990.grid;
    for (z = 0; z < D_80127990.height; z++) {
        for (x = 0; x < D_80127990.width; x++, gridPtr++) {
            m = mask[*gridPtr & 0x1FFF];
            if (x > 0) {
                u16 g = D_80127990.grid[z * D_80127990.width + x - 1];
                if (!(g & 0xC000)) {
                    m &= ~0x10;
                }
                if (!(g & 0x8000)) {
                    m &= ~1;
                }
            }
            if (x < D_80127990.width - 1) {
                u16 g = D_80127990.grid[z * D_80127990.width + x + 1];
                if (!(g & 0xC000)) {
                    m &= ~0x20;
                }
                if (!(g & 0x8000)) {
                    m &= ~2;
                }
            }
            if (z > 0) {
                u16 g = D_80127990.grid[x + (z - 1) * D_80127990.width];
                if (!(g & 0xC000)) {
                    m &= ~0x40;
                }
                if (!(g & 0x8000)) {
                    m &= ~4;
                }
            }
            if (z < D_80127990.height - 1) {
                u16 g = D_80127990.grid[x + (z + 1) * D_80127990.width];
                if (!(g & 0xC000)) {
                    m &= ~0x80;
                }
                if (!(g & 0x8000)) {
                    m &= ~0x80;
                }
            }
            mask[*gridPtr & 0x1FFF] = m;
        }
    }

    tile = D_80127990.tiles;
    for (i = 0; i < D_80127b94->numTiles; i++, tile++) {
        u8 flags = tile->flags;
        m = mask[i];
        if (!(flags & 0x18)) {
            if (flags & 2) {
                if (m & 0x40) {
                    tile->h[1] = tile->h[0] + (tile->h[2] - tile->h[0]) / 2;
                    tile->h[3] = tile->h[2] + (tile->h[4] - tile->h[2]) / 2;
                }
                if (m & 0x10) {
                    tile->h[5] = tile->h[0] + (tile->h[10] - tile->h[0]) / 2;
                    tile->h[15] = tile->h[10] + (tile->h[20] - tile->h[10]) / 2;
                }
                if (m & 0x20) {
                    tile->h[9] = tile->h[4] + (tile->h[14] - tile->h[4]) / 2;
                    tile->h[19] = tile->h[14] + (tile->h[24] - tile->h[14]) / 2;
                }
                if (m & 0x80) {
                    tile->h[21] = tile->h[20] + (tile->h[22] - tile->h[20]) / 2;
                    tile->h[23] = tile->h[22] + (tile->h[24] - tile->h[22]) / 2;
                }
                tile->h[6] = tile->h[0] + (tile->h[12] - tile->h[0]) / 2;
                tile->h[7] = tile->h[2] + (tile->h[12] - tile->h[2]) / 2;
                tile->h[8] = tile->h[2] + (tile->h[14] - tile->h[2]) / 2;
                tile->h[11] = tile->h[10] + (tile->h[12] - tile->h[10]) / 2;
                tile->h[13] = tile->h[12] + (tile->h[14] - tile->h[12]) / 2;
                tile->h[16] = tile->h[10] + (tile->h[22] - tile->h[10]) / 2;
                tile->h[17] = tile->h[12] + (tile->h[22] - tile->h[12]) / 2;
                tile->h[18] = tile->h[12] + (tile->h[24] - tile->h[12]) / 2;
            } else if (flags & 1) {
                s32 base;
                s32 d;
                s32 e;
                s32 a;
                s32 b;
                if (m & 4) {
                    base = tile->h[0];
                    d = tile->h[4] - base;
                    tile->h[1] = base + d / 4;
                    tile->h[2] = base + d / 2;
                    tile->h[3] = base + (d * 3) / 4;
                }
                if (m & 2) {
                    base = tile->h[4];
                    d = tile->h[24] - base;
                    tile->h[9] = base + d / 4;
                    tile->h[14] = base + d / 2;
                    tile->h[19] = base + (d * 3) / 4;
                }
                if (m & 1) {
                    base = tile->h[0];
                    d = tile->h[20] - base;
                    tile->h[5] = base + d / 4;
                    tile->h[10] = base + d / 2;
                    tile->h[15] = base + (d * 3) / 4;
                }
                if (m & 8) {
                    base = tile->h[20];
                    d = tile->h[24] - base;
                    tile->h[21] = base + d / 4;
                    tile->h[22] = base + d / 2;
                    tile->h[23] = base + (d * 3) / 4;
                }
                base = tile->h[0];
                d = tile->h[24] - base;
                tile->h[6] = base + d / 4;
                tile->h[12] = base + d / 2;
                tile->h[18] = base + (d * 3) / 4;
                e = (tile->h[24] - tile->h[4]) / 4 + tile->h[4];
                base = tile->h[6];
                d = e - base;
                tile->h[7] = base + d / 3;
                tile->h[13] = tile->h[12] + (((tile->h[24] - tile->h[4]) / 2 + tile->h[4]) - tile->h[12]) / 2;
                tile->h[8] = base + (d * 2) / 3;
                d = tile->h[18] - (base = ((tile->h[20] - tile->h[0]) * 3) / 4 + tile->h[0]);
                tile->h[16] = base + d / 3;
                tile->h[17] = base + (d * 2) / 3;
                base = (tile->h[20] - tile->h[0]) / 2 + tile->h[0];
                tile->h[11] = base + (tile->h[12] - base) / 2;
            }
        }
    }

    func_8000227c(mask);
}
