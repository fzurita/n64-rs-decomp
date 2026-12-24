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
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
    f32 radius;
} LightObj;

extern WorldMap D_80127990;
extern u16 D_80127b90;
extern LightNode *D_80127b9c;

void func_800436a8(LightObj *arg0, u16 *arg1) {
    f32 hScale = D_80127990.heightScale * 0.00390625f * 0.5f;
    f32 r = arg0->radius;
    f32 cz = arg0->z;
    f32 cx = arg0->x;
    f32 cy = arg0->y;
    s32 zMin = (s32)(cz - r);
    s32 zMax;
    s32 xMax;
    s32 xMin;
    s32 remaining;
    s32 cellIdx;
    u16 *tilePtr;
    u16 *headPtr;

    if (zMin < 0) {
        zMin = 0;
    }
    zMax = (s32)(cz + r);
    if (zMax >= D_80127990.height) {
        zMax = D_80127990.height - 1;
    }
    xMax = (s32)(cx + r);
    if (xMax >= D_80127990.width) {
        xMax = D_80127990.width - 1;
    }
    xMin = (s32)(cx - r);
    if (xMin < 0) {
        xMin = 0;
    }

    cellIdx = xMin + zMin * D_80127990.width;
    cx -= (f32)xMin;
    r *= r;
    xMax -= xMin;
    remaining = 0x40;
    tilePtr = &D_80127990.tileGrid[cellIdx];
    headPtr = &D_80127990.cellHeads[cellIdx];
    xMin = (D_80127990.width - xMax) - 1;

    for (; zMin <= zMax; zMin++) {
        f32 dz = cz - (f32)zMin;
        s32 x;
        if (dz > 0.5f) {
            dz -= 1.0f;
        }
        dz *= dz;
        for (x = 0; x <= xMax; x++) {
            f32 dx = cx - (f32)x;
            f32 distSq;
            if (dx > 0.5f) {
                dx -= 1.0f;
            }
            distSq = dz + dx * dx;
            if (distSq < r) {
                s32 tid = *tilePtr & 0x1FFF;
                f32 dy = (f32)D_80127990.tiles[tid].minH * hScale - cy;
                if (dy < 0.0f) {
                    dy = cy - (f32)D_80127990.tiles[tid].maxH * hScale;
                    if (dy < 0.0f) {
                        dy = 0.0f;
                    }
                }
                if (distSq + dy * dy < r) {
                    s32 cur;
                    LightNode *node;
                    if (D_80127b90 == 0xFFFF) {
                        *arg1 = 0xFFFF;
                        return;
                    }
                    node = &D_80127b9c[D_80127b90];
                    *arg1++ = D_80127b90;
                    cur = *headPtr;
                    if (cur != 0xFFFF) {
                        cur &= 0x7FFF;
                        while (D_80127b9c[cur].type == 0) {
                            if (D_80127b9c[cur].next != 0xFFFF) {
                                cur = D_80127b9c[cur].next;
                            } else {
                                D_80127b9c[cur].next = D_80127b90;
                                node->prev = cur;
                                cur = 0xFFFF;
                                D_80127b90 = node->next;
                                node->next = 0xFFFF;
                                break;
                            }
                        }
                        if (cur != 0xFFFF) {
                            if ((node->prev = D_80127b9c[cur].prev) != 0xFFFF) {
                                D_80127b9c[D_80127b9c[cur].prev].next = D_80127b90;
                            } else {
                                *headPtr = D_80127b90;
                            }
                            D_80127b9c[cur].prev = D_80127b90;
                            D_80127b90 = node->next;
                            node->next = cur;
                        }
                    } else {
                        *headPtr = D_80127b90;
                        D_80127b90 = node->next;
                        node->prev = 0xFFFF;
                        node->next = 0xFFFF;
                    }
                    remaining--;
                    node->type = 1;
                    node->cell = cellIdx;
                    node->obj = arg0;
                    if (remaining == 0) {
                        if (D_80127b90 != 0xFFFF) {
                            D_80127b9c[D_80127b90].prev = 0xFFFF;
                        }
                        return;
                    }
                }
            }
            tilePtr++;
            headPtr++;
            cellIdx++;
        }
        tilePtr += xMin;
        headPtr += xMin;
        cellIdx += xMin;
    }

    *arg1 = 0xFFFF;
    if (D_80127b90 != 0xFFFF) {
        D_80127b9c[D_80127b90].prev = 0xFFFF;
    }
}
