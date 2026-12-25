/* Merged Pure-C TU: main/text2/world/world_water (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[2];
    u8 flags;
    s8 minY;
    s8 maxY;
    u8 pad5[0x19];
} TileInfo;
typedef struct {
    u16 *grid;
    TileInfo *tiles;
    s32 f8;
    u8 padC[4];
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
    s16 fA;
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
    u8 pad16[2];
    s16 f18;
    s16 f1A;
    u8 pad1C[2];
    u16 f1E;
    u8 pad20[0x10];
    s8 f30;
    u8 pad31[0x87];
} WaterQuad;
typedef struct {
    u8 pad0[5];
    s8 h[25];
} TileRec;
typedef struct {
    u8 pad0[4];
    TileRec *recs;
} WorldMap_u1;
typedef struct {
    u8 pad0[68];
    s8 *heights;
    u8 pad48[15];
    u8 baked03;
    u8 pad58[96];
} CachedTile;
typedef struct {
    u8 pad0[5];
    s8 vals[25];
} TileInfo_u2;
typedef struct {
    u16 *map;
    TileInfo_u2 *tiles;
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
typedef struct {
    u8 r, g, b, a;
} ColorRGBA;
typedef struct {
    u8 pad0[5];
    s8 vals[25];
} TileInfo_u3;
typedef struct {
    u16 *map;
    TileInfo_u3 *tiles;
    u8 pad8[0x30];
    u16 stride;
} MapState_u3;
typedef struct {
    u8 pad0[0x14];
    u16 flags;
    u16 pad16;
    u16 tx;
    u16 tz;
    u8 pad1C[0x38];
    ColorRGBA data[25];
} PatchB8_u3;
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 count;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 entries[1];
} AnimHdr;
typedef struct {
    AnimHdr *hdr;
    s16 off;
    u16 count;
    u16 unk8;
    u16 padA;
    f32 phase;
    f32 speed;
} AnimTrack;
typedef struct {
    u8 pad0[0xC];
    u16 *data;
} MapState_u4;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
    f32 fC;
    f32 f10;
} AnimTrack_u5;
typedef struct {
    u16 f0;
    u16 f2;
} Tile4;
typedef struct {
    u8 pad[0xC];
    Tile4 *tiles;
} MapState_u5;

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

extern void *heap_alloc(s32, s32);
extern void c_memcpy(void *, void *, s32);
extern WaterObj *Actor_Find(const char *);
extern f32 __sinf(f32);
extern void TileNorm_Corners(CachedTile *, WorldMap_u1 *);
extern void TileNorm_Middles(CachedTile *, WorldMap_u1 *);
extern void TileNorm_Rest(CachedTile *, WorldMap_u1 *);
extern void TileLight_Bake(CachedTile *);
extern s32 level_config_get_flag(s32);

void Water_Init(WorldMap *arg0, s32 arg1) {
    extern void *hmap_buffer_t[2];
    extern WaterQuad g_WaterTemplates[4];
    extern WorldMap g_WaterMap;
    extern TileInfo g_WaterRecs[];
    extern s32 g_WaterSampleLevel;

    WaterObj *water;
    TileInfo *tile;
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
            g_WaterAmpY = (g_WaterAmp * arg0->scaleY) * 0.00390625f;

            tile = arg0->tiles;
            for (j = 0; j < arg1; j++, tile++) {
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

            tile = arg0->tiles;
            j = 0;
            i = 0;
            for (; j < arg0->width * arg0->height; j++) {
                if (tile[arg0->grid[j] & 0x1FFF].flags & 0x18) {
                    arg0->grid[j] |= 0x2000;
                    arg0->grid[j] &= 0x3FFF;
                    if (tile[arg0->grid[j] & 0x1FFF].flags & 0x10) {
                        i++;
                    }
                }
            }

            if (i > 0) {
                hmap_buffer_t[0] = heap_alloc(i * 0x19, 0);
                hmap_buffer_t[1] = heap_alloc(i * 0x19, 0);
            }

            c_memcpy(&g_WaterMap, arg0, sizeof(WorldMap));
            g_WaterMap.grid = g_WaterMapTiles;
            g_WaterMap.height = 4;
            g_WaterMap.width = 4;
            g_WaterMap.tiles = g_WaterRecs;
            g_WaterMap.f8 = 0;

            for (i = 0; i < 4; i++) {
                g_WaterTemplates[i].f18 = (i % 2) + 1;
                g_WaterTemplates[i].f1A = (i / 2) + 1;
                g_WaterTemplates[i].f30 = 0;
                g_WaterTemplates[i].f12 = 0;
                g_WaterTemplates[i].f10 = 0;
                g_WaterTemplates[i].fE = 0;
                g_WaterTemplates[i].fC = 0;
                g_WaterTemplates[i].fA = 0;
                g_WaterTemplates[i].f14 = 0;
                g_WaterTemplates[i].f1E = 0xFFFF;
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
    extern CachedTile g_WaterTemplates[4];
    extern WorldMap_u1 g_WaterMap;
    extern TileRec g_WaterRecs[2][4];
    extern s32 g_WaterSampleLevel;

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

    g_WaterMap.recs = g_WaterRecs[g_WaterFrame];
    for (j = 0; j < 4; j++) {
        g_WaterTemplates[j].heights = g_WaterRecs[g_WaterFrame][j].h;
        TileNorm_Corners(&g_WaterTemplates[j], &g_WaterMap);
        TileNorm_Middles(&g_WaterTemplates[j], &g_WaterMap);
        TileNorm_Rest(&g_WaterTemplates[j], &g_WaterMap);
        TileLight_Bake(&g_WaterTemplates[j]);
        g_WaterTemplates[j].baked03 = 1;
    }
}

void Water_DrawTile(PatchB8 *arg0) {
    extern MapState world_hmap;
    extern u8 *hmap_buffer_t[];
    extern PatchB8 g_WaterTemplates[4];
    extern TileInfo_u2 g_WaterRecs[2][4];
    extern s32 g_WaterSampleLevel[1];

    s32 i;
    u8 *dst;
    s8 *src;
    s8 *ov;

    if (arg0->flags & 0x40) {
        s32 idx = (arg0->tz & 1) * 2 + (arg0->tx & 1);
        arg0->unk44 = (u8 *)g_WaterRecs[g_WaterFrame][idx].vals;
        arg0->items[0] = g_WaterTemplates[idx].items[0];
        arg0->items[1] = g_WaterTemplates[idx].items[1];
        arg0->items[2] = g_WaterTemplates[idx].items[2];
        arg0->items[3] = g_WaterTemplates[idx].items[3];
        arg0->items[4] = g_WaterTemplates[idx].items[4];
        return;
    }
    dst = hmap_buffer_t[g_WaterFrame] + g_WaterBufUsed * 25;
    src = world_hmap.tiles[world_hmap.map[arg0->tx + arg0->tz * world_hmap.stride] & 0x1FFF].vals;
    ov = g_WaterRecs[g_WaterFrame][(arg0->tz & 1) * 2 + (arg0->tx & 1)].vals;
    for (i = 0; i < 25; i++) {
        dst[i] = (src[i] >= g_WaterSampleLevel[0]) ? ov[i] : src[i];
    }
    arg0->unk44 = dst;
    g_WaterBufUsed++;
    if (g_WaterBufMax < g_WaterBufUsed) {
        g_WaterBufMax = g_WaterBufUsed;
    }
}

ColorRGBA *Water_TileLevel(PatchB8_u3 *arg0) {
    extern MapState_u3 world_hmap;
    extern PatchB8_u3 g_WaterTemplates[4];
    extern s32 g_WaterSampleLevel[1];

    u16 tz = arg0->tz;
    u16 tx = arg0->tx;
    ColorRGBA *src = g_WaterTemplates[(tz & 1) * 2 + (tx & 1)].data;
    s8 *mask;
    s32 i;

    if (arg0->flags & 0x40) {
        return src;
    }
    mask = world_hmap.tiles[world_hmap.map[(s16)tx + (s16)tz * world_hmap.stride] & 0x1FFF].vals;
    for (i = 0; i < 25; i++) {
        if (mask[i] >= g_WaterSampleLevel[0]) {
            arg0->data[i] = src[i];
        }
    }
    arg0->data[0].a = 1;
    return arg0->data;
}

void World_InitTexAnims(s32 arg0) {
    extern MapState_u4 world_hmap;
    extern AnimTrack g_TexAnims[16];
    extern s8 g_TexAnimOrder[16];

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
    q = &g_TexAnimOrder[i];
    do {
        *q-- = i--;
    } while (i >= 0);
    p = (AnimHdr *)((u8 *)world_hmap.data + arg0 * 4);
    i = 0;
    off = arg0 + 3;
    for (; i < 16; i++) {
        s32 j;
        f32 spd;
        if (p->unk0 == 0xFFFF) {
            break;
        }
        g_TexAnims[i].hdr = p;
        g_TexAnims[i].phase = phase;
        spd = 2.0f;
        if (p->unk8 != 0) {
            spd = (f32)p->unk8;
        }
        g_TexAnims[i].speed = spd;
        if (spd > 8.0f) {
            g_TexAnims[i].speed = 8.0f;
        }
        g_TexAnims[i].off = off;
        g_TexAnims[i].count = p->count;
        g_TexAnims[i].unk8 = p->unk0;
        world_hmap.data[p->unk0 * 2] = off | 0x8000;
        for (j = 0; j < p->count; j++) {
            p->entries[(j * 2) | 1] = 0xFFFF;
        }
        off += 3 + j;
        p = (AnimHdr *)((u8 *)p + (j * 4 + 0xC));
        phase += 1.0f / 15.0f;
    }
    g_TexAnimCount = i;
}

void World_UpdateTexAnims(f32 arg0) {
    extern MapState_u5 world_hmap;
    extern AnimTrack_u5 g_TexAnims[];
    extern u8 g_TexAnimOrder[];

    u8 moved[4];
    s32 i, count;
    for (i = 0, count = 0; i < g_TexAnimCount; i++) {
        AnimTrack_u5 *t = &g_TexAnims[g_TexAnimOrder[i]];
        u16 frame;

        t->fC += t->f10 * arg0;
        frame = (t->f4 + ((s32)t->fC % (s32)t->f6)) | 0x8000;
        if (count < 4) {
            if ((world_hmap.tiles[t->f8].f0 & 0x4000) && (world_hmap.tiles[t->f8].f0 & ~0x4000) != frame) {
                moved[count++] = i;
                world_hmap.tiles[t->f8].f0 = frame;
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
