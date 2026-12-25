/* Merged Pure-C TU: main/engine/terrain/tile_lighting (12 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"
#include "f5_fpu_intrinsics.h"

enum {
    DLIGHT_MSG_SET = 0x1000
};

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;
typedef struct {
    u16 anim;
    u8 flags;
    s8 minH;
    s8 maxH;
    s8 h[25];
} TileRec;
typedef struct {
    f32 r;
    f32 g;
    f32 b;
    u8 type;
    u8 negative;
    u8 isBox;
    u8 padF;
    Vec3f pos;
    f32 radius;
} TileLight;
typedef struct {
    F5_PTR_CELL(u16) tiles;
    F5_PTR_CELL(TileRec) recs;
    F5_PTR_CELL(u16) cellHeads;
    u32 tcache;
    f32 heightScale;
    Vec3f origin;
    u8 pad20[0x18];
    u16 width;
    u16 height;
    f32 ambR;
    f32 ambG;
    f32 ambB;
    F5_PTR_CELL(TileLight) sun;
} WorldMap;
typedef struct {
    u16 prev;
    u16 next;
    u16 kind;
    u16 cell;
    F5_PTR_CELL(void) ptr;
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
    s16 tx;
    s16 tz;
    u16 anim;
    u16 mapNode;
    u8 pad20[0x10];
    u8 lod;
    u8 pad31[0x13];
    F5_PTR_CELL(s8) heights;
    F5_PTR_CELL(Color4) colorPtr;
    u8 pad4C[8];
    Color4 colors[25];
} CachedTile;
typedef struct {
    Vec3f pos;
    f32 radius;
    u16 flags;
    u16 pad12;
    union {
        F5_PTR_CELL(Color4) palette;
        Color4 color;
    } c;
    u8 startIdx;
    u8 endIdx;
    u16 pad1A;
    f32 speed;
} LightParams;
typedef struct {
    Vec3f color;
    u8 type;
    u8 padD;
    u8 isBox;
    u8 padF;
    Vec3f pos;
    f32 radius;
    u16 nodes[64];
    u32 flags;
    F5_PTR_CELL(Color4) palette;
    u8 startIdx;
    u8 endIdx;
    u16 padAA;
    f32 speed;
    f32 frame;
} LightVars;
typedef struct {
    u32 pad0;
    F5_PTR_CELL(LightVars) vars;
    u8 pad8[0xE];
    u16 id;
} GameObj;

typedef Color4 TileColorRow[25];

extern F5_PTR_CELL(u16) cnorm_free;
extern u16 g_CnormFreeCount;
extern F5_PTR_CELL(Vec3f) cnorm_pool;
extern u16 g_MapNodeFree;
extern F5_PTR_CELL(TileColorRow) g_DynColorBuf;
extern s32 g_DynColorFree;
extern u16 g_ObjListLights;
extern F5_PTR_CELL(CachedTile) cached_tiles_pool;
extern WorldMap world_hmap;
extern F5_PTR_CELL(MapNode) map_nodes_pool;

extern u16 actor_list_add(u16, void *);
extern void actor_destroy(u16);
extern Color4 *Water_TileLevel(CachedTile *);

s32 TileNorm_Reclaim(void) {
    CachedTile *cur = &F5_PTR_GET(cached_tiles_pool, CachedTile)[F5_PTR_GET(cached_tiles_pool, CachedTile)[3].next];

    while (g_CnormFreeCount < 10) {
        if (cur->index == 4) {
            return 0;
        }
        if ((cur->nextCopy == 0xFFFF || cur->owner != 0xFFFF) && !(cur->flags & 0x40) && cur->norm[0] != 0) {
            s32 i;
            for (i = 0; cur->norm[i] != 0; i++) {
                if (i >= 5) {
                    break;
                }
                F5_PTR_GET(cnorm_free, u16)[g_CnormFreeCount++] = cur->norm[i];
                cur->norm[i] = 0;
            }
            cur->flags |= 3;
        }
        cur = &F5_PTR_GET(cached_tiles_pool, CachedTile)[cur->next];
    }
    return 1;
}

void TileNorm_Corners(CachedTile *arg0, WorldMap *arg1) {
    s32 cell = arg0->tx + arg0->tz * arg1->width;
    s8 *center = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cell] & 0x1FFF].h;
    f32 ny = 256.0f / arg1->heightScale;

    if (arg0->norm[0] == 0) {
        if (g_CnormFreeCount == 0 && !TileNorm_Reclaim()) {
            return;
        }
        arg0->norm[0] = F5_PTR_GET(cnorm_free, u16)[--g_CnormFreeCount];
    }

    {
        Vec3f *out = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[0]];
        s8 *left;
        s8 *right;
        s8 *up;
        s8 *down;
        f32 ny2;
        f32 dx;
        f32 dz;
        f32 len;

        if (arg0->tx > 0) {
            left = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cell - 1] & 0x1FFF].h;
        } else {
            left = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cell] & 0x1FFF].h;
        }
        if (arg0->tx < arg1->width - 1) {
            right = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cell + 1] & 0x1FFF].h;
        } else {
            right = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cell] & 0x1FFF].h;
        }
        if (arg0->tz > 0) {
            up = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cell - arg1->width] & 0x1FFF].h;
        } else {
            up = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cell] & 0x1FFF].h;
        }
        if (arg0->tz < arg1->height - 1) {
            down = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cell + arg1->width] & 0x1FFF].h;
        } else {
            down = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cell] & 0x1FFF].h;
        }

        ny2 = ny * ny;

        dx = (f32)(left[3] - center[1]);
        dz = (f32)(up[15] - center[5]);
        len = sqrtf(dx * dx + ny2 + dz * dz);
        out[0].x = dx / len;
        out[0].y = ny / len;
        out[0].z = dz / len;

        dx = (f32)(center[3] - right[1]);
        dz = (f32)(up[19] - center[9]);
        len = sqrtf(dx * dx + ny2 + dz * dz);
        out[1].x = dx / len;
        out[1].y = ny / len;
        out[1].z = dz / len;

        dx = (f32)(left[23] - center[21]);
        dz = (f32)(center[15] - down[5]);
        len = sqrtf(dx * dx + ny2 + dz * dz);
        out[2].x = dx / len;
        out[2].y = ny / len;
        out[2].z = dz / len;

        dx = (f32)(center[23] - right[21]);
        dz = (f32)(center[19] - down[9]);
        len = sqrtf(dx * dx + ny2 + dz * dz);
        out[3].x = dx / len;
        out[3].y = ny / len;
        out[3].z = dz / len;

        arg0->flags = (arg0->flags & ~3) | 2;
    }
}

void TileNorm_Middles(CachedTile *arg0, WorldMap *arg1) {
    s32 cellIdx = arg0->tx + arg0->tz * arg1->width;
    s8 *center = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx] & 0x1FFF].h;
    f32 dy = 256.0f / arg1->heightScale;
    Vec3f *out;
    s8 *left;
    s8 *right;
    s8 *up;
    s8 *down;
    f32 dy2;
    f32 nx;
    f32 nz;
    f32 len;

    if (arg0->norm[1] == 0) {
        if (g_CnormFreeCount == 0 && TileNorm_Reclaim() == 0) {
            return;
        }
        arg0->norm[1] = F5_PTR_GET(cnorm_free, u16)[--g_CnormFreeCount];
    }

    out = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[1]];
    if (arg0->tx > 0) {
        left = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx - 1] & 0x1FFF].h;
    } else {
        left = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx] & 0x1FFF].h;
    }
    if (arg0->tx < arg1->width - 1) {
        right = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx + 1] & 0x1FFF].h;
    } else {
        right = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx] & 0x1FFF].h;
    }
    if (arg0->tz > 0) {
        up = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx - arg1->width] & 0x1FFF].h;
    } else {
        up = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx] & 0x1FFF].h;
    }
    if (arg0->tz < arg1->height - 1) {
        down = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx + arg1->width] & 0x1FFF].h;
    } else {
        down = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx] & 0x1FFF].h;
    }

    dy2 = dy * dy;

    nx = (f32)(center[1] - center[3]);
    nz = (f32)(up[17] - center[7]);
    len = sqrtf(nx * nx + dy2 + nz * nz);
    out[0].x = nx / len;
    out[0].y = dy / len;
    out[0].z = nz / len;

    nx = (f32)(left[13] - center[11]);
    nz = (f32)(center[5] - center[15]);
    len = sqrtf(nx * nx + dy2 + nz * nz);
    out[1].x = nx / len;
    out[1].y = dy / len;
    out[1].z = nz / len;

    nx = (f32)(center[11] - center[13]);
    nz = (f32)(center[7] - center[17]);
    len = sqrtf(nx * nx + dy2 + nz * nz);
    out[2].x = nx / len;
    out[2].y = dy / len;
    out[2].z = nz / len;

    nx = (f32)(center[13] - right[11]);
    nz = (f32)(center[9] - center[19]);
    len = sqrtf(nx * nx + dy2 + nz * nz);
    out[3].x = nx / len;
    out[3].y = dy / len;
    out[3].z = nz / len;

    nx = (f32)(center[21] - center[23]);
    nz = (f32)(center[17] - down[7]);
    len = sqrtf(nx * nx + dy2 + nz * nz);
    out[4].x = nx / len;
    out[4].y = dy / len;
    out[4].z = nz / len;

    arg0->flags = (arg0->flags & 0xFFFC) | 1;
}

void TileNorm_Rest(CachedTile *arg0, WorldMap *arg1) {
    s32 cellIdx = arg0->tx + arg0->tz * arg1->width;
    s8 *center = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx] & 0x1FFF].h;
    f32 dy = 256.0f / arg1->heightScale;
    s8 *left;
    s8 *right;
    s8 *up;
    s8 *down;
    Vec3f *out;
    s32 i;
    f32 nx;
    f32 nz;
    f32 len;

    if (arg0->norm[2] == 0) {
        if (g_CnormFreeCount < 3 && TileNorm_Reclaim() == 0) {
            return;
        }
        arg0->norm[2] = F5_PTR_GET(cnorm_free, u16)[--g_CnormFreeCount];
        arg0->norm[3] = F5_PTR_GET(cnorm_free, u16)[--g_CnormFreeCount];
        arg0->norm[4] = F5_PTR_GET(cnorm_free, u16)[--g_CnormFreeCount];
    }

    if (arg0->tx > 0) {
        left = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx - 1] & 0x1FFF].h;
    } else {
        left = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx] & 0x1FFF].h;
    }
    if (arg0->tx < arg1->width - 1) {
        right = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx + 1] & 0x1FFF].h;
    } else {
        right = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx] & 0x1FFF].h;
    }
    if (arg0->tz > 0) {
        up = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx - arg1->width] & 0x1FFF].h;
    } else {
        up = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx] & 0x1FFF].h;
    }
    if (arg0->tz < arg1->height - 1) {
        down = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx + arg1->width] & 0x1FFF].h;
    } else {
        down = F5_PTR_GET(arg1->recs, TileRec)[F5_PTR_GET(arg1->tiles, u16)[cellIdx] & 0x1FFF].h;
    }

    out = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[2]];
    nx = (f32)(left[8] - center[6]);
    nz = (f32)(center[0] - center[10]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[0].x = nx / len;
    out[0].y = dy / len;
    out[0].z = nz / len;

    for (i = 1; i < 4; i++) {
        nx = (f32)(center[i + 4] - center[i + 6]);
        nz = (f32)(center[i] - center[i + 10]);
        len = sqrtf(nx * nx + dy * dy + nz * nz);
        out[i].x = nx / len;
        out[i].y = dy / len;
        out[i].z = nz / len;
    }

    nx = (f32)(center[8] - right[6]);
    nz = (f32)(center[4] - center[14]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[4].x = nx / len;
    out[4].y = dy / len;
    out[4].z = nz / len;

    out = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[3]];
    nx = (f32)(left[18] - center[16]);
    nz = (f32)(center[10] - center[20]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[0].x = nx / len;
    out[0].y = dy / len;
    out[0].z = nz / len;

    for (i = 1; i < 4; i++) {
        nx = (f32)(center[i + 14] - center[i + 16]);
        nz = (f32)(center[i + 10] - center[i + 20]);
        len = sqrtf(nx * nx + dy * dy + nz * nz);
        out[i].x = nx / len;
        out[i].y = dy / len;
        out[i].z = nz / len;
    }

    nx = (f32)(center[18] - right[16]);
    nz = (f32)(center[14] - center[24]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[4].x = nx / len;
    out[4].y = dy / len;
    out[4].z = nz / len;

    out = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[4]];
    nx = (f32)(center[0] - center[2]);
    nz = (f32)(up[16] - center[6]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[0].x = nx / len;
    out[0].y = dy / len;
    out[0].z = nz / len;

    nx = (f32)(center[2] - center[4]);
    nz = (f32)(up[18] - center[8]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[1].x = nx / len;
    out[1].y = dy / len;
    out[1].z = nz / len;

    nx = (f32)(center[10] - center[12]);
    nz = (f32)(center[6] - center[16]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[2].x = nx / len;
    out[2].y = dy / len;
    out[2].z = nz / len;

    nx = (f32)(center[12] - center[14]);
    nz = (f32)(center[8] - center[18]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[3].x = nx / len;
    out[3].y = dy / len;
    out[3].z = nz / len;

    nx = (f32)(center[20] - center[22]);
    nz = (f32)(center[16] - down[6]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[4].x = nx / len;
    out[4].y = dy / len;
    out[4].z = nz / len;

    out = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[0]];
    nx = (f32)(center[22] - center[24]);
    nz = (f32)(center[18] - down[8]);
    len = sqrtf(nx * nx + dy * dy + nz * nz);
    out[4].x = nx / len;
    out[4].y = dy / len;
    out[4].z = nz / len;

    arg0->flags &= 0xFFFC;
}

void TileLight_BakeVertex(Color4 *arg0, Vec3f *arg1, TileLight **arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 r;
    f32 g;
    f32 b;
    f32 dist2;
    f32 atten;
    TileLight *light;

    atten = arg1->x * F5_PTR_GET(world_hmap.sun, TileLight)->pos.x + arg1->y * F5_PTR_GET(world_hmap.sun, TileLight)->pos.y + arg1->z * F5_PTR_GET(world_hmap.sun, TileLight)->pos.z;
    if (atten > 0.0f) {
        r = world_hmap.ambR + F5_PTR_GET(world_hmap.sun, TileLight)->r * atten;
        g = world_hmap.ambG + F5_PTR_GET(world_hmap.sun, TileLight)->g * atten;
        b = world_hmap.ambB + F5_PTR_GET(world_hmap.sun, TileLight)->b * atten;
    } else {
        r = world_hmap.ambR;
        g = world_hmap.ambG;
        b = world_hmap.ambB;
    }

    while ((light = *arg2++) != NULL) {
        if (light->isBox != 0) {
            dist2 = arg3 - light->pos.x;
            if (dist2 < 0.0f) {
                dist2 = -dist2;
            }
            atten = arg5 - light->pos.z;
            if (atten < 0.0f) {
                atten = -atten;
            }
            {
                f32 rad = light->radius;
                if (dist2 >= rad || atten >= rad) {
                    continue;
                }
                {
                    f32 t = (dist2 > atten) ? (dist2 / rad) : (atten / rad);
                    atten = sqrtf(1.0f - t);
                    if (((u32)light << 1) & 1U) {
                        f32 *q = (f32 *)arg1;
                        f32 z0 = q[0];
                        atten = (z0 + rad) + atten;
                    }
                    goto apply_atten;
                }
            }
        } else {
            f32 d;
            dist2 = arg3 - light->pos.x;
            atten = arg1->x * dist2;
            dist2 = dist2 * dist2;
            d = arg4 - light->pos.y;
            atten += arg1->y * d;
            dist2 += d * d;
            d = arg5 - light->pos.z;
            atten += arg1->z * d;
            dist2 += d * d;
            if (atten > 0.01f && dist2 < light->radius * light->radius) {
                if (dist2 < 0.0001f) {
                    r += light->r;
                    g += light->g;
                    b += light->b;
                } else {
                    atten = atten * ((1.0f / sqrtf(dist2)) - (1.0f / light->radius));
                apply_atten:
                    r += light->r * atten;
                    g += light->g * atten;
                    b += light->b * atten;
                }
            }
        }
    }

    if (r >= 256.0f) {
        arg0->r = 0xFF;
    } else if (r < 0.0f) {
        arg0->r = 0;
    } else {
        arg0->r = (u8)r;
    }
    if (g >= 256.0f) {
        arg0->g = 0xFF;
    } else if (g < 0.0f) {
        arg0->g = 0;
    } else {
        arg0->g = (u8)g;
    }
    if (b >= 256.0f) {
        arg0->b = 0xFF;
    } else if (b < 0.0f) {
        arg0->b = 0;
    } else {
        arg0->b = (u8)b;
    }
}

void TileLight_Bake(CachedTile *arg0) {
    TileLight *lights[10];
    u16 idx;
    s32 count = 0;
    s8 *h;
    f32 baseX;
    f32 baseZ;
    f32 scaleY;
    Vec3f *norm;

    if (F5_PTR_GET(world_hmap.cellHeads, u16) != NULL) {
        idx = F5_PTR_GET(world_hmap.cellHeads, u16)[arg0->tx + arg0->tz * world_hmap.width];
        if (idx != 0xFFFF) {
            idx = F5_PTR_GET(map_nodes_pool, MapNode)[idx & 0x7FFF].next;
            if (idx != 0xFFFF) {
                do {
                    if (F5_PTR_GET(map_nodes_pool, MapNode)[idx].kind == 2) {
                        lights[count++] = F5_PTR_GET(F5_PTR_GET(map_nodes_pool, MapNode)[idx].ptr, TileLight);
                    }
                    if (count >= 9) {
                        break;
                    }
                    idx = F5_PTR_GET(map_nodes_pool, MapNode)[idx].next;
                } while (idx != 0xFFFF);
            }
        }
    }
    lights[count] = NULL;

    h = F5_PTR_GET(arg0->heights, s8);
    baseX = (f32)arg0->tx;
    baseZ = (f32)arg0->tz;
    scaleY = world_hmap.heightScale * 0.00390625f * 0.5f;

    norm = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[0]];
    TileLight_BakeVertex(&arg0->colors[0], norm++, lights, baseX + 0.0f, (f32)h[0] * scaleY, baseZ + 0.0f);
    TileLight_BakeVertex(&arg0->colors[4], norm++, lights, baseX + 1.0f, (f32)h[4] * scaleY, baseZ + 0.0f);
    TileLight_BakeVertex(&arg0->colors[20], norm++, lights, baseX + 0.0f, (f32)h[20] * scaleY, baseZ + 1.0f);
    TileLight_BakeVertex(&arg0->colors[24], norm++, lights, baseX + 1.0f, (f32)h[24] * scaleY, baseZ + 1.0f);

    if (arg0->lod < 2) {
        norm = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[1]];
        TileLight_BakeVertex(&arg0->colors[2], norm++, lights, baseX + 0.5f, (f32)h[2] * scaleY, baseZ + 0.0f);
        TileLight_BakeVertex(&arg0->colors[10], norm++, lights, baseX + 0.0f, (f32)h[10] * scaleY, baseZ + 0.5f);
        TileLight_BakeVertex(&arg0->colors[12], norm++, lights, baseX + 0.5f, (f32)h[12] * scaleY, baseZ + 0.5f);
        TileLight_BakeVertex(&arg0->colors[14], norm++, lights, baseX + 1.0f, (f32)h[14] * scaleY, baseZ + 0.5f);
        TileLight_BakeVertex(&arg0->colors[22], norm++, lights, baseX + 0.5f, (f32)h[22] * scaleY, baseZ + 1.0f);

        if (arg0->lod == 0) {
            norm = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[2]];
            TileLight_BakeVertex(&arg0->colors[5], norm++, lights, baseX + 0.0f, (f32)h[5] * scaleY, baseZ + 0.25f);
            TileLight_BakeVertex(&arg0->colors[6], norm++, lights, baseX + 0.25f, (f32)h[6] * scaleY, baseZ + 0.25f);
            TileLight_BakeVertex(&arg0->colors[7], norm++, lights, baseX + 0.5f, (f32)h[7] * scaleY, baseZ + 0.25f);
            TileLight_BakeVertex(&arg0->colors[8], norm++, lights, baseX + 0.75f, (f32)h[8] * scaleY, baseZ + 0.25f);
            TileLight_BakeVertex(&arg0->colors[9], norm++, lights, baseX + 1.0f, (f32)h[9] * scaleY, baseZ + 0.25f);

            norm = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[3]];
            TileLight_BakeVertex(&arg0->colors[15], norm++, lights, baseX + 0.0f, (f32)h[15] * scaleY, baseZ + 0.75f);
            TileLight_BakeVertex(&arg0->colors[16], norm++, lights, baseX + 0.25f, (f32)h[16] * scaleY, baseZ + 0.75f);
            TileLight_BakeVertex(&arg0->colors[17], norm++, lights, baseX + 0.5f, (f32)h[17] * scaleY, baseZ + 0.75f);
            TileLight_BakeVertex(&arg0->colors[18], norm++, lights, baseX + 0.75f, (f32)h[18] * scaleY, baseZ + 0.75f);
            TileLight_BakeVertex(&arg0->colors[19], norm++, lights, baseX + 1.0f, (f32)h[19] * scaleY, baseZ + 0.75f);

            norm = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[4]];
            TileLight_BakeVertex(&arg0->colors[1], norm++, lights, baseX + 0.25f, (f32)h[1] * scaleY, baseZ + 0.0f);
            TileLight_BakeVertex(&arg0->colors[3], norm++, lights, baseX + 0.75f, (f32)h[3] * scaleY, baseZ + 0.0f);
            TileLight_BakeVertex(&arg0->colors[11], norm++, lights, baseX + 0.25f, (f32)h[11] * scaleY, baseZ + 0.5f);
            TileLight_BakeVertex(&arg0->colors[13], norm++, lights, baseX + 0.75f, (f32)h[13] * scaleY, baseZ + 0.5f);
            TileLight_BakeVertex(&arg0->colors[21], norm++, lights, baseX + 0.25f, (f32)h[21] * scaleY, baseZ + 1.0f);
            norm = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[0]];
            TileLight_BakeVertex(&arg0->colors[23], norm + 4, lights, baseX + 0.75f, (f32)h[23] * scaleY, baseZ + 1.0f);
        }
    }
}

s32 TileLight_AddToMap(TileLight *arg0, s32 arg1) {
    f32 r;
    f32 rSq;
    f32 hScale;
    s32 z;
    s32 zMax;
    s32 xMax;
    s32 count;

    arg0->pos.x *= 0.5f;
    arg0->pos.y *= 0.5f;
    arg0->pos.z *= 0.5f;
    r = arg0->radius * 0.5f;
    rSq = r * r;
    arg0->radius = r;

    z = (s32)(arg0->pos.z - r);
    hScale = world_hmap.heightScale * 0.00390625f * 0.5f;
    count = 0;
    if (z < 0) {
        z = 0;
    }
    zMax = (s32)(arg0->pos.z + r);
    if (zMax >= world_hmap.height) {
        zMax = world_hmap.height - 1;
    }
    xMax = (s32)(arg0->pos.x + r);
    if (xMax >= world_hmap.width) {
        xMax = world_hmap.width - 1;
    }

    for (; z <= zMax; z++) {
        s32 x = (s32)(arg0->pos.x - arg0->radius);
        s32 cellIdx;
        if (x < 0) {
            x = 0;
        }
        cellIdx = x + z * world_hmap.width;
        for (; x <= xMax; x++) {
            f32 dz = arg0->pos.z - (f32)z;
            TileRec *tile = &F5_PTR_GET(world_hmap.recs, TileRec)[F5_PTR_GET(world_hmap.tiles, u16)[cellIdx] & 0x1FFF];
            f32 dx;
            f32 dy;

            f32 distSq;

            if (dz > 0.0f) {
                dz -= 1.0f;
            }
            dx = arg0->pos.x - (f32)x;
            if (dx > 0.0f) {
                dx -= 1.0f;
            }
            dy = (f32)tile->minH * hScale - arg0->pos.y;
            if (dy < 0.0f) {
                dy = arg0->pos.y - (f32)tile->maxH * hScale;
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
                    s32 idx = g_MapNodeFree;
                    s32 cur;
                    if (idx == 0xFFFF) {
                        return count;
                    }
                    cur = F5_PTR_GET(map_nodes_pool, MapNode)[idx].next;
                    if (cur != 0xFFFF) {
                        F5_PTR_GET(map_nodes_pool, MapNode)[cur].prev = F5_PTR_GET(map_nodes_pool, MapNode)[idx].prev;
                    }
                    cur = F5_PTR_GET(map_nodes_pool, MapNode)[idx].prev;
                    if (cur != 0xFFFF) {
                        F5_PTR_GET(map_nodes_pool, MapNode)[cur].next = F5_PTR_GET(map_nodes_pool, MapNode)[idx].next;
                    } else {
                        g_MapNodeFree = F5_PTR_GET(map_nodes_pool, MapNode)[idx].next;
                    }
                    cur = F5_PTR_GET(world_hmap.cellHeads, u16)[cellIdx];
                    if (cur != 0xFFFF) {
                        cur &= 0x7FFF;
                        while (F5_PTR_GET(map_nodes_pool, MapNode)[cur].kind != 2) {
                            if (F5_PTR_GET(map_nodes_pool, MapNode)[cur].next == 0xFFFF) {
                                F5_PTR_GET(map_nodes_pool, MapNode)[cur].next = idx;
                                F5_PTR_GET(map_nodes_pool, MapNode)[idx].prev = cur;
                                cur = 0xFFFF;
                                F5_PTR_GET(map_nodes_pool, MapNode)[idx].next = 0xFFFF;
                                break;
                            }
                            cur = F5_PTR_GET(map_nodes_pool, MapNode)[cur].next;
                        }
                        if (cur != 0xFFFF) {
                            if ((F5_PTR_GET(map_nodes_pool, MapNode)[idx].prev = F5_PTR_GET(map_nodes_pool, MapNode)[cur].prev) != 0xFFFF) {
                                F5_PTR_GET(map_nodes_pool, MapNode)[F5_PTR_GET(map_nodes_pool, MapNode)[cur].prev].next = idx;
                            } else {
                                F5_PTR_GET(world_hmap.cellHeads, u16)[cellIdx] = idx;
                            }
                            F5_PTR_GET(map_nodes_pool, MapNode)[idx].next = cur;
                            F5_PTR_GET(map_nodes_pool, MapNode)[cur].prev = idx;
                        }
                    } else {
                        F5_PTR_GET(map_nodes_pool, MapNode)[idx].prev = cur;
                        F5_PTR_GET(map_nodes_pool, MapNode)[idx].next = cur;
                        F5_PTR_GET(world_hmap.cellHeads, u16)[cellIdx] = idx;
                    }
                    F5_PTR_GET(map_nodes_pool, MapNode)[idx].kind = 2;
                    F5_PTR_GET(map_nodes_pool, MapNode)[idx].cell = cellIdx;
                    F5_PTR_SET(F5_PTR_GET(map_nodes_pool, MapNode)[idx].ptr, void, arg0);
                }
            }
            cellIdx++;
        }
    }

    if (arg1 == 0) {
        arg0->pos.x = 2.0f * arg0->pos.x;
        arg0->pos.y = 2.0f * arg0->pos.y;
        arg0->pos.z = 2.0f * arg0->pos.z;
        arg0->radius = 2.0f * arg0->radius;
    }
    return count;
}

void TileLight_AddLights(u8 *arg0, Vec3f *arg1, TileLight **arg2, u8 *arg3, f32 arg4, f32 arg5, f32 arg6) {
    TileLight *light;
    f32 r;
    f32 g;
    f32 b;

    r = arg3[0];
    g = arg3[1];
    b = arg3[2];

    while ((light = *arg2++) != NULL) {
        f32 distSq;
        f32 dot;
        f32 d;

        distSq = arg4 - light->pos.x;
        dot = arg1->x * distSq;
        distSq = distSq * distSq;

        d = arg5 - light->pos.y;
        dot += arg1->y * d;
        distSq += d * d;

        d = arg6 - light->pos.z;
        dot += arg1->z * d;
        distSq += d * d;

        if (dot > 0.01f) {
            f32 rad = light->radius;
            if (distSq < rad * rad) {
                if (distSq < 0.0001f) {
                    r += light->r;
                    g += light->g;
                    b += light->b;
                } else {
                    dot *= (1.0f / sqrtf(distSq)) - (1.0f / rad);
                    r += light->r * dot;
                    g += light->g * dot;
                    b += light->b * dot;
                }
            }
        }
    }

    if (r >= 256.0f) {
        arg0[0] = 255;
    } else if (r < 0.0f) {
        arg0[0] = 0;
    } else {
        arg0[0] = (u8)r;
    }

    if (g >= 256.0f) {
        arg0[1] = 255;
    } else if (g < 0.0f) {
        arg0[1] = 0;
    } else {
        arg0[1] = (u8)g;
    }

    if (b >= 256.0f) {
        arg0[2] = 255;
    } else if (b < 0.0f) {
        arg0[2] = 0;
    } else {
        arg0[2] = (u8)b;
    }
}

void TileLight_UpdateTile(CachedTile *arg0) {
    TileLight *lights[10];
    Color4 *baseColors;
    Color4 *dstColors;
    s32 idx;
    s32 count;
    s8 *h;
    f32 baseX;
    f32 baseZ;
    f32 scaleY;
    Vec3f *norm;

    if (arg0->flags & 0x20) {
        if (arg0->flags & 0x40) {
            F5_PTR_SET(arg0->colorPtr, Color4, Water_TileLevel(arg0));
            return;
        }
        {
            CachedTile *parent = &F5_PTR_GET(cached_tiles_pool, CachedTile)[arg0->owner];
            if (!(parent->flags & 0x40)) {
                if ((parent->flags & 3) == 0) {
                    F5_PTR_SET(arg0->colorPtr, Color4, parent->colors);
                    return;
                }
                if (parent->lod < 3 && (parent->flags & 3) == 3) {
                    TileNorm_Corners(parent, &world_hmap);
                }
                if (parent->lod < 2 && (parent->flags & 3) == 2) {
                    TileNorm_Middles(parent, &world_hmap);
                }
                if (parent->lod == 0) {
                    TileNorm_Rest(parent, &world_hmap);
                }
                TileLight_Bake(parent);
            }
            F5_PTR_SET(arg0->colorPtr, Color4, parent->colors);
            return;
        }
    }

    if (!(arg0->flags & 0x40)) {
        if (arg0->lod < (arg0->flags & 3)) {
            if (arg0->lod < 3 && (arg0->flags & 3) == 3) {
                TileNorm_Corners(arg0, &world_hmap);
            }
            if (arg0->lod < 2 && (arg0->flags & 3) == 2) {
                TileNorm_Middles(arg0, &world_hmap);
            }
            if (arg0->lod == 0) {
                TileNorm_Rest(arg0, &world_hmap);
            }
            TileLight_Bake(arg0);
            arg0->colors[0].a = 1;
        }
    }

    baseColors = arg0->colors;
    if (arg0->flags & 0xC0) {
        baseColors = Water_TileLevel(arg0);
    }

    idx = F5_PTR_GET(map_nodes_pool, MapNode)[arg0->mapNode].next;
    if (idx == 0xFFFF || F5_PTR_GET(map_nodes_pool, MapNode)[idx].kind != 1) {
        F5_PTR_SET(arg0->colorPtr, Color4, baseColors);
        return;
    }

    if (g_DynColorFree <= 0) {
        F5_PTR_SET(arg0->colorPtr, Color4, arg0->colors);
        return;
    }

    g_DynColorFree--;
    dstColors = F5_PTR_GET(g_DynColorBuf, TileColorRow)[g_DynColorFree];
    F5_PTR_SET(arg0->colorPtr, Color4, dstColors);

    count = 0;
    do {
        lights[count++] = F5_PTR_GET(F5_PTR_GET(map_nodes_pool, MapNode)[idx].ptr, TileLight);
        idx = F5_PTR_GET(map_nodes_pool, MapNode)[idx].next;
    } while (idx != 0xFFFF && F5_PTR_GET(map_nodes_pool, MapNode)[idx].kind == 1 && count < 8);
    lights[count] = NULL;

    baseX = (f32)arg0->tx;
    h = F5_PTR_GET(arg0->heights, s8);
    baseZ = (f32)arg0->tz;
    scaleY = world_hmap.heightScale * 0.00390625f * 0.5f;

    norm = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[0]];
    TileLight_AddLights((u8 *)&dstColors[0], norm++, lights, (u8 *)&baseColors[0], baseX + 0.0f, (f32)h[0] * scaleY, baseZ + 0.0f);
    TileLight_AddLights((u8 *)&dstColors[4], norm++, lights, (u8 *)&baseColors[4], baseX + 1.0f, (f32)h[4] * scaleY, baseZ + 0.0f);
    TileLight_AddLights((u8 *)&dstColors[20], norm++, lights, (u8 *)&baseColors[20], baseX + 0.0f, (f32)h[20] * scaleY, baseZ + 1.0f);
    TileLight_AddLights((u8 *)&dstColors[24], norm++, lights, (u8 *)&baseColors[24], baseX + 1.0f, (f32)h[24] * scaleY, baseZ + 1.0f);

    if (arg0->lod < 2) {
        norm = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[1]];
        TileLight_AddLights((u8 *)&dstColors[2], norm++, lights, (u8 *)&baseColors[2], baseX + 0.5f, (f32)h[2] * scaleY, baseZ + 0.0f);
        TileLight_AddLights((u8 *)&dstColors[10], norm++, lights, (u8 *)&baseColors[10], baseX + 0.0f, (f32)h[10] * scaleY, baseZ + 0.5f);
        TileLight_AddLights((u8 *)&dstColors[12], norm++, lights, (u8 *)&baseColors[12], baseX + 0.5f, (f32)h[12] * scaleY, baseZ + 0.5f);
        TileLight_AddLights((u8 *)&dstColors[14], norm++, lights, (u8 *)&baseColors[14], baseX + 1.0f, (f32)h[14] * scaleY, baseZ + 0.5f);
        TileLight_AddLights((u8 *)&dstColors[22], norm++, lights, (u8 *)&baseColors[22], baseX + 0.5f, (f32)h[22] * scaleY, baseZ + 1.0f);

        if (arg0->lod == 0) {
            norm = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[2]];
            TileLight_AddLights((u8 *)&dstColors[5], norm++, lights, (u8 *)&baseColors[5], baseX + 0.0f, (f32)h[5] * scaleY, baseZ + 0.25f);
            TileLight_AddLights((u8 *)&dstColors[6], norm++, lights, (u8 *)&baseColors[6], baseX + 0.25f, (f32)h[6] * scaleY, baseZ + 0.25f);
            TileLight_AddLights((u8 *)&dstColors[7], norm++, lights, (u8 *)&baseColors[7], baseX + 0.5f, (f32)h[7] * scaleY, baseZ + 0.25f);
            TileLight_AddLights((u8 *)&dstColors[8], norm++, lights, (u8 *)&baseColors[8], baseX + 0.75f, (f32)h[8] * scaleY, baseZ + 0.25f);
            TileLight_AddLights((u8 *)&dstColors[9], norm++, lights, (u8 *)&baseColors[9], baseX + 1.0f, (f32)h[9] * scaleY, baseZ + 0.25f);

            norm = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[3]];
            TileLight_AddLights((u8 *)&dstColors[15], norm++, lights, (u8 *)&baseColors[15], baseX + 0.0f, (f32)h[15] * scaleY, baseZ + 0.75f);
            TileLight_AddLights((u8 *)&dstColors[16], norm++, lights, (u8 *)&baseColors[16], baseX + 0.25f, (f32)h[16] * scaleY, baseZ + 0.75f);
            TileLight_AddLights((u8 *)&dstColors[17], norm++, lights, (u8 *)&baseColors[17], baseX + 0.5f, (f32)h[17] * scaleY, baseZ + 0.75f);
            TileLight_AddLights((u8 *)&dstColors[18], norm++, lights, (u8 *)&baseColors[18], baseX + 0.75f, (f32)h[18] * scaleY, baseZ + 0.75f);
            TileLight_AddLights((u8 *)&dstColors[19], norm++, lights, (u8 *)&baseColors[19], baseX + 1.0f, (f32)h[19] * scaleY, baseZ + 0.75f);

            norm = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[4]];
            TileLight_AddLights((u8 *)&dstColors[1], norm++, lights, (u8 *)&baseColors[1], baseX + 0.25f, (f32)h[1] * scaleY, baseZ + 0.0f);
            TileLight_AddLights((u8 *)&dstColors[3], norm++, lights, (u8 *)&baseColors[3], baseX + 0.75f, (f32)h[3] * scaleY, baseZ + 0.0f);
            TileLight_AddLights((u8 *)&dstColors[11], norm++, lights, (u8 *)&baseColors[11], baseX + 0.25f, (f32)h[11] * scaleY, baseZ + 0.5f);
            TileLight_AddLights((u8 *)&dstColors[13], norm++, lights, (u8 *)&baseColors[13], baseX + 0.75f, (f32)h[13] * scaleY, baseZ + 0.5f);
            TileLight_AddLights((u8 *)&dstColors[21], norm++, lights, (u8 *)&baseColors[21], baseX + 0.25f, (f32)h[21] * scaleY, baseZ + 1.0f);
            norm = &F5_PTR_GET(cnorm_pool, Vec3f)[arg0->norm[0]];
            TileLight_AddLights((u8 *)&dstColors[23], norm + 4, lights, (u8 *)&baseColors[23], baseX + 0.75f, (f32)h[23] * scaleY, baseZ + 1.0f);
        }
    }
}

void DLight_AddToMap(TileLight *arg0, u16 *arg1) {
    f32 hScale = world_hmap.heightScale * 0.00390625f * 0.5f;
    f32 r = arg0->radius;
    f32 cz = arg0->pos.z;
    f32 cx = arg0->pos.x;
    f32 cy = arg0->pos.y;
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
    if (zMax >= world_hmap.height) {
        zMax = world_hmap.height - 1;
    }
    xMax = (s32)(cx + r);
    if (xMax >= world_hmap.width) {
        xMax = world_hmap.width - 1;
    }
    xMin = (s32)(cx - r);
    if (xMin < 0) {
        xMin = 0;
    }

    cellIdx = xMin + zMin * world_hmap.width;
    cx -= (f32)xMin;
    r *= r;
    xMax -= xMin;
    remaining = 0x40;
    tilePtr = &F5_PTR_GET(world_hmap.tiles, u16)[cellIdx];
    headPtr = &F5_PTR_GET(world_hmap.cellHeads, u16)[cellIdx];
    xMin = (world_hmap.width - xMax) - 1;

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
                f32 dy = (f32)F5_PTR_GET(world_hmap.recs, TileRec)[tid].minH * hScale - cy;
                if (dy < 0.0f) {
                    dy = cy - (f32)F5_PTR_GET(world_hmap.recs, TileRec)[tid].maxH * hScale;
                    if (dy < 0.0f) {
                        dy = 0.0f;
                    }
                }
                if (distSq + dy * dy < r) {
                    s32 cur;
                    MapNode *node;
                    if (g_MapNodeFree == 0xFFFF) {
                        *arg1 = 0xFFFF;
                        return;
                    }
                    node = &F5_PTR_GET(map_nodes_pool, MapNode)[g_MapNodeFree];
                    *arg1++ = g_MapNodeFree;
                    cur = *headPtr;
                    if (cur != 0xFFFF) {
                        cur &= 0x7FFF;
                        while (F5_PTR_GET(map_nodes_pool, MapNode)[cur].kind == 0) {
                            if (F5_PTR_GET(map_nodes_pool, MapNode)[cur].next != 0xFFFF) {
                                cur = F5_PTR_GET(map_nodes_pool, MapNode)[cur].next;
                            } else {
                                F5_PTR_GET(map_nodes_pool, MapNode)[cur].next = g_MapNodeFree;
                                node->prev = cur;
                                cur = 0xFFFF;
                                g_MapNodeFree = node->next;
                                node->next = 0xFFFF;
                                break;
                            }
                        }
                        if (cur != 0xFFFF) {
                            if ((node->prev = F5_PTR_GET(map_nodes_pool, MapNode)[cur].prev) != 0xFFFF) {
                                F5_PTR_GET(map_nodes_pool, MapNode)[F5_PTR_GET(map_nodes_pool, MapNode)[cur].prev].next = g_MapNodeFree;
                            } else {
                                *headPtr = g_MapNodeFree;
                            }
                            F5_PTR_GET(map_nodes_pool, MapNode)[cur].prev = g_MapNodeFree;
                            g_MapNodeFree = node->next;
                            node->next = cur;
                        }
                    } else {
                        *headPtr = g_MapNodeFree;
                        g_MapNodeFree = node->next;
                        node->prev = 0xFFFF;
                        node->next = 0xFFFF;
                    }
                    remaining--;
                    node->kind = 1;
                    node->cell = cellIdx;
                    F5_PTR_SET(node->ptr, void, arg0);
                    if (remaining == 0) {
                        if (g_MapNodeFree != 0xFFFF) {
                            F5_PTR_GET(map_nodes_pool, MapNode)[g_MapNodeFree].prev = 0xFFFF;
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
    if (g_MapNodeFree != 0xFFFF) {
        F5_PTR_GET(map_nodes_pool, MapNode)[g_MapNodeFree].prev = 0xFFFF;
    }
}

s32 DLight_Handler(GameObj *arg0, u32 arg1, void *arg2) {
    LightVars *vars = F5_PTR_GET(arg0->vars, LightVars);
    u16 msg = (u16)arg1;
    s32 i;
    s32 idx;
    s32 next;
    s32 prev;

    switch (msg) {
        case MSG_CREATE:
            actor_list_add(g_ObjListLights, arg0);
            vars->flags = 0;
            vars->nodes[0] = 0xFFFF;
            vars->type = 1;
            vars->isBox = 0;
            if (arg2 != NULL) {
                LightParams *p = (LightParams *)arg2;
                p->flags |= 3;
                DLight_Handler(arg0, 0x1000, arg2);
                return 1;
            }
            vars->flags = 0x10000;
            break;

        case DLIGHT_MSG_SET:
            if (arg2 != NULL) {
                LightParams *p = (LightParams *)arg2;
                if (p->flags & 1) {
                    vars->pos.x = (p->pos.x - world_hmap.origin.x) * 0.5f;
                    vars->pos.y = (p->pos.y - world_hmap.origin.y) * 0.5f;
                    vars->pos.z = (p->pos.z - world_hmap.origin.z) * 0.5f;
                    vars->radius = p->radius * 0.5f;
                    vars->flags |= 1;
                }
                if (p->flags & 2) {
                    if (p->flags & 0x100) {
                        F5_PTR_SET(vars->palette, Color4, F5_PTR_GET(p->c.palette, Color4));
                        vars->startIdx = p->startIdx;
                        vars->endIdx = p->endIdx;
                        vars->speed = p->speed;
                        vars->frame = (f32)vars->startIdx;
                        vars->color.x = (f32)F5_PTR_GET(vars->palette, Color4)[vars->startIdx].r;
                        vars->color.y = (f32)F5_PTR_GET(vars->palette, Color4)[vars->startIdx].g;
                        vars->color.z = (f32)F5_PTR_GET(vars->palette, Color4)[vars->startIdx].b;
                        vars->flags |= (p->flags & 0x300);
                    } else {
                        vars->color.x = (f32)p->c.color.r;
                        vars->color.y = (f32)p->c.color.g;
                        vars->color.z = (f32)p->c.color.b;
                    }
                }
            }
            return 1;

        case MSG_DESTROY: {
            for (i = 0; i < 64; i++) {
                idx = vars->nodes[i];
                if (idx == 0xFFFF) {
                    break;
                }
                next = F5_PTR_GET(map_nodes_pool, MapNode)[idx].next;
                prev = F5_PTR_GET(map_nodes_pool, MapNode)[idx].prev;
                if (next != 0xFFFF) {
                    F5_PTR_GET(map_nodes_pool, MapNode)[next].prev = prev;
                }
                if (prev != 0xFFFF) {
                    F5_PTR_GET(map_nodes_pool, MapNode)[prev].next = next;
                } else {
                    F5_PTR_GET(world_hmap.cellHeads, u16)[F5_PTR_GET(map_nodes_pool, MapNode)[idx].cell] = next;
                }
                next = (F5_PTR_GET(map_nodes_pool, MapNode)[idx].next = g_MapNodeFree);
                if (next != 0xFFFF) {
                    F5_PTR_GET(map_nodes_pool, MapNode)[next].prev = idx;
                }
                g_MapNodeFree = idx;
            }
            F5_PTR_GET(map_nodes_pool, MapNode)[g_MapNodeFree].prev = 0xFFFF;
            break;
        }

        case MSG_UPDATE:
            if (vars->flags & 0x100) {
                f32 dt = *(f32 *)arg2;
                vars->frame += dt * vars->speed;
                i = (s32)vars->frame;
                if (i >= vars->endIdx) {
                    if (vars->flags & 0x200) {
                        actor_destroy(arg0->id);
                        return 1;
                    }
                    vars->frame = (vars->frame - (f32)i) + (f32)vars->startIdx;
                    i = (s32)vars->frame;
                }
                vars->color.x = (f32)F5_PTR_GET(vars->palette, Color4)[i].r;
                vars->color.y = (f32)F5_PTR_GET(vars->palette, Color4)[i].g;
                vars->color.z = (f32)F5_PTR_GET(vars->palette, Color4)[i].b;
            }
            if (vars->flags & 1) {
                vars->flags &= ~1;
                for (i = 0; i < 64; i++) {
                    idx = vars->nodes[i];
                    if (idx == 0xFFFF) {
                        break;
                    }
                    next = F5_PTR_GET(map_nodes_pool, MapNode)[idx].next;
                    prev = F5_PTR_GET(map_nodes_pool, MapNode)[idx].prev;
                    if (next != 0xFFFF) {
                        F5_PTR_GET(map_nodes_pool, MapNode)[next].prev = prev;
                    }
                    if (prev != 0xFFFF) {
                        F5_PTR_GET(map_nodes_pool, MapNode)[prev].next = next;
                    } else {
                        F5_PTR_GET(world_hmap.cellHeads, u16)[F5_PTR_GET(map_nodes_pool, MapNode)[idx].cell] = next;
                    }
                    next = (F5_PTR_GET(map_nodes_pool, MapNode)[idx].next = g_MapNodeFree);
                    if (next != 0xFFFF) {
                        F5_PTR_GET(map_nodes_pool, MapNode)[next].prev = idx;
                    }
                    g_MapNodeFree = idx;
                }
                F5_PTR_GET(map_nodes_pool, MapNode)[g_MapNodeFree].prev = 0xFFFF;
                DLight_AddToMap((TileLight *)vars, vars->nodes);
            }
            break;

        case MSG_DRAW:
            break;

        default:
            return 1;
    }
    return 1;
}

void TileLight_UpdateCopy(CachedTile *arg0) {
    if (arg0->flags & 0x40) {
        F5_PTR_SET(arg0->colorPtr, Color4, Water_TileLevel(arg0));
    } else {
        CachedTile *p = &F5_PTR_GET(cached_tiles_pool, CachedTile)[arg0->owner];
        if (!(p->flags & 0x40) && (p->flags & 3) != 0) {
            if (p->lod < 3 && (p->flags & 3) == 3) {
                TileNorm_Corners(p, &world_hmap);
            }
            if (p->lod < 2 && (p->flags & 3) == 2) {
                TileNorm_Middles(p, &world_hmap);
            }
            if (p->lod == 0) {
                TileNorm_Rest(p, &world_hmap);
            }
            TileLight_Bake(p);
        }
        F5_PTR_SET(arg0->colorPtr, Color4, p->colors);
    }
}
