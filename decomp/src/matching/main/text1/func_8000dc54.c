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
    u16 flags;
    u16 texId;
} TexEntry;

typedef struct HmBlock {
    struct HmBlock *prev;
    struct HmBlock *next;
    u32 *entries[64];
} HmBlock;

typedef struct HmTile {
    struct HmTile *next;
    u32 f04;
    u16 x;
    u16 y;
    u16 z;
    u16 f0E;
    u8 lod;
    u8 lod1;
    u8 lod2;
    u8 lod3;
    u8 lod4;
    u8 stepShift;
    u16 f16;
    u16 f18;
    u16 f1A;
    u16 f1C;
    u16 f1E;
    s16 gridSize;
    s16 f22;
    s8 *heights;
    u8 *colors;
    u16 texIdx;
    u16 flags;
} HmTile;

typedef struct {
    u8 pad00[0x0C];
    u32 flags;
    u8 pad10[0x10];
    HmTile *tiles;
    u8 pad24[0x0C];
    u32 lastFrame;
    u8 pad34[0x20];
    HmBlock *blocks;
} HmObj;

extern u16 func_8001db88(u16);
extern u32 D_8010c034;
extern u32 D_8010c48c;

s32 func_8000dc54(s32 arg0, s32 arg1, HmObj *obj) {
    HmBlock *blk = obj->blocks;
    HmTile *tile;
    u16 prevTex;
    u16 texSize;
    u32 i;

    obj->lastFrame = D_8010c48c;
    if (blk != NULL) {
        while (blk->prev != NULL) {
            blk = blk->prev;
        }
        tile = obj->tiles;
        prevTex = 0xFFFF;
        while (blk != NULL) {
            u32 **base = blk->entries;
            for (i = 0; i < 64; i++) {
                if (base[i] == NULL) {
                    break;
                }
                if (tile->flags & 2) {
                    tile->flags &= ~2;
                    if (prevTex != tile->texIdx) {
                        TexEntry *te = (TexEntry *)(tile->texIdx * 4 + D_8010c034);
                        if (te->flags & 1) {
                            texSize = func_8001db88(te->texId);
                        } else {
                            texSize = 0;
                        }
                        prevTex = tile->texIdx;
                    }
                    if (tile->lod == 2 && tile->f16 == 0 && tile->lod1 == 2 && tile->lod2 == 2 && tile->lod3 == 2 && tile->lod4 == 2 && tile->f18 == 0 && tile->f1A == 0 && tile->f1C == 0 && tile->f1E == 0) {
                        s8 *h = tile->heights;
                        u8 *c = tile->colors;
                        u32 *cmd = base[i];
                        cmd[0] = 0x05000000 | ((tile->gridSize & 0xFF) << 16) | ((tile->flags & 1) ? 0x300 : 0x200);
                        cmd[1] = (h[0] << 20) | ((h[4] << 4) & 0xFFFF);
                        cmd[2] = (h[20] << 20) | ((h[24] << 4) & 0xFFFF);
                        cmd[3] = (c[0] << 24) | (c[1] << 16) | (c[2] << 8) | c[3];
                        cmd[4] = (c[16] << 24) | (c[17] << 16) | (c[18] << 8) | c[19];
                        cmd[5] = (c[80] << 24) | (c[81] << 16) | (c[82] << 8) | c[83];
                        cmd[6] = (c[96] << 24) | (c[97] << 16) | (c[98] << 8) | c[99];
                        cmd[7] = ((texSize - 1) << 5) & 0xFFFF;
                        cmd[8] = (tile->x << 16) | tile->y;
                        cmd[9] = (tile->z << 16) | ((tile->f22 << 2) & 0xFFFF);
                    } else {
                        s32 gs = (u16)tile->gridSize;
                        u8 ss = tile->stepShift;
                        u32 *cmd;
                        s32 step;
                        u32 w0 = 0x05000000 | ((gs & 0xFF) << 16) | ((ss & 0xF) << 12) | ((tile->flags & 1) << 8) | tile->lod;
                        cmd = base[i];
                        cmd[0] = w0;
                        cmd[1] = (tile->lod1 << 24) | (tile->lod2 << 16) | (tile->lod3 << 8) | tile->lod4;
                        cmd[2] = (u32)tile->heights;
                        cmd[3] = (u32)tile->colors;
                        step = ((gs - 1) >> ss) + 1;
                        cmd[4] = (((u16)tile->gridSize * (u16)tile->gridSize) << 16) | ((step * step * 4) & 0xFFFF);
                        cmd[5] = (tile->f16 << 16) | tile->f18;
                        cmd[6] = (tile->f1A << 16) | tile->f1C;
                        cmd[7] = (tile->f1E << 16) | ((((texSize - 1) << (tile->lod + 5)) / ((u16)tile->gridSize - 1)) & 0xFFFF);
                        cmd[8] = (tile->x << 16) | tile->y;
                        cmd[9] = (tile->z << 16) | ((tile->f22 << tile->lod) & 0xFFFF);
                    }
                }
                tile = tile->next;
            }
            blk = blk->next;
        }
    }
    obj->flags &= ~0x200;
    return 1;
}
