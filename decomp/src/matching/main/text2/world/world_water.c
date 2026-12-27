/* Merged Pure-C TU: main/text2/world/world_water (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[2];
    u8 flags;
    s8 minY;
    s8 maxY;
    s8 h[25];
} TileRec;
typedef struct {
    F5_PTR_CELL(u16) grid;
    F5_PTR_CELL(TileRec) tiles;
    s32 cellHeads;
    F5_PTR_CELL(u16) codes;
    f32 scaleY;
    u8 pad14[0x24];
    u16 width;
    u16 height;
    u8 pad3C[0x1C];
} WorldMap;
typedef struct {
    u8 pad0[0x60];
    s32 waterHeight;
    s32 waveAmp;
    f32 waveFreq;
    f32 waveSpeed;
} WaterObj;
typedef struct {
    u8 pad0[0xA];
    s16 norm0;
    s16 norm1;
    s16 norm2;
    s16 norm3;
    s16 norm4;
    s16 flags;
    u8 pad16[2];
    s16 x;
    s16 z;
    u8 pad1C[2];
    u16 mapNode;
    u8 pad20[0x10];
    s8 patchFlag;
    u8 pad31[0x87];
} WaterQuad;
typedef struct {
    u8 r, g, b, a;
} ColorRGBA;
typedef struct {
    u8 pad0[0xA];
    u16 items[5];
    u16 flags;
    u16 pad16;
    s16 tx;
    s16 tz;
    u16 pad1C;
    u16 mapNode;
    u8 pad20[0x10];
    s8 patchFlag;
    u8 pad31[0x13];
    F5_PTR_CELL(s8) heights;
    u8 pad48[0xC];
    ColorRGBA data[25];
} CachedTile;
typedef struct {
    u8 pad0[0xA];
    u16 items[5];
    u16 flags;
    u16 pad16;
    s16 tx;
    s16 tz;
    u8 pad1C[0x28];
    F5_PTR_CELL(u8) heights;
    u8 pad48[0xB8 - 0x48];
} WaterTileDraw;
typedef struct {
    u8 pad0[0x14];
    u16 flags;
    u16 pad16;
    u16 tx;
    u16 tz;
    u8 pad1C[0x38];
    ColorRGBA data[25];
} WaterTileBake;
typedef struct {
    u16 code;
    u16 pad2;
    u16 count;
    u16 pad6;
    u16 rate;
    u16 padA;
    u16 entries[1];
} AnimHdr;
typedef struct {
    F5_PTR_CELL(AnimHdr) hdr;
    u16 off;
    u16 count;
    u16 code;
    u16 padA;
    f32 phase;
    f32 speed;
} AnimTrack;
typedef struct {
    u16 recLo;
    u16 recHi;
    u16 first;
    u16 count;
    u16 code;
    u16 padA;
    f32 phase;
    f32 rate;
} TexAnimState;
typedef struct {
    u16 code;
    u16 material;
} TileCodePair;
typedef struct {
    u8 pad[0xC];
    F5_PTR_CELL(TileCodePair) tiles;
} WorldCodeMap;

extern f32 g_WaterAmpY;
extern u8 g_WaterOn;
extern u8 g_WaterFrame;
extern f32 g_WaterPhaseX;
extern f32 g_WaterPhaseZ;
extern f32 g_WaterRateX;
extern f32 g_WaterRateZ;
extern f32 g_WaterAmp;
extern s32 g_WaterBufUsed;
extern u16 g_WaterMapTiles[];
extern f32 g_WaterSines[8];
extern s32 g_WaterBufMax;
extern s32 g_TexAnimCount;
extern WorldMap g_WaterMap;
extern WorldMap world_hmap;
extern F5_PTR_CELL(u8) hmap_buffer_t[2];
extern CachedTile g_WaterTemplates[4];
extern TileRec g_WaterRecs[2][4];
extern s32 g_WaterSampleLevel;
extern AnimTrack g_TexAnims[16];
extern u8 g_TexAnimOrder[16];

extern void *heap_alloc(s32, s32);
extern void c_memcpy(void *, void *, s32);
extern WaterObj *Actor_Find(const char *);
extern f32 __sinf(f32);
extern void TileNorm_Corners(CachedTile *, WorldMap *);
extern void TileNorm_Middles(CachedTile *, WorldMap *);
extern void TileNorm_Rest(CachedTile *, WorldMap *);
extern void TileLight_Bake(CachedTile *);
extern s32 level_config_get_flag(s32);

void Water_Init(WorldMap *map, s32 numTiles) {
    WaterObj *water;
    TileRec *tile;
    s32 i;
    s32 j;

    g_WaterOn = 0;
    water = Actor_Find("player_StartPosition");
    if (water != NULL) {
        if (water->waterHeight != 0) {
            g_WaterSampleLevel = 0x7F - water->waterHeight;
            g_WaterAmp = (f32)water->waveAmp;
            g_WaterRateX = water->waveFreq;
            g_WaterRateZ = water->waveSpeed;
            g_WaterAmpY = (g_WaterAmp * map->scaleY) * 0.00390625f;

            tile = F5_PTR_GET(map->tiles, TileRec);
            for (j = 0; j < numTiles; j++, tile++) {
                if (tile->minY >= g_WaterSampleLevel) {
                    tile->flags |= 8;
                    tile->minY = (s8)(s32)((f32)g_WaterSampleLevel - g_WaterAmp);
                    tile->maxY = (s8)(s32)((f32)g_WaterSampleLevel + g_WaterAmp);
                    g_WaterOn = 1;
                } else if (tile->maxY >= g_WaterSampleLevel) {
                    tile->flags |= 0x10;
                    tile->maxY = (s8)(s32)((f32)g_WaterSampleLevel + g_WaterAmp);
                    g_WaterOn = 1;
                }
            }

            tile = F5_PTR_GET(map->tiles, TileRec);
            j = 0;
            i = 0;
            for (; j < map->width * map->height; j++) {
                if (tile[F5_PTR_GET(map->grid, u16)[j] & 0x1FFF].flags & 0x18) {
                    F5_PTR_GET(map->grid, u16)[j] |= 0x2000;
                    F5_PTR_GET(map->grid, u16)[j] &= 0x3FFF;
                    if (tile[F5_PTR_GET(map->grid, u16)[j] & 0x1FFF].flags & 0x10) {
                        i++;
                    }
                }
            }

            if (i > 0) {
                F5_PTR_SET(hmap_buffer_t[0], u8, heap_alloc(i * 0x19, 0));
                F5_PTR_SET(hmap_buffer_t[1], u8, heap_alloc(i * 0x19, 0));
            }

            c_memcpy(&g_WaterMap, map, sizeof(WorldMap));
            F5_PTR_SET(g_WaterMap.grid, u16, g_WaterMapTiles);
            g_WaterMap.height = 4;
            g_WaterMap.width = 4;
            F5_PTR_SET(g_WaterMap.tiles, TileRec, g_WaterRecs[0]);
            g_WaterMap.cellHeads = 0;

            for (i = 0; i < 4; i++) {
                g_WaterTemplates[i].tx = (i % 2) + 1;
                g_WaterTemplates[i].tz = (i / 2) + 1;
                g_WaterTemplates[i].patchFlag = 0;
                g_WaterTemplates[i].items[4] = 0;
                g_WaterTemplates[i].items[3] = 0;
                g_WaterTemplates[i].items[2] = 0;
                g_WaterTemplates[i].items[1] = 0;
                g_WaterTemplates[i].items[0] = 0;
                g_WaterTemplates[i].flags = 0;
                g_WaterTemplates[i].mapNode = 0xFFFF;
            }

            for (i = 0; i < 4; i++) {
                for (j = 0; j < 4; j++) {
                    g_WaterMapTiles[i * 4 + j] = ((i + 1) % 2) * 2 + ((j + 1) % 2);
                }
            }

            g_WaterFrame = 0;
            g_WaterBufUsed = 0;
            g_WaterPhaseX = g_WaterPhaseZ = 0.0f;
        }
    }
}

void Water_Update(f32 dt) {
    s32 i;
    s32 j;
    f32 phaseX;
    f32 phaseZ;
    f32 wave;
    s8 *left;
    s8 *right;

    if (g_WaterOn == 0) {
        return;
    }

    g_WaterBufUsed = 0;
    g_WaterFrame = (g_WaterFrame == 0);

    g_WaterPhaseX += (g_WaterRateX * 3.1415927f) * dt;
    g_WaterPhaseZ += (g_WaterRateZ * 3.1415927f) * dt;
#ifdef PC_PORT
    /* PC_PORT: Wrap water sine phases across large frame deltas or long sessions
     * so float32 precision never degrades in __sinf(); retail N64 sessions are short
     * and fixed-cadence so unbounded accumulation stays small. */
    while (g_WaterPhaseX >= 6.2831855f) {
        g_WaterPhaseX -= 6.2831855f;
    }
    while (g_WaterPhaseX < 0.0f) {
        g_WaterPhaseX += 6.2831855f;
    }
    while (g_WaterPhaseZ >= 6.2831855f) {
        g_WaterPhaseZ -= 6.2831855f;
    }
    while (g_WaterPhaseZ < 0.0f) {
        g_WaterPhaseZ += 6.2831855f;
    }
#endif
    phaseX = g_WaterPhaseX;

    for (i = 0; i < 8; i++) {
        g_WaterSines[i] = __sinf(phaseX);
        phaseX += 0.7853982f;
    }

    left = g_WaterRecs[g_WaterFrame][0].h;
    right = g_WaterRecs[g_WaterFrame][1].h;
    phaseZ = g_WaterPhaseZ;
    for (j = 0; j < 5; j++) {
        wave = __sinf(phaseZ) * g_WaterAmp;
        left[0] = right[4] = (s8)(s32)(g_WaterSines[0] * wave + (f32)g_WaterSampleLevel);
        left[1] = (s8)(s32)(g_WaterSines[1] * wave + (f32)g_WaterSampleLevel);
        left[2] = (s8)(s32)(g_WaterSines[2] * wave + (f32)g_WaterSampleLevel);
        left[3] = (s8)(s32)(g_WaterSines[3] * wave + (f32)g_WaterSampleLevel);
        left[4] = right[0] = (s8)(s32)(g_WaterSines[4] * wave + (f32)g_WaterSampleLevel);
        right[1] = (s8)(s32)(g_WaterSines[5] * wave + (f32)g_WaterSampleLevel);
        right[2] = (s8)(s32)(g_WaterSines[6] * wave + (f32)g_WaterSampleLevel);
        right[3] = (s8)(s32)(g_WaterSines[7] * wave + (f32)g_WaterSampleLevel);
        left += 5;
        right += 5;
        phaseZ += 0.7853982f;
    }

    phaseZ -= 0.7853982f;
    left = g_WaterRecs[g_WaterFrame][2].h;
    right = g_WaterRecs[g_WaterFrame][3].h;
    for (j = 0; j < 5; j++) {
        wave = __sinf(phaseZ) * g_WaterAmp;
        left[0] = right[4] = (s8)(s32)(g_WaterSines[0] * wave + (f32)g_WaterSampleLevel);
        left[1] = (s8)(s32)(g_WaterSines[1] * wave + (f32)g_WaterSampleLevel);
        left[2] = (s8)(s32)(g_WaterSines[2] * wave + (f32)g_WaterSampleLevel);
        left[3] = (s8)(s32)(g_WaterSines[3] * wave + (f32)g_WaterSampleLevel);
        left[4] = right[0] = (s8)(s32)(g_WaterSines[4] * wave + (f32)g_WaterSampleLevel);
        right[1] = (s8)(s32)(g_WaterSines[5] * wave + (f32)g_WaterSampleLevel);
        right[2] = (s8)(s32)(g_WaterSines[6] * wave + (f32)g_WaterSampleLevel);
        right[3] = (s8)(s32)(g_WaterSines[7] * wave + (f32)g_WaterSampleLevel);
        left += 5;
        right += 5;
        phaseZ += 0.7853982f;
    }

    F5_PTR_SET(g_WaterMap.tiles, TileRec, g_WaterRecs[g_WaterFrame]);
    for (j = 0; j < 4; j++) {
        F5_PTR_SET(g_WaterTemplates[j].heights, s8, g_WaterRecs[g_WaterFrame][j].h);
        TileNorm_Corners(&g_WaterTemplates[j], &g_WaterMap);
        TileNorm_Middles(&g_WaterTemplates[j], &g_WaterMap);
        TileNorm_Rest(&g_WaterTemplates[j], &g_WaterMap);
        TileLight_Bake(&g_WaterTemplates[j]);
        g_WaterTemplates[j].data[0].a = 1;
    }
}

void Water_DrawTile(WaterTileDraw *tile) {
    s32 i;
    u8 *dst;
    s8 *src;
    s8 *ov;

    if (tile->flags & 0x40) {
        s32 idx = (tile->tz & 1) * 2 + (tile->tx & 1);
        F5_PTR_SET(tile->heights, u8, (u8 *)g_WaterRecs[g_WaterFrame][idx].h);
        tile->items[0] = g_WaterTemplates[idx].items[0];
        tile->items[1] = g_WaterTemplates[idx].items[1];
        tile->items[2] = g_WaterTemplates[idx].items[2];
        tile->items[3] = g_WaterTemplates[idx].items[3];
        tile->items[4] = g_WaterTemplates[idx].items[4];
        return;
    }
    dst = F5_PTR_GET(hmap_buffer_t[g_WaterFrame], u8) + g_WaterBufUsed * 25;
    src = F5_PTR_GET(world_hmap.tiles, TileRec)[F5_PTR_GET(world_hmap.grid, u16)[tile->tx + tile->tz * world_hmap.width] & 0x1FFF].h;
    ov = g_WaterRecs[g_WaterFrame][(tile->tz & 1) * 2 + (tile->tx & 1)].h;
    for (i = 0; i < 25; i++) {
        dst[i] = (src[i] >= g_WaterSampleLevel) ? ov[i] : src[i];
    }
    F5_PTR_SET(tile->heights, u8, dst);
    g_WaterBufUsed++;
    if (g_WaterBufMax < g_WaterBufUsed) {
        g_WaterBufMax = g_WaterBufUsed;
    }
}

ColorRGBA *Water_TileLevel(WaterTileBake *tile) {
    u16 tz = tile->tz;
    u16 tx = tile->tx;
    ColorRGBA *src = g_WaterTemplates[(tz & 1) * 2 + (tx & 1)].data;
    s8 *mask;
    s32 i;

    if (tile->flags & 0x40) {
        return src;
    }
    mask = F5_PTR_GET(world_hmap.tiles, TileRec)[F5_PTR_GET(world_hmap.grid, u16)[(s16)tx + (s16)tz * world_hmap.width] & 0x1FFF].h;
    for (i = 0; i < 25; i++) {
        if (mask[i] >= g_WaterSampleLevel) {
            tile->data[i] = src[i];
        }
    }
    tile->data[0].a = 1;
    return tile->data;
}

void World_InitTexAnims(s32 baseCode) {
    f32 phase = 0.0f;
    s32 i;
    s16 off;
    AnimHdr *p;
    s8 *q;

    if (level_config_get_flag(7) != 0) {
        g_TexAnimCount = 0;
        return;
    }
    i = 15;
    q = (s8 *)&g_TexAnimOrder[i];
    do {
        *q-- = i--;
    } while (i >= 0);
    p = (AnimHdr *)((u8 *)F5_PTR_GET(world_hmap.codes, u16) + baseCode * 4);
    i = 0;
    off = baseCode + 3;
    for (; i < 16; i++) {
        s32 j;
        f32 spd;
        if (p->code == 0xFFFF) {
            break;
        }
        F5_PTR_SET(g_TexAnims[i].hdr, AnimHdr, p);
        g_TexAnims[i].phase = phase;
        spd = 2.0f;
        if (p->rate != 0) {
            spd = (f32)p->rate;
        }
        g_TexAnims[i].speed = spd;
        if (spd > 8.0f) {
            g_TexAnims[i].speed = 8.0f;
        }
        g_TexAnims[i].off = off;
        g_TexAnims[i].count = p->count;
        g_TexAnims[i].code = p->code;
        F5_PTR_GET(world_hmap.codes, u16)[p->code * 2] = off | 0x8000;
        for (j = 0; j < p->count; j++) {
            p->entries[(j * 2) | 1] = 0xFFFF;
        }
        off += 3 + j;
        p = (AnimHdr *)((u8 *)p + (j * 4 + 0xC));
        phase += 1.0f / 15.0f;
    }
    g_TexAnimCount = i;
}

void World_UpdateTexAnims(f32 dt) {
    u8 moved[4];
    s32 i, count;
    for (i = 0, count = 0; i < g_TexAnimCount; i++) {
        AnimTrack *t = &g_TexAnims[g_TexAnimOrder[i]];
        u16 frame;

        t->phase += t->speed * dt;
#ifdef PC_PORT
        /* PC_PORT: Guard against t->count == 0 and wrap t->phase with a while loop
         * so large dt spikes or long sessions never overflow (s32)t->phase or index
         * out-of-range terrain animation frames. */
        if (t->count == 0) {
            continue;
        }
        {
            f32 limit = (f32)t->count;
            s32 idx;
            while (t->phase >= limit) {
                t->phase -= limit;
            }
            while (t->phase < 0.0f) {
                t->phase += limit;
            }
            idx = (s32)t->phase;
            if (idx < 0 || idx >= (s32)t->count) {
                idx = 0;
            }
            frame = (t->off + idx) | 0x8000;
        }
#else
        frame = (t->off + ((s32)t->phase % (s32)t->count)) | 0x8000;
#endif
        if (count < 4) {
            if ((((TileCodePair *)F5_PTR_GET(world_hmap.codes, u16))[t->code].code & 0x4000) && (((TileCodePair *)F5_PTR_GET(world_hmap.codes, u16))[t->code].code & ~0x4000) != frame) {
                moved[count++] = i;
                ((TileCodePair *)F5_PTR_GET(world_hmap.codes, u16))[t->code].code = frame;
            }
        }
    }

    for (i = 0; i < count; i++) {
        s32 j;
        u8 saved = g_TexAnimOrder[moved[i]];
        for (j = moved[i]; j < g_TexAnimCount - 1; j++) {
            g_TexAnimOrder[j] = g_TexAnimOrder[j + 1];
        }
        g_TexAnimOrder[j] = saved;
    }
}
