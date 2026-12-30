/* Merged Pure-C TU: main/text2/world/world_load (18 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_enums.h"
#include "rs_types.h"

enum TerrainLodBand {
    TERRAIN_BAND_FAR       = 0,
    TERRAIN_BAND_FAR_MORPH = 1,
    TERRAIN_BAND_MID       = 2,
    TERRAIN_BAND_MID_MORPH = 3
};

typedef struct NodeC {
    /* 0x00 */ u16 prev;
    /* 0x02 */ u16 next;
    /* 0x04 */ s32 kindCell;
    /* 0x08 */ s32 data;
} NodeC; /* sizeof == 0x0C */

typedef struct DrawPatch DrawPatch;
struct DrawPatch {
    /* 0x00 */ F5_PTR_CELL(DrawPatch) next;
    /* 0x04 */ F5_PTR_CELL(DrawPatch) prev;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ s16 z;
    /* 0x0E */ s16 reserved0E;
    /* 0x10 */ u8 lod[5];
    /* 0x15 */ s8 colorShift;
    /* 0x16 */ u16 morph[5];
}; /* sizeof == 0x20 */

typedef struct TerrainTile {
    /* 0x00 */ u16 prev;
    /* 0x02 */ u16 next;
    /* 0x04 */ u16 prevCopy;
    /* 0x06 */ u16 nextCopy;
    /* 0x08 */ u16 owner;
    /* 0x0A */ u16 norm[5];
    /* 0x14 */ u16 flags;
    /* 0x16 */ u16 index;
    /* 0x18 */ s16 x;
    /* 0x1A */ s16 z;
    /* 0x1C */ u16 anim;
    /* 0x1E */ u16 mapNode;
    /* 0x20 */ DrawPatch patch;
    /* 0x40 */ s16 samplesPerSide;
    /* 0x42 */ s16 patchSize;
    /* 0x44 */ F5_PTR_CELL(s8) heights;
    /* 0x48 */ F5_PTR_CELL(Color4) colorsPtr;
    /* 0x4C */ u16 material;
    /* 0x4E */ s16 sortFlags;
    /* 0x50 */ f32 midY;
    /* 0x54 */ Color4 colors[25];
} TerrainTile; /* sizeof == 0xB8 */

typedef struct TileNode TileNode;
struct TileNode {
    /* 0x00 */ F5_PTR_CELL(TileNode) prev;  /* farther (NULL at head) */
    /* 0x04 */ F5_PTR_CELL(TileNode) next;  /* nearer (NULL at tail) */
    /* 0x08 */ f32 dist;
    /* 0x0C */ s32 gx;
    /* 0x10 */ s32 gz;
    /* 0x14 */ F5_PTR_CELL(TerrainTile) tile;
}; /* sizeof == 0x18 */

/* Local GameInfo view retaining .flag23 at 0x23 for 03_widescreen.patch compatibility */
typedef struct GlobalState {
    /* 0x00 */ u8 level;
    /* 0x01 */ u8 craft;
    /* 0x02 */ u8 difficulty;
    /* 0x03 */ u8 secondaryWeapon;
    /* 0x04 */ u8 saveSlot;
    /* 0x05 */ u8 controlScheme;
    /* 0x06 */ u8 language;
    /* 0x07 */ char pilotName[4];
    /* 0x0C */ u32 cheatFlags;
    /* 0x10 */ s32 flags;
    /* 0x14 */ u8 demoIndex;
    /* 0x15 */ u8 demoSet;
    /* 0x16 */ u8 inputLocked;
    /* 0x18 */ s32 progressFlags[2];
    /* 0x20 */ u8 volume[3];
    /* 0x23 */ u8 flag23;
} GlobalState;

typedef struct ViewCam {
    /* 0x00 */ u32 flags;
    /* 0x04 */ u16 mode;
    /* 0x08 */ u8 pad08[0x20];
    /* 0x28 */ Mat3x4 view;
} ViewCam; /* sizeof == 0x58 */

typedef struct HmpTileInfo {
    /* 0x00 */ u16 anim;
    /* 0x02 */ u8 flags;
    /* 0x03 */ s8 minH;
    /* 0x04 */ s8 maxH;
    /* 0x05 */ s8 h[5][5];
} HmpTileInfo; /* sizeof == 0x1E */

typedef struct WorldLight {
    /* 0x00 */ Vec3f color;
    /* 0x0C */ u8 type;
    /* 0x0D */ u8 neg;
    /* 0x0E */ u8 pad0E;
    /* 0x0F */ u8 hiMemOnly;
    /* 0x10 */ Vec3f dir;
    /* 0x1C */ f32 radius;
} WorldLight; /* sizeof == 0x20 */

typedef struct WorldLightTable {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 amb[4];
    /* 0x08 */ u8 fog[4];
    /* 0x0C */ WorldLight lights[1];
} WorldLightTable;

typedef struct HmpHeader {
    /* 0x00 */ Vec3f origin;
    /* 0x0C */ u32 reserved0C;
    /* 0x10 */ f32 heightScale;
    /* 0x14 */ u32 reserved14;
    /* 0x18 */ u16 numTiles;
    /* 0x1A */ u16 numTex;
    /* 0x1C */ F5_PTR_CELL(HmpTileInfo) tiles;
    /* 0x20 */ F5_PTR_CELL(WorldLightTable) lightTable;
    /* 0x24 */ u16 width;
    /* 0x26 */ u16 height;
    /* 0x28 */ u16 tileGrid[1];
} HmpHeader;

typedef struct HalLight HalLight;
struct HalLight {
    /* 0x00 */ F5_PTR_CELL(HalLight) next;
    /* 0x04 */ F5_PTR_CELL(HalLight) prev;
    /* 0x08 */ u8 type;
    /* 0x0C */ Vec3f pos;
    /* 0x18 */ Vec3f dir;
    /* 0x24 */ Vec3f color;
    /* 0x30 */ f32 range;
    /* 0x34 */ f32 intensity;
    /* 0x38 */ u8 pad38[0x20];
}; /* sizeof == 0x58 */

typedef struct WorldMap {
    /* 0x00 */ F5_PTR_CELL(u16) tileGrid;
    /* 0x04 */ F5_PTR_CELL(HmpTileInfo) tiles;
    /* 0x08 */ F5_PTR_CELL(u16) cellHeads;
    /* 0x0C */ F5_PTR_CELL(u16) texTable;
    /* 0x10 */ f32 heightScale;
    /* 0x14 */ Vec3f origin;
    /* 0x20 */ f32 minX;
    /* 0x24 */ f32 maxX;
    /* 0x28 */ f32 sizeX;
    /* 0x2C */ f32 minZ;
    /* 0x30 */ f32 maxZ;
    /* 0x34 */ f32 sizeZ;
    /* 0x38 */ u16 width;
    /* 0x3A */ u16 height;
    /* 0x3C */ Vec3f ambColor;
    /* 0x48 */ F5_PTR_CELL(WorldLight) dirLights[4];
} WorldMap; /* sizeof == 0x58 */

typedef struct HalObject HalObject;
struct HalObject {
    /* 0x00 */ F5_PTR_CELL(HalObject) next;
    /* 0x04 */ F5_PTR_CELL(HalObject) prev;
    /* 0x08 */ F5_PTR_CELL(void) source;
    /* 0x0C */ u32 flags;
    /* 0x10 */ F5_PTR_CELL(void) lights;
    /* 0x14 */ s32 numVerts;
    /* 0x18 */ s32 numNormals;
    /* 0x1C */ f32 fogDist;
    /* 0x20 */ F5_PTR_CELL(void) prims;
    /* 0x24 */ F5_PTR_CELL(void) verts;
    /* 0x28 */ F5_PTR_CELL(void) normals;
    /* 0x2C */ u8 pad2C[0x30];
}; /* sizeof == 0x5C */

typedef struct WorldVars {
    /* 0x000 */ ModelNode node;
    /* 0x04C */ HalObject farObj;
    /* 0x0A8 */ HalObject nearObj;
    /* 0x104 */ u16 skyObj;
    /* 0x108 */ s32 frames;
    /* 0x10C */ Vec3f lastDir;
} WorldVars; /* sizeof == 0x118 */

extern u16 g_MapNodeFree;
extern u16 g_MapNodeUsed;
extern s16 g_SpanLeft[];
extern s16 g_SpanRight[];
extern s32 g_GridX;
extern s32 g_GridCols;
extern s32 g_GridZ;
extern s32 g_GridRows;
extern f32 g_HeightScale;
extern u16 g_WorldMaxTiles;
extern f32 g_WorldDetailDefault[5];
extern f32 g_world_patch_min_split_dist_sq;
extern f32 g_WorldDistNear;
extern f32 g_WorldViewDist;
extern Vec3f g_ViewPyramid[5];
extern f32 g_ViewScale;
extern F5_PTR_CELL(void) g_DynColorBuf;
extern s32 g_DynColorMax;
extern F5_PTR_CELL(void) tile_dcol_bufs[2];
extern s32 g_DynColorFree;
extern s32 g_RenderFrameCount;
extern HalLight g_WorldLights[];
extern Vec3f g_WorldLightObj;
extern s32 g_data_drive;
extern s32 g_GameThreadId;
extern F5_PTR_CELL(HalLight) g_Viewport0Lights;
extern u32 g_LoopFlags;
extern u8 g_InFrontend;
extern u32 g_GameInfoFlags;
extern s32 g_CurrentLevelId;
extern u8 g_WorldFogColor[3];
extern f32 g_WorldFogBase;
extern u8 g_PlayerDying;
extern PlayerView g_Viewports;
extern f32 g_WorldDistNear_b2;
extern f32 g_WorldDistFar;
extern f32 g_WorldLodHighY;
extern f32 g_WorldLodLowY;
extern char g_WorldName[];
extern f32 g_WorldFogScale;
extern F5_PTR_CELL(NodeC) map_nodes_pool;
extern s8 g_GridTop[64][64];
extern s8 g_GridBottom[64][64];
extern F5_PTR_CELL(void) g_GridTiles[64][64];
extern WorldMap world_hmap;
extern F5_PTR_CELL(TileNode) sorted_pool;
extern GlobalState g_GameInfo;
extern F5_PTR_CELL(ViewCam) g_ViewCamera;
extern F5_PTR_CELL(HmpHeader) world_map;
extern u32 g_HalRenderEnableMask;
extern u32 g_HalRenderDisableMask;

extern void *heap_alloc(u32, u16);
extern f32 hal_VecNormalize(Vec3f *);
extern int sprintf(char *, const char *, ...);
extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern TerrainTile *TileCache_Get(s32, s32, s32);
extern void TileCache_Touch(TerrainTile *, f32);
extern void Water_DrawTile(TerrainTile *);
extern void TileLight_UpdateTile(TerrainTile *);
extern void TileCache_Age(void);
extern f32 __sinf(f32);
extern f32 __cosf(f32);
extern void hal_MtxTransformPoint(Mat3x4 *, Vec3f *, Vec3f *);
extern void *gsys_malloc(u32, s32);
extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern u8 gsys_UnloadResource(s32, s32);
extern u32 drive_entry_stored_size(s32, char *);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);
extern void World_InitTexAnims(u16);
extern s32 TileLight_AddToMap(WorldLight *, s32);
extern s32 level_config_get_extra_map_nodes(void);
extern int abs(int);
extern s32 node_pending_pair_clear(void *);
extern s32 dl_color_store_and_coldtbl_gradient_set(u8, u8, u8, f32, f32);
extern s32 tex_alt_state_flag_set(u8);
extern s32 attract_state_word_set_a(s32);
extern s32 attract_state_word_set_b(s32);
extern void hal_MtxIdentity(Mat3x4 *);
extern void vec3_add_inplace(Mat3x4 *, f32, f32, f32);
extern void matrix_scale_mul(Mat3x4 *, f32, f32, f32);
extern void hal_MtxSetScale(Mat3x4 *, f32, f32, f32);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern s32 actor_send_msg(u16, u32, void *);
extern u16 actor_create(void *, void *, s32, s32);
extern s32 sky_weather_actor_handler(void *, u16, void *);
extern u32 Level_GetFarTerrainFlags(void);
extern u32 Level_GetNearTerrainFlags(void);
extern u8 TowCable_IsIdle(void);
extern void heap_free(void *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern s32 color_rgb_bytes_store(u8, u8, u8);
extern void Water_Init(void *, u16);
extern void * level_objects_load(void *);
extern void TileCache_Init(s32);
extern u16 Glow_LoadTexture(void *);
extern void level_config_get_sky_horizon_rgb(u8 *);
extern void TileCache_Free(void);
extern void TileTexCache_Free(void);
void World_UpdateLod(HalView *fogOut);

void World_InitMapNodes(s32 maxNodes) {
    s32 i;
    u16 inv;

    F5_PTR_SET(map_nodes_pool, NodeC, heap_alloc(maxNodes * 0xC, 0));
    for (i = 0; i < maxNodes; i++) {
        F5_PTR_GET(map_nodes_pool, NodeC)[i].prev = i - 1;
        F5_PTR_GET(map_nodes_pool, NodeC)[i].next = i + 1;
        F5_PTR_GET(map_nodes_pool, NodeC)[i].data = 0;
    }
    inv = 0xFFFF;
    g_MapNodeUsed = inv;
    g_MapNodeFree = 0;
    F5_PTR_GET(map_nodes_pool, NodeC)[maxNodes - 1].next = inv;
    F5_PTR_GET(map_nodes_pool, NodeC)[0].prev = inv;
}

s32 World_ScanLeftEdge(Vec3f *v0, Vec3f *v1, s32 spanIdx) {
    if (v1->z > v0->z) {
        f32 slope = (v1->x - v0->x) / (v1->z - v0->z);
        s32 z0 = (s32)v0->z;
        s32 z1 = (s32)v1->z;
        if (slope < 0.0f) {
            for (; z0 < z1; z0++) {
                g_SpanLeft[spanIdx] = (s16)(v0->x + ((f32)(z0 + 1) - v0->z) * slope);
                spanIdx++;
            }
            g_SpanLeft[spanIdx] = (s16)v1->x;
        } else {
            if (spanIdx == 0 || v0->x < (f32)g_SpanLeft[spanIdx]) {
                g_SpanLeft[spanIdx] = (s16)v0->x;
            }
            for (z0 = z0 + 1; z0 <= z1; z0++) {
                spanIdx++;
                g_SpanLeft[spanIdx] = (s16)(v0->x + ((f32)z0 - v0->z) * slope);
            }
        }
    }
    return spanIdx;
}

s32 World_ScanRightEdge(Vec3f *v0, Vec3f *v1, s32 spanIdx) {
    if (v1->z > v0->z) {
        f32 slope = (v1->x - v0->x) / (v1->z - v0->z);
        s32 z0 = (s32)v0->z;
        s32 z1 = (s32)v1->z;
        if (slope < 0.0f) {
            if (spanIdx == 0 || (f32)g_SpanRight[spanIdx] < v0->x) {
                g_SpanRight[spanIdx] = (s16)v0->x;
            }
            for (z0 = z0 + 1; z0 <= z1; z0++) {
                spanIdx++;
                g_SpanRight[spanIdx] = (s16)(v0->x + ((f32)z0 - v0->z) * slope);
            }
        } else {
            for (; z0 < z1; z0++) {
                g_SpanRight[spanIdx] = (s16)(v0->x + ((f32)(z0 + 1) - v0->z) * slope);
                spanIdx++;
            }
            g_SpanRight[spanIdx] = (s16)v1->x;
        }
    }
    return spanIdx;
}

void World_ClipSpan(Vec3f *p0, Vec3f *p1, Vec3f *p2, f32 heightScale) {
    Vec3f e1;
    Vec3f e2;
    Vec3f n;
    Vec3f *v0 = p0;
    Vec3f *v1 = p1;
    Vec3f *v2 = p2;
    f32 d;
    s32 zCount;
    s32 zStart;
    s32 zEnd;
    s32 z;

    while (v0->z > v1->z || v0->z > v2->z) {
        Vec3f *swapV = v0;
        v0 = v1;
        v1 = v2;
        v2 = swapV;
    }

    e1.x = v1->x - v0->x;
    e1.y = v1->y - v0->y;
    e1.z = v1->z - v0->z;
    e2.x = v2->x - v0->x;
    e2.y = v2->y - v0->y;
    e2.z = v2->z - v0->z;
    hal_VecCross(&n, &e1, &e2);
    hal_VecNormalize(&n);

    if ((f64)n.y < 0.2 && (f64)n.y > -0.2) {
        d = e1.z * e2.x - e1.x * e2.z;
        if (d < 0.0f) {
            d = -d;
        }
        if (d < 10.0f && d > -10.0f) {
            return;
        }
    }

    d = (-v0->x * n.x) + (-v0->y * n.y) + (-v0->z * n.z);

    if (v1->z > v2->z) {
        if (((v1->x - v0->x) / (v1->z - v0->z)) - ((v2->x - v0->x) / (v2->z - v0->z)) < 0.0f) {
            zCount = World_ScanLeftEdge(v0, v1, 0);
            World_ScanRightEdge(v2, v1, World_ScanRightEdge(v0, v2, 0));
        } else {
            zCount = World_ScanLeftEdge(v2, v1, World_ScanLeftEdge(v0, v2, 0));
            World_ScanRightEdge(v0, v1, 0);
        }
    } else {
        if (((v2->x - v0->x) / (v2->z - v0->z)) - ((v1->x - v0->x) / (v1->z - v0->z)) < 0.0f) {
            zCount = World_ScanLeftEdge(v0, v2, 0);
            World_ScanRightEdge(v1, v2, World_ScanRightEdge(v0, v1, 0));
        } else {
            zCount = World_ScanLeftEdge(v1, v2, World_ScanLeftEdge(v0, v1, 0));
            World_ScanRightEdge(v0, v2, 0);
        }
    }

    zStart = (s32)v0->z;
    zEnd = zStart + zCount;

    if (n.y > 0.0f) {
        s32 i = 0;
        for (z = zStart; z <= zEnd; z++, i++) {
            s32 x = g_SpanLeft[i];
            s32 xEnd = g_SpanRight[i];
            for (; x <= xEnd; x++) {
                f32 val = -d / n.y;
                if (n.x > 0.0f) val -= (n.x * (f32)(x + 1)) / n.y; else val -= (n.x * (f32)x) / n.y;
                if (n.z > 0.0f) val -= (n.z * (f32)(z + 1)) / n.y; else val -= (n.z * (f32)z) / n.y;
                val = (f32)(s32)(val * heightScale);
                val = (val > 127.0f) ? 127.0f : ((val < -128.0f) ? -128.0f : val);
                g_GridBottom[z][x] = (s8)(s32)val;
            }
        }
    } else {
        s32 i = 0;
        for (z = zStart; z <= zEnd; z++, i++) {
            s32 x = g_SpanLeft[i];
            s32 xEnd = g_SpanRight[i];
            for (; x <= xEnd; x++) {
                f32 val = -d / n.y;
                if (n.x > 0.0f) val -= (n.x * (f32)(x + 1)) / n.y; else val -= (n.x * (f32)x) / n.y;
                if (n.z > 0.0f) val -= (n.z * (f32)(z + 1)) / n.y; else val -= (n.z * (f32)z) / n.y;
                val = (f32)(s32)(val * heightScale);
                val = (val > 127.0f) ? 127.0f : ((val < -128.0f) ? -128.0f : val);
                g_GridTop[z][x] = (s8)(s32)val;
            }
        }
    }
}

void World_CullCells(Vec3f *frustumPts) {
    Vec3f pts[5];
    f32 minX;
    f32 maxX;
    f32 minZ;
    f32 maxZ;
    f32 scale;
    s32 i;
    s32 x;
    s32 z;
    s32 adj;

    scale = 512.0f / g_HeightScale;
    minX = maxX = frustumPts[0].x;
    minZ = maxZ = frustumPts[0].z;

    for (i = 1; i < 5; i++) {
        if (frustumPts[i].x < minX) {
            minX = frustumPts[i].x;
        } else if (frustumPts[i].x > maxX) {
            maxX = frustumPts[i].x;
        }
        if (frustumPts[i].z < minZ) {
            minZ = frustumPts[i].z;
        } else if (frustumPts[i].z > maxZ) {
            maxZ = frustumPts[i].z;
        }
    }

    g_GridX = (minX < 0.0f) ? ((s32)minX - 1) : (s32)minX;
    g_GridCols = (maxX >= 0.0f) ? ((s32)maxX + 1) : (s32)maxX;
    g_GridZ = (minZ < 0.0f) ? ((s32)minZ - 1) : (s32)minZ;
    g_GridRows = (maxZ >= 0.0f) ? ((s32)maxZ + 1) : (s32)maxZ;

    for (i = 0; i < 5; i++) {
        pts[i].x = frustumPts[i].x - g_GridX;
        pts[i].y = frustumPts[i].y;
        pts[i].z = frustumPts[i].z - g_GridZ;
    }

    g_GridCols -= g_GridX;
    g_GridRows -= g_GridZ;

    for (z = 0; z < g_GridRows; z++) {
        for (x = 0; x < g_GridCols; x++) {
            g_GridTop[z][x] = g_GridBottom[z][x] = -128;
        }
    }

    World_ClipSpan(&pts[0], &pts[1], &pts[2], scale);
    World_ClipSpan(&pts[0], &pts[2], &pts[3], scale);
    World_ClipSpan(&pts[0], &pts[3], &pts[4], scale);
    World_ClipSpan(&pts[0], &pts[4], &pts[1], scale);
    World_ClipSpan(&pts[1], &pts[4], &pts[3], scale);
    World_ClipSpan(&pts[3], &pts[2], &pts[1], scale);
}

TileNode *World_CollectTiles(Vec3f *frustumPts, Vec3f *centre) {
    TileNode *cur = NULL;
    TileNode *head = NULL;
    s32 count = 0;
    s32 clamped = 0;
    s32 w = g_GridCols;
    s32 h = g_GridRows;
    f32 dz = ((f32)g_GridZ - frustumPts->z) + 0.5f;
    u16 *gridPtr;
    s32 z;
    s32 x;

    {
        s32 gridW = world_hmap.width;
        s32 minX = g_GridX;
        u16 *base = F5_PTR_GET(world_hmap.tileGrid, u16);
        if (minX < 0) {
            gridPtr = base;
            clamped = 1;
        } else if (minX >= gridW) {
            gridPtr = base + (gridW - 1);
            clamped = 1;
        } else {
            gridPtr = base + minX;
        }
    }

    if (g_GridZ >= (s32)world_hmap.height) {
        clamped = 1;
        gridPtr += world_hmap.width * (world_hmap.height - 1);
    } else if (g_GridZ < 0) {
        clamped = 1;
    } else {
        gridPtr += world_hmap.width * g_GridZ;
    }

    if (g_GridX + g_GridCols >= (s32)world_hmap.width) {
        clamped = 1;
    }
    if (g_GridZ + g_GridRows >= (s32)world_hmap.height) {
        clamped = 1;
    }

    for (z = 0; z < h; z++) {
        f32 dx = ((f32)g_GridX - frustumPts->x) + 0.5f;
        for (x = 0; x < w; x++) {
            s32 idx = x + (z << 6);
            if (g_GridTop[0][idx] != -128 || g_GridBottom[0][idx] != -128) {
                HmpTileInfo *meta = &F5_PTR_GET(world_hmap.tiles, HmpTileInfo)[*gridPtr & 0x1FFF];
                if (g_GridTop[0][idx] < meta->minH || meta->maxH < g_GridBottom[0][idx]) {
                    g_GridBottom[0][idx] = 0x7F;
                    g_GridTop[0][idx] = 0x7F;
                    F5_PTR_SET(g_GridTiles[z][x], void, NULL);
                } else {
                    TileNode *node = &F5_PTR_GET(sorted_pool, TileNode)[count];
                    count++;
                    if (count >= (s32)g_WorldMaxTiles) {
                        break;
                    }
                    {
                        TerrainTile *tile = TileCache_Get(x + g_GridX, z + g_GridZ, 1);
                        F5_PTR_SET(node->tile, TerrainTile, tile);
                        if (tile != NULL) {
                            node->gx = x;
                            node->gz = z;
                            node->dist = dx * dx + dz * dz;
                            TileCache_Touch(tile, 1.0f);
                        }
                    }
                    if (F5_PTR_GET(node->tile, TerrainTile) == NULL) {
                        count--;
                        g_GridBottom[0][idx] = 0x7E;
                        g_GridTop[0][idx] = 0x7E;
                        F5_PTR_SET(g_GridTiles[z][x], void, NULL);
                    } else {
                        DrawPatch *patch;
                        F5_PTR_SET(g_GridTiles[z][x], void, node);
                        patch = &F5_PTR_GET(node->tile, TerrainTile)->patch;
                        patch->x = (s16)(s32)((((f32)(x + g_GridX) + (f32)(x + g_GridX)) + world_hmap.minX - centre->x) * 512.0f * 0.5f);
                        patch->z = (s16)(s32)((((f32)(z + g_GridZ) + (f32)(z + g_GridZ)) + world_hmap.minZ - centre->z) * 512.0f * 0.5f);
                        patch->y = 0;
                        patch->lod[0] = 0;
                        if (cur == NULL) {
                            head = node;
                            F5_PTR_SET(head->next, TileNode, NULL);
                            F5_PTR_SET(head->prev, TileNode, NULL);
                        } else {
                            f32 distSq = node->dist;
                            if (cur->dist < distSq) {
                                TileNode *farther = F5_PTR_GET(cur->prev, TileNode);
                                while (farther != NULL) {
                                    farther = F5_PTR_GET(cur->prev, TileNode);
                                    if (distSq <= farther->dist) {
                                        break;
                                    }
                                    cur = farther;
                                    farther = F5_PTR_GET(cur->prev, TileNode);
                                }
                                F5_PTR_SET(node->prev, TileNode, farther);
                                if (farther != NULL) {
                                    F5_PTR_SET(farther->next, TileNode, node);
                                } else {
                                    head = node;
                                }
                                F5_PTR_SET(node->next, TileNode, cur);
                                F5_PTR_SET(cur->prev, TileNode, node);
                            } else {
                                TileNode *nearer;
                                while ((nearer = F5_PTR_GET(cur->next, TileNode)) != NULL) {
                                    if (nearer->dist <= distSq) {
                                        break;
                                    }
                                    cur = nearer;
                                }
                                F5_PTR_SET(node->next, TileNode, nearer);
                                if (nearer != NULL) {
                                    F5_PTR_SET(nearer->prev, TileNode, node);
                                }
                                F5_PTR_SET(node->prev, TileNode, cur);
                                F5_PTR_SET(cur->next, TileNode, node);
                            }
                        }
                        cur = node;
                    }
                }
            } else {
                F5_PTR_SET(g_GridTiles[z][x], void, NULL);
            }
            if (!clamped || (x + g_GridX >= 0 && x + g_GridX + 1 < (s32)world_hmap.width)) {
                gridPtr++;
            }
            dx += 1.0f;
        }
        if (!clamped) {
            gridPtr += (world_hmap.width - w);
        } else {
            if (g_GridX < 0) {
                gridPtr = F5_PTR_GET(world_hmap.tileGrid, u16);
            } else if (g_GridX >= (s32)world_hmap.width) {
                gridPtr = F5_PTR_GET(world_hmap.tileGrid, u16) + (world_hmap.width - 1);
            } else {
                gridPtr = F5_PTR_GET(world_hmap.tileGrid, u16) + g_GridX;
            }
            if (g_GridZ + z + 1 >= (s32)world_hmap.height) {
                gridPtr += world_hmap.width * (world_hmap.height - 1);
            } else if (g_GridZ + z >= 0) {
                gridPtr += world_hmap.width * (g_GridZ + z + 1);
            }
        }
        dz += 1.0f;
    }
    if (((F5_PTR_ADDR(frustumPts) << 1) & 1U) != 0U) {
        s32 z = (s32)F5_PTR_ADDR(gridPtr);
        do { z += (s32)F5_PTR_ADDR(gridPtr); z += (s32)F5_PTR_ADDR(gridPtr); z += (s32)F5_PTR_ADDR(gridPtr); } while (0);
        *(s32 *)frustumPts = z;
    }
    return head;
}

s32 World_LinkPatches(TileNode *headNode, F5_PTR_CELL(DrawPatch) *outNearList) {
    DrawPatch *split = NULL;
    TileNode *node;
    TileNode *stopNode;
    s32 band;
    s32 score;
    DrawPatch *patch;

    if (headNode == NULL) {
        return 0;
    }

    band = 0;
    stopNode = NULL;
    while (headNode->dist < g_WorldDetailDefault[band + 1]) {
        band++;
    }

    node = headNode;
    score = 0;
    while (1) {
        TerrainTile *tile = F5_PTR_GET(node->tile, TerrainTile);
        u16 flags = tile->flags;
        u8 lod;
        f32 morph;
        s32 nextBand;
        patch = &tile->patch;

        nextBand = band + 1;
        while (node->dist < g_WorldDetailDefault[nextBand]) {
            band = nextBand;
            if (band == 3) {
                stopNode = F5_PTR_GET(node->prev, TileNode);
            }
            nextBand = band + 1;
        }

        switch (band) {
            case TERRAIN_BAND_FAR:
                score += 1;
                lod = 2;
                morph = 0.0f;
                break;
            case TERRAIN_BAND_FAR_MORPH:
                score += 2;
                lod = 1;
                morph = (node->dist - g_WorldDetailDefault[2]) / (g_WorldDetailDefault[1] - g_WorldDetailDefault[2]);
                break;
            case TERRAIN_BAND_MID:
                score += 2;
                lod = 1;
                morph = 0.0f;
                break;
            case TERRAIN_BAND_MID_MORPH:
                score += 3;
                lod = 0;
                morph = (node->dist - g_WorldDetailDefault[4]) / (g_WorldDetailDefault[3] - g_WorldDetailDefault[4]);
                break;
            default:
                score += 3;
                lod = 0;
                morph = 0.0f;
                break;
        }

        if (((F5_PTR_ADDR(node) << 1) & 1U) != 0U) {
            ((u8 *)node)[0] = (u8)nextBand; ((u8 *)node)[1] = (u8)nextBand; ((u8 *)node)[2] = (u8)nextBand; ((u8 *)node)[3] = (u8)nextBand; ((u8 *)node)[4] = (u8)nextBand;
            ((u8 *)node)[5] = (u8)nextBand; ((u8 *)node)[6] = (u8)nextBand; ((u8 *)node)[7] = (u8)nextBand; ((u8 *)node)[8] = (u8)nextBand; ((u8 *)node)[9] = (u8)nextBand;
            ((u8 *)node)[10] = (u8)nextBand; ((u8 *)node)[11] = (u8)nextBand; ((u8 *)node)[12] = (u8)nextBand; ((u8 *)node)[13] = (u8)nextBand; ((u8 *)node)[14] = (u8)nextBand;
            ((u8 *)node)[15] = (u8)nextBand; ((u8 *)node)[16] = (u8)nextBand; ((u8 *)node)[17] = (u8)nextBand; ((u8 *)node)[18] = (u8)nextBand; ((u8 *)node)[19] = (u8)nextBand;
        }
        if (flags & 8) {
            morph = 0.0f;
            lod = 1;
            if (g_GameInfo.cheatFlags & 0x08000000) {
                F5_PTR_GET(node->tile, TerrainTile)->colors[0].g = F5_PTR_GET(node->tile, TerrainTile)->colors[0].b = F5_PTR_GET(node->tile, TerrainTile)->colors[4].r = F5_PTR_GET(node->tile, TerrainTile)->colors[4].b =
                    F5_PTR_GET(node->tile, TerrainTile)->colors[20].r = F5_PTR_GET(node->tile, TerrainTile)->colors[20].b = F5_PTR_GET(node->tile, TerrainTile)->colors[24].g = F5_PTR_GET(node->tile, TerrainTile)->colors[24].b = 0;
            }
        } else if (flags & 4) {
            lod = 2;
            if (g_GameInfo.cheatFlags & 0x08000000) {
                F5_PTR_GET(node->tile, TerrainTile)->colors[0].r = F5_PTR_GET(node->tile, TerrainTile)->colors[0].g = F5_PTR_GET(node->tile, TerrainTile)->colors[0].b = 0xFF;
                F5_PTR_GET(node->tile, TerrainTile)->colors[4].r = F5_PTR_GET(node->tile, TerrainTile)->colors[4].g = F5_PTR_GET(node->tile, TerrainTile)->colors[4].b = 0;
                F5_PTR_GET(node->tile, TerrainTile)->colors[20].r = 0xFF;
                F5_PTR_GET(node->tile, TerrainTile)->colors[20].g = 0xFF;
                F5_PTR_GET(node->tile, TerrainTile)->colors[20].b = 0;
                F5_PTR_GET(node->tile, TerrainTile)->colors[24].r = 0xFF;
                F5_PTR_GET(node->tile, TerrainTile)->colors[24].g = 0;
                F5_PTR_GET(node->tile, TerrainTile)->colors[24].b = 0xFF;
            }
        }

        if (lod == 2) {
            patch->lod[0] = patch->lod[1] = patch->lod[2] = patch->lod[3] = patch->lod[4] = lod;
            patch->morph[0] = patch->morph[1] = patch->morph[2] = patch->morph[3] = patch->morph[4] = 0;
        } else {
            patch->lod[0] = patch->lod[1] = patch->lod[2] = patch->lod[3] = patch->lod[4] = lod;
            patch->morph[0] = patch->morph[1] = patch->morph[2] = patch->morph[3] = patch->morph[4] = (u16)(morph * 65535.0f);
        }

        if (F5_PTR_GET(node->tile, TerrainTile)->flags & 0xC0) {
            Water_DrawTile(F5_PTR_GET(node->tile, TerrainTile));
        }
        TileLight_UpdateTile(F5_PTR_GET(node->tile, TerrainTile));

        if (F5_PTR_GET(node->next, TileNode) == NULL) {
            F5_PTR_SET(F5_PTR_GET(node->tile, TerrainTile)->patch.next, DrawPatch, NULL);
            break;
        }
        F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(node->next, TileNode)->tile, TerrainTile)->patch.prev, DrawPatch, &F5_PTR_GET(node->tile, TerrainTile)->patch);
        F5_PTR_SET(F5_PTR_GET(node->tile, TerrainTile)->patch.next, DrawPatch, &F5_PTR_GET(F5_PTR_GET(node->next, TileNode)->tile, TerrainTile)->patch);
        if (split == NULL && node->dist < g_world_patch_min_split_dist_sq) {
            F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(node->next, TileNode)->tile, TerrainTile)->patch.prev, DrawPatch, NULL);
            F5_PTR_SET(F5_PTR_GET(node->tile, TerrainTile)->patch.next, DrawPatch, NULL);
            split = &F5_PTR_GET(F5_PTR_GET(node->next, TileNode)->tile, TerrainTile)->patch;
            F5_PTR_SET(*outNearList, DrawPatch, split);
        }
        node = F5_PTR_GET(node->next, TileNode);
    }

    for (; node != stopNode; node = F5_PTR_GET(node->prev, TileNode)) {
        s32 gz;
        patch = &F5_PTR_GET(node->tile, TerrainTile)->patch;

        if (patch->lod[0] != 0) {
            continue;
        }
        gz = node->gz;
        { s32 da = (s32)F5_PTR_ADDR(node) ^ 1; s32 db = (s32)F5_PTR_ADDR(stopNode) ^ 2; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; }
        band = node->gx;
        {
            TileNode *sn;
            if ((gz > 0 && (sn = F5_PTR_GET(g_GridTiles[gz - 1][band], void)) != NULL && F5_PTR_GET(sn->tile, TerrainTile)->patch.lod[0] == 2) ||
                (gz < g_GridRows - 1 && (sn = F5_PTR_GET(g_GridTiles[gz + 1][band], void)) != NULL && F5_PTR_GET(sn->tile, TerrainTile)->patch.lod[0] == 2) ||
                (band > 0 && (sn = F5_PTR_GET(g_GridTiles[gz][band - 1], void)) != NULL && F5_PTR_GET(sn->tile, TerrainTile)->patch.lod[0] == 2) ||
                (band < g_GridCols - 1 && (sn = F5_PTR_GET(g_GridTiles[gz][band + 1], void)) != NULL && F5_PTR_GET(sn->tile, TerrainTile)->patch.lod[0] == 2)) {
                patch->lod[0] = patch->lod[1] = patch->lod[2] = patch->lod[3] = patch->lod[4] = 1;
                patch->morph[0] = patch->morph[1] = patch->morph[2] = patch->morph[3] = patch->morph[4] = 0;
                if (((F5_PTR_ADDR(node) << 1) & 1U) != 0U) { ((u8 *)node)[0] = 1; ((u8 *)node)[1] = 1; ((u8 *)node)[2] = 1; ((u8 *)node)[3] = 1; ((u8 *)node)[4] = 1; ((u8 *)node)[5] = 1; ((u8 *)node)[6] = 1; ((u8 *)node)[7] = 1; ((u8 *)node)[8] = 1; ((u8 *)node)[9] = 1; ((u8 *)node)[10] = 1; ((u8 *)node)[11] = 1; ((u8 *)node)[12] = 1; ((u8 *)node)[13] = 1; ((u8 *)node)[14] = 1; ((u8 *)node)[15] = 1; ((u8 *)node)[16] = 1; ((u8 *)node)[17] = 1; ((u8 *)node)[18] = 1; ((u8 *)node)[19] = 1; ((u8 *)node)[20] = 1; ((u8 *)node)[21] = 1; ((u8 *)node)[22] = 1; ((u8 *)node)[23] = 1; ((u8 *)node)[24] = 1; ((u8 *)node)[25] = 1; ((u8 *)node)[26] = 1; ((u8 *)node)[27] = 1; ((u8 *)node)[28] = 1; ((u8 *)node)[29] = 1; }
            }
        }
    }

    for (node = headNode; node != NULL; node = F5_PTR_GET(node->next, TileNode)) {
        s32 gz;
        TileNode *sn;

        band = node->gx;
        patch = &F5_PTR_GET(node->tile, TerrainTile)->patch;
        gz = node->gz;

        if (gz > 0 && (sn = F5_PTR_GET(g_GridTiles[gz - 1][band], void)) != NULL) {
            DrawPatch *nb = &F5_PTR_GET(sn->tile, TerrainTile)->patch;
            if (nb->lod[0] < patch->lod[0]) {
                nb->lod[4] = patch->lod[3];
                nb->morph[4] = patch->morph[3];
            } else {
                patch->lod[3] = nb->lod[4];
                patch->morph[3] = nb->morph[4];
            }
        }
        if (band > 0 && (sn = F5_PTR_GET(g_GridTiles[gz][band - 1], void)) != NULL) {
            DrawPatch *nb = &F5_PTR_GET(sn->tile, TerrainTile)->patch;
            if (nb->lod[0] < patch->lod[0]) {
                nb->lod[2] = patch->lod[1];
                nb->morph[2] = patch->morph[1];
            } else {
                patch->lod[1] = nb->lod[2];
                patch->morph[1] = nb->morph[2];
            }
        }
    }

    F5_PTR_SET(F5_PTR_GET(headNode->tile, TerrainTile)->patch.prev, DrawPatch, NULL);
    return score;
}

void *World_Draw(Vec3f *centre, F5_PTR_CELL(void) *nearList, f32 fovDeg) {
    Mat3x4 m;
    Vec3f v;
    Mat3x4 *cam = &F5_PTR_GET(g_ViewCamera, ViewCam)->view;
    f32 halfFov;
    f32 rad;
    TileNode *list;

    TileCache_Age();
    g_DynColorFree = g_DynColorMax;
    F5_PTR_SET(g_DynColorBuf, void, F5_PTR_GET(tile_dcol_bufs[g_RenderFrameCount & 1], void));

    g_ViewPyramid[0].x = (cam->m[9] - world_hmap.origin.x) * 0.5f;
    g_ViewPyramid[0].y = (cam->m[10] - world_hmap.origin.y) * 0.5f;
    g_ViewPyramid[0].z = (cam->m[11] - world_hmap.origin.z) * 0.5f;

    v.x = -4.0f * g_ViewScale;
    v.y = -3.0f;
    halfFov = (fovDeg + 4.0f) * 0.5f;
    rad = (halfFov * 3.1415927f) / 180.0f;
    rad = __sinf(rad) / __cosf(rad);
    v.z = 3.0f / rad;
    g_WorldViewDist = (g_WorldDistNear * g_ViewScale) / __sinf(((90.0f - halfFov) * 3.1415927f) / 180.0f);
    hal_VecNormalize(&v);
    v.x *= g_WorldViewDist;
    v.y *= g_WorldViewDist;
    v.z *= g_WorldViewDist;

    m = *cam;
    m.m[9] = g_ViewPyramid[0].x;
    m.m[10] = g_ViewPyramid[0].y;
    m.m[11] = g_ViewPyramid[0].z;
    hal_MtxTransformPoint(&m, &v, &g_ViewPyramid[1]);
    v.x = -v.x;
    hal_MtxTransformPoint(&m, &v, &g_ViewPyramid[2]);
    v.y = -v.y;
    hal_MtxTransformPoint(&m, &v, &g_ViewPyramid[3]);
    v.x = -v.x;
    hal_MtxTransformPoint(&m, &v, &g_ViewPyramid[4]);

    centre->x = (f32)(s32)(g_ViewPyramid[0].x + world_hmap.origin.x * 0.5f) * 2.0f;
    centre->z = (f32)(s32)(g_ViewPyramid[0].z + world_hmap.origin.z * 0.5f) * 2.0f;
    centre->y = world_hmap.origin.y;
    World_CullCells(g_ViewPyramid);
    list = World_CollectTiles(g_ViewPyramid, centre);
    if (list == NULL) {
        return NULL;
    }
    World_LinkPatches(list, (F5_PTR_CELL(DrawPatch) *)nearList);
    return &F5_PTR_GET(list->tile, TerrainTile)->patch;
}

void L3d_MarkTiles8000(f32 minX, f32 maxX, f32 minZ, f32 maxZ) {
    s32 x0 = (s32)((minX - world_hmap.minX) * 0.5f);
    s32 x1;
    s32 z0;
    s32 z1;
    s32 x;

    if (x0 < 0) {
        x0 = 0;
    }
    x1 = (s32)((maxX - world_hmap.minX) * 0.5f);
    if (x1 >= world_hmap.width) {
        x1 = world_hmap.width - 1;
    }
    z0 = (s32)((minZ - world_hmap.minZ) * 0.5f);
    if (z0 < 0) {
        z0 = 0;
    }
    z1 = (s32)((maxZ - world_hmap.minZ) * 0.5f);
    if (z1 >= world_hmap.height) {
        z1 = world_hmap.height - 1;
    }
    for (; z0 <= z1; z0++) {
        for (x = x0; x <= x1; x++) {
            F5_PTR_GET(world_hmap.tileGrid, u16)[x + z0 * world_hmap.width] |= 0x8000;
            F5_PTR_GET(world_hmap.tiles, HmpTileInfo)[F5_PTR_GET(world_hmap.tileGrid, u16)[x + z0 * world_hmap.width] & 0x1FFF].flags |= 1;
        }
    }
}

void L3d_MarkTiles4000(f32 minX, f32 maxX, f32 minZ, f32 maxZ) {
    s32 x0 = (s32)((minX - world_hmap.minX) * 0.5f);
    s32 x1;
    s32 z0;
    s32 z1;
    s32 x;

    if (x0 < 0) {
        x0 = 0;
    }
    x1 = (s32)((maxX - world_hmap.minX) * 0.5f);
    if (x1 >= world_hmap.width) {
        x1 = world_hmap.width - 1;
    }
    z0 = (s32)((minZ - world_hmap.minZ) * 0.5f);
    if (z0 < 0) {
        z0 = 0;
    }
    z1 = (s32)((maxZ - world_hmap.minZ) * 0.5f);
    if (z1 >= world_hmap.height) {
        z1 = world_hmap.height - 1;
    }
    for (; z0 <= z1; z0++) {
        for (x = x0; x <= x1; x++) {
            F5_PTR_GET(world_hmap.tileGrid, u16)[x + z0 * world_hmap.width] |= 0x4000;
            F5_PTR_GET(world_hmap.tiles, HmpTileInfo)[F5_PTR_GET(world_hmap.tileGrid, u16)[x + z0 * world_hmap.width] & 0x1FFF].flags |= 2;
        }
    }
}

s32 World_Load(const s32 skipLights, char *worldName, char *unusedName) {
    char path[40];
    Vec3f normCol;
    s32 sz;
    s32 fd;
    s32 i;
    s32 c;
    s32 numTiles;
    f32 ox;
    f32 oz;
    s32 pass;
    s32 numDir;
    s32 numNodes;

    sprintf(path, "%s/hmp", worldName);
    sz = drive_entry_stored_size(g_data_drive, path);
    F5_PTR_SET(world_map, HmpHeader, gsys_malloc(sz, 0));
    fd = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, path, 0);
    drive_ring_post_read(g_GameThreadId, 0, fd, 0, sz, F5_PTR_GET(world_map, HmpHeader));
    gsys_UnloadResource(g_GameThreadId, fd);

    F5_PTR_SET(F5_PTR_GET(world_map, HmpHeader)->tiles, HmpTileInfo, (HmpTileInfo *)((u8 *)F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->tiles, HmpTileInfo) + F5_PTR_ADDR(F5_PTR_GET(world_map, HmpHeader))));
    F5_PTR_SET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable, (WorldLightTable *)((u8 *)F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable) + F5_PTR_ADDR(F5_PTR_GET(world_map, HmpHeader))));
    F5_PTR_SET(world_hmap.tileGrid, u16, F5_PTR_GET(world_map, HmpHeader)->tileGrid);
    F5_PTR_SET(world_hmap.tiles, HmpTileInfo, F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->tiles, HmpTileInfo));

    numTiles = F5_PTR_GET(world_map, HmpHeader)->numTiles;
    for (i = 0; i < numTiles; i++) {
        sz = 0;
        for (numDir = 1; numDir < 4; numDir++) {
            for (c = 1; c < 4; c++) {
                s8 v = F5_PTR_GET(world_hmap.tiles, HmpTileInfo)[i].h[numDir][c];
                sz += abs(v - F5_PTR_GET(world_hmap.tiles, HmpTileInfo)[i].h[numDir][c - 1]);
                sz += abs(v - F5_PTR_GET(world_hmap.tiles, HmpTileInfo)[i].h[numDir][c + 1]);
                sz += abs(v - F5_PTR_GET(world_hmap.tiles, HmpTileInfo)[i].h[numDir - 1][c]);
                sz += abs(v - F5_PTR_GET(world_hmap.tiles, HmpTileInfo)[i].h[numDir + 1][c]);
            }
        }
        if (sz < 20) {
            F5_PTR_GET(world_hmap.tiles, HmpTileInfo)[i].flags |= 1;
        }
    }

    ox = F5_PTR_GET(world_map, HmpHeader)->origin.x;
    world_hmap.minX = ox;
    world_hmap.maxX = ox + 2.0f * (f32)F5_PTR_GET(world_map, HmpHeader)->width;
    oz = F5_PTR_GET(world_map, HmpHeader)->origin.z;
    world_hmap.minZ = oz;
    world_hmap.maxZ = oz + 2.0f * (f32)F5_PTR_GET(world_map, HmpHeader)->height;
    world_hmap.sizeX = 2.0f * (f32)F5_PTR_GET(world_map, HmpHeader)->width;
    world_hmap.sizeZ = 2.0f * (f32)F5_PTR_GET(world_map, HmpHeader)->height;
    world_hmap.width = F5_PTR_GET(world_map, HmpHeader)->width;
    world_hmap.height = F5_PTR_GET(world_map, HmpHeader)->height;
    world_hmap.heightScale = F5_PTR_GET(world_map, HmpHeader)->heightScale * 256.0f;
    world_hmap.origin.x = ox;
    world_hmap.origin.y = F5_PTR_GET(world_map, HmpHeader)->origin.y;
    world_hmap.origin.z = oz;

    F5_PTR_SET(world_hmap.cellHeads, u16, gsys_malloc(world_hmap.width * world_hmap.height * 2, 0));
    for (i = 0; i < world_hmap.width * world_hmap.height; i++) {
        F5_PTR_GET(world_hmap.cellHeads, u16)[i] = 0xFFFF;
    }
    for (i = 0; i < world_hmap.width * world_hmap.height; i++) {
        if (F5_PTR_GET(world_hmap.tiles, HmpTileInfo)[F5_PTR_GET(world_hmap.tileGrid, u16)[i] & 0x1FFF].flags & 1) {
            F5_PTR_GET(world_hmap.tileGrid, u16)[i] |= 0x8000;
        }
    }

    sprintf(path, "%s_TEX", worldName);
    sz = drive_entry_stored_size(g_data_drive, path);
    F5_PTR_SET(world_hmap.texTable, u16, gsys_malloc(sz, 0));
    fd = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, path, 0);
    drive_ring_post_read(g_GameThreadId, 0, fd, 0, sz, F5_PTR_GET(world_hmap.texTable, u16));
    gsys_UnloadResource(g_GameThreadId, fd);

    for (i = 0; i < F5_PTR_GET(world_map, HmpHeader)->numTex; i++) {
        F5_PTR_GET(world_hmap.texTable, u16)[(i << 1) | 1] = 0xFFFF;
    }

    pass = 0;
    numDir = 0;
    numNodes = 0;
    World_InitTexAnims(F5_PTR_GET(world_map, HmpHeader)->numTex);

    for (; pass < 2; pass++) {
        for (i = 0; i < F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->count; i++) {
            if (F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].type == 0) {
                if ((F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].hiMemOnly == 0 || g_GameInfo.flag23 != 0) && numDir <= 0 && pass == 0) {
                    hal_VecNormalize(&F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].dir);
                    if (F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].neg != 0) {
                        F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.x = -F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.x;
                        F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.y = -F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.y;
                        F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.z = -F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.z;
                    }
                    if (skipLights == 0) {
                        F5_PTR_SET(g_WorldLights[numDir].next, HalLight, NULL);
                        if (numDir == 0) {
                            F5_PTR_SET(g_WorldLights[0].prev, HalLight, NULL);
                        } else {
                            F5_PTR_SET(g_WorldLights[numDir].prev, HalLight, &g_WorldLights[numDir - 1]);
                            F5_PTR_SET(g_WorldLights[numDir - 1].next, HalLight, &g_WorldLights[numDir]);
                        }
                        g_WorldLights[numDir].type = 1;
                        g_WorldLights[numDir].dir.x = F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].dir.x;
                        g_WorldLights[numDir].dir.y = F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].dir.y;
                        g_WorldLights[numDir].dir.z = F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].dir.z;
                        normCol.x = F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.x / 255.0f;
                        normCol.y = F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.y / 255.0f;
                        normCol.z = F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.z / 255.0f;
                        hal_VecNormalize(&normCol);
                        g_WorldLights[numDir].color.x = normCol.x;
                        g_WorldLights[numDir].color.y = normCol.y;
                        g_WorldLights[numDir].color.z = normCol.z;
                    }
                    F5_PTR_SET(world_hmap.dirLights[numDir], WorldLight, &F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i]);
                    numDir++;
                }
            } else if (F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].type == 1) {
                if (F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].neg != 0 && pass == 1) {
                    F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.x = -F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.x;
                    F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.y = -F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.y;
                    F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.z = -F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i].color.z;
                }
                if (pass == 0) {
                    numNodes += TileLight_AddToMap(&F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i], 0);
                } else {
                    TileLight_AddToMap(&F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->lights[i], 1);
                }
            }
        }
        if (pass == 0) {
            World_InitMapNodes(numNodes + g_WorldMaxTiles + level_config_get_extra_map_nodes());
            if (numNodes == 0) {
                break;
            }
        }
    }

    if (numDir < 4) {
        F5_PTR_SET(world_hmap.dirLights[numDir], WorldLight, NULL);
    }
    world_hmap.ambColor.x = (f32)F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->amb[0];
    world_hmap.ambColor.y = (f32)F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->amb[1];
    world_hmap.ambColor.z = (f32)F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->amb[2];
    g_WorldLightObj.x = (f32)F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->fog[0] / 255.0f;
    g_WorldLightObj.y = (f32)F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->fog[1] / 255.0f;
    g_WorldLightObj.z = (f32)F5_PTR_GET(F5_PTR_GET(world_map, HmpHeader)->lightTable, WorldLightTable)->fog[2] / 255.0f;

    if (skipLights == 0) {
        if (numDir < 4) {
            F5_PTR_SET(g_WorldLights[numDir].next, HalLight, NULL);
            if (numDir == 0) {
                F5_PTR_SET(g_WorldLights[0].prev, HalLight, NULL);
            } else {
                F5_PTR_SET(g_WorldLights[numDir].prev, HalLight, &g_WorldLights[numDir - 1]);
                F5_PTR_SET(g_WorldLights[numDir - 1].next, HalLight, &g_WorldLights[numDir]);
            }
            g_WorldLights[numDir].type = 0;
            g_WorldLights[numDir].color.x = 0.5f;
            g_WorldLights[numDir].color.y = 0.5f;
            g_WorldLights[numDir].color.z = 0.5f;
            numDir++;
        }
        if (numDir > 0) {
            F5_PTR_SET(g_Viewport0Lights, HalLight, g_WorldLights);
        }
    }
    return 1;
}

#define INIT_OBJ(o, flg) \
    do { \
        (o).flags = (flg); \
        F5_PTR_SET((o).lights, void, NULL); \
        (o).numNormals = 0; \
        (o).numVerts = 0; \
        F5_PTR_SET((o).prims, void, NULL); \
        F5_PTR_SET((o).normals, void, NULL); \
        F5_PTR_SET((o).verts, void, NULL); \
        node_pending_pair_clear(&(o)); \
    } while (0)
s32 World_Handler(GameObj *obj, u16 msg, void *msgData) {
    WorldVars *wv = F5_PTR_GET(obj->data, WorldVars);
    switch (msg) {
    case MSG_DESTROY:
        break;
    case MSG_CREATE:
        wv = (WorldVars *)heap_alloc(sizeof(WorldVars), 0);
        F5_PTR_SET(obj->data, void, wv);
        F5_PTR_SET(wv->farObj.next, HalObject, &wv->nearObj);
        F5_PTR_SET(wv->farObj.source, void, NULL);
        F5_PTR_SET(wv->farObj.prev, HalObject, NULL);
        INIT_OBJ(wv->farObj, Level_GetFarTerrainFlags() | 0x80040000);
        F5_PTR_SET(wv->nearObj.next, HalObject, NULL);
        F5_PTR_SET(wv->nearObj.prev, HalObject, &wv->farObj);
        F5_PTR_SET(wv->nearObj.source, void, NULL);
        wv->nearObj.flags = Level_GetNearTerrainFlags();
        wv->nearObj.flags |= 0x80050000;
        F5_PTR_SET(wv->nearObj.lights, void, NULL);
        wv->nearObj.numNormals = 0;
        wv->nearObj.numVerts = 0;
        F5_PTR_SET(wv->nearObj.prims, void, NULL);
        F5_PTR_SET(wv->nearObj.normals, void, NULL);
        F5_PTR_SET(wv->nearObj.verts, void, NULL);
        node_pending_pair_clear(&wv->nearObj);
        F5_PTR_SET(wv->node.child, ModelNode, NULL);
        F5_PTR_SET(wv->node.parent, ModelNode, NULL);
        F5_PTR_SET(wv->node.prev, ModelNode, NULL);
        F5_PTR_SET(wv->node.next, ModelNode, NULL);
        F5_PTR_SET(wv->node.objects, void, &wv->farObj);
        wv->node.nodeFlags = 0;
        hal_MtxIdentity((Mat3x4 *)wv->node.local);
        matrix_scale_mul((Mat3x4 *)wv->node.local, 1.0f, world_hmap.heightScale * 0.0625f, 1.0f);
        wv->frames = 0;
        wv->skyObj = actor_create((void *)sky_weather_actor_handler, NULL, 4, 100);
        break;
    case MSG_DRAW: {
        DrawMsgArgs *data = (DrawMsgArgs *)msgData;
        Vec3f centre;
        void *patches;
        F5_PTR_SET(wv->nearObj.prims, void, NULL);
        if (g_CurrentLevelId == 10) {
            g_WorldDistNear = 22.0f;
            patches = NULL;
        } else {
            patches = World_Draw(&centre, &wv->nearObj.prims, F5_PTR_GET(data->view, HalView)->fovDeg);
        }
        World_UpdateLod(F5_PTR_GET(data->view, HalView));
        {
            f32 zFar = F5_PTR_GET(data->view, HalView)->zFar;
            f32 fogStart = zFar * g_WorldFogBase;
            dl_color_store_and_coldtbl_gradient_set(g_WorldFogColor[0], g_WorldFogColor[1], g_WorldFogColor[2], fogStart, 32.0f / (zFar - fogStart));
        }
        tex_alt_state_flag_set(1);
        {
            u8 ok = 0;
            if (g_InFrontend != 1) {
                wv->frames++;
                if (wv->frames > 4 && !(g_GameInfoFlags & 1) && !(g_LoopFlags & 1)) {
                    ok = (g_PlayerDying == 0);
                }
            }
            if (ok == 1) {
                Vec3f dir;
                dir.x = F5_PTR_GET(g_Viewports.cam, ViewCam)->view.m[2];
                dir.y = F5_PTR_GET(g_Viewports.cam, ViewCam)->view.m[5];
                dir.z = F5_PTR_GET(g_Viewports.cam, ViewCam)->view.m[8];
                hal_VecNormalize(&dir);
                if (three_component_dot_product(&dir, &wv->lastDir) >= 0.9999f) {
                    g_HalRenderEnableMask |= 0x11;
                    g_HalRenderDisableMask &= ~0x11;
                    wv->farObj.flags = (wv->farObj.flags & ~0x30000000) | 0x30000000;
                    wv->nearObj.flags = (wv->farObj.flags & ~0x30000000) | 0x30000000;
                } else {
                    g_HalRenderDisableMask |= 0x11;
                    g_HalRenderEnableMask &= ~0x11;
                    wv->farObj.flags &= ~0x30000000;
                    wv->nearObj.flags &= ~0x30000000;
                }
                if (g_InFrontend == 0 && !(g_HalRenderEnableMask & 1) && !TowCable_IsIdle()) {
                    g_HalRenderEnableMask |= 0x11;
                    g_HalRenderDisableMask &= ~0x11;
                }
            }
        }
        wv->lastDir.x = F5_PTR_GET(g_Viewports.cam, ViewCam)->view.m[2];
        wv->lastDir.y = F5_PTR_GET(g_Viewports.cam, ViewCam)->view.m[5];
        wv->lastDir.z = F5_PTR_GET(g_Viewports.cam, ViewCam)->view.m[8];
        hal_VecNormalize(&wv->lastDir);
        if (patches != NULL) {
            F5_PTR_SET(wv->farObj.prims, void, patches);
            hal_MtxSetScale((Mat3x4 *)wv->node.local, 1.0f, world_hmap.heightScale * 0.0625f, 1.0f);
            vec3_add_inplace((Mat3x4 *)wv->node.local, centre.x, centre.y, centre.z);
            F5_PTR_SET(wv->node.next, ModelNode, F5_PTR_LOAD(F5_PTR_GET(data->drawList[1], F5Ptr32), ModelNode));
            if (F5_PTR_GET(wv->node.next, ModelNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(wv->node.next, ModelNode)->prev, ModelNode, &wv->node);
            }
            F5_PTR_STORE(F5_PTR_GET(data->drawList[1], F5Ptr32), ModelNode, &wv->node);
            F5_PTR_SET(wv->node.prev, ModelNode, NULL);
        }
        if (g_InFrontend != 1 || g_CurrentLevelId != 19) {
            actor_send_msg(wv->skyObj, 4, data);
        }
        attract_state_word_set_a(g_HalRenderEnableMask);
        attract_state_word_set_b(g_HalRenderDisableMask);
        break;
    }
    }
    return 1;
}

void World_FlattenTiles(s32 levelId) {
    u8 *mask;
    u16 *gridPtr;
    s32 x;
    s32 z;
    s32 m;
    s32 i;
    HmpTileInfo *tile;

    mask = heap_alloc(F5_PTR_GET(world_map, HmpHeader)->numTiles, 0);
    mem_fill_byte_fast(mask, 0xFF, F5_PTR_GET(world_map, HmpHeader)->numTiles);

    gridPtr = F5_PTR_GET(world_hmap.tileGrid, u16);
    for (z = 0; z < world_hmap.height; z++) {
        for (x = 0; x < world_hmap.width; x++, gridPtr++) {
            m = mask[*gridPtr & 0x1FFF];
            if (x > 0) {
                u16 g = F5_PTR_GET(world_hmap.tileGrid, u16)[z * world_hmap.width + x - 1];
                if (!(g & 0xC000)) {
                    m &= ~0x10;
                }
                if (!(g & 0x8000)) {
                    m &= ~1;
                }
            }
            if (x < world_hmap.width - 1) {
                u16 g = F5_PTR_GET(world_hmap.tileGrid, u16)[z * world_hmap.width + x + 1];
                if (!(g & 0xC000)) {
                    m &= ~0x20;
                }
                if (!(g & 0x8000)) {
                    m &= ~2;
                }
            }
            if (z > 0) {
                u16 g = F5_PTR_GET(world_hmap.tileGrid, u16)[x + (z - 1) * world_hmap.width];
                if (!(g & 0xC000)) {
                    m &= ~0x40;
                }
                if (!(g & 0x8000)) {
                    m &= ~4;
                }
            }
            if (z < world_hmap.height - 1) {
                u16 g = F5_PTR_GET(world_hmap.tileGrid, u16)[x + (z + 1) * world_hmap.width];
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

    tile = F5_PTR_GET(world_hmap.tiles, HmpTileInfo);
    for (i = 0; i < F5_PTR_GET(world_map, HmpHeader)->numTiles; i++, tile++) {
        u8 flags = tile->flags;
        m = mask[i];
        if (!(flags & 0x18)) {
            if (flags & 2) {
                if (m & 0x40) {
                    tile->h[0][1] = tile->h[0][0] + (tile->h[0][2] - tile->h[0][0]) / 2;
                    tile->h[0][3] = tile->h[0][2] + (tile->h[0][4] - tile->h[0][2]) / 2;
                }
                if (m & 0x10) {
                    tile->h[1][0] = tile->h[0][0] + (tile->h[2][0] - tile->h[0][0]) / 2;
                    tile->h[3][0] = tile->h[2][0] + (tile->h[4][0] - tile->h[2][0]) / 2;
                }
                if (m & 0x20) {
                    tile->h[1][4] = tile->h[0][4] + (tile->h[2][4] - tile->h[0][4]) / 2;
                    tile->h[3][4] = tile->h[2][4] + (tile->h[4][4] - tile->h[2][4]) / 2;
                }
                if (m & 0x80) {
                    tile->h[4][1] = tile->h[4][0] + (tile->h[4][2] - tile->h[4][0]) / 2;
                    tile->h[4][3] = tile->h[4][2] + (tile->h[4][4] - tile->h[4][2]) / 2;
                }
                tile->h[1][1] = tile->h[0][0] + (tile->h[2][2] - tile->h[0][0]) / 2;
                tile->h[1][2] = tile->h[0][2] + (tile->h[2][2] - tile->h[0][2]) / 2;
                tile->h[1][3] = tile->h[0][2] + (tile->h[2][4] - tile->h[0][2]) / 2;
                tile->h[2][1] = tile->h[2][0] + (tile->h[2][2] - tile->h[2][0]) / 2;
                tile->h[2][3] = tile->h[2][2] + (tile->h[2][4] - tile->h[2][2]) / 2;
                tile->h[3][1] = tile->h[2][0] + (tile->h[4][2] - tile->h[2][0]) / 2;
                tile->h[3][2] = tile->h[2][2] + (tile->h[4][2] - tile->h[2][2]) / 2;
                tile->h[3][3] = tile->h[2][2] + (tile->h[4][4] - tile->h[2][2]) / 2;
            } else if (flags & 1) {
                s32 base;
                s32 d;
                s32 e;
                s32 a;
                s32 b;
                if (m & 4) {
                    base = tile->h[0][0];
                    d = tile->h[0][4] - base;
                    tile->h[0][1] = base + d / 4;
                    tile->h[0][2] = base + d / 2;
                    tile->h[0][3] = base + (d * 3) / 4;
                }
                if (m & 2) {
                    base = tile->h[0][4];
                    d = tile->h[4][4] - base;
                    tile->h[1][4] = base + d / 4;
                    tile->h[2][4] = base + d / 2;
                    tile->h[3][4] = base + (d * 3) / 4;
                }
                if (m & 1) {
                    base = tile->h[0][0];
                    d = tile->h[4][0] - base;
                    tile->h[1][0] = base + d / 4;
                    tile->h[2][0] = base + d / 2;
                    tile->h[3][0] = base + (d * 3) / 4;
                }
                if (m & 8) {
                    base = tile->h[4][0];
                    d = tile->h[4][4] - base;
                    tile->h[4][1] = base + d / 4;
                    tile->h[4][2] = base + d / 2;
                    tile->h[4][3] = base + (d * 3) / 4;
                }
                base = tile->h[0][0];
                d = tile->h[4][4] - base;
                tile->h[1][1] = base + d / 4;
                tile->h[2][2] = base + d / 2;
                tile->h[3][3] = base + (d * 3) / 4;
                e = (tile->h[4][4] - tile->h[0][4]) / 4 + tile->h[0][4];
                base = tile->h[1][1];
                d = e - base;
                tile->h[1][2] = base + d / 3;
                tile->h[2][3] = tile->h[2][2] + (((tile->h[4][4] - tile->h[0][4]) / 2 + tile->h[0][4]) - tile->h[2][2]) / 2;
                tile->h[1][3] = base + (d * 2) / 3;
                d = tile->h[3][3] - (base = ((tile->h[4][0] - tile->h[0][0]) * 3) / 4 + tile->h[0][0]);
                tile->h[3][1] = base + d / 3;
                tile->h[3][2] = base + (d * 2) / 3;
                base = (tile->h[4][0] - tile->h[0][0]) / 2 + tile->h[0][0];
                tile->h[2][1] = base + (tile->h[2][2] - base) / 2;
            }
        }
    }

    heap_free(mask);
}

void World_Init(s32 maxTiles) {
    char buf[40];
    g_WorldMaxTiles = maxTiles;
    sprintf(g_WorldName, "level/lv_%c", g_CurrentLevelId < 10 ? g_CurrentLevelId + '0' : g_CurrentLevelId + 'W');
    F5_PTR_SET(world_map, HmpHeader, NULL);
    if (g_CurrentLevelId != 10) {
        TileCache_Init(maxTiles);
        F5_PTR_SET(sorted_pool, TileNode, heap_alloc(maxTiles * 0x18, 0));
    }
    World_Load(0, g_WorldName, g_WorldName);
    level_objects_load(g_WorldName);
    sprintf(buf, "%s/ref_TM", g_WorldName);
    Glow_LoadTexture(buf);
    Water_Init(&world_hmap, F5_PTR_GET(world_map, HmpHeader)->numTiles);
    g_WorldFogBase = 0.9f;
    if (g_CurrentLevelId == 2) {
        g_WorldFogBase = 0.3f;
    }
    g_WorldFogScale = 5.0f;
    level_config_get_sky_horizon_rgb(g_WorldFogColor);
    color_rgb_bytes_store(g_WorldFogColor[0], g_WorldFogColor[1], g_WorldFogColor[2]);
    tex_alt_state_flag_set(1);
    g_WorldDistNear_b2 = 16.0f;
    g_WorldDistFar = 24.0f;
    g_WorldDistNear = 16.0f;
    g_WorldLodHighY = (g_CurrentLevelId == 12) ? -2.0f : 2.0f;
    g_WorldLodLowY = (g_CurrentLevelId == 12) ? -20.0f : -8.0f;
    g_ViewScale = 1.0f;
    if (g_InFrontend == 0 && g_CurrentLevelId != 17) {
        World_FlattenTiles(g_CurrentLevelId);
    }
    g_HalRenderDisableMask = 0;
    g_HalRenderEnableMask = 0;
}

void World_UpdateLod(HalView *fogOut) {
    f32 y = F5_PTR_GET(g_ViewCamera, ViewCam)->view.m[10];
    f32 f;

    if (y > g_WorldLodHighY || g_WorldLodHighY <= g_WorldLodLowY) {
        g_WorldDistNear = g_WorldDistNear_b2;
    } else if (y < g_WorldLodLowY) {
        g_WorldDistNear = g_WorldDistFar;
    } else {
        g_WorldDistNear = g_WorldDistNear_b2 + ((g_WorldDistFar - g_WorldDistNear_b2) * (y - g_WorldLodHighY)) / (g_WorldLodLowY - g_WorldLodHighY);
    }
    if (g_CurrentLevelId == 10) {
        g_WorldDistNear = 22.0f;
    }
    if (g_CurrentLevelId == 2 || g_CurrentLevelId == 19) {
        g_world_patch_min_split_dist_sq = 0.0f;
    } else {
        f32 v = g_WorldFogBase * 0.7f;
        g_world_patch_min_split_dist_sq = v;
        g_world_patch_min_split_dist_sq = (v * v) * g_WorldDistNear * g_WorldDistNear;
    }
    f = (g_WorldDistNear - g_WorldDistNear * 0.25f) + 1.0f;
    fogOut->zFar = f + f;
}

void World_Shutdown(void) {
    if (F5_PTR_GET(world_map, HmpHeader) != NULL) {
        heap_free(F5_PTR_GET(world_hmap.cellHeads, u16));
        heap_free(F5_PTR_GET(world_hmap.texTable, u16));
        heap_free(F5_PTR_GET(world_map, HmpHeader));
        F5_PTR_SET(world_map, HmpHeader, NULL);
    }
    if (g_CurrentLevelId != 0xA) {
        TileTexCache_Free();
        TileCache_Free();
        heap_free(F5_PTR_GET(map_nodes_pool, NodeC));
        heap_free(F5_PTR_GET(sorted_pool, TileNode));
    }
}

void World_SetViewAspect(f32 aspectScale) {
    g_ViewScale = aspectScale;
}

void World_SetDetail(f32 distNear, f32 distFar) {
    g_WorldDistNear_b2 = distNear;
    g_WorldDistFar = distFar;
}
