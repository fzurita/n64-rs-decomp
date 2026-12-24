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
    s8 minH;
    s8 maxH;
    u8 pad5[0x19];
} TileInfo;

typedef struct {
    u16 *tileGrid;
    TileInfo *tiles;
    u16 *cellHeads;
    u32 padC;
    f32 heightScale;
    u8 pad14[0x24];
    u16 width;
    u16 height;
} WorldMap;

typedef struct {
    u16 prev;
    u16 next;
    u16 type;
    s16 cell;
    void *obj;
} LightNode;

typedef struct {
    u8 pad0[0xE];
    u8 isBox;
    u8 padF;
    f32 x;
    f32 y;
    f32 z;
    f32 radius;
} LightObj;

extern WorldMap D_80127990;
extern u16 D_80127b90;
extern LightNode *D_80127b9c;

s32 func_800425b8(LightObj *arg0, s32 arg1) {
    f32 r;
    f32 rSq;
    f32 hScale;
    s32 z;
    s32 zMax;
    s32 xMax;
    s32 count;

    arg0->x *= 0.5f;
    arg0->y *= 0.5f;
    arg0->z *= 0.5f;
    r = arg0->radius * 0.5f;
    rSq = r * r;
    arg0->radius = r;

    z = (s32)(arg0->z - r);
    hScale = D_80127990.heightScale * 0.00390625f * 0.5f;
    count = 0;
    if (z < 0) {
        z = 0;
    }
    zMax = (s32)(arg0->z + r);
    if (zMax >= D_80127990.height) {
        zMax = D_80127990.height - 1;
    }
    xMax = (s32)(arg0->x + r);
    if (xMax >= D_80127990.width) {
        xMax = D_80127990.width - 1;
    }

    for (; z <= zMax; z++) {
        s32 x = (s32)(arg0->x - arg0->radius);
        s32 cellIdx;
        if (x < 0) {
            x = 0;
        }
        cellIdx = x + z * D_80127990.width;
        for (; x <= xMax; x++) {
            f32 dz = arg0->z - (f32)z;
            TileInfo *tile = &D_80127990.tiles[D_80127990.tileGrid[cellIdx] & 0x1FFF];
            f32 dx;
            f32 dy;

            f32 distSq;

            if (dz > 0.0f) {
                dz -= 1.0f;
            }
            dx = arg0->x - (f32)x;
            if (dx > 0.0f) {
                dx -= 1.0f;
            }
            dy = (f32)tile->minH * hScale - arg0->y;
            if (dy < 0.0f) {
                dy = arg0->y - (f32)tile->maxH * hScale;
                if (dy < 0.0f) {
                    dy = 0.0f;
                }
            }
            distSq = dx * dx + dy * dy + dz * dz;
            if (arg0->isBox != 0 || distSq < rSq) {
                count++;
                if (arg1 == 0) {
                    continue;
                }
                {
                    s32 idx = D_80127b90;
                    s32 cur;
                    if (idx == 0xFFFF) {
                        return count;
                    }
                    cur = D_80127b9c[idx].next;
                    if (cur != 0xFFFF) {
                        D_80127b9c[cur].prev = D_80127b9c[idx].prev;
                    }
                    cur = D_80127b9c[idx].prev;
                    if (cur != 0xFFFF) {
                        D_80127b9c[cur].next = D_80127b9c[idx].next;
                    } else {
                        D_80127b90 = D_80127b9c[idx].next;
                    }
                    cur = D_80127990.cellHeads[cellIdx];
                    if (cur != 0xFFFF) {
                        cur &= 0x7FFF;
                        while (D_80127b9c[cur].type != 2) {
                            if (D_80127b9c[cur].next == 0xFFFF) {
                                D_80127b9c[cur].next = idx;
                                D_80127b9c[idx].prev = cur;
                                cur = 0xFFFF;
                                D_80127b9c[idx].next = 0xFFFF;
                                break;
                            }
                            cur = D_80127b9c[cur].next;
                        }
                        if (cur != 0xFFFF) {
                            if ((D_80127b9c[idx].prev = D_80127b9c[cur].prev) != 0xFFFF) {
                                D_80127b9c[D_80127b9c[cur].prev].next = idx;
                            } else {
                                D_80127990.cellHeads[cellIdx] = idx;
                            }
                            D_80127b9c[idx].next = cur;
                            D_80127b9c[cur].prev = idx;
                        }
                    } else {
                        D_80127b9c[idx].prev = cur;
                        D_80127b9c[idx].next = cur;
                        D_80127990.cellHeads[cellIdx] = idx;
                    }
                    D_80127b9c[idx].type = 2;
                    D_80127b9c[idx].cell = cellIdx;
                    D_80127b9c[idx].obj = arg0;
                }
            }
            cellIdx++;
        }
    }

    if (arg1 == 0) {
        arg0->x = 2.0f * arg0->x;
        arg0->y = 2.0f * arg0->y;
        arg0->z = 2.0f * arg0->z;
        arg0->radius = 2.0f * arg0->radius;
    }
    return count;
}
