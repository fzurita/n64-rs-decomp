/* Merged Pure-C TU: main/engine/game/space_skybox (10 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 r, g, b, a;
} ColorRGBA;
typedef struct {
    F5_PTR_CELL(u8) mips[8];
    F5_PTR_CELL(u8) pal;
    F5_PTR_CELL(char) name;
    s16 w;
    s16 h;
    u8 mipCount;
    u8 alphaPlaneShift;
    u16 flags;
    u8 pad30[4];
    s16 matFlags;
    f32 matScaleU;
    f32 matScaleV;
    s32 matBlendParam;
    s8 matAlphaMode;
    u8 pad45[3];
    char nameBuf[16];
    u8 pixels[0x1000];
    u8 palData[0x300];
    u8 pad1358[0x14];
} TempTexBuf;
typedef struct {
    u16 anim;
    u8 flags;
    s8 minY;
    s8 maxY;
    s8 h[25];
} TileRec;
typedef struct {
    F5_PTR_CELL(u16) grid;
    F5_PTR_CELL(TileRec) recs;
    F5_PTR_CELL(u16) cells;
    F5_PTR_CELL(u16) tcache;
    f32 scaleY;
    u8 pad14[0x24];
    u16 width;
    u16 height;
} WorldMap;
typedef struct {
    u16 prev;
    u16 next;
    u16 kind;
    u16 cell;
    F5_PTR_CELL(void) data;
} MapNode;
typedef struct {
    u16 prev;
    u16 next;
    u16 prevCopy;
    u16 nextCopy;
    u16 owner;
    u16 norm[5];
    u16 flags;
    u16 index;
    s16 x;
    s16 z;
    u16 anim;
    u16 mapNode;
    u8 pad20[16];
    u8 edgeLod[4];
    u8 lod;
    s8 colorShift;
    s16 morph[5];
    s16 samplesPerSide;
    s16 patchSize;
    F5_PTR_CELL(s8) heights;
    F5_PTR_CELL(ColorRGBA) colorsPtr;
    u16 material;
    s16 sortFlags;
    f32 midY;
    union {
        ColorRGBA colors[25];
        struct {
            u8 pad54[3];
            u8 bakedAlpha;
        } b;
    } c;
} CachedTile;
typedef struct {
    u16 prev;
    u16 next;
    u16 material;
    u16 texId;
    u16 codeIdx;
    u8 ready;
    u8 pad0B;
} TileTexSlot;
typedef struct {
    u8 pad0[20];
    F5_PTR_CELL(TileTexSlot) slot;
    u32 texId;
    u8 id;
    u8 pad1D[3];
} DmaReq;
typedef struct {
    u8 pad0[4];
    u16 matId;
    u16 palId;
    u16 pad8;
    s8 ready;
} TexInfo;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(TexInfo) info;
    s32 offset;
    u8 slot;
} ReqItem;

extern s32 g_TilePoolCount;
extern u16 g_CnormFreeCount;
extern s32 g_DynColorMax;
extern s32 g_CnormCount;
extern s32 g_TileTexCacheCount;
extern u16 g_TileTexCacheCountLo;
extern s32 g_TileTexFileHandle;
extern s32 g_data_drive;
extern u16 g_MapNodeFree;
extern s32 g_space_dust_expired_cnt;
extern F5_PTR_CELL(s16) cnorm_free;
extern F5_PTR_CELL(void) cnorm_pool;
extern F5_PTR_CELL(CachedTile) cached_tiles_pool;
extern F5_PTR_CELL(u8) tile_dcol_bufs[2];
extern F5_PTR_CELL(TileTexSlot) g_TileTexCacheSlots;
extern DmaReq g_TileTexCacheReqs[32];
extern u8 g_TileTexCacheReqBusy[32];
extern s32 g_TileTexCacheTask;
extern s32 g_GameThreadId;
extern WorldMap world_hmap;
extern F5_PTR_CELL(MapNode) map_nodes_pool;

extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern s32 engine_task_alloc(s32, s32, s32, void *);
extern s32 engine_task_start(s32);
extern u16 hal_MaterialCreateAuto(void *, void *, s32);
extern u16 hal_TexGetPalette(u16);
extern u32 get_palette_texel_cursor_gap(void);
extern s32 sprintf(char *, const char *, ...);
extern s32 drive_completion_release(s32, s32, void *, s32);
extern u8 gsys_UnloadResource(s32, s32);
extern s32 engine_task_destroy(s32);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);
extern ReqItem *drive_sync_wait_result(s32);
extern void *hal_MaterialLockTexels(u16);
extern s32 hal_MaterialUnlockTexels(u16, void *);
extern s32 *hal_PaletteLock(u16);
extern s32 hal_PaletteUnlock(u16, void *);
CachedTile *TileCache_GetOutside(s32 tileX, s32 tileZ);
void TileCache_Touch(CachedTile *t, f32 use);
void TileTexCache_WorkerThread(s32 *taskId);

void TileCache_Init(s32 poolCount) {
    s32 i;
    s32 j;
    s32 off;
    u8 *buf;
    CachedTile *t;

    F5_PTR_SET(cached_tiles_pool, CachedTile, (CachedTile *)heap_alloc(poolCount * sizeof(CachedTile), 0));
    g_TilePoolCount = poolCount;
    for (i = 0; i < poolCount; i++) {
        F5_PTR_GET(cached_tiles_pool, CachedTile)[i].index = i;
    }
    off = 5 * sizeof(CachedTile);
    for (i = 5; i < poolCount; i++) {
        t = (CachedTile *)((u8 *)F5_PTR_GET(cached_tiles_pool, CachedTile) + off);
        t->prev = i - 1;
        t->next = i + 1;
        t->mapNode = 0xFFFF;
        t->prevCopy = 0xFFFF;
        t->nextCopy = 0xFFFF;
        t->owner = 0xFFFF;
        F5_PTR_SET(t->colorsPtr, ColorRGBA, t->c.colors);
        t->colorShift = 0;
        t->sortFlags = 0;
        t->samplesPerSide = 5;
        t->patchSize = 0x80;
        for (j = 24; j >= 0; j--) {
            t->c.colors[j].a = 0xFF;
        }
        t->norm[4] = 0;
        t->norm[3] = 0;
        t->norm[2] = 0;
        t->norm[1] = 0;
        t->norm[0] = 0;
        off += sizeof(CachedTile);
    }
    if (((u32)off << 1) & 1U) { do { do { g_TilePoolCount = off; g_CnormCount = off; } while (0); } while (0); }
    F5_PTR_GET(cached_tiles_pool, CachedTile)[5].prev = 3;
    F5_PTR_GET(cached_tiles_pool, CachedTile)[poolCount - 1].next = 4;
    for (i = 0; i < 3; i++) {
        F5_PTR_GET(cached_tiles_pool, CachedTile)[i].next = 0xFFFF;
        F5_PTR_GET(cached_tiles_pool, CachedTile)[i].prev = 0xFFFF;
        F5_PTR_GET(cached_tiles_pool, CachedTile)[i].prevCopy = 0xFFFF;
        F5_PTR_GET(cached_tiles_pool, CachedTile)[i].nextCopy = 0xFFFF;
        F5_PTR_GET(cached_tiles_pool, CachedTile)[i].owner = 0xFFFF;
    }
    t = &F5_PTR_GET(cached_tiles_pool, CachedTile)[3];
    t->next = 5;
    F5_PTR_GET(cached_tiles_pool, CachedTile)[3].prev = 0xFFFF;
    t->prevCopy = 0xFFFF;
    t->nextCopy = 0xFFFF;
    t->owner = 0xFFFF;
    t = &F5_PTR_GET(cached_tiles_pool, CachedTile)[4];
    F5_PTR_GET(cached_tiles_pool, CachedTile)[4].prev = poolCount - 1;
    t->next = 0xFFFF;
    t->prevCopy = 0xFFFF;
    t->nextCopy = 0xFFFF;
    t->owner = 0xFFFF;
    g_CnormCount = poolCount * 2;
    F5_PTR_SET(cnorm_pool, void, heap_alloc((poolCount * 8 + g_CnormCount + 1) * 12, 0));
    F5_PTR_SET(cnorm_free, s16, (s16 *)heap_alloc(g_CnormCount * 2, 0));
    for (i = 0; i < g_CnormCount; i++) {
        F5_PTR_GET(cnorm_free, s16)[i] = i * 5 + 1;
    }
    g_CnormFreeCount = g_CnormCount;
    g_DynColorMax = poolCount / 10;
    buf = (u8 *)heap_alloc(g_DynColorMax * 200, 0);
    F5_PTR_SET(tile_dcol_bufs[0], u8, buf);
    F5_PTR_SET(tile_dcol_bufs[1], u8, buf + g_DynColorMax * 100);
}

void TileTexCache_Init(u32 reserveBytes) {
    s32 i;
    TempTexBuf *buf;

    g_TileTexCacheCount = ((get_palette_texel_cursor_gap() - reserveBytes) / 2112U) + 4;
    F5_PTR_SET(g_TileTexCacheSlots, TileTexSlot, (TileTexSlot *)heap_alloc(g_TileTexCacheCount * sizeof(TileTexSlot), 0));

    for (i = 5; i < g_TileTexCacheCount; i++) {
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].prev = i - 1;
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].next = i + 1;
    }

    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[5].prev = 3;
    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[g_TileTexCacheCount - 1].next = 4;

    for (i = 0; i < 3; i++) {
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].next = 0xFFFF;
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].prev = 0xFFFF;
    }

    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[3].prev = 0xFFFF;
    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[3].next = 5;
    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[4].prev = F5_BE_SUBWORD_U16(g_TileTexCacheCount, g_TileTexCacheCountLo) - 1;
    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[4].next = 0xFFFF;

    buf = (TempTexBuf *)heap_alloc(sizeof(TempTexBuf), 0);
    {
        u8 *p = (u8 *)buf + 0xFFF;
        for (i = 0xFFF; i >= 0; i--, p--) {
            p[0x58] = i;
        }
    }
    for (i = 0; i < 0x100; i++) {
        buf->palData[i * 3 + 0] = buf->palData[i * 3 + 1] = buf->palData[i * 3 + 2] = i * 16;
    }

    buf->matFlags = 1;
    buf->matAlphaMode = 1;
    buf->mipCount = 1;
    F5_PTR_SET(buf->mips[0], u8, buf->pixels);
    buf->h = 64;
    buf->w = 64;
    buf->flags = 16;
    F5_PTR_SET(buf->pal, u8, buf->palData);
    buf->matBlendParam = 0;
    F5_PTR_SET(buf->name, char, buf->nameBuf);
    buf->matScaleU = 0.2f;
    buf->matScaleV = 1.0f;

    for (i = 5; i < g_TileTexCacheCount; i++) {
        sprintf(buf->nameBuf, "ltex_cache_%d", i);
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].material = hal_MaterialCreateAuto(&buf->matFlags, buf, 0);
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].texId = hal_TexGetPalette(F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].material);
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].codeIdx = 0xFFFF;
    }

    heap_free(buf);
    g_TileTexFileHandle = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, "level/tex", 0);

    for (i = 0; i < 32; i++) {
        g_TileTexCacheReqBusy[i] = 0;
        g_TileTexCacheReqs[i].id = i;
    }

    g_TileTexCacheTask = engine_task_alloc(0x42, 0x800, 10, TileTexCache_WorkerThread);
    engine_task_start(g_TileTexCacheTask);
    get_palette_texel_cursor_gap();
}

void TileTexCache_Reset(void) {
    s32 i;

    for (i = 5; i < g_TileTexCacheCount; i++) {
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].prev = i - 1;
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].next = i + 1;
    }
    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[5].prev = 3;
    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[g_TileTexCacheCount - 1].next = 4;
    for (i = 0; i < 3; i++) {
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].next = 0xFFFF;
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].prev = 0xFFFF;
    }
    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[3].prev = 0xFFFF;
    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[3].next = 5;
    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[4].prev = g_TileTexCacheCount - 1;
    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[4].next = 0xFFFF;
}

void *TileCache_Get(s32 tileX, s32 tileZ, s32 returnCached) {
    s32 cellIdx;
    u16 head;

    if (tileX < 0 || tileX >= world_hmap.width || tileZ < 0 || tileZ >= world_hmap.height) {
        return TileCache_GetOutside(tileX, tileZ);
    }

    cellIdx = tileX + tileZ * world_hmap.width;
    head = F5_PTR_GET(world_hmap.cells, u16)[cellIdx];
    {
        u32 h = head;
        if (h != 0xFFFF) {
            if ((head & 0x8000) && returnCached != 0) {
                return F5_PTR_GET(F5_PTR_GET(map_nodes_pool, MapNode)[h & 0x7FFF].data, void);
            }
        }
    }

    if ((F5_PTR_GET(world_hmap.grid, u16)[cellIdx] & 0x1FFF) == 0xFFFF) {
        return NULL;
    }

    {
        CachedTile *tile = &F5_PTR_GET(cached_tiles_pool, CachedTile)[F5_PTR_GET(cached_tiles_pool, CachedTile)[3].next];
        while (tile->nextCopy != 0xFFFF && tile->owner == 0xFFFF) {
            tile = &F5_PTR_GET(cached_tiles_pool, CachedTile)[tile->next];
        }

        if (tile->index == 4 || g_MapNodeFree == 0xFFFF) {
            return NULL;
        }

        if (tile->mapNode != 0xFFFF) {
            if (tile->flags & 0x20) {
                if (tile->prevCopy != 0xFFFF) {
                    u16 prevCopyIdx = tile->prevCopy;
                    F5_PTR_GET(cached_tiles_pool, CachedTile)[prevCopyIdx].nextCopy = tile->nextCopy;
                }
                if (tile->nextCopy != 0xFFFF) {
                    u16 nextCopyIdx = tile->nextCopy;
                    F5_PTR_GET(cached_tiles_pool, CachedTile)[nextCopyIdx].prevCopy = tile->prevCopy;
                }
                for (head = 0; head < 5; head++) {
                    tile->norm[head] = 0;
                }
            } else {
                head = tile->mapNode;

                if (F5_PTR_GET(map_nodes_pool, MapNode)[head].prev != 0xFFFF) {
                    F5_PTR_GET(map_nodes_pool, MapNode)[F5_PTR_GET(map_nodes_pool, MapNode)[head].prev].next = F5_PTR_GET(map_nodes_pool, MapNode)[head].next;
                } else {
                    F5_PTR_GET(world_hmap.cells, u16)[tile->x + tile->z * world_hmap.width] = F5_PTR_GET(map_nodes_pool, MapNode)[head].next;
                }
                if (F5_PTR_GET(map_nodes_pool, MapNode)[head].next != 0xFFFF) {
                    F5_PTR_GET(map_nodes_pool, MapNode)[F5_PTR_GET(map_nodes_pool, MapNode)[head].next].prev = F5_PTR_GET(map_nodes_pool, MapNode)[head].prev;
                }
                F5_PTR_GET(map_nodes_pool, MapNode)[g_MapNodeFree].prev = head;
                F5_PTR_GET(map_nodes_pool, MapNode)[head].next = g_MapNodeFree;
                g_MapNodeFree = head;

                if (!(tile->flags & 0x40)) {
                    for (head = 0; tile->norm[head] != 0 && head < 5; head++) {
                        F5_PTR_GET(cnorm_free, s16)[g_CnormFreeCount++] = tile->norm[head];
                        tile->norm[head] = 0;
                    }
                } else {
                    for (head = 0; head < 5; head++) {
                        tile->norm[head] = 0;
                    }
                }
            }
            tile->mapNode = 0xFFFF;
        }

        tile->x = tileX;
        tile->z = tileZ;
        {
            TileRec *ti = &F5_PTR_GET(world_hmap.recs, TileRec)[F5_PTR_GET(world_hmap.grid, u16)[cellIdx] & 0x1FFF];
            tile->midY = ((f32)ti->minY + (f32)(ti->maxY - ti->minY) * 0.5f) * world_hmap.scaleY * 0.00390625f * 0.5f;
            tile->flags = 3;
        }
        return tile;
    }
}

#define CLAMP_X(x) ((x) < 0 ? 0 : ((x) >= world_hmap.width ? world_hmap.width - 1 : (x)))
#define CLAMP_Y(y) ((y) < 0 ? 0 : ((y) >= world_hmap.height ? world_hmap.height - 1 : (y)))
CachedTile *TileCache_GetOutside(s32 tileX, s32 tileZ) {
    s32 x;
    s32 y;
    CachedTile *base;
    u16 tile;
    u32 t32;

    if (tileX < 0) {
        x = 0;
        y = CLAMP_Y(tileZ);
    } else if (tileX >= world_hmap.width) {
        x = world_hmap.width - 1;
        y = CLAMP_Y(tileZ);
    } else if (tileZ < 0) {
        x = CLAMP_X(tileX);
        y = 0;
    } else {
        x = CLAMP_X(tileX);
        y = world_hmap.height - 1;
    }

    tile = F5_PTR_GET(world_hmap.cells, u16)[x + y * world_hmap.width];
    t32 = tile;
    if (t32 != 0xFFFF && (tile & 0x8000)) {
        u16 idx;
        CachedTile *cur;

        base = F5_PTR_GET(F5_PTR_GET(map_nodes_pool, MapNode)[t32 & 0x7FFF].data, CachedTile);
        idx = base->nextCopy;

        while (idx != 0xFFFF) {
            cur = &F5_PTR_GET(cached_tiles_pool, CachedTile)[idx];
            if (cur->x == tileX && cur->z == tileZ) {
                break;
            }
            idx = cur->nextCopy;
        }
        if (idx != 0xFFFF) {
            return cur;
        }

        if (((u32)base << 1) & 1U) { do { do { base->prev = 0; base->next = 0; } while (0); } while (0); }
        TileCache_Touch(base, 1.0f);
        cur = TileCache_Get(x, y, 0);
        if (cur != NULL) {
            cur->x = tileX;
            cur->z = tileZ;
            cur->flags |= 0x20;
            if ((cur->nextCopy = base->nextCopy) != 0xFFFF) {
                F5_PTR_GET(cached_tiles_pool, CachedTile)[base->nextCopy].prevCopy = cur->index;
            }
            cur->owner = base->index;
            cur->prevCopy = cur->owner;
            base->nextCopy = cur->index;
            if (((u32)cur << 1) & 1U) { cur->prev = 0; }
            return cur;
        }
        return NULL;
    } else {
        base = TileCache_Get(x, y, 1);
        if (base != NULL) {
            if (((u32)base << 1) & 1U) { do { do { base->prev = 0; base->next = 0; } while (0); } while (0); }
        TileCache_Touch(base, 1.0f);
            return TileCache_GetOutside(tileX, tileZ);
        }
        return NULL;
    }
}

void TileCache_Touch(CachedTile *t, f32 use) {
    u32 cell;
    u16 n;
    if (use < 0.8f && (t->prev == 3 || use < 0.5f)) {
        return;
    }

    if (t->mapNode != 0xFFFF) {
        if (t->next != 0xFFFF) {
            F5_PTR_GET(cached_tiles_pool, CachedTile)[t->next].prev = t->prev;
        }
        F5_PTR_GET(cached_tiles_pool, CachedTile)[t->prev].next = t->next;
        t->next = F5_PTR_GET(cached_tiles_pool, CachedTile)[0].next;
        if (t->next != 0xFFFF) {
            F5_PTR_GET(cached_tiles_pool, CachedTile)[t->next].prev = t->index;
        }
        t->prev = 0;
        F5_PTR_GET(cached_tiles_pool, CachedTile)[0].next = t->index;
        if (t->flags & 0x20) {
            TileCache_Touch(&F5_PTR_GET(cached_tiles_pool, CachedTile)[t->owner], 1.0f);
        }
    } else {
        TileRec *rec;
        cell = t->x + t->z * world_hmap.width;
        n = g_MapNodeFree;

        F5_PTR_GET(cached_tiles_pool, CachedTile)[t->next].prev = t->prev;
        F5_PTR_GET(cached_tiles_pool, CachedTile)[t->prev].next = t->next;
        t->next = F5_PTR_GET(cached_tiles_pool, CachedTile)[0].next;
        if (t->next != 0xFFFF) {
            F5_PTR_GET(cached_tiles_pool, CachedTile)[t->next].prev = t->index;
        }
        t->prev = 0;
        F5_PTR_GET(cached_tiles_pool, CachedTile)[0].next = t->index;

        if (t->flags & 0x20) {
            CachedTile *owner = &F5_PTR_GET(cached_tiles_pool, CachedTile)[t->owner];
            cell = owner->x + owner->z * world_hmap.width;
            t->mapNode = owner->mapNode;
            TileCache_Touch(owner, 1.0f);
        } else {
            u16 next;
            t->owner = 0xFFFF;
            t->nextCopy = 0xFFFF;
            t->prevCopy = 0xFFFF;
            next = F5_PTR_GET(map_nodes_pool, MapNode)[n].next;
            if (next != 0xFFFF) {
                F5_PTR_GET(map_nodes_pool, MapNode)[next].prev = F5_PTR_GET(map_nodes_pool, MapNode)[n].prev;
            }
            next = F5_PTR_GET(map_nodes_pool, MapNode)[n].prev;
            if (next != 0xFFFF) {
                F5_PTR_GET(map_nodes_pool, MapNode)[next].next = F5_PTR_GET(map_nodes_pool, MapNode)[n].next;
            } else {
                g_MapNodeFree = F5_PTR_GET(map_nodes_pool, MapNode)[n].next;
            }
            F5_PTR_GET(map_nodes_pool, MapNode)[n].next = F5_PTR_GET(world_hmap.cells, u16)[cell];
            if (F5_PTR_GET(map_nodes_pool, MapNode)[n].next != 0xFFFF) {
                F5_PTR_GET(map_nodes_pool, MapNode)[F5_PTR_GET(world_hmap.cells, u16)[cell]].prev = n;
            }
            F5_PTR_GET(map_nodes_pool, MapNode)[n].prev = 0xFFFF;
            F5_PTR_GET(map_nodes_pool, MapNode)[n].kind = 0;
            do { do { F5_PTR_GET(map_nodes_pool, MapNode)[n].cell = (u16)cell; } while (0); } while (0);
            F5_PTR_GET(world_hmap.cells, u16)[cell] = n | 0x8000;
            F5_PTR_SET(F5_PTR_GET(map_nodes_pool, MapNode)[n].data, void, t);
            t->mapNode = n;
        }

        rec = &F5_PTR_GET(world_hmap.recs, TileRec)[F5_PTR_GET(world_hmap.grid, u16)[cell] & 0x1FFF];
        if (F5_PTR_GET(world_hmap.grid, u16)[cell] & 0x8000) {
            t->flags |= 4;
        }
        if (F5_PTR_GET(world_hmap.grid, u16)[cell] & 0x4000) {
            t->flags |= 8;
        }
        if (rec->flags & 8) {
            t->flags |= 0x40;
        }
        if (rec->flags & 0x10) {
            t->flags |= 0x80;
        }
        t->lod = 0;
        t->edgeLod[3] = 0;
        t->edgeLod[2] = 0;
        t->edgeLod[1] = 0;
        t->edgeLod[0] = 0;
        t->morph[4] = 0;
        t->morph[3] = 0;
        t->morph[2] = 0;
        t->morph[1] = 0;
        t->morph[0] = 0;
        F5_PTR_SET(t->heights, s8, rec->h);
        t->c.b.bakedAlpha = 1;
        t->material = 0;
        t->anim = rec->anim;
    }

    {
        u16 anim = t->anim;
        u32 anim2 = anim * 2;
        if (anim != 0xFFFF) {
            u16 slotIdx;
            TileTexSlot *s;
            n = anim2;
        if (F5_PTR_GET(world_hmap.tcache, u16)[n] & 0x8000) {
            if (anim2 & 1) {
                u32 q0 = t->flags;
                u32 q1 = t->index;
                do {
                    if (q0 != 0xFFFF && q1 != 0xFFFF) {
                        F5_PTR_GET(world_hmap.tcache, u16)[n] = (u16)(F5_PTR_GET(world_hmap.tcache, u16)[n] + q0 + q1 + (anim2 ^ (anim2 >> 1) ^ (anim2 >> 2) ^ (anim2 >> 3) ^ (anim2 >> 4)));
                    }
                } while (0);
                return;
            }
            F5_PTR_GET(world_hmap.tcache, u16)[n] |= 0x4000;
            n = (F5_PTR_GET(world_hmap.tcache, u16)[n] & 0x3FFF) * 2;
            if (F5_PTR_GET(world_hmap.tcache, u16)[n | 1] != 0xFFFF) {
                s = &F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[F5_PTR_GET(world_hmap.tcache, u16)[n | 1] & 0x3FFF];
                if (s->ready != 0) {
                    do { F5_PTR_GET(world_hmap.tcache, u16)[(t->anim * 2) | 1] = s->material; } while (0);
                }
            }
        }
        slotIdx = F5_PTR_GET(world_hmap.tcache, u16)[n | 1];
        if (slotIdx != 0xFFFF) {
            s = &F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[slotIdx & ~0xC000];
            if (s->ready != 0) {
                if (s->next != 0xFFFF) {
                    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[s->next].prev = s->prev;
                }
                F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[s->prev].next = s->next;
                s->next = F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[0].next;
                if (s->next != 0xFFFF) {
                    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[s->next].prev = slotIdx;
                }
                s->prev = 0;
                F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[0].next = slotIdx;
                t->material = s->material;
            }
        } else {
            u16 victimIdx;
            cell = 0;
            while (cell < 32 && g_TileTexCacheReqBusy[cell] != 0) {
                cell++;
            }
            victimIdx = F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[3].next;
            if (victimIdx != 4 && cell < 32) {
                s = &F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[victimIdx];
                F5_PTR_GET(world_hmap.tcache, u16)[n | 1] = victimIdx;
                if (s->codeIdx != 0xFFFF) {
                    F5_PTR_GET(world_hmap.tcache, u16)[s->codeIdx | 1] = 0xFFFF;
                }
                F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[s->next].prev = s->prev;
                F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[s->prev].next = s->next;
                s->next = F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[0].next;
                if (s->next != 0xFFFF) {
                    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[s->next].prev = victimIdx;
                }
                s->prev = 0;
                F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[0].next = victimIdx;
                s->codeIdx = n;
                s->ready = 0;
                g_TileTexCacheReqBusy[cell] = 1;
                F5_PTR_SET(g_TileTexCacheReqs[cell].slot, TileTexSlot, s);
                g_TileTexCacheReqs[cell].texId = F5_PTR_GET(world_hmap.tcache, u16)[s->codeIdx];
                drive_completion_release(g_GameThreadId, g_TileTexCacheTask, &g_TileTexCacheReqs[cell], 0);
                g_space_dust_expired_cnt++;
            }
        }
    }
    }
}

void TileCache_Age(void) {
    u16 id;
    s32 i;

    id = F5_PTR_GET(cached_tiles_pool, CachedTile)[2].next;
    if (id != 0xFFFF) {
        F5_PTR_GET(cached_tiles_pool, CachedTile)[id].prev = F5_PTR_GET(cached_tiles_pool, CachedTile)[4].prev;
        F5_PTR_GET(cached_tiles_pool, CachedTile)[F5_PTR_GET(cached_tiles_pool, CachedTile)[4].prev].next = id;
        while (F5_PTR_GET(cached_tiles_pool, CachedTile)[id].next != 0xFFFF) {
            id = F5_PTR_GET(cached_tiles_pool, CachedTile)[id].next;
        }
        F5_PTR_GET(cached_tiles_pool, CachedTile)[id].next = 4;
        F5_PTR_GET(cached_tiles_pool, CachedTile)[4].prev = id;
    }
    for (i = 2; i > 0; i--) {
        F5_PTR_GET(cached_tiles_pool, CachedTile)[i].next = F5_PTR_GET(cached_tiles_pool, CachedTile)[i - 1].next;
        if (F5_PTR_GET(cached_tiles_pool, CachedTile)[i].next != 0xFFFF) {
            F5_PTR_GET(cached_tiles_pool, CachedTile)[F5_PTR_GET(cached_tiles_pool, CachedTile)[i].next].prev = i;
        }
    }
    F5_PTR_GET(cached_tiles_pool, CachedTile)[0].next = 0xFFFF;

    id = F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[2].next;
    if (id != 0xFFFF) {
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[id].prev = F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[4].prev;
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[4].prev].next = id;
        while (F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[id].next != 0xFFFF) {
            id = F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[id].next;
        }
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[id].next = 4;
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[4].prev = id;
    }
    for (i = 2; i > 0; i--) {
        F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].next = F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i - 1].next;
        if (F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].next != 0xFFFF) {
            F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[i].next].prev = i;
        }
    }
    F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot)[0].next = 0xFFFF;
}

void TileCache_Free(void) {
    heap_free(F5_PTR_GET(cached_tiles_pool, CachedTile));
    heap_free(F5_PTR_GET(cnorm_pool, void));
    heap_free(F5_PTR_GET(cnorm_free, s16));
    heap_free(F5_PTR_GET(tile_dcol_bufs[0], u8));
}

void TileTexCache_Free(void) {
    heap_free(F5_PTR_GET(g_TileTexCacheSlots, TileTexSlot));
    engine_task_destroy(g_TileTexCacheTask);
    gsys_UnloadResource(g_GameThreadId, g_TileTexFileHandle);
}

void TileTexCache_WorkerThread(s32 *taskId) {
    while (1) {
        ReqItem *req = drive_sync_wait_result(*taskId);
        s32 *buf1 = (s32 *)hal_MaterialLockTexels(F5_PTR_GET(req->info, TexInfo)->matId);
        s32 *buf2 = hal_PaletteLock(F5_PTR_GET(req->info, TexInfo)->palId);
        s32 i;
        s32 sz = 0x820;

        drive_ring_post_read(*taskId, 0, g_TileTexFileHandle, req->offset * 0x820, sz, buf1);
        for (i = 0; i < 8; i++) {
            buf2[i] = buf1[0x200 + i];
        }
        hal_MaterialUnlockTexels(F5_PTR_GET(req->info, TexInfo)->matId, buf1);
        hal_PaletteUnlock(F5_PTR_GET(req->info, TexInfo)->palId, buf2);
        F5_PTR_GET(req->info, TexInfo)->ready = 1;
        g_TileTexCacheReqBusy[req->slot] = 0;
    }
}
