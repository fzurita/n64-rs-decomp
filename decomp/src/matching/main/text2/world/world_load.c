/* Merged Pure-C TU: main/text2/world/world_load (18 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u16 prev;
    u16 next;
    s32 unk4;
    s32 unk8;
} NodeC;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct {
    u8 pad0[3];
    s8 f03;
    s8 f04;
    u8 pad5[0x19];
} TileMeta;
typedef struct {
    u16 *grid;
    TileMeta *meta;
    u8 pad8[0x18];
    f32 originX;
    u8 pad24[8];
    f32 originZ;
    u8 pad30[8];
    u16 gridW;
    u16 gridH;
} TerrainInfo;
typedef struct {
    u8 pad0[8];
    s16 x;
    s16 y;
    s16 z;
    u8 padE[2];
    s8 f10;
} TileSubObj;
typedef struct {
    u8 pad0[0x20];
    TileSubObj sub;
} TileObj;
typedef struct TileNode TileNode;
struct TileNode {
    TileNode *next;
    TileNode *prev;
    f32 distSq;
    s32 gx;
    s32 gz;
    TileObj *obj;
};
typedef struct DrawPatch DrawPatch;
struct DrawPatch {
    DrawPatch *next;
    DrawPatch *prev;
    u8 pad8[8];
    u8 lod[5];
    u8 pad15;
    u16 morph[5];
};
typedef struct {
    u8 pad0[0x14];
    u16 flags;
    u8 pad16[0xA];
    DrawPatch patch;
    u8 pad40[0x14];
    u8 col0[4];
    u8 pad58[0xC];
    u8 col1[4];
    u8 pad68[0x3C];
    u8 col2[4];
    u8 padA8[0xC];
    u8 col3[4];
} TerrainTile;
typedef struct SortNode SortNode;
struct SortNode {
    SortNode *prev;
    SortNode *next;
    f32 dist;
    s32 gx;
    s32 gz;
    TerrainTile *tile;
};
typedef struct {
    u8 pad0[0xC];
    u32 flags;
} GlobalState;
typedef struct {
    f32 m[3][3];
    Vec3f t;
} Matrix;
typedef struct {
    u8 pad0[0x28];
    Matrix view;
} ViewCam;
typedef struct {
    u8 pad0[0x14];
    Vec3f origin;
} TerrainInfo_u7;
typedef struct {
    u8 pad0[0x20];
    u8 patch;
} TileObj_u7;
typedef struct {
    u8 pad0[0x14];
    TileObj_u7 *tile;
} VisibleTile;
typedef struct {
    u8 pad0[2];
    u8 flags;
    u8 pad3[0x1E - 3];
} TileInfo;
typedef struct {
    u16 *map;
    TileInfo *tiles;
    u8 pad8[0x18];
    f32 originX;
    f32 unk24;
    f32 unk28;
    f32 originZ;
    u8 pad30[8];
    u16 width;
    u16 height;
} MapState;
typedef struct {
    u8 pad0[2];
    u8 flags;
    s8 minH;
    s8 maxH;
    s8 h[5][5];
} TileInfo_u10;
typedef struct {
    u16 unk0;
    u16 unk2;
} TexEntry;
typedef struct {
    Vec3f color;
    u8 type;
    u8 neg;
    u8 padE;
    u8 flag1B;
    Vec3f dir;
    f32 radius;
} WorldLight;
typedef struct {
    s32 count;
    u8 amb[4];
    u8 fog[4];
    WorldLight lights[1];
} WorldLightTable;
typedef struct {
    Vec3f origin;
    u32 padC;
    f32 heightScale;
    u32 pad14;
    u16 numTiles;
    u16 numTex;
    TileInfo_u10 *tiles;
    WorldLightTable *lightTable;
    u16 width;
    u16 height;
    u16 tileGrid[1];
} HmpHeader;
typedef struct HalLight HalLight;
struct HalLight {
    HalLight *next;
    HalLight *prev;
    u8 type;
    u8 pad9[0xF];
    Vec3f dir;
    Vec3f color;
    u8 pad30[0x28];
};
typedef struct {
    u16 *tileGrid;
    TileInfo_u10 *tiles;
    u16 *cellHeads;
    u16 *texTable;
    f32 heightScale;
    Vec3f origin;
    f32 minX;
    f32 maxX;
    f32 sizeX;
    f32 minZ;
    f32 maxZ;
    f32 sizeZ;
    u16 width;
    u16 height;
    Vec3f ambColor;
    WorldLight *dirLights[4];
} WorldMap;
typedef struct HalObject HalObject;
struct HalObject {
    HalObject *next;
    HalObject *prev;
    void *source;
    u32 flags;
    void *lights;
    s32 numVerts;
    s32 numNormals;
    u32 pad1C;
    void *prims;
    void *verts;
    void *normals;
    u8 pad2C[0x30];
};
typedef struct HalNode HalNode;
struct HalNode {
    HalNode *next;
    HalNode *prev;
    HalNode *parent;
    HalNode *children;
    HalObject *objects;
    s32 unk_14;
    u32 pad18;
    Matrix local;
};
typedef struct {
    HalNode node;
    HalObject farObj;
    HalObject nearObj;
    u16 skyObj;
    u16 pad106;
    s32 frames;
    Vec3f lastDir;
} WorldVars;
typedef struct {
    u8 pad0[4];
    WorldVars *data;
} GameObj;
typedef struct {
    u8 pad0[0x20];
    f32 fovDeg;
    u32 pad24;
    f32 zFar;
} HalView;
typedef struct {
    HalView *view;
    HalNode **drawList0;
    HalNode **drawList1;
} DrawMsgArgs;
typedef struct {
    u32 pad0;
    ViewCam *cam;
} Viewport;
typedef struct {
    u8 pad0[0x10];
    f32 heightScale;
} TerrainInfo_u11;
typedef struct {
    u8 pad0[2];
    u8 flags;
    s8 minY;
    s8 maxY;
    s8 h[25];
} TileInfo_u12;
typedef struct {
    u16 *grid;
    TileInfo_u12 *tiles;
    u8 pad8[0x30];
    u16 width;
    u16 height;
} WorldMap_u12;
typedef struct {
    u8 pad0[0x18];
    u16 numTiles;
} WorldHeader;
typedef struct { u8 pad[0x18]; u16 f18; } World_8003c758;
typedef struct {
    u8 pad0[0x50];
    f32 y;
} ShipPos;
typedef struct {
    u8 pad0[0x28];
    f32 unk28;
} FogOut;
typedef struct { u8 pad[8]; void *f8; void *fC; } S_8003ca98;

extern u16 D_80127b90;
extern u16 D_80127b98;
extern s16 D_80121840[];
extern s16 D_801218e0[];
extern s32 D_80123980;
extern s32 D_80123984;
extern s32 D_80123988;
extern s32 D_8012398c;
extern f32 D_801279a0;
extern u16 D_8012181c;
extern f32 D_80091f64[5];
extern f32 D_80091f84;
extern f32 D_80091f7c;
extern f32 D_80091f80;
extern Vec3f D_801217e0[5];
extern f32 D_80121820;
extern void *D_80128620;
extern s32 D_80128630;
extern void *D_80128638[2];
extern s32 D_80128644;
extern s32 D_8012946c;
extern HalLight D_801279f0[];
extern Vec3f D_80127b80;
extern s32 D_801288cc;
extern s32 D_801294f0;
extern HalLight *D_801298f4;
extern u32 D_800fe60c;
extern u8 D_80121709;
extern u32 D_80121720;
extern s32 D_80121740;
extern u8 D_801279e8[3];
extern f32 D_80127b8c;
extern u8 D_80129408;
extern Viewport D_801298e8;
extern f32 D_80121824;
extern f32 D_80121828;
extern f32 D_8012182c;
extern f32 D_80121830;
extern char D_80127b50[];
extern f32 D_80127b7c;

extern void hal_VecCross(Vec3f *, Vec3f *, Vec3f *);
extern TileObj *TileCache_Get(s32, s32, s32);
extern void TileCache_Touch(TileObj *, f32);
extern void Water_DrawTile(TerrainTile *, DrawPatch *, u8);
extern void TileLight_UpdateTile(TerrainTile *);
extern void TileCache_Age(void);
extern f32 __sinf(f32);
extern f32 __cosf(f32);
extern void hal_MtxTransformPoint(Matrix *, Vec3f *, Vec3f *);
extern void *gsys_malloc(u32, s32);
extern s32 drive_ring_post_open(s32, s32, s32, char *, s32);
extern u8 gsys_UnloadResource(s32, s32);
extern u32 drive_entry_stored_size(s32, char *);
extern u8 drive_ring_post_read(s32, s32, s32, s32, u32, void *);
extern void World_InitTexAnims(u16);
extern s32 TileLight_AddToMap(WorldLight *, s32);
extern s32 level_config_get_extra_map_nodes(void);
extern int abs(int);
extern void node_pending_pair_clear(HalObject *);
extern void dl_color_store_and_coldtbl_gradient_set(u8, u8, u8, f32, f32);
extern void tex_alt_state_flag_set(s32);
extern void attract_state_word_set_a(u32);
extern void attract_state_word_set_b(u32);
extern void hal_MtxIdentity(Matrix *);
extern void vec3_add_inplace(Matrix *, f32, f32, f32);
extern void matrix_scale_mul(Matrix *, f32, f32, f32);
extern void hal_MtxSetScale(Matrix *, f32, f32, f32);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern void actor_send_msg(u16, s32, void *);
extern u16 actor_create(void *, void *, s32, s32);
extern s32 sky_weather_actor_handler(void *, u16, void *);
extern u32 Level_GetFarTerrainFlags(void);
extern u32 Level_GetNearTerrainFlags(void);
extern u8 TowCable_IsIdle(void);
extern void heap_free(void *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void color_rgb_bytes_store(u8, u8, u8);
extern void Water_Init(void *, u16);
extern void level_objects_load(char *);
extern void TileCache_Init(s32);
extern void Glow_LoadTexture(char *);
extern void level_config_get_sky_horizon_rgb(u8 *);
extern s32 TileCache_Free(void);
extern s32 TileTexCache_Free(void);
void World_UpdateLod(FogOut *arg0);

void World_InitMapNodes(s32 arg0) {
    extern void *heap_alloc(s32, s32);
    extern NodeC *D_80127b9c;

    s32 i;
    u16 inv;

    D_80127b9c = heap_alloc(arg0 * 0xC, 0);
    for (i = 0; i < arg0; i++) {
        D_80127b9c[i].prev = i - 1;
        D_80127b9c[i].next = i + 1;
        D_80127b9c[i].unk8 = 0;
    }
    inv = 0xFFFF;
    D_80127b98 = inv;
    D_80127b90 = 0;
    D_80127b9c[arg0 - 1].next = inv;
    D_80127b9c[0].prev = inv;
}

s32 World_ScanLeftEdge(Vec3f *arg0, Vec3f *arg1, s32 arg2) {
    if (arg1->z > arg0->z) {
        f32 slope = (arg1->x - arg0->x) / (arg1->z - arg0->z);
        s32 z0 = (s32)arg0->z;
        s32 z1 = (s32)arg1->z;
        if (slope < 0.0f) {
            for (; z0 < z1; z0++) {
                D_80121840[arg2] = (s16)(arg0->x + ((f32)(z0 + 1) - arg0->z) * slope);
                arg2++;
            }
            D_80121840[arg2] = (s16)arg1->x;
        } else {
            if (arg2 == 0 || arg0->x < (f32)D_80121840[arg2]) {
                D_80121840[arg2] = (s16)arg0->x;
            }
            for (z0 = z0 + 1; z0 <= z1; z0++) {
                arg2++;
                D_80121840[arg2] = (s16)(arg0->x + ((f32)z0 - arg0->z) * slope);
            }
        }
    }
    return arg2;
}

s32 World_ScanRightEdge(Vec3f *arg0, Vec3f *arg1, s32 arg2) {
    if (arg1->z > arg0->z) {
        f32 slope = (arg1->x - arg0->x) / (arg1->z - arg0->z);
        s32 z0 = (s32)arg0->z;
        s32 z1 = (s32)arg1->z;
        if (slope < 0.0f) {
            if (arg2 == 0 || (f32)D_801218e0[arg2] < arg0->x) {
                D_801218e0[arg2] = (s16)arg0->x;
            }
            for (z0 = z0 + 1; z0 <= z1; z0++) {
                arg2++;
                D_801218e0[arg2] = (s16)(arg0->x + ((f32)z0 - arg0->z) * slope);
            }
        } else {
            for (; z0 < z1; z0++) {
                D_801218e0[arg2] = (s16)(arg0->x + ((f32)(z0 + 1) - arg0->z) * slope);
                arg2++;
            }
            D_801218e0[arg2] = (s16)arg1->x;
        }
    }
    return arg2;
}

void World_ClipSpan(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, f32 arg3) {
    extern f32 hal_VecNormalize(Vec3f *);
    extern s8 D_80121980[64][64];
    extern s8 D_80122980[64][64];

    Vec3f e1;
    Vec3f e2;
    Vec3f n;
    Vec3f *v0 = arg0;
    Vec3f *v1 = arg1;
    Vec3f *v2 = arg2;
    f32 d;
    s32 zCount;
    s32 zStart;
    s32 zEnd;
    s32 z;

    while (v0->z > v1->z || v0->z > v2->z) {
        Vec3f *tmp = v0;
        v0 = v1;
        v1 = v2;
        v2 = tmp;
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
            s32 x = D_80121840[i];
            s32 xEnd = D_801218e0[i];
            for (; x <= xEnd; x++) {
                f32 val = -d / n.y;
                if (n.x > 0.0f) val -= (n.x * (f32)(x + 1)) / n.y; else val -= (n.x * (f32)x) / n.y;
                if (n.z > 0.0f) val -= (n.z * (f32)(z + 1)) / n.y; else val -= (n.z * (f32)z) / n.y;
                val = (f32)(s32)(val * arg3);
                val = (val > 127.0f) ? 127.0f : ((val < -128.0f) ? -128.0f : val);
                D_80122980[z][x] = (s8)(s32)val;
            }
        }
    } else {
        s32 i = 0;
        for (z = zStart; z <= zEnd; z++, i++) {
            s32 x = D_80121840[i];
            s32 xEnd = D_801218e0[i];
            for (; x <= xEnd; x++) {
                f32 val = -d / n.y;
                if (n.x > 0.0f) val -= (n.x * (f32)(x + 1)) / n.y; else val -= (n.x * (f32)x) / n.y;
                if (n.z > 0.0f) val -= (n.z * (f32)(z + 1)) / n.y; else val -= (n.z * (f32)z) / n.y;
                val = (f32)(s32)(val * arg3);
                val = (val > 127.0f) ? 127.0f : ((val < -128.0f) ? -128.0f : val);
                D_80121980[z][x] = (s8)(s32)val;
            }
        }
    }
}

void World_CullCells(Vec3f *arg0) {
    extern s8 D_80121980[64][64];
    extern s8 D_80122980[64][64];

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

    scale = 512.0f / D_801279a0;
    minX = maxX = arg0[0].x;
    minZ = maxZ = arg0[0].z;

    for (i = 1; i < 5; i++) {
        if (arg0[i].x < minX) {
            minX = arg0[i].x;
        } else if (arg0[i].x > maxX) {
            maxX = arg0[i].x;
        }
        if (arg0[i].z < minZ) {
            minZ = arg0[i].z;
        } else if (arg0[i].z > maxZ) {
            maxZ = arg0[i].z;
        }
    }

    D_80123980 = (minX < 0.0f) ? ((s32)minX - 1) : (s32)minX;
    D_80123984 = (maxX >= 0.0f) ? ((s32)maxX + 1) : (s32)maxX;
    D_80123988 = (minZ < 0.0f) ? ((s32)minZ - 1) : (s32)minZ;
    D_8012398c = (maxZ >= 0.0f) ? ((s32)maxZ + 1) : (s32)maxZ;

    for (i = 0; i < 5; i++) {
        pts[i].x = arg0[i].x - D_80123980;
        pts[i].y = arg0[i].y;
        pts[i].z = arg0[i].z - D_80123988;
    }

    D_80123984 -= D_80123980;
    D_8012398c -= D_80123988;

    for (z = 0; z < D_8012398c; z++) {
        for (x = 0; x < D_80123984; x++) {
            D_80121980[z][x] = D_80122980[z][x] = -128;
        }
    }

    World_ClipSpan(&pts[0], &pts[1], &pts[2], scale);
    World_ClipSpan(&pts[0], &pts[2], &pts[3], scale);
    World_ClipSpan(&pts[0], &pts[3], &pts[4], scale);
    World_ClipSpan(&pts[0], &pts[4], &pts[1], scale);
    World_ClipSpan(&pts[1], &pts[4], &pts[3], scale);
    World_ClipSpan(&pts[3], &pts[2], &pts[1], scale);
}

TileNode *World_CollectTiles(Vec3f *arg0, Vec3f *arg1) {
    extern s8 D_80121980[];
    extern s8 D_80122980[];
    extern TileNode *D_80123990[64][64];
    extern TerrainInfo D_80127990;
    extern TileNode *D_801279ec;

    TileNode *cur = NULL;
    TileNode *head = NULL;
    s32 count = 0;
    s32 clamped = 0;
    s32 w = D_80123984;
    s32 h = D_8012398c;
    f32 dz = ((f32)D_80123988 - arg0->z) + 0.5f;
    u16 *gridPtr;
    s32 z;
    s32 x;

    {
        s32 gridW = D_80127990.gridW;
        s32 minX = D_80123980;
        u16 *base = D_80127990.grid;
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

    if (D_80123988 >= (s32)D_80127990.gridH) {
        clamped = 1;
        gridPtr += D_80127990.gridW * (D_80127990.gridH - 1);
    } else if (D_80123988 < 0) {
        clamped = 1;
    } else {
        gridPtr += D_80127990.gridW * D_80123988;
    }

    if (D_80123980 + D_80123984 >= (s32)D_80127990.gridW) {
        clamped = 1;
    }
    if (D_80123988 + D_8012398c >= (s32)D_80127990.gridH) {
        clamped = 1;
    }

    for (z = 0; z < h; z++) {
        f32 dx = ((f32)D_80123980 - arg0->x) + 0.5f;
        for (x = 0; x < w; x++) {
            s32 idx = x + (z << 6);
            if (D_80121980[idx] != -128 || D_80122980[idx] != -128) {
                TileMeta *meta = &D_80127990.meta[*gridPtr & 0x1FFF];
                if (D_80121980[idx] < meta->f03 || meta->f04 < D_80122980[idx]) {
                    D_80122980[idx] = 0x7F;
                    D_80121980[idx] = 0x7F;
                    D_80123990[z][x] = NULL;
                } else {
                    TileNode *node = &D_801279ec[count];
                    count++;
                    if (count >= (s32)D_8012181c) {
                        break;
                    }
                    {
                        TileObj *obj = TileCache_Get(x + D_80123980, z + D_80123988, 1);
                        node->obj = obj;
                        if (obj != NULL) {
                            node->gx = x;
                            node->gz = z;
                            node->distSq = dx * dx + dz * dz;
                            TileCache_Touch(obj, 1.0f);
                        }
                    }
                    if (node->obj == NULL) {
                        count--;
                        D_80122980[idx] = 0x7E;
                        D_80121980[idx] = 0x7E;
                        D_80123990[z][x] = NULL;
                    } else {
                        TileSubObj *sub;
                        D_80123990[z][x] = node;
                        sub = &node->obj->sub;
                        sub->x = (s16)(s32)((((f32)(x + D_80123980) + (f32)(x + D_80123980)) + D_80127990.originX - arg1->x) * 512.0f * 0.5f);
                        sub->z = (s16)(s32)((((f32)(z + D_80123988) + (f32)(z + D_80123988)) + D_80127990.originZ - arg1->z) * 512.0f * 0.5f);
                        sub->y = 0;
                        sub->f10 = 0;
                        if (cur == NULL) {
                            head = node;
                            head->prev = NULL;
                            head->next = NULL;
                        } else {
                            f32 distSq = node->distSq;
                            if (cur->distSq < distSq) {
                                TileNode *next = cur->next;
                                while (next != NULL) {
                                    next = cur->next;
                                    if (distSq <= next->distSq) {
                                        break;
                                    }
                                    cur = next;
                                    next = cur->next;
                                }
                                node->next = next;
                                if (next != NULL) {
                                    next->prev = node;
                                } else {
                                    head = node;
                                }
                                node->prev = cur;
                                cur->next = node;
                            } else {
                                TileNode *prev;
                                while ((prev = cur->prev) != NULL) {
                                    if (prev->distSq <= distSq) {
                                        break;
                                    }
                                    cur = prev;
                                }
                                node->prev = prev;
                                if (prev != NULL) {
                                    prev->next = node;
                                }
                                node->next = cur;
                                cur->prev = node;
                            }
                        }
                        cur = node;
                    }
                }
            } else {
                D_80123990[z][x] = NULL;
            }
            if (!clamped || (x + D_80123980 >= 0 && x + D_80123980 + 1 < (s32)D_80127990.gridW)) {
                gridPtr++;
            }
            dx += 1.0f;
        }
        if (!clamped) {
            gridPtr += (D_80127990.gridW - w);
        } else {
            if (D_80123980 < 0) {
                gridPtr = D_80127990.grid;
            } else if (D_80123980 >= (s32)D_80127990.gridW) {
                gridPtr = D_80127990.grid + (D_80127990.gridW - 1);
            } else {
                gridPtr = D_80127990.grid + D_80123980;
            }
            if (D_80123988 + z + 1 >= (s32)D_80127990.gridH) {
                gridPtr += D_80127990.gridW * (D_80127990.gridH - 1);
            } else if (D_80123988 + z >= 0) {
                gridPtr += D_80127990.gridW * (D_80123988 + z + 1);
            }
        }
        dz += 1.0f;
    }
    if ((((u32)arg0 << 1) & 1U) != 0U) {
        s32 z = (s32)gridPtr;
        do { z += (s32)gridPtr; z += (s32)gridPtr; z += (s32)gridPtr; } while (0); 
        *(s32 *)arg0 = z;
    }
    return head;
}

s32 World_LinkPatches(SortNode *arg0, DrawPatch **arg1) {
    extern GlobalState D_80121710;
    extern SortNode *D_80123990[64][64];

    DrawPatch *split = NULL;
    SortNode *node;
    SortNode *stopNode;
    s32 band;
    s32 score;
    DrawPatch *patch;

    if (arg0 == NULL) {
        return 0;
    }

    band = 0;
    stopNode = NULL;
    while (arg0->dist < D_80091f64[band + 1]) {
        band++;
    }

    node = arg0;
    score = 0;
    while (1) {
        TerrainTile *tile = node->tile;
        u16 flags = tile->flags;
        u8 lod;
        f32 morph;
        patch = &tile->patch;

        while (node->dist < D_80091f64[band + 1]) {
            band++;
            if (band == 3) {
                stopNode = node->prev;
            }
        }

        switch (band) {
            case 0:
                score += 1;
                lod = 2;
                morph = 0.0f;
                break;
            case 1:
                score += 2;
                lod = 1;
                morph = (node->dist - D_80091f64[2]) / (D_80091f64[1] - D_80091f64[2]);
                break;
            case 2:
                score += 2;
                lod = 1;
                morph = 0.0f;
                break;
            case 3:
                score += 3;
                lod = 0;
                morph = (node->dist - D_80091f64[4]) / (D_80091f64[3] - D_80091f64[4]);
                break;
            default:
                score += 3;
                lod = 0;
                morph = 0.0f;
                break;
        }

        if (flags & 8) {
            morph = 0.0f;
            lod = 1;
            if (D_80121710.flags & 0x08000000) {
                node->tile->col0[1] = node->tile->col0[2] = node->tile->col1[0] = node->tile->col1[2] =
                    node->tile->col2[0] = node->tile->col2[2] = node->tile->col3[1] = node->tile->col3[2] = 0;
            }
        } else if (flags & 4) {
            lod = 2;
            if (D_80121710.flags & 0x08000000) {
                node->tile->col0[0] = node->tile->col0[1] = node->tile->col0[2] = 0xFF;
                node->tile->col1[0] = node->tile->col1[1] = node->tile->col1[2] = 0;
                node->tile->col2[0] = 0xFF;
                node->tile->col2[1] = 0xFF;
                node->tile->col2[2] = 0;
                node->tile->col3[0] = 0xFF;
                node->tile->col3[1] = 0;
                node->tile->col3[2] = 0xFF;
            }
        }

        if (lod == 2) {
            patch->lod[0] = patch->lod[1] = patch->lod[2] = patch->lod[3] = patch->lod[4] = lod;
            patch->morph[0] = patch->morph[1] = patch->morph[2] = patch->morph[3] = patch->morph[4] = 0;
        } else {
            patch->lod[0] = patch->lod[1] = patch->lod[2] = patch->lod[3] = patch->lod[4] = lod;
            patch->morph[0] = patch->morph[1] = patch->morph[2] = patch->morph[3] = patch->morph[4] = (u16)(morph * 65535.0f);
        }

        if (node->tile->flags & 0xC0) {
            Water_DrawTile(node->tile, patch, lod);
        }
        TileLight_UpdateTile(node->tile);

        if (node->next == NULL) {
            node->tile->patch.next = NULL;
            break;
        }
        node->next->tile->patch.prev = &node->tile->patch;
        node->tile->patch.next = &node->next->tile->patch;
        if (split == NULL && node->dist < D_80091f84) {
            node->next->tile->patch.prev = NULL;
            node->tile->patch.next = NULL;
            split = &node->next->tile->patch;
            *arg1 = split;
        }
        node = node->next;
    }

    for (; node != stopNode; node = node->prev) {
        s32 gz;
        patch = &node->tile->patch;

        if (patch->lod[0] != 0) {
            continue;
        }
        gz = node->gz;
        { s32 da = (s32)node ^ 1; s32 db = (s32)stopNode ^ 2; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; da ^= db; db ^= da; }
        band = node->gx;
        {
            SortNode *sn;
            if ((gz > 0 && (sn = D_80123990[gz - 1][band]) != NULL && sn->tile->patch.lod[0] == 2) ||
                (gz < D_8012398c - 1 && (sn = D_80123990[gz + 1][band]) != NULL && sn->tile->patch.lod[0] == 2) ||
                (band > 0 && (sn = D_80123990[gz][band - 1]) != NULL && sn->tile->patch.lod[0] == 2) ||
                (band < D_80123984 - 1 && (sn = D_80123990[gz][band + 1]) != NULL && sn->tile->patch.lod[0] == 2)) {
                patch->lod[0] = patch->lod[1] = patch->lod[2] = patch->lod[3] = patch->lod[4] = 1;
                patch->morph[0] = patch->morph[1] = patch->morph[2] = patch->morph[3] = patch->morph[4] = 0;
                if ((((u32)node << 1) & 1U) != 0U) { ((u8 *)node)[0] = 1; ((u8 *)node)[1] = 1; ((u8 *)node)[2] = 1; ((u8 *)node)[3] = 1; ((u8 *)node)[4] = 1; ((u8 *)node)[5] = 1; ((u8 *)node)[6] = 1; ((u8 *)node)[7] = 1; ((u8 *)node)[8] = 1; ((u8 *)node)[9] = 1; ((u8 *)node)[10] = 1; ((u8 *)node)[11] = 1; ((u8 *)node)[12] = 1; ((u8 *)node)[13] = 1; ((u8 *)node)[14] = 1; ((u8 *)node)[15] = 1; ((u8 *)node)[16] = 1; ((u8 *)node)[17] = 1; ((u8 *)node)[18] = 1; ((u8 *)node)[19] = 1; ((u8 *)node)[20] = 1; ((u8 *)node)[21] = 1; ((u8 *)node)[22] = 1; ((u8 *)node)[23] = 1; ((u8 *)node)[24] = 1; ((u8 *)node)[25] = 1; ((u8 *)node)[26] = 1; ((u8 *)node)[27] = 1; ((u8 *)node)[28] = 1; ((u8 *)node)[29] = 1; }
            }
        }
    }

    for (node = arg0; node != NULL; node = node->next) {
        s32 gz;
        SortNode *sn;

        band = node->gx;
        patch = &node->tile->patch;
        gz = node->gz;

        if (gz > 0 && (sn = D_80123990[gz - 1][band]) != NULL) {
            DrawPatch *nb = &sn->tile->patch;
            if (nb->lod[0] < patch->lod[0]) {
                nb->lod[4] = patch->lod[3];
                nb->morph[4] = patch->morph[3];
            } else {
                patch->lod[3] = nb->lod[4];
                patch->morph[3] = nb->morph[4];
            }
        }
        if (band > 0 && (sn = D_80123990[gz][band - 1]) != NULL) {
            DrawPatch *nb = &sn->tile->patch;
            if (nb->lod[0] < patch->lod[0]) {
                nb->lod[2] = patch->lod[1];
                nb->morph[2] = patch->morph[1];
            } else {
                patch->lod[1] = nb->lod[2];
                patch->morph[1] = nb->morph[2];
            }
        }
    }

    arg0->tile->patch.prev = NULL;
    return score;
}

void *World_Draw(Vec3f *centre, void **nearList, f32 fovDeg) {
    extern void hal_VecNormalize(Vec3f *);
    extern TerrainInfo_u7 D_80127990;
    extern ViewCam *D_801298ec;

    Matrix m;
    Vec3f v;
    Matrix *cam = &D_801298ec->view;
    f32 halfFov;
    f32 rad;
    VisibleTile *list;

    TileCache_Age();
    D_80128644 = D_80128630;
    D_80128620 = D_80128638[D_8012946c & 1];

    D_801217e0[0].x = (cam->t.x - D_80127990.origin.x) * 0.5f;
    D_801217e0[0].y = (cam->t.y - D_80127990.origin.y) * 0.5f;
    D_801217e0[0].z = (cam->t.z - D_80127990.origin.z) * 0.5f;

    v.x = -4.0f * D_80121820;
    v.y = -3.0f;
    halfFov = (fovDeg + 4.0f) * 0.5f;
    rad = (halfFov * 3.1415927f) / 180.0f;
    rad = __sinf(rad) / __cosf(rad);
    v.z = 3.0f / rad;
    D_80091f80 = (D_80091f7c * D_80121820) / __sinf(((90.0f - halfFov) * 3.1415927f) / 180.0f);
    hal_VecNormalize(&v);
    v.x *= D_80091f80;
    v.y *= D_80091f80;
    v.z *= D_80091f80;

    m = *cam;
    m.t.x = D_801217e0[0].x;
    m.t.y = D_801217e0[0].y;
    m.t.z = D_801217e0[0].z;
    hal_MtxTransformPoint(&m, &v, &D_801217e0[1]);
    v.x = -v.x;
    hal_MtxTransformPoint(&m, &v, &D_801217e0[2]);
    v.y = -v.y;
    hal_MtxTransformPoint(&m, &v, &D_801217e0[3]);
    v.x = -v.x;
    hal_MtxTransformPoint(&m, &v, &D_801217e0[4]);

    centre->x = (f32)(s32)(D_801217e0[0].x + D_80127990.origin.x * 0.5f) * 2.0f;
    centre->z = (f32)(s32)(D_801217e0[0].z + D_80127990.origin.z * 0.5f) * 2.0f;
    centre->y = D_80127990.origin.y;
    World_CullCells(D_801217e0);
    list = World_CollectTiles(D_801217e0, centre);
    if (list == NULL) {
        return NULL;
    }
    World_LinkPatches(list, nearList);
    return &list->tile->patch;
}

void L3d_MarkTiles8000(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    extern MapState D_80127990;

    s32 x0 = (s32)((arg0 - D_80127990.originX) * 0.5f);
    s32 x1;
    s32 z0;
    s32 z1;
    s32 x;

    if (x0 < 0) {
        x0 = 0;
    }
    x1 = (s32)((arg1 - D_80127990.originX) * 0.5f);
    if (x1 >= D_80127990.width) {
        x1 = D_80127990.width - 1;
    }
    z0 = (s32)((arg2 - D_80127990.originZ) * 0.5f);
    if (z0 < 0) {
        z0 = 0;
    }
    z1 = (s32)((arg3 - D_80127990.originZ) * 0.5f);
    if (z1 >= D_80127990.height) {
        z1 = D_80127990.height - 1;
    }
    for (; z0 <= z1; z0++) {
        for (x = x0; x <= x1; x++) {
            D_80127990.map[x + z0 * D_80127990.width] |= 0x8000;
            D_80127990.tiles[D_80127990.map[x + z0 * D_80127990.width] & 0x1FFF].flags |= 1;
        }
    }
}

void L3d_MarkTiles4000(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    extern MapState D_80127990;

    s32 x0 = (s32)((arg0 - D_80127990.originX) * 0.5f);
    s32 x1;
    s32 z0;
    s32 z1;
    s32 x;

    if (x0 < 0) {
        x0 = 0;
    }
    x1 = (s32)((arg1 - D_80127990.originX) * 0.5f);
    if (x1 >= D_80127990.width) {
        x1 = D_80127990.width - 1;
    }
    z0 = (s32)((arg2 - D_80127990.originZ) * 0.5f);
    if (z0 < 0) {
        z0 = 0;
    }
    z1 = (s32)((arg3 - D_80127990.originZ) * 0.5f);
    if (z1 >= D_80127990.height) {
        z1 = D_80127990.height - 1;
    }
    for (; z0 <= z1; z0++) {
        for (x = x0; x <= x1; x++) {
            D_80127990.map[x + z0 * D_80127990.width] |= 0x4000;
            D_80127990.tiles[D_80127990.map[x + z0 * D_80127990.width] & 0x1FFF].flags |= 2;
        }
    }
}

s32 World_Load(const s32 arg0, char *arg1, char *arg2) {
    extern f32 hal_VecNormalize(Vec3f *);
    extern s32 sprintf(char *, const char *, ...);
    extern u8 D_80121710[];
    extern WorldMap D_80127990;
    extern HmpHeader *D_80127b94;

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

    sprintf(path, "%s/hmp", arg1);
    sz = drive_entry_stored_size(D_801288cc, path);
    D_80127b94 = gsys_malloc(sz, 0);
    fd = drive_ring_post_open(D_801294f0, 0, D_801288cc, path, 0);
    drive_ring_post_read(D_801294f0, 0, fd, 0, sz, D_80127b94);
    gsys_UnloadResource(D_801294f0, fd);

    D_80127b94->tiles = (TileInfo_u10 *)((u8 *)D_80127b94->tiles + (u32)D_80127b94);
    D_80127b94->lightTable = (WorldLightTable *)((u8 *)D_80127b94->lightTable + (u32)D_80127b94);
    D_80127990.tileGrid = D_80127b94->tileGrid;
    D_80127990.tiles = D_80127b94->tiles;

    numTiles = D_80127b94->numTiles;
    for (i = 0; i < numTiles; i++) {
        sz = 0;
        for (numDir = 1; numDir < 4; numDir++) {
            for (c = 1; c < 4; c++) {
                s8 v = D_80127990.tiles[i].h[numDir][c];
                sz += abs(v - D_80127990.tiles[i].h[numDir][c - 1]);
                sz += abs(v - D_80127990.tiles[i].h[numDir][c + 1]);
                sz += abs(v - D_80127990.tiles[i].h[numDir - 1][c]);
                sz += abs(v - D_80127990.tiles[i].h[numDir + 1][c]);
            }
        }
        if (sz < 20) {
            D_80127990.tiles[i].flags |= 1;
        }
    }

    ox = D_80127b94->origin.x;
    D_80127990.minX = ox;
    D_80127990.maxX = ox + 2.0f * (f32)D_80127b94->width;
    oz = D_80127b94->origin.z;
    D_80127990.minZ = oz;
    D_80127990.maxZ = oz + 2.0f * (f32)D_80127b94->height;
    D_80127990.sizeX = 2.0f * (f32)D_80127b94->width;
    D_80127990.sizeZ = 2.0f * (f32)D_80127b94->height;
    D_80127990.width = D_80127b94->width;
    D_80127990.height = D_80127b94->height;
    D_80127990.heightScale = D_80127b94->heightScale * 256.0f;
    D_80127990.origin.x = ox;
    D_80127990.origin.y = D_80127b94->origin.y;
    D_80127990.origin.z = oz;

    D_80127990.cellHeads = gsys_malloc(D_80127990.width * D_80127990.height * 2, 0);
    for (i = 0; i < D_80127990.width * D_80127990.height; i++) {
        D_80127990.cellHeads[i] = 0xFFFF;
    }
    for (i = 0; i < D_80127990.width * D_80127990.height; i++) {
        if (D_80127990.tiles[D_80127990.tileGrid[i] & 0x1FFF].flags & 1) {
            D_80127990.tileGrid[i] |= 0x8000;
        }
    }

    sprintf(path, "%s_TEX", arg1);
    sz = drive_entry_stored_size(D_801288cc, path);
    D_80127990.texTable = gsys_malloc(sz, 0);
    fd = drive_ring_post_open(D_801294f0, 0, D_801288cc, path, 0);
    drive_ring_post_read(D_801294f0, 0, fd, 0, sz, D_80127990.texTable);
    gsys_UnloadResource(D_801294f0, fd);

    for (i = 0; i < D_80127b94->numTex; i++) {
        D_80127990.texTable[(i << 1) | 1] = 0xFFFF;
    }

    pass = 0;
    numDir = 0;
    numNodes = 0;
    World_InitTexAnims(D_80127b94->numTex);

    for (; pass < 2; pass++) {
        for (i = 0; i < D_80127b94->lightTable->count; i++) {
            if (D_80127b94->lightTable->lights[i].type == 0) {
                if ((D_80127b94->lightTable->lights[i].flag1B == 0 || D_80121710[0x23] != 0) && numDir <= 0 && pass == 0) {
                    hal_VecNormalize(&D_80127b94->lightTable->lights[i].dir);
                    if (D_80127b94->lightTable->lights[i].neg != 0) {
                        D_80127b94->lightTable->lights[i].color.x = -D_80127b94->lightTable->lights[i].color.x;
                        D_80127b94->lightTable->lights[i].color.y = -D_80127b94->lightTable->lights[i].color.y;
                        D_80127b94->lightTable->lights[i].color.z = -D_80127b94->lightTable->lights[i].color.z;
                    }
                    if (arg0 == 0) {
                        D_801279f0[numDir].next = NULL;
                        if (numDir == 0) {
                            D_801279f0[0].prev = NULL;
                        } else {
                            D_801279f0[numDir].prev = &D_801279f0[numDir - 1];
                            D_801279f0[numDir - 1].next = &D_801279f0[numDir];
                        }
                        D_801279f0[numDir].type = 1;
                        D_801279f0[numDir].dir.x = D_80127b94->lightTable->lights[i].dir.x;
                        D_801279f0[numDir].dir.y = D_80127b94->lightTable->lights[i].dir.y;
                        D_801279f0[numDir].dir.z = D_80127b94->lightTable->lights[i].dir.z;
                        normCol.x = D_80127b94->lightTable->lights[i].color.x / 255.0f;
                        normCol.y = D_80127b94->lightTable->lights[i].color.y / 255.0f;
                        normCol.z = D_80127b94->lightTable->lights[i].color.z / 255.0f;
                        hal_VecNormalize(&normCol);
                        D_801279f0[numDir].color.x = normCol.x;
                        D_801279f0[numDir].color.y = normCol.y;
                        D_801279f0[numDir].color.z = normCol.z;
                    }
                    D_80127990.dirLights[numDir] = &D_80127b94->lightTable->lights[i];
                    numDir++;
                }
            } else if (D_80127b94->lightTable->lights[i].type == 1) {
                if (D_80127b94->lightTable->lights[i].neg != 0 && pass == 1) {
                    D_80127b94->lightTable->lights[i].color.x = -D_80127b94->lightTable->lights[i].color.x;
                    D_80127b94->lightTable->lights[i].color.y = -D_80127b94->lightTable->lights[i].color.y;
                    D_80127b94->lightTable->lights[i].color.z = -D_80127b94->lightTable->lights[i].color.z;
                }
                if (pass == 0) {
                    numNodes += TileLight_AddToMap(&D_80127b94->lightTable->lights[i], 0);
                } else {
                    TileLight_AddToMap(&D_80127b94->lightTable->lights[i], 1);
                }
            }
        }
        if (pass == 0) {
            World_InitMapNodes(numNodes + D_8012181c + level_config_get_extra_map_nodes());
            if (numNodes == 0) {
                break;
            }
        }
    }

    if (numDir < 4) {
        D_80127990.dirLights[numDir] = NULL;
    }
    D_80127990.ambColor.x = (f32)D_80127b94->lightTable->amb[0];
    D_80127990.ambColor.y = (f32)D_80127b94->lightTable->amb[1];
    D_80127990.ambColor.z = (f32)D_80127b94->lightTable->amb[2];
    D_80127b80.x = (f32)D_80127b94->lightTable->fog[0] / 255.0f;
    D_80127b80.y = (f32)D_80127b94->lightTable->fog[1] / 255.0f;
    D_80127b80.z = (f32)D_80127b94->lightTable->fog[2] / 255.0f;

    if (arg0 == 0) {
        if (numDir < 4) {
            D_801279f0[numDir].next = NULL;
            if (numDir == 0) {
                D_801279f0[0].prev = NULL;
            } else {
                D_801279f0[numDir].prev = &D_801279f0[numDir - 1];
                D_801279f0[numDir - 1].next = &D_801279f0[numDir];
            }
            D_801279f0[numDir].type = 0;
            D_801279f0[numDir].color.x = 0.5f;
            D_801279f0[numDir].color.y = 0.5f;
            D_801279f0[numDir].color.z = 0.5f;
            numDir++;
        }
        if (numDir > 0) {
            D_801298f4 = D_801279f0;
        }
    }
    return 1;
}

#define INIT_OBJ(o, flg) \
    do { \
        (o).flags = (flg); \
        (o).lights = NULL; \
        (o).numNormals = 0; \
        (o).numVerts = 0; \
        (o).prims = NULL; \
        (o).normals = NULL; \
        (o).verts = NULL; \
        node_pending_pair_clear(&(o)); \
    } while (0)
s32 World_Handler(GameObj *obj, u16 msg, void *arg2) {
    extern void *heap_alloc(s32, s32);
    extern void hal_VecNormalize(Vec3f *);
    extern TerrainInfo_u11 D_80127990;
    extern u32 D_80129468;
    extern u32 D_801294f8;

    WorldVars *wv = obj->data;
    switch (msg) {
    case 2:
        break;
    case 1:
        wv = (WorldVars *)heap_alloc(sizeof(WorldVars), 0);
        obj->data = wv;
        wv->farObj.next = &wv->nearObj;
        wv->farObj.source = NULL;
        wv->farObj.prev = NULL;
        INIT_OBJ(wv->farObj, Level_GetFarTerrainFlags() | 0x80040000);
        wv->nearObj.next = NULL;
        wv->nearObj.prev = &wv->farObj;
        wv->nearObj.source = NULL;
        wv->nearObj.flags = Level_GetNearTerrainFlags();
        wv->nearObj.flags |= 0x80050000;
        wv->nearObj.lights = NULL;
        wv->nearObj.numNormals = 0;
        wv->nearObj.numVerts = 0;
        wv->nearObj.prims = NULL;
        wv->nearObj.normals = NULL;
        wv->nearObj.verts = NULL;
        node_pending_pair_clear(&wv->nearObj);
        wv->node.children = NULL;
        wv->node.parent = NULL;
        wv->node.prev = NULL;
        wv->node.next = NULL;
        wv->node.objects = &wv->farObj;
        wv->node.unk_14 = 0;
        hal_MtxIdentity(&wv->node.local);
        matrix_scale_mul(&wv->node.local, 1.0f, D_80127990.heightScale * 0.0625f, 1.0f);
        wv->frames = 0;
        wv->skyObj = actor_create((void *)sky_weather_actor_handler, NULL, 4, 100);
        break;
    case 4: {
        DrawMsgArgs *data = (DrawMsgArgs *)arg2;
        Vec3f centre;
        void *patches;
        wv->nearObj.prims = NULL;
        if (D_80121740 == 10) {
            D_80091f7c = 22.0f;
            patches = NULL;
        } else {
            patches = World_Draw(&centre, &wv->nearObj.prims, data->view->fovDeg);
        }
        World_UpdateLod(data->view);
        {
            f32 zFar = data->view->zFar;
            f32 fogStart = zFar * D_80127b8c;
            dl_color_store_and_coldtbl_gradient_set(D_801279e8[0], D_801279e8[1], D_801279e8[2], fogStart, 32.0f / (zFar - fogStart));
        }
        tex_alt_state_flag_set(1);
        {
            u8 ok = 0;
            if (D_80121709 != 1) {
                wv->frames++;
                if (wv->frames > 4 && !(D_80121720 & 1) && !(D_800fe60c & 1)) {
                    ok = (D_80129408 == 0);
                }
            }
            if (ok == 1) {
                Vec3f dir;
                dir.x = D_801298e8.cam->view.m[0][2];
                dir.y = D_801298e8.cam->view.m[1][2];
                dir.z = D_801298e8.cam->view.m[2][2];
                hal_VecNormalize(&dir);
                if (three_component_dot_product(&dir, &wv->lastDir) >= 0.9999f) {
                    D_80129468 |= 0x11;
                    D_801294f8 &= ~0x11;
                    wv->farObj.flags = (wv->farObj.flags & ~0x30000000) | 0x30000000;
                    wv->nearObj.flags = (wv->farObj.flags & ~0x30000000) | 0x30000000;
                } else {
                    D_801294f8 |= 0x11;
                    D_80129468 &= ~0x11;
                    wv->farObj.flags &= ~0x30000000;
                    wv->nearObj.flags &= ~0x30000000;
                }
                if (D_80121709 == 0 && !(D_80129468 & 1) && !TowCable_IsIdle()) {
                    D_80129468 |= 0x11;
                    D_801294f8 &= ~0x11;
                }
            }
        }
        wv->lastDir.x = D_801298e8.cam->view.m[0][2];
        wv->lastDir.y = D_801298e8.cam->view.m[1][2];
        wv->lastDir.z = D_801298e8.cam->view.m[2][2];
        hal_VecNormalize(&wv->lastDir);
        if (patches != NULL) {
            wv->farObj.prims = patches;
            hal_MtxSetScale(&wv->node.local, 1.0f, D_80127990.heightScale * 0.0625f, 1.0f);
            vec3_add_inplace(&wv->node.local, centre.x, centre.y, centre.z);
            wv->node.next = *data->drawList1;
            if (wv->node.next != NULL) {
                wv->node.next->prev = &wv->node;
            }
            *data->drawList1 = &wv->node;
            wv->node.prev = NULL;
        }
        if (D_80121709 != 1 || D_80121740 != 19) {
            actor_send_msg(wv->skyObj, 4, data);
        }
        attract_state_word_set_a(D_80129468);
        attract_state_word_set_b(D_801294f8);
        break;
    }
    }
    return 1;
}

void World_FlattenTiles(s32 arg0) {
    extern void *heap_alloc(s32, s32);
    extern WorldMap_u12 D_80127990;
    extern WorldHeader *D_80127b94;

    u8 *mask;
    u16 *gridPtr;
    s32 x;
    s32 z;
    s32 m;
    s32 i;
    TileInfo_u12 *tile;

    mask = heap_alloc(D_80127b94->numTiles, 0);
    mem_fill_byte_fast(mask, 0xFF, D_80127b94->numTiles);

    gridPtr = D_80127990.grid;
    for (z = 0; z < D_80127990.height; z++) {
        for (x = 0; x < D_80127990.width; x++, gridPtr++) {
            m = mask[*gridPtr & 0x1FFF];
            if (x > 0) {
                u16 g = D_80127990.grid[z * D_80127990.width + x - 1];
                if (!(g & 0xC000)) {
                    m &= ~0x10;
                }
                if (!(g & 0x8000)) {
                    m &= ~1;
                }
            }
            if (x < D_80127990.width - 1) {
                u16 g = D_80127990.grid[z * D_80127990.width + x + 1];
                if (!(g & 0xC000)) {
                    m &= ~0x20;
                }
                if (!(g & 0x8000)) {
                    m &= ~2;
                }
            }
            if (z > 0) {
                u16 g = D_80127990.grid[x + (z - 1) * D_80127990.width];
                if (!(g & 0xC000)) {
                    m &= ~0x40;
                }
                if (!(g & 0x8000)) {
                    m &= ~4;
                }
            }
            if (z < D_80127990.height - 1) {
                u16 g = D_80127990.grid[x + (z + 1) * D_80127990.width];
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

    tile = D_80127990.tiles;
    for (i = 0; i < D_80127b94->numTiles; i++, tile++) {
        u8 flags = tile->flags;
        m = mask[i];
        if (!(flags & 0x18)) {
            if (flags & 2) {
                if (m & 0x40) {
                    tile->h[1] = tile->h[0] + (tile->h[2] - tile->h[0]) / 2;
                    tile->h[3] = tile->h[2] + (tile->h[4] - tile->h[2]) / 2;
                }
                if (m & 0x10) {
                    tile->h[5] = tile->h[0] + (tile->h[10] - tile->h[0]) / 2;
                    tile->h[15] = tile->h[10] + (tile->h[20] - tile->h[10]) / 2;
                }
                if (m & 0x20) {
                    tile->h[9] = tile->h[4] + (tile->h[14] - tile->h[4]) / 2;
                    tile->h[19] = tile->h[14] + (tile->h[24] - tile->h[14]) / 2;
                }
                if (m & 0x80) {
                    tile->h[21] = tile->h[20] + (tile->h[22] - tile->h[20]) / 2;
                    tile->h[23] = tile->h[22] + (tile->h[24] - tile->h[22]) / 2;
                }
                tile->h[6] = tile->h[0] + (tile->h[12] - tile->h[0]) / 2;
                tile->h[7] = tile->h[2] + (tile->h[12] - tile->h[2]) / 2;
                tile->h[8] = tile->h[2] + (tile->h[14] - tile->h[2]) / 2;
                tile->h[11] = tile->h[10] + (tile->h[12] - tile->h[10]) / 2;
                tile->h[13] = tile->h[12] + (tile->h[14] - tile->h[12]) / 2;
                tile->h[16] = tile->h[10] + (tile->h[22] - tile->h[10]) / 2;
                tile->h[17] = tile->h[12] + (tile->h[22] - tile->h[12]) / 2;
                tile->h[18] = tile->h[12] + (tile->h[24] - tile->h[12]) / 2;
            } else if (flags & 1) {
                s32 base;
                s32 d;
                s32 e;
                s32 a;
                s32 b;
                if (m & 4) {
                    base = tile->h[0];
                    d = tile->h[4] - base;
                    tile->h[1] = base + d / 4;
                    tile->h[2] = base + d / 2;
                    tile->h[3] = base + (d * 3) / 4;
                }
                if (m & 2) {
                    base = tile->h[4];
                    d = tile->h[24] - base;
                    tile->h[9] = base + d / 4;
                    tile->h[14] = base + d / 2;
                    tile->h[19] = base + (d * 3) / 4;
                }
                if (m & 1) {
                    base = tile->h[0];
                    d = tile->h[20] - base;
                    tile->h[5] = base + d / 4;
                    tile->h[10] = base + d / 2;
                    tile->h[15] = base + (d * 3) / 4;
                }
                if (m & 8) {
                    base = tile->h[20];
                    d = tile->h[24] - base;
                    tile->h[21] = base + d / 4;
                    tile->h[22] = base + d / 2;
                    tile->h[23] = base + (d * 3) / 4;
                }
                base = tile->h[0];
                d = tile->h[24] - base;
                tile->h[6] = base + d / 4;
                tile->h[12] = base + d / 2;
                tile->h[18] = base + (d * 3) / 4;
                e = (tile->h[24] - tile->h[4]) / 4 + tile->h[4];
                base = tile->h[6];
                d = e - base;
                tile->h[7] = base + d / 3;
                tile->h[13] = tile->h[12] + (((tile->h[24] - tile->h[4]) / 2 + tile->h[4]) - tile->h[12]) / 2;
                tile->h[8] = base + (d * 2) / 3;
                d = tile->h[18] - (base = ((tile->h[20] - tile->h[0]) * 3) / 4 + tile->h[0]);
                tile->h[16] = base + d / 3;
                tile->h[17] = base + (d * 2) / 3;
                base = (tile->h[20] - tile->h[0]) / 2 + tile->h[0];
                tile->h[11] = base + (tile->h[12] - base) / 2;
            }
        }
    }

    heap_free(mask);
}

void World_Init(s32 arg0) {
    extern void *heap_alloc(u32, s32);
    extern s32 sprintf(char *, char *, ...);
    extern u8 D_80127990[];
    extern void *D_801279ec;
    extern World_8003c758 *D_80127b94;
    extern s32 D_80129468;
    extern s32 D_801294f8;

    char buf[40];
    D_8012181c = arg0;
    sprintf(D_80127b50, "level/lv_%c", D_80121740 < 10 ? D_80121740 + '0' : D_80121740 + 'W');
    D_80127b94 = NULL;
    if (D_80121740 != 10) {
        TileCache_Init(arg0);
        D_801279ec = heap_alloc(arg0 * 0x18, 0);
    }
    World_Load(0, D_80127b50, D_80127b50);
    level_objects_load(D_80127b50);
    sprintf(buf, "%s/ref_TM", D_80127b50);
    Glow_LoadTexture(buf);
    Water_Init(D_80127990, D_80127b94->f18);
    D_80127b8c = 0.9f;
    if (D_80121740 == 2) {
        D_80127b8c = 0.3f;
    }
    D_80127b7c = 5.0f;
    level_config_get_sky_horizon_rgb(D_801279e8);
    color_rgb_bytes_store(D_801279e8[0], D_801279e8[1], D_801279e8[2]);
    tex_alt_state_flag_set(1);
    D_80121824 = 16.0f;
    D_80121828 = 24.0f;
    D_80091f7c = 16.0f;
    D_8012182c = (D_80121740 == 12) ? -2.0f : 2.0f;
    D_80121830 = (D_80121740 == 12) ? -20.0f : -8.0f;
    D_80121820 = 1.0f;
    if (D_80121709 == 0 && D_80121740 != 17) {
        World_FlattenTiles(D_80121740);
    }
    D_801294f8 = 0;
    D_80129468 = 0;
}

void World_UpdateLod(FogOut *arg0) {
    extern ShipPos *D_801298ec;

    f32 y = D_801298ec->y;
    f32 f;

    if (y > D_8012182c || D_8012182c <= D_80121830) {
        D_80091f7c = D_80121824;
    } else if (y < D_80121830) {
        D_80091f7c = D_80121828;
    } else {
        D_80091f7c = D_80121824 + ((D_80121828 - D_80121824) * (y - D_8012182c)) / (D_80121830 - D_8012182c);
    }
    if (D_80121740 == 10) {
        D_80091f7c = 22.0f;
    }
    if (D_80121740 == 2 || D_80121740 == 19) {
        D_80091f84 = 0.0f;
    } else {
        f32 v = D_80127b8c * 0.7f;
        D_80091f84 = v;
        D_80091f84 = (v * v) * D_80091f7c * D_80091f7c;
    }
    f = (D_80091f7c - D_80091f7c * 0.25f) + 1.0f;
    arg0->unk28 = f + f;
}

void World_Shutdown(void) {
    extern S_8003ca98 D_80127990;
    extern void *D_801279ec;
    extern void *D_80127b94;
    extern void *D_80127b9c;

    if (D_80127b94 != NULL) {
        heap_free(D_80127990.f8);
        heap_free(D_80127990.fC);
        heap_free(D_80127b94);
        D_80127b94 = NULL;
    }
    if (D_80121740 != 0xA) {
        TileTexCache_Free();
        TileCache_Free();
        heap_free(D_80127b9c);
        heap_free(D_801279ec);
    }
}

void World_SetViewAspect(f32 arg0) {
    D_80121820 = arg0;
}

void World_SetDetail(f32 arg0, f32 arg1) {
    D_80121824 = arg0;
    D_80121828 = arg1;
}
