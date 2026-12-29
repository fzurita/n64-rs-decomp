/* Merged Pure-C TU: main/engine/sys/hob_model (34 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u16 next;
    u16 prev;
    s32 def;
    F5_PTR_CELL(void) block;
} NodeC;
typedef struct {
    F5_PTR_CELL(void) mip[8];
    F5_PTR_CELL(void) palette;
    F5_PTR_CELL(void) name;
    u8 pad28[0x0C];
} HalTexInfo;
typedef struct {
    u16 numTex;
    u16 pad2;
    HalTexInfo tex[1];
} TexTable;
typedef struct {
    u16 flags;
    u16 texture;
    u8 pad4[0x20];
} HalMaterial;
typedef struct {
    u16 numMaterials;
    u16 pad2;
    F5_PTR_CELL(TexTable) textures;
    HalMaterial mat[1];
} HmtFile;
typedef struct HalObject HalObject;
struct HalObject {
    F5_PTR_CELL(HalObject) next;
    u8 pad4[8];
    u32 flags;
};
typedef struct HalNode HalNode;
struct HalNode {
    F5_PTR_CELL(HalNode) next;
    u8 pad4[8];
    F5_PTR_CELL(HalNode) children;
    F5_PTR_CELL(HalObject) objects;
};
typedef struct {
    F5_PTR_CELL(void) fn;
    u8 pad4[8];
} ModelNamedObj;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(HalNode) node;
} SkelEntry;
typedef struct {
    u16 numNodes;
    u16 numObjects;
    SkelEntry entry[1];
} ModelSkeleton;
typedef struct {
    u16 numNodes;
    u16 pad2;
    F5_PTR_CELL(HalObject) obj[1];
} ModelLodList;
typedef struct {
    u8 name[16];
    F5_PTR_CELL(HalNode) root;
    F5_PTR_CELL(ModelSkeleton) skeleton;
    F5_PTR_CELL(ModelLodList) lod[4];
    F5_PTR_CELL(void) nodeNames;
    F5_PTR_CELL(ModelNamedObj) namedObjs;
    F5_PTR_CELL(void) locators;
    f32 boundingRadius;
    u16 flags;
    s16 refCount;
    s32 blinkFrame;
    u8 pad40[0x18];
    F5_PTR_CELL(void) shapes;
    u8 pad5C[0x18];
} ModelDef;
typedef struct {
    u16 numModels;
    u16 pad2;
    s32 headerSize;
    ModelDef model[1];
} HobFile;
typedef struct {
    u16 next;
    u16 pad2;
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(HobFile) block;
} ModelDirEntry;
typedef struct { u8 name[0x38]; u16 flags; } ModelDefLookup;
typedef struct { u16 next; u16 pad; F5_PTR_CELL(ModelDefLookup) def; u32 block; } DirEntryLookup;
typedef struct DrawNode DrawNode;
struct DrawNode {
    F5_PTR_CELL(DrawNode) next;
    F5_PTR_CELL(DrawNode) prev;
    F5_PTR_CELL(void) data;
    s32 flags;
    u8 pad10[0x4C];
};
typedef struct InstNode InstNode;
struct InstNode {
    F5_PTR_CELL(InstNode) parent;
    F5_PTR_CELL(InstNode) child;
    F5_PTR_CELL(InstNode) sibling;
    F5_PTR_CELL(InstNode) next;
    F5_PTR_CELL(DrawNode) draws;
    s32 flags;
    s32 extra;
    f32 local[12];
};
typedef struct {
    u32 links;
    F5_PTR_CELL(InstNode) src;
} NodeDesc;
typedef struct {
    u16 numNodes;
    u16 numDraws;
    NodeDesc nodes[1];
} ModelTree;
typedef struct {
    u8 name[0x14];
    F5_PTR_CELL(ModelTree) tree;
    F5_PTR_CELL(F5Ptr32) drawTable;
    u8 pad1C[0x1C];
    u16 flags;
    u16 refCount;
} ModelAsset;
typedef struct {
    u16 next;
    u16 pad2;
    F5_PTR_CELL(ModelAsset) asset;
    u32 pad8;
} HashEntry;
typedef struct {
    F5_PTR_CELL(ModelAsset) asset;
    u32 pad4;
    u16 flags;
    u8 lod;
    u8 sphereSlot;
} ModelInst;
typedef struct { u8 pad0[8]; F5_PTR_CELL(void) polys; s32 numPolys; } CloneHalMesh;
typedef struct {
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) next;
    u32 parent;
    u32 flags;
    u8 pad10[0x10];
    F5_PTR_CELL(CloneHalMesh) prims;
} CloneHalObj;
typedef struct {
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(void) prev;
    F5_PTR_CELL(void) parent;
    F5_PTR_CELL(void) children;
    F5_PTR_CELL(CloneHalObj) objects;
    u32 flags;
    u8 pad18[0x34];
} CloneHalNode;
typedef struct { u16 numNodes; u16 pad; F5_PTR_CELL(CloneHalObj) obj[1]; } CloneLodList;
typedef struct {
    u8 name[0x10];
    F5_PTR_CELL(HalNode) root;
    F5_PTR_CELL(void) skeleton;
    F5_PTR_CELL(CloneLodList) lod[4];
    u8 pad28[0x10];
    u16 flags;
} CloneModelDef;
typedef struct {
    F5_PTR_CELL(CloneModelDef) def;
    F5_PTR_CELL(void) lodDist;
    u16 flags;
    u8 lod;
    u8 sphereSlot;
    CloneHalNode node;
    CloneHalObj obj;
} CloneModelInst;
typedef struct { u16 next; u16 pad; F5_PTR_CELL(CloneModelDef) def; u32 block; } CloneDirEntry;
typedef struct { u8 pad[0xC]; u32 flags; } ChunkHalObj;
typedef struct { u16 numNodes; u16 pad; F5_PTR_CELL(ChunkHalObj) obj[1]; } ChunkLodList;
typedef struct { u8 pad0[0x18]; F5_PTR_CELL(ChunkLodList) lod[4]; u8 pad28[0x12]; u16 refCount; } DestroyModelDef;
typedef struct { F5_PTR_CELL(DestroyModelDef) def; F5_PTR_CELL(void) lodDist; u16 flags; u8 lod; u8 sphereSlot; } DestroyModelInst;
typedef struct { u8 pad0[0x18]; F5_PTR_CELL(ChunkLodList) lod[4]; u8 pad28[0x10]; u16 flags; } EvictModelDef;
typedef struct { F5_PTR_CELL(EvictModelDef) def; } EvictModelInst;
typedef struct { u16 next; u16 pad; F5_PTR_CELL(EvictModelDef) def; u32 block; } EvictDirEntry;
typedef struct LodDrawNode LodDrawNode;
struct LodDrawNode {
    F5_PTR_CELL(LodDrawNode) next;
    F5_PTR_CELL(LodDrawNode) prev;
    F5_PTR_CELL(void) data;
    u8 padC[0x50];
};
typedef struct PartNode PartNode;
struct PartNode {
    F5_PTR_CELL(PartNode) next;
    F5_PTR_CELL(PartNode) prev;
    u8 pad8[8];
    F5_PTR_CELL(LodDrawNode) draws;
    u8 pad14[0x38];
};
typedef struct {
    u16 count;
    u16 maxDraws;
} LodInfo;
typedef struct {
    u8 pad0[0x10];
    s32 tex;
    F5_PTR_CELL(LodInfo) baseLod;
    F5_PTR_CELL(LodInfo) lods[4];
    u8 pad28[0x10];
    u16 flags;
    u16 pad3A;
    u32 frame;
} DrawModelDef;
typedef struct {
    F5_PTR_CELL(DrawModelDef) def;
    F5_PTR_CELL(f32) lodDists;
    u16 flags;
    u8 lod;
    u8 slot;
    PartNode parts[1];
} DrawModelInst;
typedef struct {
    u16 count;
    u16 maxMeshes;
    s32 items[1];
} LodTable;
typedef struct {
    u8 pad0[0x10];
    s32 rootNode;
    F5_PTR_CELL(LodTable) baseLod;
    F5_PTR_CELL(LodTable) lods[4];
    u8 pad28[0x10];
    u16 flags;
    u16 pad3A;
    u32 blinkFrame;
    u32 pad40;
    f32 sphereScale;
} ScaledModelDef;
typedef struct MeshNode {
    F5_PTR_CELL(struct MeshNode) next;
    F5_PTR_CELL(struct MeshNode) prev;
    s32 mesh;
    u8 padC[0x50];
} MeshNode;
typedef struct ScaledPartNode {
    F5_PTR_CELL(struct ScaledPartNode) next;
    F5_PTR_CELL(struct ScaledPartNode) prev;
    u8 pad8[8];
    F5_PTR_CELL(MeshNode) meshes;
    u8 pad14[0x38];
} ScaledPartNode;
typedef struct {
    F5_PTR_CELL(ScaledModelDef) def;
    F5_PTR_CELL(f32) lodDists;
    u16 flags;
    u8 lod;
    u8 sphereSlot;
    ScaledPartNode parts[1];
} ScaledModelInst;
typedef struct {
    F5_PTR_CELL(ScaledPartNode) head;
    u8 pad4[0x24];
    f32 lodScale;
} DrawList;
typedef struct {
    f32 m[12];
} Mtx3x4;
typedef struct HardpointNode {
    u8 pad0[8];
    F5_PTR_CELL(struct HardpointNode) parent;
    u8 padC[0x10];
    Mtx3x4 mtx;
} HardpointNode;
typedef struct { F5_PTR_CELL(ModelDef) hdr; u8 pad4[8]; HardpointNode nodes[1]; } ModelObj;
typedef struct {
    F5_PTR_CELL(void) ptr;
    s32 name0;
    s32 name1;
} TableC;
typedef struct SubMesh {
    F5_PTR_CELL(struct SubMesh) next;
    F5_PTR_CELL(u8) prev;
    F5_PTR_CELL(u8) polys;
    u32 count;
} SubMesh;
typedef struct Mesh {
    F5_PTR_CELL(struct Mesh) next;
    F5_PTR_CELL(u8) prev;
    s32 parent;
    u32 flags;
    u8 pad10[0x10];
    F5_PTR_CELL(SubMesh) sub;
    F5_PTR_CELL(u8) verts;
    F5_PTR_CELL(u8) normals;
} Mesh;
typedef struct Node {
    F5_PTR_CELL(struct Node) next;
    u32 prev;
    u32 parent;
    F5_PTR_CELL(struct Node) child;
    u32 objects;
    u8 pad14[8];
    u8 mtx[0x30];
    u32 flags;
    f32 px, py, pz;
    f32 rx, ry, rz;
    u8 quat[0x10];
    f32 tx, ty, tz;
} Node;
typedef struct {
    f32 r;
    f32 g;
    f32 b;
} ColorScale;
typedef struct {
    u32 flags;
    u32 word1;
} PolyHdr;
typedef struct {
    u32 flags;
    u32 layout;
    union {
        u16 rawIdx;
        u32 word;
    } mat;
} RelocPolyHdr;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} TintColor;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(void) lodDist;
    u16 flags;
    u8 lod;
    u8 sphereSlot;
    InstNode node;
    DrawNode draw;
} SimpleModelInst;
typedef struct {
    F5_PTR_CELL(ModelDef) def;
} ModelInstRef;
typedef struct {
    u8 name[6];
    u8 nodeIdx;
    u8 numPoints;
} HardpointEntry;
typedef struct {
    u8 name[6];
    s16 count;
    F5_PTR_CELL(HardpointEntry) next;
} HardpointIter;
typedef struct HalMesh HalMesh;
struct HalMesh {
    F5_PTR_CELL(HalMesh) next;
    u32 pad4;
    F5_PTR_CELL(PolyHdr) polys;
    u32 numPolys;
};
typedef struct HalObj HalObj;
struct HalObj {
    F5_PTR_CELL(HalObj) next;
    u8 pad4[0x1C];
    F5_PTR_CELL(HalMesh) meshes;
};
typedef struct ListItem {
    F5_PTR_CELL(struct ListItem) next;
    F5_PTR_CELL(struct ListItem) prev;
    s32 val;
    u8 padC[0x5C - 0xC];
} ListItem;
typedef struct {
    u8 pad0[0x10];
    F5_PTR_CELL(ListItem) head;
    u8 pad14[0x4C - 0x14];
} Slot4C;
typedef struct {
    u16 count;
    u16 limit;
} SubHdr;
typedef struct {
    u16 pad0;
    u16 limit;
    s32 data[1];
} TableInfo;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(SubHdr) sub;
    F5_PTR_CELL(TableInfo) tables[1];
} ModelHdr;
typedef struct {
    F5_PTR_CELL(ModelHdr) hdr;
    u8 pad4[6];
    s8 curTable;
    u8 padB;
    Slot4C slots[1];
} Container;
typedef struct {
    u8 name[9];
    u8 idx;
} EntryA;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(ModelSkeleton) skeleton;
    u8 pad18[0x10];
    F5_PTR_CELL(EntryA) nodeNames;
} Header;
typedef struct {
    F5_PTR_CELL(Header) hdr;
    u8 pad4[8];
    u8 slots[1][0x4C];
} NodeLookupInst;
typedef struct { s32 id; u8 name[8]; } ModelTagEntry;
typedef struct { u8 pad[0x2C]; F5_PTR_CELL(ModelTagEntry) list; } TagModelDef;
typedef struct { F5_PTR_CELL(TagModelDef) def; } TagModelInst;
typedef struct {
    u32 flags;
    u32 layout;
    union {
        struct {
#ifdef PC_PORT
            /* On N64 BE, mat is the high 16 bits of word +8 (offset +8); on PC LE, high 16 bits are at +10. */
            u16 rest;
            u16 mat;
#else
            u16 mat;
            u16 rest;
#endif
        } parts;
        u32 word;
    } matWord;
} MatHalPoly;
typedef struct MatHalMesh {
    F5_PTR_CELL(struct MatHalMesh) next;
    u32 pad4;
    F5_PTR_CELL(MatHalPoly) polys;
    s32 count;
} MatHalMesh;
typedef struct { u8 pad[0x20]; F5_PTR_CELL(MatHalMesh) mesh; } MatHalObj;
typedef struct ColorHalNode {
    F5_PTR_CELL(struct ColorHalNode) next;
    u32 prev;
    u32 parent;
    F5_PTR_CELL(struct ColorHalNode) child;
    s32 objects;
} ColorHalNode;

extern u16 g_hob_hash_tail_next;
extern u16 g_hob_hash_free_head;
extern u16 g_hob_tagged_inst_count;
extern u16 g_hob_extra_inst_count;
extern u8 g_hob_inst_free_count;
extern s32 g_hob_pool_active_count;
extern u16 g_hob_slot_free_top;
extern s32 g_data_drive;
extern s16 g_OpkgType;
extern s32 g_GameThreadId;
extern f32 k_hob_default_lod_dist_sq[];
extern u8 g_InFrontend;
extern ModelDirEntry g_hob_hash_nodes[96];
extern u16 g_hob_hash_buckets[25];
extern F5_PTR_CELL(u8) g_hob_inst_pool;
extern u8 g_hob_inst_free_stack[96];
extern u8 g_hob_slot_free_stack[128];
extern u32 g_RenderFrameCount;

extern void *heap_alloc(u32, u16);
extern void heap_free(void *);
extern void c_memcpy(void *, void *, u32);
extern void hob_node_tree_set_flags(void *, s32, s32);
extern s32 node_pending_pair_clear(void *);
extern s32 desc_chunk_list_append(void *);
extern u8 frustum_sphere_test(void *, void *, void *, f32, f32 *);
extern u8 *name_table_entry_walk(void *, void *);
extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern void gsys_UnloadResource(s32, s32);
extern s32 drive_entry_stored_size(s32, const void *);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);
extern s32 drive_entry_kind_lookup(s32, const void *);
extern s32 record_emit_driver(void *, void *, void *);
extern u16 hal_MaterialCreateAuto(void *, void *, u8);
extern s32 sprintf(void *, const char *, ...);
extern void hob_node_tree_emit_meshes(void *, ModelNamedObj *);
extern s32 hob_tex_downsample_half(void *);
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern void hal_MtxMul(void *, void *, void *);
extern void hal_MtxTransformPoint(void *, void *, void *);
extern void hal_MtxRotateVector(void *, void *, void *);
extern f32 hal_VecNormalize(void *);
extern void hal_MtxIdentity(void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void quat_to_matrix_convert_b(void *, void *);
void hob_mesh_list_relocate(Mesh *mesh, s32 baseOff, s32 srcOff, u16 *matList, TableC *namedObjs);
void hob_node_tree_relocate(Node *node, s32 baseOff, s32 srcOff, s32 matList, s32 namedObjs);
void hob_mesh_scale_vertex_colors(HalObj *obj, ColorScale *scale);
void Particle_UncacheModelNodes(HalNode *node);
void hob_node_tree_scale_colors(ColorHalNode *node, s32 scale);
void hob_mesh_list_set_flags(HalObject *obj, s32 setFlags, s32 clearFlags);

void hob_model_init(void) {
    s32 i;
    u8 *p;

    for (i = 0; i < 96; i++) {
        g_hob_hash_nodes[i].next = i + 1;
    }
    g_hob_hash_tail_next = 0xFFFF;
    for (i = 0; i < 25; i++) {
        g_hob_hash_buckets[i] = 0xFFFF;
    }
    for (i = 0; i < 128; i++) {
        g_hob_slot_free_stack[i] = i + 1;
    }
    g_hob_slot_free_top = 0x7F;
    g_hob_hash_free_head = 0;
    g_hob_extra_inst_count = 0;
    g_hob_tagged_inst_count = 0;
    F5_PTR_SET(g_hob_inst_pool, u8, heap_alloc(0x4380, 0));
    i = 95;
    p = &g_hob_inst_free_stack[i];
    do {
        *p-- = i--;
    } while (i >= 0);
    i = 96;
    g_hob_inst_free_count = i;
    g_hob_pool_active_count = 0;
}

void hob_model_load(char *path, void *colorScale, u16 flags, u32 nodeFlags) {
    u8 file[0x50];
    HobFile *opkg;
    HobFile *fileBlock;
    u8 *variant;
    u16 *mat_list;
    s32 i;
    s32 type;
    u8 *base;
    u8 *srcBase;
    u8 compile;
    TexTable *table;
    HmtFile *omat;
    s32 size;
    s32 h;
    s32 j;
    s32 k;
    s32 lod;
    ModelLodList *list;

    table = NULL;
    type = g_OpkgType;
    compile = flags & 1;
    sprintf(file, "%s_HMT", path);
    if (type > 0) {
        i = 0;
        variant = file;
        for (; file[i] != '\0'; i++) {
            if (file[i] == '/') {
                variant = &file[i + 1];
            }
        }
        *variant = (u8)(type + '0');
        if (drive_entry_kind_lookup(g_data_drive, file) != 1) {
            sprintf(file, "%s_HMT", path);
            type = 0;
        }
    }

    size = drive_entry_stored_size(g_data_drive, file);
    omat = (HmtFile *)heap_alloc(size, 4);
    if (omat == NULL) {
        omat = (HmtFile *)heap_alloc(size, 0);
    }
    h = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, file, 0);
    drive_ring_post_read(g_GameThreadId, 0, h, 0, size, omat);
    gsys_UnloadResource(g_GameThreadId, h);

    if (F5_PTR_GET(omat->textures, TexTable) != NULL) {
        table = (TexTable *)((u8 *)omat + F5_PTR_ADDR(F5_PTR_GET(omat->textures, TexTable)));
        F5_PTR_SET(omat->textures, TexTable, table);
        for (i = 0; i < (s32)table->numTex; i++) {
            if (F5_PTR_GET(table->tex[i].palette, void) != NULL) {
                F5_PTR_SET(table->tex[i].palette, void, (u8 *)F5_PTR_GET(table->tex[i].palette, void) + F5_PTR_ADDR(omat));
            }
            if (F5_PTR_GET(table->tex[i].name, void) != NULL) {
                F5_PTR_SET(table->tex[i].name, void, (u8 *)F5_PTR_GET(table->tex[i].name, void) + F5_PTR_ADDR(omat));
            }
            for (j = 0; j < 8; j++) {
                if (F5_PTR_GET(table->tex[i].mip[j], void) != NULL) {
                    F5_PTR_SET(table->tex[i].mip[j], void, (u8 *)F5_PTR_GET(table->tex[i].mip[j], void) + F5_PTR_ADDR(omat));
                }
            }
            if (flags & 2) {
                hob_tex_downsample_half(&table->tex[i]);
                if (flags & 4) {
                    hob_tex_downsample_half(&table->tex[i]);
                }
            }
        }
    }

    if (omat->numMaterials == 0) {
        return;
    }

    mat_list = (u16 *)heap_alloc(omat->numMaterials * 2, 4);
    if (mat_list == NULL) {
        mat_list = (u16 *)heap_alloc(omat->numMaterials * 2, 0);
    }
    for (i = 0; i < (s32)omat->numMaterials; i++) {
        if (omat->mat[i].flags & 1) {
            mat_list[i] = hal_MaterialCreateAuto(&omat->mat[i], &table->tex[omat->mat[i].texture], 0);
        } else {
            mat_list[i] = hal_MaterialCreateAuto(&omat->mat[i], NULL, 0);
        }
    }
    heap_free(omat);

    sprintf(file, "%s_HOB", path);
    if (type > 0) {
        *variant = (u8)(type + '0');
    }
    size = drive_entry_stored_size(g_data_drive, file);
    opkg = (HobFile *)heap_alloc(size, compile ? 4 : 0x10);
    if (opkg == NULL) {
        opkg = (HobFile *)heap_alloc(size, 0x10);
    }
    srcBase = (u8 *)opkg;
    base = (u8 *)opkg;
    h = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, file, 0);
    drive_ring_post_read(g_GameThreadId, 0, h, 0, size, opkg);
    gsys_UnloadResource(g_GameThreadId, h);

    if (compile) {
        fileBlock = opkg;
        opkg = (HobFile *)heap_alloc(fileBlock->headerSize + 4, 0x10);
        c_memcpy(opkg, fileBlock, fileBlock->headerSize + 4);
        srcBase = (u8 *)fileBlock;
        base = (u8 *)opkg;
    }

    for (i = 0; i < (s32)opkg->numModels; i++) {
        ModelNamedObj *names;
        u16 slot;

        opkg->model[i].flags = 1;
        opkg->model[i].refCount = 0;
        opkg->model[i].blinkFrame = g_RenderFrameCount;
        F5_PTR_SET(opkg->model[i].nodeNames, void, (u8 *)F5_PTR_GET(opkg->model[i].nodeNames, void) + F5_PTR_ADDR(base));
        names = (ModelNamedObj *)((u8 *)F5_PTR_GET(opkg->model[i].namedObjs, ModelNamedObj) + F5_PTR_ADDR(base));
        F5_PTR_SET(opkg->model[i].namedObjs, ModelNamedObj, names);
        {
            ModelNamedObj *n = names;
            while (F5_PTR_GET(n->fn, void) != NULL) {
                F5_PTR_SET(n->fn, void, (u8 *)F5_PTR_GET(n->fn, void) + F5_PTR_ADDR(base));
                n++;
            }
        }
        F5_PTR_SET(opkg->model[i].locators, void, (u8 *)F5_PTR_GET(opkg->model[i].locators, void) + F5_PTR_ADDR(base));
        F5_PTR_SET(opkg->model[i].shapes, void, (u8 *)F5_PTR_GET(opkg->model[i].shapes, void) + F5_PTR_ADDR(base));
        if (F5_PTR_GET(opkg->model[i].root, HalNode) != NULL) {
            F5_PTR_SET(opkg->model[i].root, HalNode, (HalNode *)((u8 *)F5_PTR_GET(opkg->model[i].root, HalNode) + F5_PTR_ADDR(base)));
        }
        if (F5_PTR_GET(opkg->model[i].skeleton, ModelSkeleton) != NULL) {
            ModelSkeleton *skel = (ModelSkeleton *)((u8 *)F5_PTR_GET(opkg->model[i].skeleton, ModelSkeleton) + F5_PTR_ADDR(base));
            F5_PTR_SET(opkg->model[i].skeleton, ModelSkeleton, skel);
            for (k = 0; k < (s32)skel->numNodes; k++) {
                F5_PTR_SET(skel->entry[k].node, HalNode, (HalNode *)((u8 *)F5_PTR_GET(skel->entry[k].node, HalNode) + F5_PTR_ADDR(base)));
            }
            if (skel->numNodes != 1 || skel->numObjects != 1) {
                opkg->model[i].flags &= ~1;
            }
        }
        for (lod = 0; lod < 4; lod++) {
            if (F5_PTR_GET(opkg->model[i].lod[lod], ModelLodList) != NULL) {
                list = (ModelLodList *)((u8 *)F5_PTR_GET(opkg->model[i].lod[lod], ModelLodList) + F5_PTR_ADDR(base));
                F5_PTR_SET(opkg->model[i].lod[lod], ModelLodList, list);
                for (j = 0, k = 0; j < (s32)list->numNodes; j++, k++) {
                    for (; F5_PTR_GET(list->obj[k], HalObject) != NULL; k++) {
                        F5_PTR_SET(list->obj[k], HalObject, (HalObject *)((u8 *)F5_PTR_GET(list->obj[k], HalObject) + F5_PTR_ADDR(base)));
                        if (lod > 0) {
                            F5_PTR_SET(F5_PTR_GET(list->obj[k], HalObject)->next, HalObject, NULL);
                            hob_mesh_list_relocate((Mesh *)F5_PTR_GET(list->obj[k], HalObject), (s32)F5_PTR_ADDR(base), (s32)F5_PTR_ADDR(srcBase), mat_list, (TableC *)names);
                            if (colorScale != NULL) {
                                hob_mesh_scale_vertex_colors((HalObj *)F5_PTR_GET(list->obj[k], HalObject), colorScale);
                            }
                            if (nodeFlags != 0) {
                                hob_mesh_list_set_flags(F5_PTR_GET(list->obj[k], HalObject), nodeFlags, 0);
                            }
                        }
                    }
                }
            }
        }

        hob_node_tree_relocate((Node *)F5_PTR_GET(opkg->model[i].root, HalNode), (s32)F5_PTR_ADDR(base), (s32)F5_PTR_ADDR(srcBase), (s32)F5_PTR_ADDR(mat_list), (s32)F5_PTR_ADDR(names));
        if (nodeFlags != 0) {
            hob_node_tree_set_flags(F5_PTR_GET(opkg->model[i].root, HalNode), nodeFlags, 0);
        }
        if (colorScale != NULL) {
            hob_node_tree_scale_colors((ColorHalNode *)F5_PTR_GET(opkg->model[i].root, HalNode), (s32)F5_PTR_ADDR(colorScale));
        }
        if (F5_PTR_GET(opkg->model[i].lod[1], ModelLodList) != NULL) {
            hob_node_tree_set_flags(F5_PTR_GET(opkg->model[i].root, HalNode), 0x10000, 0);
        }

        if (compile) {
            HalNode *n = F5_PTR_GET(opkg->model[i].root, HalNode);
            while (n != NULL) {
                if (F5_PTR_GET(n->objects, HalObject) != NULL) {
                    HalObject *o = F5_PTR_GET(n->objects, HalObject);
                    do {
                        s32 idx = 0;
                        while (F5_PTR_GET(names[idx].fn, void) != NULL && o != F5_PTR_GET(names[idx].fn, HalObject)) {
                            idx++;
                        }
                        if (F5_PTR_GET(names[idx].fn, void) == NULL) {
                            record_emit_driver(o, 0, 0);
                        }
                        o = F5_PTR_GET(o->next, HalObject);
                    } while (o != NULL);
                }
                if (F5_PTR_GET(n->children, HalNode) != NULL) {
                    hob_node_tree_emit_meshes(F5_PTR_GET(n->children, HalNode), names);
                }
                n = F5_PTR_GET(n->next, HalNode);
            }
            for (lod = 1; lod < 4; lod++) {
                if (F5_PTR_GET(opkg->model[i].lod[lod], ModelLodList) != NULL) {
                    list = F5_PTR_GET(opkg->model[i].lod[lod], ModelLodList);
                    for (j = 0, k = 0; j < (s32)list->numNodes; j++, k++) {
                        for (; F5_PTR_GET(list->obj[k], HalObject) != NULL; k++) {
                            record_emit_driver(F5_PTR_GET(list->obj[k], HalObject), 0, 0);
                        }
                    }
                }
            }
            opkg->model[i].refCount = 1;
            opkg->model[i].flags |= 2;
        }

        j = 0;
        for (k = 0; k < 16; k++) {
            if (opkg->model[i].name[k] == '\0') {
                break;
            }
            j += opkg->model[i].name[k];
        }
        j %= 25;
        k = g_hob_hash_free_head;
        g_hob_hash_free_head = g_hob_hash_nodes[k].next;
        g_hob_hash_nodes[k].next = g_hob_hash_buckets[j];
        g_hob_hash_buckets[j] = k;
        F5_PTR_SET(g_hob_hash_nodes[k].def, ModelDef, &opkg->model[i]);
        if (i == 0) {
            F5_PTR_SET(g_hob_hash_nodes[k].block, HobFile, opkg);
        } else {
            F5_PTR_SET(g_hob_hash_nodes[k].block, HobFile, NULL);
        }
    }

    if (compile) {
        heap_free(fileBlock);
    }
    heap_free(mat_list);
}

static inline s32 lookup(u8 *name) {
    s32 sum = 0;
    u8 *p = name;
    s32 idx;
    while (*p != 0) {
        sum += *p++;
    }
    idx = g_hob_hash_buckets[sum % 25];
    while (idx != 0xFFFF) {
        u8 *b = F5_PTR_GET(g_hob_hash_nodes[idx].def, ModelDef)->name;
        s32 i = 0;
        while (name[i] != 0) {
            if (name[i] != b[i]) {
                break;
            }
            if (++i >= 16) {
                break;
            }
        }
        if (name[i] == b[i]) {
            break;
        }
        idx = g_hob_hash_nodes[idx].next;
    }
    return idx;
}

s32 Model_Exists(u8 *name) {
    return lookup(name) != 0xFFFF;
}

void *hob_inst_create(u8 *name) {
    u8 *p;
    s32 i;
    s32 idx;

    {
        u8 c = *name;
        i = 0;
        if (c != 0) {
            p = name;
            do {
                i += *p++;
            } while (*p != 0);
        }
    }

    idx = g_hob_hash_buckets[i % 25];
    while (idx != 0xFFFF) {
        u8 *entryName = F5_PTR_GET(g_hob_hash_nodes[idx].def, ModelDef)->name;
        i = 0;
        while (name[i] != 0) {
            if (name[i] != entryName[i]) {
                break;
            }
            i++;
            if (i >= 16) {
                break;
            }
        }
        if (name[i] == entryName[i]) {
            break;
        }
        idx = g_hob_hash_nodes[idx].next;
    }

    if (idx != 0xFFFF) {
        ModelAsset *asset = (ModelAsset *)F5_PTR_GET(g_hob_hash_nodes[idx].def, ModelDef);
        ModelTree *tree = F5_PTR_GET(asset->tree, ModelTree);
        F5_PTR_CELL(void) *drawSrc = (F5_PTR_CELL(void) *)F5_PTR_GET(asset->drawTable, F5Ptr32) + 1;
        ModelInst *inst;
        InstNode *nodes;
        DrawNode *draws;

        if ((asset->flags & 1) && g_hob_inst_free_count != 0) {
            u8 freeIdx = --g_hob_inst_free_count;
            inst = (ModelInst *)(F5_PTR_GET(g_hob_inst_pool, u8) + g_hob_inst_free_stack[freeIdx] * 0xB4);
            inst->flags = 4;
            g_hob_pool_active_count++;
        } else {
            s32 n = tree->numNodes * 0x4C;
            s32 m = tree->numDraws * 0x5C + 0xC;
            inst = heap_alloc(n + m, 0);
            inst->flags = 0;
        }

        ((ModelAsset *)F5_PTR_GET(g_hob_hash_nodes[idx].def, ModelDef))->refCount++;
        F5_PTR_SET(inst->asset, ModelAsset, (ModelAsset *)F5_PTR_GET(g_hob_hash_nodes[idx].def, ModelDef));
        inst->pad4 = 0;
        inst->lod = 0;
        inst->sphereSlot = 0;

        nodes = (InstNode *)(inst + 1);
        draws = (DrawNode *)(nodes + tree->numNodes);

        for (idx = 0; idx < tree->numDraws; idx++) {
            draws[idx].flags = 4;
            node_pending_pair_clear(&draws[idx]);
        }

        for (i = 0; i < tree->numNodes; i++) {
            u32 links = tree->nodes[i].links;
            InstNode *src;
            DrawNode *prev;

            if (links & 0x3F000000) {
                F5_PTR_SET(nodes[i].parent, InstNode, &nodes[((links >> 24) & 0x3F) - 1]);
            } else {
                F5_PTR_SET(nodes[i].parent, InstNode, NULL);
            }
            if (links & 0x00FC0000) {
                F5_PTR_SET(nodes[i].child, InstNode, &nodes[((links >> 18) & 0x3F) - 1]);
            } else {
                F5_PTR_SET(nodes[i].child, InstNode, NULL);
            }
            if (links & 0x0003F000) {
                F5_PTR_SET(nodes[i].sibling, InstNode, &nodes[((links >> 12) & 0x3F) - 1]);
            } else {
                F5_PTR_SET(nodes[i].sibling, InstNode, NULL);
            }
            if (links & 0x00000FC0) {
                F5_PTR_SET(nodes[i].next, InstNode, &nodes[((links >> 6) & 0x3F) - 1]);
            } else {
                F5_PTR_SET(nodes[i].next, InstNode, NULL);
            }

            src = F5_PTR_GET(tree->nodes[i].src, InstNode);
            nodes[i].flags = src->flags;
            nodes[i].extra = src->extra;
            c_memcpy(nodes[i].local, src->local, 0x30);

            if (F5_PTR_GET(*drawSrc, void) != NULL) {
                F5_PTR_SET(nodes[i].draws, DrawNode, draws);
                prev = NULL;
            draw_loop:
                    F5_PTR_SET(draws->next, DrawNode, (F5_PTR_GET(drawSrc[1], void) != NULL) ? (draws + 1) : NULL);
                    F5_PTR_SET(draws->prev, DrawNode, prev);
                    prev = draws;
                    F5_PTR_SET(draws->data, void, F5_PTR_GET(*drawSrc, void));
                    draws->flags = 4;
                    draws++;
                    drawSrc++;
                    if (F5_PTR_GET(*drawSrc, void) != NULL) goto draw_loop;
            } else {
                F5_PTR_SET(nodes[i].draws, DrawNode, NULL);
            }
            drawSrc++;
            if (((F5_PTR_ADDR(draws) << 1) & 1U) != 0) { node_pending_pair_clear(draws); draws->flags = 4; }
        }
        return inst;
    }
    return NULL;
}

CloneModelInst *hob_inst_create_cloned_mesh(u8 *name) {
    s32 sum = 0;
    u8 *p = name;
    s32 e;
    while (*p != 0) {
        sum += *p++;
    }
    e = g_hob_hash_buckets[sum % 25];
    while (e != 0xFFFF) {
        u8 *b = F5_PTR_GET(g_hob_hash_nodes[e].def, ModelDef)->name;
        s32 i = 0;
        while (name[i] != 0) {
            if (name[i] != b[i]) {
                break;
            }
            if (++i >= 16) {
                break;
            }
        }
        if (name[i] == b[i]) {
            break;
        }
        e = g_hob_hash_nodes[e].next;
    }
    if (e != 0xFFFF) {
        u8 *src = (u8 *)F5_PTR_GET(F5_PTR_GET(((CloneModelDef *)F5_PTR_GET(g_hob_hash_nodes[e].def, ModelDef))->lod[0], CloneLodList)->obj[0], CloneHalObj);
        CloneModelInst *in = heap_alloc(((u32 *)src)[-1] + 0x58, 0);
        CloneHalObj *obj = &in->obj;
        c_memcpy(obj, src, ((u32 *)src)[-1]);
        F5_PTR_SET(in->def, CloneModelDef, (CloneModelDef *)F5_PTR_GET(g_hob_hash_nodes[e].def, ModelDef));
        in->obj.flags &= ~8;
        in->flags = 0x1001;
        F5_PTR_SET(in->lodDist, void, NULL);
        in->lod = 0;
        in->sphereSlot = 0;
        F5_PTR_SET(in->node.children, void, NULL);
        F5_PTR_SET(in->node.parent, void, NULL);
        F5_PTR_SET(in->node.next, void, NULL);
        F5_PTR_SET(in->node.prev, void, NULL);
        F5_PTR_SET(in->node.objects, CloneHalObj, obj);
        in->node.flags = 0;
        F5_PTR_SET(in->obj.next, void, NULL);
        F5_PTR_SET(in->obj.prev, void, NULL);
        F5_PTR_SET(in->obj.prims, CloneHalMesh, (CloneHalMesh *)((u8 *)&in->obj + ((u8 *)F5_PTR_GET(in->obj.prims, CloneHalMesh) - src)));
        F5_PTR_SET(F5_PTR_GET(in->obj.prims, CloneHalMesh)->polys, void, (void *)((u8 *)&in->obj + ((u8 *)F5_PTR_GET(F5_PTR_GET(in->obj.prims, CloneHalMesh)->polys, void) - src)));
        node_pending_pair_clear(obj);
        return in;
    }
    return NULL;
}

void hob_inst_tint_vertex_colors(CloneModelInst *inst, TintColor *tint) {
    s32 scaleA;
    s32 scaleB;
    s32 scaleG;
    s32 scaleR;
    s32 polyRem;
    u8 *srcPoly;
    u32 off;
    u8 *srcCol;
    CloneHalMesh *dstMesh;
    u8 *dstCol;
    PolyHdr *dstPoly;

    dstMesh = F5_PTR_GET(F5_PTR_GET(inst->node.objects, CloneHalObj)->prims, CloneHalMesh);
    dstPoly = F5_PTR_GET(dstMesh->polys, PolyHdr);
    polyRem = dstMesh->numPolys;
    srcPoly = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(inst->def, CloneModelDef)->root, HalNode)->objects, CloneHalObj)->prims, CloneHalMesh)->polys, u8);
    scaleR = (tint->r << 8) / 255;
    scaleG = (tint->g << 8) / 255;
    scaleB = (tint->b << 8) / 255;
    scaleA = (tint->a << 8) / 255;
    if (polyRem > 0) {
        do {
            off = (dstPoly->word1 & 0x3F000) >> 0xA;
            srcCol = srcPoly + off;
            dstCol = (u8 *)dstPoly + off;
            dstCol[0] = (s8)((srcCol[0] * scaleR) >> 8);
            dstCol[1] = (s8)((srcCol[1] * scaleG) >> 8);
            dstCol[2] = (s8)((srcCol[2] * scaleB) >> 8);
            dstCol[3] = (s8)((srcCol[3] * scaleA) >> 8);
            if (dstPoly->flags & 0x10) {
                dstCol[4] = (s8)((srcCol[4] * scaleR) >> 8);
                dstCol[5] = (s8)((srcCol[5] * scaleG) >> 8);
                dstCol[6] = (s8)((srcCol[6] * scaleB) >> 8);
                dstCol[7] = (s8)((srcCol[7] * scaleA) >> 8);
                dstCol[8] = (s8)((srcCol[8] * scaleR) >> 8);
                dstCol[9] = (s8)((srcCol[9] * scaleG) >> 8);
                dstCol[10] = (s8)((srcCol[10] * scaleB) >> 8);
                dstCol[11] = (s8)((srcCol[11] * scaleA) >> 8);
                if (dstPoly->flags & 8) {
                    dstCol[12] = (s8)((srcCol[0] * scaleR) >> 8);
                    dstCol[13] = (s8)((srcCol[1] * scaleG) >> 8);
                    dstCol[14] = (s8)((srcCol[2] * scaleB) >> 8);
                    dstCol[15] = (s8)((srcCol[3] * scaleA) >> 8);
                }
            }
            polyRem -= 1;
            off = (dstPoly->word1 & 0x3F000000) >> 0x16;
            dstPoly = (PolyHdr *)((u8 *)dstPoly + off);
            srcPoly += off;
        } while (polyRem > 0);
    }
}

void hob_inst_destroy(DestroyModelInst *inst) {
    DestroyModelDef *def = F5_PTR_GET(inst->def, DestroyModelDef);
    if ((inst->flags & 0x1000) == 0) {
        def->refCount--;
        if (def->refCount == 0) {
            s32 lod;
            for (lod = 0; lod < 4 && F5_PTR_GET(def->lod[lod], ChunkLodList) != NULL; lod++) {
                F5_PTR_CELL(ChunkHalObj) *entry = F5_PTR_GET(def->lod[lod], ChunkLodList)->obj;
                s32 n;
                for (n = F5_PTR_GET(def->lod[lod], ChunkLodList)->numNodes; n > 0; n--) {
                    ChunkHalObj *obj;
                    while ((obj = F5_PTR_GET(*entry, ChunkHalObj)) != NULL) {
                        if (obj->flags & 0x10) {
                            desc_chunk_list_append(obj);
                            obj->flags |= 8;
                        }
                        entry++;
                    }
                    entry++;
                }
            }
        }
    }
    if (inst->sphereSlot != 0) {
        g_hob_slot_free_stack[++g_hob_slot_free_top] = inst->sphereSlot;
    }
    if (inst->flags & 0x80) g_hob_tagged_inst_count--;
    if (inst->flags & 0x100) g_hob_extra_inst_count--;
    if (inst->flags & 4) {
        g_hob_inst_free_stack[g_hob_inst_free_count++] = (u8)((u32)((u8 *)inst - F5_PTR_GET(g_hob_inst_pool, u8)) / 180U);
        g_hob_pool_active_count--;
    } else if ((inst->flags & 1) == 0 || (inst->flags & 0x1000) != 0) {
        heap_free(inst);
    }
}

static inline void uncache_def(EvictModelDef *def) {
    s32 lod;
    for (lod = 0; lod < 4 && F5_PTR_GET(def->lod[lod], ChunkLodList) != NULL; lod++) {
        F5_PTR_CELL(ChunkHalObj) *entry = F5_PTR_GET(def->lod[lod], ChunkLodList)->obj;
        s32 n;
        for (n = F5_PTR_GET(def->lod[lod], ChunkLodList)->numNodes; n > 0; n--) {
            ChunkHalObj *obj;
            while ((obj = F5_PTR_GET(*entry, ChunkHalObj)) != NULL) {
                if (obj->flags & 0x10) {
                    desc_chunk_list_append(obj);
                    obj->flags |= 8;
                }
                entry++;
            }
            entry++;
        }
    }
}

void hob_model_evict_chunks(EvictModelInst *inst) {
    if (inst == NULL) {
        s32 b;
        for (b = 0; b < 25; b++) {
            s32 e = g_hob_hash_buckets[b];
            while (e != 0xFFFF) {
                EvictModelDef *def = (EvictModelDef *)F5_PTR_GET(g_hob_hash_nodes[e].def, ModelDef);
                if ((def->flags & 2) == 0) {
                    uncache_def(def);
                }
                e = g_hob_hash_nodes[e].next;
            }
        }
    } else {
        uncache_def(F5_PTR_GET(inst->def, EvictModelDef));
    }
}

ModelDefLookup *hob_model_find_simple(u8 *name) {
    s32 e = lookup(name);
    if (e != 0xFFFF) {
        ModelDefLookup *def = (ModelDefLookup *)F5_PTR_GET(g_hob_hash_nodes[e].def, ModelDef);
        if (def->flags & 1) {
            return def;
        }
    }
    return NULL;
}

s32 Model_Draw(F5_PTR_CELL(PartNode) *drawList, DrawModelInst *inst, void *pos, f32 radius) {
    f32 dist;
    DrawModelDef *def = F5_PTR_GET(inst->def, DrawModelDef);
    s32 lod = -1;

    if (inst->slot != 0) {
        if (!(inst->flags & 0x20)) {
            u16 idx = ++g_hob_slot_free_top;
            g_hob_slot_free_stack[idx] = inst->slot;
            inst->slot = 0;
        }
    }

    if (g_InFrontend == 0) {
        if (g_RenderFrameCount & 1) {
            if (!(inst->flags & 0x80)) {
                if (!(inst->flags & 0x180)) {
                    if (g_hob_tagged_inst_count < g_hob_extra_inst_count) {
                        inst->flags |= 0x80;
                        g_hob_tagged_inst_count++;
                    } else {
                        inst->flags |= 0x100;
                        g_hob_extra_inst_count++;
                    }
                }
                if (frustum_sphere_test(drawList, NULL, pos, radius, &dist)) {
                    lod = 0;
                    inst->flags |= 0x200;
                } else {
                    inst->flags &= ~0x200;
                    return 0;
                }
            }
        } else {
            if (!(inst->flags & 0x100)) {
                if (!(inst->flags & 0x180)) {
                    if (g_hob_tagged_inst_count < g_hob_extra_inst_count) {
                        inst->flags |= 0x80;
                        g_hob_tagged_inst_count++;
                    } else {
                        inst->flags |= 0x100;
                        g_hob_extra_inst_count++;
                    }
                }
                if (!frustum_sphere_test(drawList, NULL, pos, radius, &dist)) {
                    inst->flags &= ~0x200;
                    return 0;
                }
                lod = 0;
                inst->flags |= 0x200;
            }
        }
    } else {
        if (frustum_sphere_test(drawList, NULL, pos, radius, &dist)) {
            inst->flags |= 0x200;
        } else {
            inst->flags &= ~0x200;
        }
    }

    if (inst->flags & 0x200) {
        if (F5_PTR_GET(def->lods[1], LodInfo) != NULL && lod == 0) {
            f32 *dists = F5_PTR_GET(inst->lodDists, f32);
            if (dists == NULL) {
                dists = k_hob_default_lod_dist_sq;
            }
            while (lod < 4) {
                if (F5_PTR_GET(def->lods[lod + 1], LodInfo) == NULL) {
                    break;
                }
                if (dist < dists[lod]) {
                    break;
                }
                lod++;
            }
            if (lod != inst->lod) {
                DrawModelDef *mdef = F5_PTR_GET(inst->def, DrawModelDef);
                LodInfo *newLod = F5_PTR_GET(mdef->lods[lod], LodInfo);
                if (newLod != NULL) {
                    LodInfo *baseLod = F5_PTR_GET(mdef->baseLod, LodInfo);
                    if (baseLod->maxDraws >= newLod->maxDraws) {
                        F5_PTR_CELL(void) *src = (F5_PTR_CELL(void) *)((u8 *)newLod + 4);
                        s32 count = baseLod->count;
                        LodDrawNode *dst = (LodDrawNode *)&inst->parts[count];
                        PartNode *part = inst->parts;
                        s32 i;

                        for (i = 0; i < count; i++, part++, src++) {
                            LodDrawNode *prev = NULL;
                            if (F5_PTR_GET(*src, void) != NULL) {
                                F5_PTR_SET(part->draws, LodDrawNode, dst);
                            draw_loop:
                                    F5_PTR_SET(dst->next, LodDrawNode, (F5_PTR_GET(src[1], void) != NULL) ? dst + 1 : NULL);
                                    F5_PTR_SET(dst->prev, LodDrawNode, prev);
                                    prev = dst;
                                    F5_PTR_SET(dst->data, void, F5_PTR_GET(*src, void));
                                    dst++;
                                    src++;
                                    if (F5_PTR_GET(*src, void) != NULL) goto draw_loop;
                                    if ((((u32)i << 1) & 1U) != 0U) {
                                        s32 z2 = (s32)F5_PTR_ADDR(prev);
                                        z2 += (s32)F5_PTR_ADDR(prev);
                                        *(s32 *)prev = z2;
                                    }
                            } else {
                                F5_PTR_SET(part->draws, LodDrawNode, NULL);
                            }
                        }
                        if (((F5_PTR_ADDR(inst) << 1) & 1U) != 0) {
                            s32 z = count;
                            do { do { do {
                                z += count; z += count; z += count; z += count;
                                z += count; z += count; z += count; z += count;
                            } while (0); } while (0); } while (0);
                            do {
                                z += (s32)F5_PTR_ADDR(dst); z += (s32)F5_PTR_ADDR(dst); z += (s32)F5_PTR_ADDR(dst);
                                
                            } while (0);
                            *(s32 *)inst = z;
                        }
                        inst->lod = (u8)lod;
                    }
                }
            }
        }

        if ((inst->flags & 8) && inst->lod == 0 && def->frame <= g_RenderFrameCount) {
            def->frame = g_RenderFrameCount + 1;
            def->flags ^= 0x10;
            if (def->flags & 0x10) {
                hob_node_tree_set_flags(F5_PTR(void, def->tex), 0x120, 0x100000);
            } else {
                hob_node_tree_set_flags(F5_PTR(void, def->tex), 0xA0, 0x100000);
            }
        }

        {
            PartNode *head = F5_PTR_GET(*drawList, PartNode);
            F5_PTR_SET(inst->parts[0].next, PartNode, head);
            if (head != NULL) {
                F5_PTR_SET(head->prev, PartNode, &inst->parts[0]);
            }
            F5_PTR_SET(inst->parts[0].prev, PartNode, NULL);
            F5_PTR_SET(*drawList, PartNode, &inst->parts[0]);
        }
        return 1;
    }
    return 0;
}

s32 hob_inst_submit_scaled_visible(DrawList *drawList, ScaledModelInst *inst, void *pose, f32 baseScale, f32 distScale) {
    f32 dist;
    ScaledModelDef *def = F5_PTR_GET(inst->def, ScaledModelDef);

    if (inst->sphereSlot != 0 && !(inst->flags & 0x20)) {
        g_hob_slot_free_stack[++g_hob_slot_free_top] = inst->sphereSlot;
        inst->sphereSlot = 0;
    }

    if (frustum_sphere_test(drawList, NULL, pose, def->sphereScale * (baseScale + distScale), &dist)) {
        if (F5_PTR_GET(def->lods[1], LodTable) != NULL) {
            f32 *dists = F5_PTR_GET(inst->lodDists, f32);
            s32 lod = 0;

            if (dists == NULL) {
                dists = k_hob_default_lod_dist_sq;
            }
            do {
                if (F5_PTR_GET(def->lods[lod + 1], LodTable) == NULL || dist < dists[lod]) {
                    break;
                }
                lod++;
            } while (lod < 4);
            if (lod != inst->lod) {
                ScaledModelDef *d = F5_PTR_GET(inst->def, ScaledModelDef);
                LodTable *tbl = F5_PTR_GET(d->lods[lod], LodTable);
                if (tbl != NULL && F5_PTR_GET(d->baseLod, LodTable)->maxMeshes >= tbl->maxMeshes) {
                    s32 *item = tbl->items;
                    s32 numParts = F5_PTR_GET(d->baseLod, LodTable)->count;
                    MeshNode *mesh = (MeshNode *)&inst->parts[numParts];
                    s32 i;
                    ScaledPartNode *part = inst->parts;

                    for (i = 0; i < numParts; ) {
                        MeshNode *prev = NULL;
                        if (*item != 0) {
                            F5_PTR_SET(part->meshes, MeshNode, mesh);
                        mesh_loop:
                                F5_PTR_SET(mesh->next, MeshNode, (item[1] != 0) ? (mesh + 1) : NULL);
                                F5_PTR_SET(mesh->prev, MeshNode, prev);
                                prev = mesh;
                                mesh->mesh = *item;
                                mesh++;
                                item++;
                                if (*item != 0) goto mesh_loop;
                                if ((((u32)i << 1) & 1U) != 0U) {
                                    s32 z2 = (s32)F5_PTR_ADDR(prev);
                                    z2 += (s32)F5_PTR_ADDR(prev);
                                    *(s32 *)prev = z2;
                                }
                        } else {
                            F5_PTR_SET(part->meshes, MeshNode, NULL);
                        }
                        i++;
                        part++;
                        item++;
                    }
                    if (((F5_PTR_ADDR(drawList) << 1) & 1U) != 0) {
                        s32 z = numParts;
                        do { do { do {
                            z += numParts; z += numParts; z += numParts; z += numParts;
                            z += numParts; z += numParts; z += numParts; z += numParts;
                        } while (0); } while (0); } while (0);
                        do {
                            z += (s32)F5_PTR_ADDR(mesh); z += (s32)F5_PTR_ADDR(mesh); z += (s32)F5_PTR_ADDR(mesh);
                            
                        } while (0);
                        *(s32 *)drawList = z;
                    }
                    inst->lod = lod;
                }
            }
        }

        if ((inst->flags & 8) && inst->lod == 0 && def->blinkFrame <= g_RenderFrameCount) {
            def->blinkFrame = g_RenderFrameCount + 1;
            def->flags ^= 0x10;
            if (def->flags & 0x10) {
                hob_node_tree_set_flags(F5_PTR(void, def->rootNode), 0x120, 0x100000);
            } else {
                hob_node_tree_set_flags(F5_PTR(void, def->rootNode), 0xA0, 0x100000);
            }
        }

        dist /= drawList->lodScale;
        if (dist > 1.0f) {
            dist = distScale;
        } else {
            dist *= distScale;
        }
        pose_to_mtx34_scaled((u8 *)inst + 0x28, pose, baseScale + dist);

        {
            ScaledPartNode *head = F5_PTR_GET(drawList->head, ScaledPartNode);
            F5_PTR_SET(inst->parts[0].next, ScaledPartNode, head);
            if (head != NULL) {
                F5_PTR_SET(head->prev, ScaledPartNode, &inst->parts[0]);
            }
            F5_PTR_SET(inst->parts[0].prev, ScaledPartNode, NULL);
            F5_PTR_SET(drawList->head, ScaledPartNode, &inst->parts[0]);
        }
        return 1;
    }

    pose_to_mtx34_scaled((u8 *)inst + 0x28, pose, baseScale);
    return 0;
}

s32 hob_inst_get_hardpoint(ModelObj *inst, u8 *name, s32 pointIdx, u8 *outFrame, Mtx3x4 *outMtx, s32 useCachedMtx) {
    Mtx3x4 scratch[2];
    u8 *p = F5_PTR_GET(F5_PTR_GET(inst->hdr, ModelDef)->locators, u8);

    while (*p != 0) {
        s32 i;
        for (i = 0; i < 6; i++) {
            if (p[i] != name[i]) {
                break;
            }
            if (p[i] == 0) {
                break;
            }
        }
        if (p[i] == name[i] && p[i] == 0) {
            u8 *pt;
            Mtx3x4 *mat;
            if (pointIdx < p[7]) {
                pt = p + pointIdx * 0x24 + 8;
            } else {
                pt = p + (p[7] - 1) * 0x24 + 8;
            }
            if (outMtx != NULL && useCachedMtx != 0) {
                mat = outMtx;
            } else {
                HardpointNode *node = &inst->nodes[p[6]];
                if (F5_PTR_GET(node->parent, HardpointNode) == NULL) {
                    if (outMtx != NULL) {
                        mat = outMtx;
                        c_memcpy(mat, &node->mtx, 0x30);
                    } else {
                        mat = &node->mtx;
                    }
                } else {
                    Mtx3x4 *cur = &node->mtx;
                    node = F5_PTR_GET(node->parent, HardpointNode);
                    do {
                        if (F5_PTR_GET(node->parent, HardpointNode) == NULL && outMtx != NULL) {
                            mat = outMtx;
                        } else {
                            i++;
                            mat = &scratch[i & 1];
                        }
                        hal_MtxMul(&node->mtx, cur, mat);
                        node = F5_PTR_GET(node->parent, HardpointNode);
                        cur = mat;
                    } while (node != NULL);
                }
            }
            hal_MtxTransformPoint(mat, pt, outFrame);
            hal_MtxRotateVector(mat, pt + 0xC, outFrame + 0xC);
            hal_VecNormalize(outFrame + 0xC);
            hal_MtxRotateVector(mat, pt + 0x18, outFrame + 0x18);
            hal_VecNormalize(outFrame + 0x18);
            return 1;
        }
        p = p + p[7] * 0x24 + 8;
    }
    return 0;
}

s32 hob_inst_get_hardpoint_indexed(ModelObj *inst, u8 *name, s32 pointIdx, s32 *inOutIdx, u8 *outFrame, Mtx3x4 *outMtx, s32 useCachedMtx) {
    Mtx3x4 scratch[2];
    u8 *p = F5_PTR_GET(F5_PTR_GET(inst->hdr, ModelDef)->locators, u8);
    s32 idx = 0;
    s32 i;

    if (name == NULL) {
        idx = *inOutIdx;
        while (idx > 0) {
            idx--;
            p = p + p[7] * 0x24 + 8;
        }
        goto found;
    }
    while (*p != 0) {
        for (i = 0; i < 6; i++) {
            if (p[i] != name[i]) {
                break;
            }
            if (p[i] == 0) {
                break;
            }
        }
        if (p[i] == name[i] && p[i] == 0) {
            u8 *pt;
            Mtx3x4 *mat;
        found:
            if (pointIdx < p[7]) {
                pt = p + pointIdx * 0x24 + 8;
            } else {
                pt = p + (p[7] - 1) * 0x24 + 8;
            }
            if (outMtx != NULL && useCachedMtx != 0) {
                mat = outMtx;
            } else {
                HardpointNode *node = &inst->nodes[p[6]];
                if (F5_PTR_GET(node->parent, HardpointNode) == NULL) {
                    if (outMtx != NULL) {
                        mat = outMtx;
                        c_memcpy(mat, &node->mtx, 0x30);
                    } else {
                        mat = &node->mtx;
                    }
                } else {
                    Mtx3x4 *cur = &node->mtx;
                    node = F5_PTR_GET(node->parent, HardpointNode);
                    do {
                        if (F5_PTR_GET(node->parent, HardpointNode) == NULL && outMtx != NULL) {
                            mat = outMtx;
                        } else {
                            i++;
                            mat = &scratch[i & 1];
                        }
                        hal_MtxMul(&node->mtx, cur, mat);
                        node = F5_PTR_GET(node->parent, HardpointNode);
                        cur = mat;
                    } while (node != NULL);
                }
            }
            hal_MtxTransformPoint(mat, pt, outFrame);
            hal_MtxRotateVector(mat, pt + 0xC, outFrame + 0xC);
            hal_VecNormalize(outFrame + 0xC);
            hal_MtxRotateVector(mat, pt + 0x18, outFrame + 0x18);
            hal_VecNormalize(outFrame + 0x18);
            if (name != NULL) {
                *inOutIdx = idx;
            }
            return 1;
        }
        idx++;
        p = p + p[7] * 0x24 + 8;
    }
    return 0;
}

void hob_mesh_list_relocate(Mesh *mesh, s32 baseOff, s32 srcOff, u16 *matList, TableC *namedObjs) {
    while (mesh != NULL) {
        s32 off = srcOff;
        if (F5_PTR_GET(namedObjs->ptr, void) != NULL) {
            TableC *t = namedObjs;
            while (F5_PTR_GET(t->ptr, void) != NULL) {
                if (mesh == F5_PTR_GET(t->ptr, Mesh)) {
                    off = baseOff;
                    break;
                }
                t++;
            }
        }
        ((u32 *)mesh)[-1] -= F5_PTR_ADDR(mesh) - baseOff;
        mesh->flags |= 0x100008;
        if (F5_PTR_GET(mesh->next, Mesh) != NULL) {
            F5_PTR_SET(mesh->next, Mesh, (Mesh *)((u8 *)F5_PTR_GET(mesh->next, Mesh) + baseOff));
        }
        if (F5_PTR_GET(mesh->prev, u8) != NULL) {
            F5_PTR_ADD(mesh->prev, u8, baseOff);
        }
        if (F5_PTR_GET(mesh->sub, SubMesh) != NULL) {
            SubMesh *sm;
            F5_PTR_SET(mesh->sub, SubMesh, (SubMesh *)((u8 *)F5_PTR_GET(mesh->sub, SubMesh) + off));
            for (sm = F5_PTR_GET(mesh->sub, SubMesh); sm != NULL; sm = F5_PTR_GET(sm->next, SubMesh)) {
                if (F5_PTR_GET(sm->next, SubMesh) != NULL) {
                    F5_PTR_SET(sm->next, SubMesh, (SubMesh *)((u8 *)F5_PTR_GET(sm->next, SubMesh) + off));
                }
                if (F5_PTR_GET(sm->prev, u8) != NULL) {
                    F5_PTR_ADD(sm->prev, u8, off);
                }
                if (F5_PTR_GET(sm->polys, u8) != NULL && matList != NULL) {
                    RelocPolyHdr *poly;
                    u32 i;
                    F5_PTR_ADD(sm->polys, u8, off);
                    poly = F5_PTR_GET(sm->polys, RelocPolyHdr);
                    for (i = 0; i < sm->count; i++) {
                        u32 stride = (poly->layout & 0x3F000000) >> 22;
                        /* Reads u16 at +8 before writing u32 at +8; paired with pc_asset_endian.c */
                        poly->mat.word = matList[poly->mat.rawIdx] << 16;
                        poly = (RelocPolyHdr *)((u8 *)poly + stride);
                    }
                }
            }
        }
        if (F5_PTR_GET(mesh->verts, u8) != NULL) {
            F5_PTR_ADD(mesh->verts, u8, off);
        }
        if (F5_PTR_GET(mesh->normals, u8) != NULL) {
            F5_PTR_ADD(mesh->normals, u8, off);
        }
        mesh = F5_PTR_GET(mesh->next, Mesh);
    }
}

void hob_node_tree_relocate(Node *node, s32 baseOff, s32 srcOff, s32 matList, s32 namedObjs) {
    while (node != NULL) {
        if (F5_PTR_GET(node->next, Node) != NULL) {
            F5_PTR_SET(node->next, Node, (Node *)((u8 *)F5_PTR_GET(node->next, Node) + baseOff));
        }
        if (node->prev != 0) {
            node->prev += baseOff;
        }
        if (node->parent != 0) {
            node->parent += baseOff;
        }
        if (F5_PTR_GET(node->child, Node) != NULL) {
            F5_PTR_SET(node->child, Node, (Node *)((u8 *)F5_PTR_GET(node->child, Node) + baseOff));
        }
        if (node->objects != 0) {
            node->objects += baseOff;
            hob_mesh_list_relocate(F5_PTR(Mesh, node->objects), baseOff, srcOff, F5_PTR(u16, matList), F5_PTR(TableC, namedObjs));
        }
        if (F5_PTR_GET(node->child, Node) != NULL) {
            hob_node_tree_relocate(F5_PTR_GET(node->child, Node), baseOff, srcOff, matList, namedObjs);
        }
        hal_MtxIdentity(node->mtx);
        if (node->flags & 1) {
            vec3_add_inplace(node->mtx, -node->px, -node->py, -node->pz);
        }
        if (node->flags & 2) {
            matrix_scale_mul(node->mtx, node->rx, node->ry, node->rz);
        }
        if (node->flags & 4) {
            quat_to_matrix_convert_b(node->mtx, node->quat);
        }
        if ((node->flags & 9) == 9) {
            vec3_add_inplace(node->mtx, node->tx + node->px, node->ty + node->py, node->tz + node->pz);
        } else if ((node->flags & 9) == 8) {
            vec3_add_inplace(node->mtx, node->tx, node->ty, node->tz);
        } else if (node->flags & 1) {
            vec3_add_inplace(node->mtx, node->px, node->py, node->pz);
        }
        node = F5_PTR_GET(node->next, Node);
    }
}

static __inline__ u8 scale_ch(u8 c, f32 scale) {
    f32 v = (f32)c * scale;
    if (v < 0.0f) {
        return 0;
    }
    if (v >= 256.0f) {
        return 0xFF;
    }
    return (u8)v;
}

#define SCALE_CH(dst, scale) ((dst) = scale_ch((dst), (scale)))
void hob_mesh_scale_vertex_colors(HalObj *obj, ColorScale *scale) {
    while (obj != NULL) {
        if (F5_PTR_GET(obj->meshes, HalMesh) != NULL) {
            HalMesh *mesh = F5_PTR_GET(obj->meshes, HalMesh);
            do {
                if (F5_PTR_GET(mesh->polys, PolyHdr) != NULL) {
                    PolyHdr *poly = F5_PTR_GET(mesh->polys, PolyHdr);
                    u32 i;
                    for (i = 0; i < mesh->numPolys; i++) {
                        u8 *col = (u8 *)poly + ((poly->word1 >> 10) & 0xFC);
                        if (poly->flags & 0x10) {
                            SCALE_CH(col[0], scale->r);
                            SCALE_CH(col[1], scale->g);
                            SCALE_CH(col[2], scale->b);
                            SCALE_CH(col[4], scale->r);
                            SCALE_CH(col[5], scale->g);
                            SCALE_CH(col[6], scale->b);
                            SCALE_CH(col[8], scale->r);
                            SCALE_CH(col[9], scale->g);
                            SCALE_CH(col[10], scale->b);
                            if (poly->flags & 8) {
                                SCALE_CH(col[12], scale->r);
                                SCALE_CH(col[13], scale->g);
                                SCALE_CH(col[14], scale->b);
                            }
                        } else {
                            SCALE_CH(col[0], scale->r);
                            SCALE_CH(col[1], scale->g);
                            SCALE_CH(col[2], scale->b);
                        }
                        poly = (PolyHdr *)((u8 *)poly + ((poly->word1 >> 22) & 0xFC));
                    }
                }
                mesh = F5_PTR_GET(mesh->next, HalMesh);
            } while (mesh != NULL);
        }
        obj = F5_PTR_GET(obj->next, HalObj);
    }
}

void hob_model_shutdown(void) {
    s32 i;

    for (i = 0; i < 25; i++) {
        s32 id = g_hob_hash_buckets[i];
        while (id != 0xFFFF) {
            ModelDirEntry *node = &g_hob_hash_nodes[id];
            u16 next;
            if (F5_PTR_GET(node->block, HobFile) != NULL) {
                heap_free(F5_PTR_GET(node->block, HobFile));
            }
            next = node->next;
            g_hob_hash_buckets[i] = next;
            id = next;
            if ((F5_PTR_ADDR(node) << 1) & 1U) {
                do {
                    g_hob_hash_buckets[i] = next;
                } while (0);
            }
        }
    }
}

void *hob_inst_create_simple(ModelDef *def, SimpleModelInst *instBuf) {
    DrawNode *draw;
    SimpleModelInst *inst;

    inst = instBuf;
    if (inst == NULL) {
        inst = heap_alloc(0xB4, 0);
    }
    F5_PTR_SET(inst->def, ModelDef, def);
    draw = &inst->draw;
    def->refCount++;
    F5_PTR_SET(inst->lodDist, void, NULL);
    inst->flags = 1;
    inst->lod = 0;
    inst->sphereSlot = 0;
    F5_PTR_SET(inst->node.next, InstNode, NULL);
    F5_PTR_SET(inst->node.sibling, InstNode, NULL);
    F5_PTR_SET(inst->node.parent, InstNode, NULL);
    F5_PTR_SET(inst->node.child, InstNode, NULL);
    F5_PTR_SET(inst->node.draws, DrawNode, draw);
    inst->node.flags = 0;
    F5_PTR_SET(inst->draw.prev, DrawNode, NULL);
    F5_PTR_SET(inst->draw.next, DrawNode, NULL);
    F5_PTR_SET(inst->draw.data, void, F5_PTR_GET(F5_PTR_GET(def->lod[0], ModelLodList)->obj[0], HalObject));
    inst->draw.flags = 4;
    node_pending_pair_clear(draw);
    return inst;
}

void hob_inst_set_lod(Container *inst, s32 lod) {
    TableInfo *tbl = F5_PTR_GET(F5_PTR_GET(inst->hdr, ModelHdr)->tables[lod], TableInfo);

    if (tbl != NULL) {
        SubHdr *sub = F5_PTR_GET(F5_PTR_GET(inst->hdr, ModelHdr)->sub, SubHdr);
        s32 *src = tbl->data;

        if (sub->limit >= tbl->limit) {
            s32 count = sub->count;
            s32 i = 0;
            ListItem *cur = (ListItem *)&inst->slots[count];

            if (count != 0) {
                F5_PTR_CELL(ListItem) *headp = &inst->slots[0].head;
                s32 *vp = &cur->val;

                do {
                    ListItem *prev = NULL;

                    if (*src != 0) {
                        F5_PTR_SET(*headp, ListItem, cur);
                    inner:
                        F5_PTR_SET(cur->next, ListItem, (src[1] != 0) ? (cur + 1) : NULL);
                        do {
                            F5_PTR_STORE(vp - 1, ListItem, prev);
                            prev = cur;
                        } while (0);
                        cur++;
                        *vp = *src++;
                        vp += 23;
                        if (*src != 0) {
                            goto inner;
                        }
                    } else {
                        F5_PTR_SET(*headp, ListItem, NULL);
                    }
                    i++;
                    headp += 19;
                    src++;
                } while (i < count);
            }
            if ((((u32)count << 1) & 1U)) {
                do { do { do { do {
                    inst->curTable = count;
                    inst->padB = count;
                    inst->pad4[0] = count;
                    inst->pad4[1] = count;
                    inst->pad4[2] = count;
                    inst->pad4[3] = count;
                } while (0); } while (0); } while (0); } while (0);
                do { do { do {
                    inst->pad4[4] = (s8)F5_PTR_ADDR(cur);
                    inst->pad4[5] = (s8)F5_PTR_ADDR(cur);
                } while (0); } while (0); } while (0);
            }
            inst->curTable = lod;
        }
    }
}

u8 Model_IsVisible(void *view, void *inst, void *pos, f32 radius) {
    f32 dist;
    return frustum_sphere_test(view, NULL, pos, radius, &dist);
}

void *hob_inst_find_node_by_name(NodeLookupInst *inst, u8 *name, s32 *outNode) {
    EntryA *p = F5_PTR_GET(F5_PTR_GET(inst->hdr, Header)->nodeNames, EntryA);

    if (p == NULL) {
        return NULL;
    }
    while (p->name[0] != 0) {
        s32 i;
        for (i = 0; i < 9; i++) {
            if (p->name[i] != name[i]) {
                break;
            }
            if (p->name[i] == 0) {
                if (outNode != NULL) {
                    *outNode = (s32)F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(inst->hdr, Header)->skeleton, ModelSkeleton)->entry[p->idx].node, HalNode));
                }
                return &inst->slots[p->idx];
            }
        }
        p++;
    }
    return NULL;
}

f32 hob_inst_get_bounding_radius(ModelInstRef *inst) {
    return F5_PTR_GET(inst->def, ModelDef)->boundingRadius;
}

ModelTagEntry *hob_inst_find_tag_by_name(TagModelInst *inst, u8 *name) {
    ModelTagEntry *cur = F5_PTR_GET(F5_PTR_GET(inst->def, TagModelDef)->list, ModelTagEntry);
    if (cur == NULL) {
        return NULL;
    }
    while (cur->id != 0) {
        u32 i;
        for (i = 0; i < 7; i++) {
            if (cur->name[i] != name[i]) {
                break;
            }
            if (cur->name[i] == 0) {
                return cur;
            }
        }
        cur++;
    }
    return NULL;
}

void Model_SetDrawFlags(ModelInstRef *inst, HalObject *obj, s32 setFlags, s32 clearFlags) {
    if (inst != NULL) {
        hob_node_tree_set_flags(F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->root, HalNode), setFlags, clearFlags);
        return;
    }
    hob_mesh_list_set_flags(obj, setFlags, clearFlags);
}

void hob_mesh_replace_material(MatHalObj *obj, u16 oldMat, u32 newMat) {
    MatHalMesh *m = F5_PTR_GET(obj->mesh, MatHalMesh);
    while (m != NULL) {
        s32 n = m->count;
        MatHalPoly *p = F5_PTR_GET(m->polys, MatHalPoly);
        while (n > 0) {
            if (oldMat == 0xFFFF || p->matWord.parts.mat == oldMat) {
                p->matWord.word = p->matWord.parts.rest | (newMat << 16);
            }
            n--;
            p = (MatHalPoly *)((u8 *)p + ((p->layout & 0x3F000000U) >> 22));
        }
        m = F5_PTR_GET(m->next, MatHalMesh);
    }
}

void Particle_UncacheModel(ModelInstRef *inst) {
    Particle_UncacheModelNodes(F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->root, HalNode));
}

void Particle_UncacheModelNodes(HalNode *node) {
    HalObject *firstObj;
    HalNode *child;
    HalObject *obj;

    if (node != NULL) {
        do {
            firstObj = F5_PTR_GET(node->objects, HalObject);
            if (firstObj != NULL) {
                obj = firstObj;
                do {
                    if (obj->flags & 0x10) {
                        desc_chunk_list_append(obj);
                        obj->flags |= 8;
                    }
                    obj = F5_PTR_GET(obj->next, HalObject);
                } while (obj != NULL);
            }
            child = F5_PTR_GET(node->children, HalNode);
            if (child != NULL) {
                Particle_UncacheModelNodes(child);
            }
            node = F5_PTR_GET(node->next, HalNode);
        } while (node != NULL);
    }
}

void hob_node_tree_scale_colors(ColorHalNode *node, s32 scale) {
    while (node != NULL) {
        if (node->objects != 0) {
            hob_mesh_scale_vertex_colors(F5_PTR(HalObj, node->objects), F5_PTR(ColorScale, scale));
        }
        if (F5_PTR_GET(node->child, ColorHalNode) != NULL) {
            hob_node_tree_scale_colors(F5_PTR_GET(node->child, ColorHalNode), scale);
        }
        node = F5_PTR_GET(node->next, ColorHalNode);
    }
}

u8 hob_inst_get_hardpoint_count(ModelInstRef *inst, u8 *name, s32 *outIdx) {
    u8 *p = F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->locators, u8);
    s32 idx = 0;

    while (*p != 0) {
        s32 i;
        for (i = 0; i < 6; i++) {
            if (p[i] != name[i]) {
                break;
            }
            if (p[i] == 0) {
                break;
            }
        }
        if (p[i] == name[i] && p[i] == 0) {
            if (outIdx != NULL) {
                *outIdx = idx;
            }
            return p[7];
        }
        idx++;
        p = p + p[7] * 0x24 + 8;
    }
    return 0;
}

void *hob_inst_get_hardpoint_local(ModelInstRef *inst, u8 *name, s32 pointIdx) {
    u8 *p = F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->locators, u8);

    while (*p != 0) {
        s32 i;
        for (i = 0; i < 6; i++) {
            if (p[i] != name[i]) {
                break;
            }
            if (p[i] == 0) {
                break;
            }
        }
        if (p[i] == name[i] && p[i] == 0) {
            return p + pointIdx * 0x24 + 8;
        }
        p = p + p[7] * 0x24 + 8;
    }
    return NULL;
}

s32 hob_hardpoint_iter_begin(ModelInstRef *inst, HardpointIter *iter) {
    HardpointEntry *entry;

    F5_PTR_SET(iter->next, HardpointEntry, NULL);
    iter->name[0] = 0;
    iter->count = 0;
    entry = F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->locators, HardpointEntry);
    if (entry != NULL) {
        if (entry->name[0] != 0) {
            name_table_entry_walk(iter, entry);
            iter->count = entry->numPoints;
            F5_PTR_SET(iter->next, HardpointEntry, (HardpointEntry *)((u8 *)entry + entry->numPoints * 0x24 + 8));
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 hob_hardpoint_iter_next(HardpointIter *iter) {
    HardpointEntry *entry;

    entry = F5_PTR_GET(iter->next, HardpointEntry);
    if ((entry != NULL) && (entry->name[0] != 0)) {
        name_table_entry_walk(iter, entry);
        iter->count = entry->numPoints;
        F5_PTR_SET(iter->next, HardpointEntry, (HardpointEntry *)((u8 *)entry + entry->numPoints * 0x24 + 8));
        return 1;
    }
    F5_PTR_SET(iter->next, HardpointEntry, NULL);
    iter->name[0] = 0;
    iter->count = 0;
    return 0;
}

void hob_inst_release_slot(ModelInst *inst) {
    if (inst->sphereSlot != 0 && !(inst->flags & 0x20)) {
        u16 idx = ++g_hob_slot_free_top;
        g_hob_slot_free_stack[idx] = inst->sphereSlot;
        inst->sphereSlot = 0;
    }
}

void hob_mesh_list_set_flags(HalObject *obj, s32 setFlags, s32 clearFlags) {
    while (obj != NULL) {
        obj->flags = (obj->flags & ~clearFlags) | setFlags;
        obj = F5_PTR_GET(obj->next, HalObject);
    }
}
