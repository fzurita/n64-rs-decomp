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

extern f32 D_80127b78;
extern u8 D_80127d20;
extern u8 D_80127d21;
extern f32 D_80127d24;
extern f32 D_80127d28;
extern f32 D_80127d2c;
extern f32 D_80127d30;
extern f32 D_80127d34;
extern s32 D_80127d38;
extern u16 D_80128080[];
extern f32 D_80127ba0[8];
extern s32 D_80091f90;
extern s32 D_80127d10;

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
    extern void *D_80127d18[2];
    extern WaterQuad D_80127d40[4];
    extern WorldMap D_80128020;
    extern TileInfo D_801280a0[];
    extern s32 D_80128190;

    WaterObj *water;
    TileInfo *tile;
    s32 i;
    s32 j;

    D_80127d20 = 0;
    water = Actor_Find("player_StartPosition");
    if (water != NULL) {
        if (water->waterHeight != 0) {
            D_80128190 = 0x7F - water->waterHeight;
            D_80127d34 = (f32)water->waveAmp;
            D_80127d2c = water->waveFreq;
            D_80127d30 = water->waveSpeed;
            D_80127b78 = (D_80127d34 * arg0->scaleY) * 0.00390625f;

            tile = arg0->tiles;
            for (j = 0; j < arg1; j++, tile++) {
                if (tile->minY >= D_80128190) {
                    tile->flags |= 8;
                    tile->minY = (s8)(s32)((f32)D_80128190 - D_80127d34);
                    tile->maxY = (s8)(s32)((f32)D_80128190 + D_80127d34);
                    D_80127d20 = 1;
                } else if (tile->maxY >= D_80128190) {
                    tile->flags |= 0x10;
                    tile->maxY = (s8)(s32)((f32)D_80128190 + D_80127d34);
                    D_80127d20 = 1;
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
                D_80127d18[0] = heap_alloc(i * 0x19, 0);
                D_80127d18[1] = heap_alloc(i * 0x19, 0);
            }

            c_memcpy(&D_80128020, arg0, sizeof(WorldMap));
            D_80128020.grid = D_80128080;
            D_80128020.height = 4;
            D_80128020.width = 4;
            D_80128020.tiles = D_801280a0;
            D_80128020.f8 = 0;

            for (i = 0; i < 4; i++) {
                D_80127d40[i].f18 = (i % 2) + 1;
                D_80127d40[i].f1A = (i / 2) + 1;
                D_80127d40[i].f30 = 0;
                D_80127d40[i].f12 = 0;
                D_80127d40[i].f10 = 0;
                D_80127d40[i].fE = 0;
                D_80127d40[i].fC = 0;
                D_80127d40[i].fA = 0;
                D_80127d40[i].f14 = 0;
                D_80127d40[i].f1E = 0xFFFF;
            }

            for (i = 0; i < 4; i++) {
                for (j = 0; j < 4; j++) {
                    D_80128080[i * 4 + j] = ((i + 1) % 2) * 2 + ((j + 1) % 2);
                }
            }

            D_80127d21 = 0;
            D_80127d38 = 0;
            D_80127d24 = D_80127d28 = 0.0f;
        }
    }
}

void Water_Update(f32 dt) {
    extern CachedTile D_80127d40[4];
    extern WorldMap_u1 D_80128020;
    extern TileRec D_801280a0[2][4];
    extern s32 D_80128190;

    s32 i;
    s32 j;
    f32 phaseX;
    f32 phaseZ;
    f32 wave;
    s8 *left;
    s8 *right;

    if (D_80127d20 == 0) {
        return;
    }

    D_80127d38 = 0;
    D_80127d21 = (D_80127d21 == 0);

    D_80127d24 += (D_80127d2c * 3.1415927f) * dt;
    D_80127d28 += (D_80127d30 * 3.1415927f) * dt;
    phaseX = D_80127d24;

    for (i = 0; i < 8; i++) {
        D_80127ba0[i] = __sinf(phaseX);
        phaseX += 0.7853982f;
    }

    left = D_801280a0[D_80127d21][0].h;
    right = D_801280a0[D_80127d21][1].h;
    phaseZ = D_80127d28;
    for (j = 0; j < 5; j++) {
        wave = __sinf(phaseZ) * D_80127d34;
        left[0] = right[4] = (s8)(s32)(D_80127ba0[0] * wave + (f32)D_80128190);
        left[1] = (s8)(s32)(D_80127ba0[1] * wave + (f32)D_80128190);
        left[2] = (s8)(s32)(D_80127ba0[2] * wave + (f32)D_80128190);
        left[3] = (s8)(s32)(D_80127ba0[3] * wave + (f32)D_80128190);
        left[4] = right[0] = (s8)(s32)(D_80127ba0[4] * wave + (f32)D_80128190);
        right[1] = (s8)(s32)(D_80127ba0[5] * wave + (f32)D_80128190);
        right[2] = (s8)(s32)(D_80127ba0[6] * wave + (f32)D_80128190);
        right[3] = (s8)(s32)(D_80127ba0[7] * wave + (f32)D_80128190);
        left += 5;
        right += 5;
        phaseZ += 0.7853982f;
    }

    phaseZ -= 0.7853982f;
    left = D_801280a0[D_80127d21][2].h;
    right = D_801280a0[D_80127d21][3].h;
    for (j = 0; j < 5; j++) {
        wave = __sinf(phaseZ) * D_80127d34;
        left[0] = right[4] = (s8)(s32)(D_80127ba0[0] * wave + (f32)D_80128190);
        left[1] = (s8)(s32)(D_80127ba0[1] * wave + (f32)D_80128190);
        left[2] = (s8)(s32)(D_80127ba0[2] * wave + (f32)D_80128190);
        left[3] = (s8)(s32)(D_80127ba0[3] * wave + (f32)D_80128190);
        left[4] = right[0] = (s8)(s32)(D_80127ba0[4] * wave + (f32)D_80128190);
        right[1] = (s8)(s32)(D_80127ba0[5] * wave + (f32)D_80128190);
        right[2] = (s8)(s32)(D_80127ba0[6] * wave + (f32)D_80128190);
        right[3] = (s8)(s32)(D_80127ba0[7] * wave + (f32)D_80128190);
        left += 5;
        right += 5;
        phaseZ += 0.7853982f;
    }

    D_80128020.recs = D_801280a0[D_80127d21];
    for (j = 0; j < 4; j++) {
        D_80127d40[j].heights = D_801280a0[D_80127d21][j].h;
        TileNorm_Corners(&D_80127d40[j], &D_80128020);
        TileNorm_Middles(&D_80127d40[j], &D_80128020);
        TileNorm_Rest(&D_80127d40[j], &D_80128020);
        TileLight_Bake(&D_80127d40[j]);
        D_80127d40[j].baked03 = 1;
    }
}

void Water_DrawTile(PatchB8 *arg0) {
    extern MapState D_80127990;
    extern u8 *D_80127d18[];
    extern PatchB8 D_80127d40[4];
    extern TileInfo_u2 D_801280a0[2][4];
    extern s32 D_80128190[1];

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

ColorRGBA *Water_TileLevel(PatchB8_u3 *arg0) {
    extern MapState_u3 D_80127990;
    extern PatchB8_u3 D_80127d40[4];
    extern s32 D_80128190[1];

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

void World_InitTexAnims(s32 arg0) {
    extern MapState_u4 D_80127990;
    extern AnimTrack D_80127bc0[16];
    extern s8 D_80127d00[16];

    f32 phase = 0.0f;
    s32 i;
    s16 off;
    AnimHdr *p;
    s8 *q;

    if (level_config_get_flag(7) != 0) {
        D_80127d10 = 0;
        return;
    }
    i = 15;
    q = &D_80127d00[i];
    do {
        *q-- = i--;
    } while (i >= 0);
    p = (AnimHdr *)((u8 *)D_80127990.data + arg0 * 4);
    i = 0;
    off = arg0 + 3;
    for (; i < 16; i++) {
        s32 j;
        f32 spd;
        if (p->unk0 == 0xFFFF) {
            break;
        }
        D_80127bc0[i].hdr = p;
        D_80127bc0[i].phase = phase;
        spd = 2.0f;
        if (p->unk8 != 0) {
            spd = (f32)p->unk8;
        }
        D_80127bc0[i].speed = spd;
        if (spd > 8.0f) {
            D_80127bc0[i].speed = 8.0f;
        }
        D_80127bc0[i].off = off;
        D_80127bc0[i].count = p->count;
        D_80127bc0[i].unk8 = p->unk0;
        D_80127990.data[p->unk0 * 2] = off | 0x8000;
        for (j = 0; j < p->count; j++) {
            p->entries[(j * 2) | 1] = 0xFFFF;
        }
        off += 3 + j;
        p = (AnimHdr *)((u8 *)p + (j * 4 + 0xC));
        phase += 1.0f / 15.0f;
    }
    D_80127d10 = i;
}

void World_UpdateTexAnims(f32 arg0) {
    extern MapState_u5 D_80127990;
    extern AnimTrack_u5 D_80127bc0[];
    extern u8 D_80127d00[];

    u8 moved[4];
    s32 i, count;
    for (i = 0, count = 0; i < D_80127d10; i++) {
        AnimTrack_u5 *t = &D_80127bc0[D_80127d00[i]];
        u16 frame;

        t->fC += t->f10 * arg0;
        frame = (t->f4 + ((s32)t->fC % (s32)t->f6)) | 0x8000;
        if (count < 4) {
            if ((D_80127990.tiles[t->f8].f0 & 0x4000) && (D_80127990.tiles[t->f8].f0 & ~0x4000) != frame) {
                moved[count++] = i;
                D_80127990.tiles[t->f8].f0 = frame;
            }
        }
    }

    for (i = 0; i < count; i++) {
        s32 j;
        u8 saved = D_80127d00[moved[i]];
        for (j = moved[i]; j < D_80127d10 - 1; j++) {
            D_80127d00[j] = D_80127d00[j + 1];
        }
        D_80127d00[j] = saved;
    }
}
