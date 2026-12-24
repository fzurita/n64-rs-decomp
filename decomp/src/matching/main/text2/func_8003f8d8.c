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
    u8 pad0[3];
    s8 minY;
    s8 maxY;
    u8 pad5[0x19];
} TileInfo;

typedef struct {
    u16 *grid;
    TileInfo *tiles;
    u16 *cells;
    u8 padC[4];
    f32 scaleY;
    u8 pad14[0x24];
    u16 width;
    u16 height;
} WorldMap;

typedef struct {
    u16 prev;
    u16 next;
    u16 pad4;
    u16 pad6;
    void *ptr;
} LinkNode;

typedef struct {
    u16 pad0;
    u16 lruNext;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 slots[5];
    u16 flags;
    u16 f16;
    s16 tx;
    s16 tz;
    u16 pad1C;
    u16 linkIdx;
    u8 pad20[0x30];
    f32 midY;
    u8 pad54[0x64];
} CacheTile;

extern void *func_8003fd18(s32, s32);

extern WorldMap D_80127990;
extern u16 D_80127b90;
extern LinkNode *D_80127b9c;
extern u16 *D_8012861c;
extern u16 D_80128628;
extern CacheTile *D_8012862c;

void *func_8003f8d8(s32 arg0, s32 arg1, s32 arg2) {
    s32 cellIdx;
    u16 head;

    if (arg0 < 0 || arg0 >= D_80127990.width || arg1 < 0 || arg1 >= D_80127990.height) {
        return func_8003fd18(arg0, arg1);
    }

    cellIdx = arg0 + arg1 * D_80127990.width;
    head = D_80127990.cells[cellIdx];
    {
        u32 h = head;
        if (h != 0xFFFF) {
            if ((head & 0x8000) && arg2 != 0) {
                return D_80127b9c[h & 0x7FFF].ptr;
            }
        }
    }

    if ((D_80127990.grid[cellIdx] & 0x1FFF) == 0xFFFF) {
        return NULL;
    }

    {
        CacheTile *tile = &D_8012862c[D_8012862c[3].lruNext];
        while (tile->f6 != 0xFFFF && tile->f8 == 0xFFFF) {
            tile = &D_8012862c[tile->lruNext];
        }

        if (tile->f16 == 4 || D_80127b90 == 0xFFFF) {
            return NULL;
        }

        if (tile->linkIdx != 0xFFFF) {
            if (tile->flags & 0x20) {
                if (tile->f4 != 0xFFFF) {
                    u16 f4 = tile->f4;
                    D_8012862c[f4].f6 = tile->f6;
                }
                if (tile->f6 != 0xFFFF) {
                    u16 f6 = tile->f6;
                    D_8012862c[f6].f4 = tile->f4;
                }
                for (head = 0; head < 5; head++) {
                    tile->slots[head] = 0;
                }
            } else {
                head = tile->linkIdx;

                if (D_80127b9c[head].prev != 0xFFFF) {
                    D_80127b9c[D_80127b9c[head].prev].next = D_80127b9c[head].next;
                } else {
                    D_80127990.cells[tile->tx + tile->tz * D_80127990.width] = D_80127b9c[head].next;
                }
                if (D_80127b9c[head].next != 0xFFFF) {
                    D_80127b9c[D_80127b9c[head].next].prev = D_80127b9c[head].prev;
                }
                D_80127b9c[D_80127b90].prev = head;
                D_80127b9c[head].next = D_80127b90;
                D_80127b90 = head;

                if (!(tile->flags & 0x40)) {
                    for (head = 0; tile->slots[head] != 0 && head < 5; head++) {
                        D_8012861c[D_80128628++] = tile->slots[head];
                        tile->slots[head] = 0;
                    }
                } else {
                    for (head = 0; head < 5; head++) {
                        tile->slots[head] = 0;
                    }
                }
            }
            tile->linkIdx = 0xFFFF;
        }

        tile->tx = arg0;
        tile->tz = arg1;
        {
            TileInfo *ti = &D_80127990.tiles[D_80127990.grid[cellIdx] & 0x1FFF];
            tile->midY = ((f32)ti->minY + (f32)(ti->maxY - ti->minY) * 0.5f) * D_80127990.scaleY * 0.00390625f * 0.5f;
            tile->flags = 3;
        }
        return tile;
    }
}
