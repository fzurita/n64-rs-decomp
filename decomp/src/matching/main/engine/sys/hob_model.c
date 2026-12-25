/* Merged Pure-C TU: main/engine/sys/hob_model (34 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u16 next;
    u16 prev;
    s32 unk4;
    void *unk8;
} NodeC;
typedef struct {
    void *mip[8];
    void *palette;
    void *name;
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
    TexTable *textures;
    HalMaterial mat[1];
} HmtFile;
typedef struct HalObject HalObject;
struct HalObject {
    HalObject *next;
};
typedef struct HalNode HalNode;
struct HalNode {
    HalNode *next;
    u8 pad4[8];
    void *children;
    HalObject *objects;
};
typedef struct {
    void *fn;
    u8 pad4[8];
} ModelNamedObj;
typedef struct {
    u8 pad0[4];
    HalNode *node;
} SkelEntry;
typedef struct {
    u16 numNodes;
    u16 numObjects;
    SkelEntry entry[1];
} ModelSkeleton;
typedef struct {
    u16 numNodes;
    u16 pad2;
    HalObject *obj[1];
} ModelLodList;
typedef struct {
    u8 name[16];
    HalNode *root;
    ModelSkeleton *skeleton;
    ModelLodList *lod[4];
    void *nodeNames;
    ModelNamedObj *names2C;
    void *locators;
    u8 pad34[4];
    u16 flags;
    s16 refCount;
    s32 blinkFrame;
    u8 pad40[0x18];
    void *shapes;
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
    ModelDef *def;
    HobFile *block;
} ModelDirEntry;
typedef struct { u8 name[0x38]; u16 flags; } ModelDef_8004e608;
typedef struct { u16 next; u16 pad; ModelDef_8004e608 *def; u32 unk8; } DirEntry_8004e608;
typedef struct DrawNode DrawNode;
struct DrawNode {
    DrawNode *next;
    DrawNode *prev;
    void *data;
    s32 flags;
    u8 pad10[0x4C];
};
typedef struct InstNode InstNode;
struct InstNode {
    InstNode *parent;
    InstNode *child;
    InstNode *sibling;
    InstNode *next;
    DrawNode *draws;
    s32 unk14;
    s32 unk18;
    f32 local[12];
};
typedef struct {
    u32 links;
    InstNode *src;
} NodeDesc;
typedef struct {
    u16 numNodes;
    u16 numDraws;
    NodeDesc nodes[1];
} ModelTree;
typedef struct {
    u8 name[0x14];
    ModelTree *tree;
    void **drawTable;
    u8 pad1C[0x1C];
    u16 flags;
    u16 refCount;
} ModelAsset;
typedef struct {
    u16 next;
    u16 pad2;
    ModelAsset *asset;
    u32 pad8;
} HashEntry;
typedef struct {
    ModelAsset *asset;
    u32 pad4;
    u16 flags;
    u8 unkA;
    u8 unkB;
} ModelInst;
typedef struct { u8 pad0[8]; void *polys; } HalMesh_8004eb9c;
typedef struct {
    void *prev;
    void *next;
    u32 f8;
    u32 flags;
    u8 pad10[0x10];
    HalMesh_8004eb9c *prims;
} HalObj_8004eb9c;
typedef struct {
    void *next;
    void *prev;
    void *parent;
    void *children;
    HalObj_8004eb9c *objects;
    u32 unk14;
    u8 pad18[0x34];
} HalNode_8004eb9c;
typedef struct { u16 numNodes; u16 pad; HalObj_8004eb9c *obj[1]; } Lod_8004eb9c;
typedef struct { u8 name[0x18]; Lod_8004eb9c *lod[4]; u8 pad28[0x10]; u16 flags; } ModelDef_8004eb9c;
typedef struct {
    ModelDef_8004eb9c *def;
    void *lodDist;
    u16 flags;
    u8 lod;
    u8 sphereSlot;
    HalNode_8004eb9c node;
    HalObj_8004eb9c obj;
} ModelInst_8004eb9c;
typedef struct { u16 next; u16 pad; ModelDef_8004eb9c *def; u32 unk8; } DirEntry_8004eb9c;
typedef struct { u8 pad[0xC]; u32 flags; } HalObj_8004f000;
typedef struct { u16 numNodes; u16 pad; HalObj_8004f000 *obj[1]; } Lod_8004f000;
typedef struct { u8 pad0[0x18]; Lod_8004f000 *lod[4]; u8 pad28[0x12]; u16 refCount; } ModelDef_8004f000;
typedef struct { ModelDef_8004f000 *def; void *lodDist; u16 flags; u8 lod; u8 sphereSlot; } ModelInst_8004f000;
typedef struct { u8 pad[0xC]; u32 flags; } HalObj_8004f1dc;
typedef struct { u16 numNodes; u16 pad; HalObj_8004f1dc *obj[1]; } Lod_8004f1dc;
typedef struct { u8 pad0[0x18]; Lod_8004f1dc *lod[4]; u8 pad28[0x10]; u16 flags; } ModelDef_8004f1dc;
typedef struct { ModelDef_8004f1dc *def; } ModelInst_8004f1dc;
typedef struct { u16 next; u16 pad; ModelDef_8004f1dc *def; u32 unk8; } DirEntry_8004f1dc;
typedef struct { u8 name[0x38]; u16 flags; } ModelDef_8004f3b0;
typedef struct { u16 next; u16 pad; ModelDef_8004f3b0 *def; u32 unk8; } DirEntry_8004f3b0;
typedef struct DrawNode_u9 DrawNode_u9;
struct DrawNode_u9 {
    DrawNode_u9 *next;
    DrawNode_u9 *prev;
    void *data;
    u8 padC[0x50];
};
typedef struct PartNode PartNode;
struct PartNode {
    PartNode *next;
    PartNode *prev;
    u8 pad8[8];
    DrawNode_u9 *draws;
    u8 pad14[0x38];
};
typedef struct {
    u16 count;
    u16 maxDraws;
} LodInfo;
typedef struct {
    u8 pad0[0x10];
    s32 tex;
    LodInfo *baseLod;
    LodInfo *lods[4];
    u8 pad28[0x10];
    u16 flags;
    u16 pad3A;
    u32 frame;
} ModelDef_u9;
typedef struct {
    ModelDef_u9 *def;
    f32 *lodDists;
    u16 flags;
    u8 lod;
    u8 slot;
    PartNode parts[1];
} ModelInst_u9;
typedef struct {
    u16 count;
    u16 maxMeshes;
    s32 items[1];
} LodTable;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    LodTable *baseLod;
    LodTable *lods[4];
    u8 pad28[0x10];
    u16 f38;
    u16 pad3A;
    u32 f3C;
    u32 f40;
    f32 f44;
} ModelDef_u10;
typedef struct MeshNode {
    struct MeshNode *next;
    struct MeshNode *prev;
    s32 mesh;
    u8 padC[0x50];
} MeshNode;
typedef struct PartNode_u10 {
    struct PartNode_u10 *next;
    struct PartNode_u10 *prev;
    u8 pad8[8];
    MeshNode *meshes;
    u8 pad14[0x38];
} PartNode_u10;
typedef struct {
    ModelDef_u10 *def;
    f32 *lodDists;
    u16 flags;
    u8 lod;
    u8 fB;
    PartNode_u10 parts[1];
} ModelInst_u10;
typedef struct {
    PartNode_u10 *head;
    u8 pad4[0x24];
    f32 f28;
} DrawList;
typedef struct {
    f32 m[12];
} Mtx3x4;
typedef struct Node4C {
    u8 pad0[8];
    struct Node4C *parent;
    u8 padC[0x10];
    Mtx3x4 mtx;
} Node4C;
typedef struct { void *hdr; u8 pad4[8]; Node4C nodes[1]; } ModelObj;
typedef struct {
    void *ptr;
    s32 unk4;
    s32 unk8;
} TableC;
typedef struct SubMesh {
    struct SubMesh *next;
    u8 *unk4;
    u8 *unk8;
    u32 count;
} SubMesh;
typedef struct Mesh {
    struct Mesh *next;
    u8 *unk4;
    s32 unk8;
    u32 flags;
    u8 pad10[0x10];
    SubMesh *sub;
    u8 *unk24;
    u8 *unk28;
} Mesh;
typedef struct Node {
    struct Node *next;
    u32 unk4;
    u32 unk8;
    struct Node *child;
    u32 unk10;
    u8 pad14[8];
    u8 mtx[0x30];
    u32 flags;
    f32 px, py, pz;
    f32 rx, ry, rz;
    u8 unk68[0x10];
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
typedef struct HalMesh HalMesh;
struct HalMesh {
    HalMesh *next;
    u32 pad4;
    PolyHdr *polys;
    u32 numPolys;
};
typedef struct HalObj HalObj;
struct HalObj {
    HalObj *next;
    u8 pad4[0x1C];
    HalMesh *meshes;
};
typedef struct ListItem {
    struct ListItem *next;
    struct ListItem *prev;
    s32 val;
    u8 padC[0x5C - 0xC];
} ListItem;
typedef struct {
    u8 pad0[0x10];
    ListItem *head;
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
    SubHdr *sub;
    TableInfo *tables[1];
} ModelHdr;
typedef struct {
    ModelHdr *hdr;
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
    s32 *unk14;
    u8 pad18[0x10];
    EntryA *unk28;
} Header;
typedef struct {
    Header *hdr;
    u8 pad4[8];
    u8 slots[1][0x4C];
} Container_u20;
typedef struct { s32 id; u8 name[8]; } Named_80050d5c;
typedef struct { u8 pad[0x2C]; Named_80050d5c *list; } Def_80050d5c;
typedef struct { Def_80050d5c *def; } Inst_80050d5c;
typedef struct {
    u32 f0;
    u32 f4;
    union {
        struct {
            u16 mat;
            u16 rest;
        } parts;
        u32 word;
    } matWord;
} Poly_80050e04;
typedef struct Mesh_80050e04 {
    struct Mesh_80050e04 *next;
    u32 f4;
    Poly_80050e04 *polys;
    s32 count;
} Mesh_80050e04;
typedef struct { u8 pad[0x20]; Mesh_80050e04 *mesh; } Obj_80050e04;
typedef struct Node_80050f28 {
    struct Node_80050f28 *next;
    u32 unk4;
    u32 unk8;
    struct Node_80050f28 *child;
    s32 unk10;
} Node_80050f28;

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

extern void heap_free(void *);
extern s32 drive_ring_post_open(s32, s32, s32, const void *, s32);
extern void gsys_UnloadResource(s32, s32);
extern s32 drive_entry_stored_size(s32, const void *);
extern void drive_ring_post_read(s32, s32, s32, s32, s32, void *);
extern s32 drive_entry_kind_lookup(s32, const void *);
extern void record_emit_driver(void *, s32, s32);
extern u16 hal_MaterialCreateAuto(HalMaterial *, HalTexInfo *, void *);
extern s32 sprintf(void *, const char *, ...);
extern void hob_node_tree_emit_meshes(void *, ModelNamedObj *);
extern void hob_tex_downsample_half(HalTexInfo *);
extern void pose_to_mtx34_scaled(void *, s32, f32);
extern void hal_MtxMul(void *, void *, void *);
extern void hal_MtxTransformPoint(void *, void *, void *);
extern void hal_MtxRotateVector(void *, void *, void *);
extern f32 hal_VecNormalize(void *);
extern void hal_MtxIdentity(void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void quat_to_matrix_convert_b(void *, void *);
void hob_mesh_list_relocate(Mesh *arg0, s32 arg1, s32 arg2, u16 *arg3, TableC *arg4);
void hob_node_tree_relocate(Node *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void hob_mesh_scale_vertex_colors(HalObj *arg0, ColorScale *arg1);
void Particle_UncacheModelNodes(void *arg0);
void hob_node_tree_scale_colors(Node_80050f28 *arg0, s32 arg1);
void hob_mesh_list_set_flags(void *arg0, s32 arg1, s32 arg2);

void hob_model_init(void) {
    extern void *heap_alloc(s32, s32);
    extern NodeC g_hob_hash_nodes[96];
    extern u16 g_hob_hash_buckets[25];
    extern void *g_hob_inst_pool;
    extern u8 g_hob_inst_free_stack[96];
    extern u8 g_hob_slot_free_stack[128];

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
    g_hob_inst_pool = heap_alloc(0x4380, 0);
    i = 95;
    p = &g_hob_inst_free_stack[i];
    do {
        *p-- = i--;
    } while (i >= 0);
    i = 96;
    g_hob_inst_free_count = i;
    g_hob_pool_active_count = 0;
}

void hob_model_load(char *arg0, void *arg1, u16 arg2, u32 arg3) {
    extern void *heap_alloc(s32, s32);
    extern void c_memcpy(void *, void *, s32);
    extern void hob_node_tree_set_flags(HalNode *, u32, s32);
    extern s32 g_RenderFrameCount;
    extern ModelDirEntry g_hob_hash_nodes[];
    extern u16 g_hob_hash_buckets[];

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
    compile = arg2 & 1;
    sprintf(file, "%s_HMT", arg0);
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
            sprintf(file, "%s_HMT", arg0);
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

    if (omat->textures != NULL) {
        table = (TexTable *)((u8 *)omat + (u32)omat->textures);
        omat->textures = table;
        for (i = 0; i < (s32)table->numTex; i++) {
            if (table->tex[i].palette != NULL) {
                table->tex[i].palette = (u8 *)table->tex[i].palette + (u32)omat;
            }
            if (table->tex[i].name != NULL) {
                table->tex[i].name = (u8 *)table->tex[i].name + (u32)omat;
            }
            for (j = 0; j < 8; j++) {
                if (table->tex[i].mip[j] != NULL) {
                    table->tex[i].mip[j] = (u8 *)table->tex[i].mip[j] + (u32)omat;
                }
            }
            if (arg2 & 2) {
                hob_tex_downsample_half(&table->tex[i]);
                if (arg2 & 4) {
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
            mat_list[i] = hal_MaterialCreateAuto(&omat->mat[i], &table->tex[omat->mat[i].texture], NULL);
        } else {
            mat_list[i] = hal_MaterialCreateAuto(&omat->mat[i], NULL, NULL);
        }
    }
    heap_free(omat);

    sprintf(file, "%s_HOB", arg0);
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
        opkg->model[i].nodeNames = (u8 *)opkg->model[i].nodeNames + (u32)base;
        names = (ModelNamedObj *)((u8 *)opkg->model[i].names2C + (u32)base);
        opkg->model[i].names2C = names;
        {
            ModelNamedObj *n = names;
            while (n->fn != NULL) {
                n->fn = (u8 *)n->fn + (u32)base;
                n++;
            }
        }
        opkg->model[i].locators = (u8 *)opkg->model[i].locators + (u32)base;
        opkg->model[i].shapes = (u8 *)opkg->model[i].shapes + (u32)base;
        if (opkg->model[i].root != NULL) {
            opkg->model[i].root = (HalNode *)((u8 *)opkg->model[i].root + (u32)base);
        }
        if (opkg->model[i].skeleton != NULL) {
            ModelSkeleton *skel = (ModelSkeleton *)((u8 *)opkg->model[i].skeleton + (u32)base);
            opkg->model[i].skeleton = skel;
            for (k = 0; k < (s32)skel->numNodes; k++) {
                skel->entry[k].node = (HalNode *)((u8 *)skel->entry[k].node + (u32)base);
            }
            if (skel->numNodes != 1 || skel->numObjects != 1) {
                opkg->model[i].flags &= ~1;
            }
        }
        for (lod = 0; lod < 4; lod++) {
            if (opkg->model[i].lod[lod] != NULL) {
                list = (ModelLodList *)((u8 *)opkg->model[i].lod[lod] + (u32)base);
                opkg->model[i].lod[lod] = list;
                for (j = 0, k = 0; j < (s32)list->numNodes; j++, k++) {
                    for (; list->obj[k] != NULL; k++) {
                        list->obj[k] = (HalObject *)((u8 *)list->obj[k] + (u32)base);
                        if (lod > 0) {
                            list->obj[k]->next = NULL;
                            hob_mesh_list_relocate(list->obj[k], base, srcBase, mat_list, names);
                            if (arg1 != NULL) {
                                hob_mesh_scale_vertex_colors(list->obj[k], arg1);
                            }
                            if (arg3 != 0) {
                                hob_mesh_list_set_flags(list->obj[k], arg3, 0);
                            }
                        }
                    }
                }
            }
        }

        hob_node_tree_relocate(opkg->model[i].root, base, srcBase, mat_list, names);
        if (arg3 != 0) {
            hob_node_tree_set_flags(opkg->model[i].root, arg3, 0);
        }
        if (arg1 != NULL) {
            hob_node_tree_scale_colors(opkg->model[i].root, arg1);
        }
        if (opkg->model[i].lod[1] != NULL) {
            hob_node_tree_set_flags(opkg->model[i].root, 0x10000, 0);
        }

        if (compile) {
            HalNode *n = opkg->model[i].root;
            while (n != NULL) {
                if (n->objects != NULL) {
                    HalObject *o = n->objects;
                    do {
                        s32 idx = 0;
                        while (names[idx].fn != NULL && o != names[idx].fn) {
                            idx++;
                        }
                        if (names[idx].fn == NULL) {
                            record_emit_driver(o, 0, 0);
                        }
                        o = o->next;
                    } while (o != NULL);
                }
                if (n->children != NULL) {
                    hob_node_tree_emit_meshes(n->children, names);
                }
                n = n->next;
            }
            for (lod = 1; lod < 4; lod++) {
                if (opkg->model[i].lod[lod] != NULL) {
                    list = opkg->model[i].lod[lod];
                    for (j = 0, k = 0; j < (s32)list->numNodes; j++, k++) {
                        for (; list->obj[k] != NULL; k++) {
                            record_emit_driver(list->obj[k], 0, 0);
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
        g_hob_hash_nodes[k].def = &opkg->model[i];
        if (i == 0) {
            g_hob_hash_nodes[k].block = opkg;
        } else {
            g_hob_hash_nodes[k].block = NULL;
        }
    }

    if (compile) {
        heap_free(fileBlock);
    }
    heap_free(mat_list);
}

static inline s32 lookup(u8 *name) {
    extern DirEntry_8004e608 g_hob_hash_nodes[];
    extern u16 g_hob_hash_buckets[25];

    s32 sum = 0;
    u8 *p = name;
    s32 idx;
    while (*p != 0) {
        sum += *p++;
    }
    idx = g_hob_hash_buckets[sum % 25];
    while (idx != 0xFFFF) {
        u8 *b = g_hob_hash_nodes[idx].def->name;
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

void *hob_inst_create(u8 *arg0) {
    extern void *heap_alloc(s32, s32);
    extern void node_pending_pair_clear(DrawNode *);
    extern void c_memcpy(void *, void *, s32);
    extern HashEntry g_hob_hash_nodes[];
    extern u16 g_hob_hash_buckets[25];
    extern u8 *g_hob_inst_pool;
    extern u8 g_hob_inst_free_stack[];

    u8 *p;
    s32 i;
    s32 idx;

    {
        u8 c = *arg0;
        i = 0;
        if (c != 0) {
            p = arg0;
            do {
                i += *p++;
            } while (*p != 0);
        }
    }

    idx = g_hob_hash_buckets[i % 25];
    while (idx != 0xFFFF) {
        u8 *name = g_hob_hash_nodes[idx].asset->name;
        i = 0;
        while (arg0[i] != 0) {
            if (arg0[i] != name[i]) {
                break;
            }
            i++;
            if (i >= 16) {
                break;
            }
        }
        if (arg0[i] == name[i]) {
            break;
        }
        idx = g_hob_hash_nodes[idx].next;
    }

    if (idx != 0xFFFF) {
        ModelAsset *asset = g_hob_hash_nodes[idx].asset;
        ModelTree *tree = asset->tree;
        void **drawSrc = asset->drawTable + 1;
        ModelInst *inst;
        InstNode *nodes;
        DrawNode *draws;

        if ((asset->flags & 1) && g_hob_inst_free_count != 0) {
            u8 freeIdx = --g_hob_inst_free_count;
            inst = (ModelInst *)(g_hob_inst_pool + g_hob_inst_free_stack[freeIdx] * 0xB4);
            inst->flags = 4;
            g_hob_pool_active_count++;
        } else {
            s32 n = tree->numNodes * 0x4C;
            s32 m = tree->numDraws * 0x5C + 0xC;
            inst = heap_alloc(n + m, 0);
            inst->flags = 0;
        }

        g_hob_hash_nodes[idx].asset->refCount++;
        inst->asset = g_hob_hash_nodes[idx].asset;
        inst->pad4 = 0;
        inst->unkA = 0;
        inst->unkB = 0;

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
                nodes[i].parent = &nodes[((links >> 24) & 0x3F) - 1];
            } else {
                nodes[i].parent = NULL;
            }
            if (links & 0x00FC0000) {
                nodes[i].child = &nodes[((links >> 18) & 0x3F) - 1];
            } else {
                nodes[i].child = NULL;
            }
            if (links & 0x0003F000) {
                nodes[i].sibling = &nodes[((links >> 12) & 0x3F) - 1];
            } else {
                nodes[i].sibling = NULL;
            }
            if (links & 0x00000FC0) {
                nodes[i].next = &nodes[((links >> 6) & 0x3F) - 1];
            } else {
                nodes[i].next = NULL;
            }

            src = tree->nodes[i].src;
            nodes[i].unk14 = src->unk14;
            nodes[i].unk18 = src->unk18;
            c_memcpy(nodes[i].local, src->local, 0x30);

            if (*drawSrc != NULL) {
                nodes[i].draws = draws;
                prev = NULL;
            draw_loop:
                    draws->next = (drawSrc[1] != NULL) ? (draws + 1) : NULL;
                    draws->prev = prev;
                    prev = draws;
                    draws->data = *drawSrc;
                    draws->flags = 4;
                    draws++;
                    drawSrc++;
                    if (*drawSrc != NULL) goto draw_loop;
            } else {
                nodes[i].draws = NULL;
            }
            drawSrc++;
            if (((((u32)draws) << 1) & 1U) != 0) { node_pending_pair_clear(draws); draws->flags = 4; }
        }
        return inst;
    }
    return NULL;
}

ModelInst_8004eb9c *hob_inst_create_cloned_mesh(u8 *name) {
    extern void *heap_alloc(u32, s32);
    extern void node_pending_pair_clear(void *);
    extern void c_memcpy(void *, void *, u32);
    extern DirEntry_8004eb9c g_hob_hash_nodes[];
    extern u16 g_hob_hash_buckets[25];

    s32 sum = 0;
    u8 *p = name;
    s32 e;
    while (*p != 0) {
        sum += *p++;
    }
    e = g_hob_hash_buckets[sum % 25];
    while (e != 0xFFFF) {
        u8 *b = g_hob_hash_nodes[e].def->name;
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
        u8 *src = (u8 *)g_hob_hash_nodes[e].def->lod[0]->obj[0];
        ModelInst_8004eb9c *in = heap_alloc(((u32 *)src)[-1] + 0x58, 0);
        HalObj_8004eb9c *obj = &in->obj;
        c_memcpy(obj, src, ((u32 *)src)[-1]);
        in->def = g_hob_hash_nodes[e].def;
        in->obj.flags &= ~8;
        in->flags = 0x1001;
        in->lodDist = NULL;
        in->lod = 0;
        in->sphereSlot = 0;
        in->node.children = NULL;
        in->node.parent = NULL;
        in->node.next = NULL;
        in->node.prev = NULL;
        in->node.objects = obj;
        in->node.unk14 = 0;
        in->obj.next = NULL;
        in->obj.prev = NULL;
        in->obj.prims = (HalMesh_8004eb9c *)((u8 *)&in->obj + ((u8 *)in->obj.prims - src));
        in->obj.prims->polys = (void *)((u8 *)&in->obj + ((u8 *)in->obj.prims->polys - src));
        node_pending_pair_clear(obj);
        return in;
    }
    return NULL;
}

void hob_inst_tint_vertex_colors(void *arg0, void *arg1) {
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_t2;
    s32 temp_t3;
    s32 var_t4;
    u8 *var_t5;
    u32 off;
    u8 *temp_a0;
    void *temp_v0;
    u8 *temp_v1_2;
    u8 *var_t0;

    temp_v0 = (*(void **)((s8 *)(*(void **)((s8 *)(arg0) + 0x1C)) + 0x20));
    var_t0 = (*(u8 **)((s8 *)(temp_v0) + 8));
    var_t4 = (*(s32 *)((s8 *)(temp_v0) + 0xC));
    var_t5 = (*(u8 **)((s8 *)(*(void **)((s8 *)(*(void **)((s8 *)(*(void **)((s8 *)(*(void **)(arg0)) + 0x10)) + 0x10)) + 0x20)) + 8));
    temp_t3 = ((*(u8 *)(arg1)) << 8) / 255;
    temp_t2 = ((*(u8 *)((s8 *)(arg1) + 1)) << 8) / 255;
    temp_a2 = ((*(u8 *)((s8 *)(arg1) + 2)) << 8) / 255;
    temp_a1 = ((*(u8 *)((s8 *)(arg1) + 3)) << 8) / 255;
    if (var_t4 > 0) {
        do {
            off = ((*(u32 *)(var_t0 + 4)) & 0x3F000) >> 0xA;
            temp_a0 = var_t5 + off;
            temp_v1_2 = var_t0 + off;
            temp_v1_2[0] = (s8)((temp_a0[0] * temp_t3) >> 8);
            temp_v1_2[1] = (s8)((temp_a0[1] * temp_t2) >> 8);
            temp_v1_2[2] = (s8)((temp_a0[2] * temp_a2) >> 8);
            temp_v1_2[3] = (s8)((temp_a0[3] * temp_a1) >> 8);
            if ((*(s32 *)(var_t0)) & 0x10) {
                temp_v1_2[4] = (s8)((temp_a0[4] * temp_t3) >> 8);
                temp_v1_2[5] = (s8)((temp_a0[5] * temp_t2) >> 8);
                temp_v1_2[6] = (s8)((temp_a0[6] * temp_a2) >> 8);
                temp_v1_2[7] = (s8)((temp_a0[7] * temp_a1) >> 8);
                temp_v1_2[8] = (s8)((temp_a0[8] * temp_t3) >> 8);
                temp_v1_2[9] = (s8)((temp_a0[9] * temp_t2) >> 8);
                temp_v1_2[10] = (s8)((temp_a0[10] * temp_a2) >> 8);
                temp_v1_2[11] = (s8)((temp_a0[11] * temp_a1) >> 8);
                if ((*(s32 *)(var_t0)) & 8) {
                    temp_v1_2[12] = (s8)((temp_a0[0] * temp_t3) >> 8);
                    temp_v1_2[13] = (s8)((temp_a0[1] * temp_t2) >> 8);
                    temp_v1_2[14] = (s8)((temp_a0[2] * temp_a2) >> 8);
                    temp_v1_2[15] = (s8)((temp_a0[3] * temp_a1) >> 8);
                }
            }
            var_t4 -= 1;
            off = ((*(u32 *)(var_t0 + 4)) & 0x3F000000) >> 0x16;
            var_t0 += off;
            var_t5 += off;
        } while (var_t4 > 0);
    }
}

void hob_inst_destroy(ModelInst_8004f000 *inst) {
    extern u8 desc_chunk_list_append(HalObj_8004f000 *);
    extern u8 *g_hob_inst_pool;
    extern u8 g_hob_inst_free_stack[];
    extern u8 g_hob_slot_free_stack[];

    ModelDef_8004f000 *def = inst->def;
    if ((inst->flags & 0x1000) == 0) {
        def->refCount--;
        if (def->refCount == 0) {
            s32 lod;
            for (lod = 0; lod < 4 && def->lod[lod] != NULL; lod++) {
                HalObj_8004f000 **entry = def->lod[lod]->obj;
                s32 n;
                for (n = def->lod[lod]->numNodes; n > 0; n--) {
                    HalObj_8004f000 *obj;
                    while ((obj = *entry) != NULL) {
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
        g_hob_inst_free_stack[g_hob_inst_free_count++] = (u8)((u32)((u8 *)inst - g_hob_inst_pool) / 180U);
        g_hob_pool_active_count--;
    } else if ((inst->flags & 1) == 0 || (inst->flags & 0x1000) != 0) {
        heap_free(inst);
    }
}

static inline void uncache_def(ModelDef_8004f1dc *def) {
    extern u8 desc_chunk_list_append(HalObj_8004f1dc *);

    s32 lod;
    for (lod = 0; lod < 4 && def->lod[lod] != NULL; lod++) {
        HalObj_8004f1dc **entry = def->lod[lod]->obj;
        s32 n;
        for (n = def->lod[lod]->numNodes; n > 0; n--) {
            HalObj_8004f1dc *obj;
            while ((obj = *entry) != NULL) {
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

void hob_model_evict_chunks(ModelInst_8004f1dc *arg0) {
    extern DirEntry_8004f1dc g_hob_hash_nodes[];
    extern u16 g_hob_hash_buckets[25];

    if (arg0 == NULL) {
        s32 b;
        for (b = 0; b < 25; b++) {
            s32 e = g_hob_hash_buckets[b];
            while (e != 0xFFFF) {
                ModelDef_8004f1dc *def = g_hob_hash_nodes[e].def;
                if ((def->flags & 2) == 0) {
                    uncache_def(def);
                }
                e = g_hob_hash_nodes[e].next;
            }
        }
    } else {
        uncache_def(arg0->def);
    }
}

ModelDef_8004f3b0 *hob_model_find_simple(u8 *name) {
    extern DirEntry_8004f3b0 g_hob_hash_nodes[];

    s32 e = lookup(name);
    if (e != 0xFFFF) {
        ModelDef_8004f3b0 *def = g_hob_hash_nodes[e].def;
        if (def->flags & 1) {
            return def;
        }
    }
    return NULL;
}

s32 Model_Draw(PartNode **arg0, ModelInst_u9 *arg1, void *arg2, f32 arg3) {
    extern u8 frustum_sphere_test(void *, void *, void *, f32, f32 *);
    extern void hob_node_tree_set_flags(s32, s32, s32);
    extern u32 g_RenderFrameCount;
    extern u8 g_hob_slot_free_stack[];

    f32 dist;
    ModelDef_u9 *def = arg1->def;
    s32 lod = -1;

    if (arg1->slot != 0) {
        if (!(arg1->flags & 0x20)) {
            u16 idx = ++g_hob_slot_free_top;
            g_hob_slot_free_stack[idx] = arg1->slot;
            arg1->slot = 0;
        }
    }

    if (g_InFrontend == 0) {
        if (g_RenderFrameCount & 1) {
            if (!(arg1->flags & 0x80)) {
                if (!(arg1->flags & 0x180)) {
                    if (g_hob_tagged_inst_count < g_hob_extra_inst_count) {
                        arg1->flags |= 0x80;
                        g_hob_tagged_inst_count++;
                    } else {
                        arg1->flags |= 0x100;
                        g_hob_extra_inst_count++;
                    }
                }
                if (frustum_sphere_test(arg0, NULL, arg2, arg3, &dist)) {
                    lod = 0;
                    arg1->flags |= 0x200;
                } else {
                    arg1->flags &= ~0x200;
                    return 0;
                }
            }
        } else {
            if (!(arg1->flags & 0x100)) {
                if (!(arg1->flags & 0x180)) {
                    if (g_hob_tagged_inst_count < g_hob_extra_inst_count) {
                        arg1->flags |= 0x80;
                        g_hob_tagged_inst_count++;
                    } else {
                        arg1->flags |= 0x100;
                        g_hob_extra_inst_count++;
                    }
                }
                if (!frustum_sphere_test(arg0, NULL, arg2, arg3, &dist)) {
                    arg1->flags &= ~0x200;
                    return 0;
                }
                lod = 0;
                arg1->flags |= 0x200;
            }
        }
    } else {
        if (frustum_sphere_test(arg0, NULL, arg2, arg3, &dist)) {
            arg1->flags |= 0x200;
        } else {
            arg1->flags &= ~0x200;
        }
    }

    if (arg1->flags & 0x200) {
        if (def->lods[1] != NULL && lod == 0) {
            f32 *dists = arg1->lodDists;
            if (dists == NULL) {
                dists = k_hob_default_lod_dist_sq;
            }
            while (lod < 4) {
                if (def->lods[lod + 1] == NULL) {
                    break;
                }
                if (dist < dists[lod]) {
                    break;
                }
                lod++;
            }
            if (lod != arg1->lod) {
                ModelDef_u9 *mdef = arg1->def;
                LodInfo *newLod = mdef->lods[lod];
                if (newLod != NULL) {
                    LodInfo *baseLod = mdef->baseLod;
                    if (baseLod->maxDraws >= newLod->maxDraws) {
                        void **src = (void **)((u8 *)newLod + 4);
                        s32 count = baseLod->count;
                        DrawNode_u9 *dst = (DrawNode_u9 *)&arg1->parts[count];
                        PartNode *part = arg1->parts;
                        s32 i;

                        for (i = 0; i < count; i++, part++, src++) {
                            DrawNode_u9 *prev = NULL;
                            if (*src != NULL) {
                                part->draws = dst;
                            draw_loop:
                                    dst->next = (src[1] != NULL) ? dst + 1 : NULL;
                                    dst->prev = prev;
                                    prev = dst;
                                    dst->data = *src;
                                    dst++;
                                    src++;
                                    if (*src != NULL) goto draw_loop;
                                    if ((((u32)i << 1) & 1U) != 0U) {
                                        s32 z2 = (s32)prev;
                                        z2 += (s32)prev;
                                        *(s32 *)prev = z2;
                                    }
                            } else {
                                part->draws = NULL;
                            }
                        }
                        if ((((u32)arg1 << 1) & 1U) != 0) {
                            s32 z = count;
                            do { do { do {
                                z += count; z += count; z += count; z += count;
                                z += count; z += count; z += count; z += count;
                            } while (0); } while (0); } while (0);
                            do {
                                z += (s32)dst; z += (s32)dst; z += (s32)dst;
                                
                            } while (0);
                            *(s32 *)arg1 = z;
                        }
                        arg1->lod = (u8)lod;
                    }
                }
            }
        }

        if ((arg1->flags & 8) && arg1->lod == 0 && def->frame <= g_RenderFrameCount) {
            def->frame = g_RenderFrameCount + 1;
            def->flags ^= 0x10;
            if (def->flags & 0x10) {
                hob_node_tree_set_flags(def->tex, 0x120, 0x100000);
            } else {
                hob_node_tree_set_flags(def->tex, 0xA0, 0x100000);
            }
        }

        {
            PartNode *head = *arg0;
            arg1->parts[0].next = head;
            if (head != NULL) {
                head->prev = &arg1->parts[0];
            }
            arg1->parts[0].prev = NULL;
            *arg0 = &arg1->parts[0];
        }
        return 1;
    }
    return 0;
}

s32 hob_inst_submit_scaled_visible(DrawList *arg0, ModelInst_u10 *arg1, s32 arg2, f32 arg3, f32 arg4) {
    extern u8 frustum_sphere_test(DrawList *, s32, s32, f32, f32 *);
    extern void hob_node_tree_set_flags(s32, s32, s32);
    extern u32 g_RenderFrameCount;
    extern u8 g_hob_slot_free_stack[];

    f32 dist;
    ModelDef_u10 *def = arg1->def;

    if (arg1->fB != 0 && !(arg1->flags & 0x20)) {
        g_hob_slot_free_stack[++g_hob_slot_free_top] = arg1->fB;
        arg1->fB = 0;
    }

    if (frustum_sphere_test(arg0, 0, arg2, def->f44 * (arg3 + arg4), &dist)) {
        if (def->lods[1] != NULL) {
            f32 *dists = arg1->lodDists;
            s32 lod = 0;

            if (dists == NULL) {
                dists = k_hob_default_lod_dist_sq;
            }
            do {
                if (def->lods[lod + 1] == NULL || dist < dists[lod]) {
                    break;
                }
                lod++;
            } while (lod < 4);
            if (lod != arg1->lod) {
                ModelDef_u10 *d = arg1->def;
                LodTable *tbl = d->lods[lod];
                if (tbl != NULL && d->baseLod->maxMeshes >= tbl->maxMeshes) {
                    s32 *item = tbl->items;
                    s32 numParts = d->baseLod->count;
                    MeshNode *mesh = (MeshNode *)&arg1->parts[numParts];
                    s32 i;
                    PartNode_u10 *part = arg1->parts;

                    for (i = 0; i < numParts; ) {
                        MeshNode *prev = NULL;
                        if (*item != 0) {
                            part->meshes = mesh;
                        mesh_loop:
                                mesh->next = (item[1] != 0) ? (mesh + 1) : NULL;
                                mesh->prev = prev;
                                prev = mesh;
                                mesh->mesh = *item;
                                mesh++;
                                item++;
                                if (*item != 0) goto mesh_loop;
                                if ((((u32)i << 1) & 1U) != 0U) {
                                    s32 z2 = (s32)prev;
                                    z2 += (s32)prev;
                                    *(s32 *)prev = z2;
                                }
                        } else {
                            part->meshes = NULL;
                        }
                        i++;
                        part++;
                        item++;
                    }
                    if ((((u32)arg0 << 1) & 1U) != 0) {
                        s32 z = numParts;
                        do { do { do {
                            z += numParts; z += numParts; z += numParts; z += numParts;
                            z += numParts; z += numParts; z += numParts; z += numParts;
                        } while (0); } while (0); } while (0);
                        do {
                            z += (s32)mesh; z += (s32)mesh; z += (s32)mesh;
                            
                        } while (0);
                        *(s32 *)arg0 = z;
                    }
                    arg1->lod = lod;
                }
            }
        }

        if ((arg1->flags & 8) && arg1->lod == 0 && def->f3C <= g_RenderFrameCount) {
            def->f3C = g_RenderFrameCount + 1;
            def->f38 ^= 0x10;
            if (def->f38 & 0x10) {
                hob_node_tree_set_flags(def->f10, 0x120, 0x100000);
            } else {
                hob_node_tree_set_flags(def->f10, 0xA0, 0x100000);
            }
        }

        dist /= arg0->f28;
        if (dist > 1.0f) {
            dist = arg4;
        } else {
            dist *= arg4;
        }
        pose_to_mtx34_scaled((u8 *)arg1 + 0x28, arg2, arg3 + dist);

        {
            PartNode_u10 *head = arg0->head;
            arg1->parts[0].next = head;
            if (head != NULL) {
                head->prev = &arg1->parts[0];
            }
            arg1->parts[0].prev = NULL;
            arg0->head = &arg1->parts[0];
        }
        return 1;
    }

    pose_to_mtx34_scaled((u8 *)arg1 + 0x28, arg2, arg3);
    return 0;
}

s32 hob_inst_get_hardpoint(ModelObj *arg0, u8 *arg1, s32 arg2, u8 *arg3, Mtx3x4 *arg4, s32 arg5) {
    extern void c_memcpy(void *, void *, s32);

    Mtx3x4 tmp[2];
    u8 *p = *(u8 **)((u8 *)(arg0->hdr) + 0x30);

    while (*p != 0) {
        s32 i;
        for (i = 0; i < 6; i++) {
            if (p[i] != arg1[i]) {
                break;
            }
            if (p[i] == 0) {
                break;
            }
        }
        if (p[i] == arg1[i] && p[i] == 0) {
            u8 *pt;
            Mtx3x4 *mat;
            if (arg2 < p[7]) {
                pt = p + arg2 * 0x24 + 8;
            } else {
                pt = p + (p[7] - 1) * 0x24 + 8;
            }
            if (arg4 != NULL && arg5 != 0) {
                mat = arg4;
            } else {
                Node4C *node = &arg0->nodes[p[6]];
                if (node->parent == NULL) {
                    if (arg4 != NULL) {
                        mat = arg4;
                        c_memcpy(mat, &node->mtx, 0x30);
                    } else {
                        mat = &node->mtx;
                    }
                } else {
                    Mtx3x4 *cur = &node->mtx;
                    node = node->parent;
                    do {
                        if (node->parent == NULL && arg4 != NULL) {
                            mat = arg4;
                        } else {
                            i++;
                            mat = &tmp[i & 1];
                        }
                        hal_MtxMul(&node->mtx, cur, mat);
                        node = node->parent;
                        cur = mat;
                    } while (node != NULL);
                }
            }
            hal_MtxTransformPoint(mat, pt, arg3);
            hal_MtxRotateVector(mat, pt + 0xC, arg3 + 0xC);
            hal_VecNormalize(arg3 + 0xC);
            hal_MtxRotateVector(mat, pt + 0x18, arg3 + 0x18);
            hal_VecNormalize(arg3 + 0x18);
            return 1;
        }
        p = p + p[7] * 0x24 + 8;
    }
    return 0;
}

s32 hob_inst_get_hardpoint_indexed(ModelObj *arg0, u8 *arg1, s32 arg2, s32 *arg3, u8 *arg4, Mtx3x4 *arg5, s32 arg6) {
    extern void c_memcpy(void *, void *, s32);

    Mtx3x4 tmp[2];
    u8 *p = *(u8 **)((u8 *)(arg0->hdr) + 0x30);
    s32 idx = 0;
    s32 i;

    if (arg1 == NULL) {
        idx = *arg3;
        while (idx > 0) {
            idx--;
            p = p + p[7] * 0x24 + 8;
        }
        goto found;
    }
    while (*p != 0) {
        for (i = 0; i < 6; i++) {
            if (p[i] != arg1[i]) {
                break;
            }
            if (p[i] == 0) {
                break;
            }
        }
        if (p[i] == arg1[i] && p[i] == 0) {
            u8 *pt;
            Mtx3x4 *mat;
        found:
            if (arg2 < p[7]) {
                pt = p + arg2 * 0x24 + 8;
            } else {
                pt = p + (p[7] - 1) * 0x24 + 8;
            }
            if (arg5 != NULL && arg6 != 0) {
                mat = arg5;
            } else {
                Node4C *node = &arg0->nodes[p[6]];
                if (node->parent == NULL) {
                    if (arg5 != NULL) {
                        mat = arg5;
                        c_memcpy(mat, &node->mtx, 0x30);
                    } else {
                        mat = &node->mtx;
                    }
                } else {
                    Mtx3x4 *cur = &node->mtx;
                    node = node->parent;
                    do {
                        if (node->parent == NULL && arg5 != NULL) {
                            mat = arg5;
                        } else {
                            i++;
                            mat = &tmp[i & 1];
                        }
                        hal_MtxMul(&node->mtx, cur, mat);
                        node = node->parent;
                        cur = mat;
                    } while (node != NULL);
                }
            }
            hal_MtxTransformPoint(mat, pt, arg4);
            hal_MtxRotateVector(mat, pt + 0xC, arg4 + 0xC);
            hal_VecNormalize(arg4 + 0xC);
            hal_MtxRotateVector(mat, pt + 0x18, arg4 + 0x18);
            hal_VecNormalize(arg4 + 0x18);
            if (arg1 != NULL) {
                *arg3 = idx;
            }
            return 1;
        }
        idx++;
        p = p + p[7] * 0x24 + 8;
    }
    return 0;
}

void hob_mesh_list_relocate(Mesh *arg0, s32 arg1, s32 arg2, u16 *arg3, TableC *arg4) {
    while (arg0 != NULL) {
        s32 off = arg2;
        if (arg4->ptr != NULL) {
            TableC *t = arg4;
            while (t->ptr != NULL) {
                if (arg0 == t->ptr) {
                    off = arg1;
                    break;
                }
                t++;
            }
        }
        ((u32 *)arg0)[-1] -= (u32)arg0 - arg1;
        arg0->flags |= 0x100008;
        if (arg0->next != NULL) {
            arg0->next = (Mesh *)((u8 *)arg0->next + arg1);
        }
        if (arg0->unk4 != NULL) {
            arg0->unk4 += arg1;
        }
        if (arg0->sub != NULL) {
            SubMesh *sm;
            arg0->sub = (SubMesh *)((u8 *)arg0->sub + off);
            for (sm = arg0->sub; sm != NULL; sm = sm->next) {
                if (sm->next != NULL) {
                    sm->next = (SubMesh *)((u8 *)sm->next + off);
                }
                if (sm->unk4 != NULL) {
                    sm->unk4 += off;
                }
                if (sm->unk8 != NULL && arg3 != NULL) {
                    u8 *p;
                    u32 i;
                    sm->unk8 += off;
                    p = sm->unk8;
                    for (i = 0; i < sm->count; i++) {
                        u32 stride = (*(u32 *)(p + 4) & 0x3F000000) >> 22;
                        *(u32 *)(p + 8) = arg3[*(u16 *)(p + 8)] << 16;
                        p += stride;
                    }
                }
            }
        }
        if (arg0->unk24 != NULL) {
            arg0->unk24 += off;
        }
        if (arg0->unk28 != NULL) {
            arg0->unk28 += off;
        }
        arg0 = arg0->next;
    }
}

void hob_node_tree_relocate(Node *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    while (arg0 != NULL) {
        if (arg0->next != NULL) {
            arg0->next = (Node *)((u8 *)arg0->next + arg1);
        }
        if (arg0->unk4 != 0) {
            arg0->unk4 += arg1;
        }
        if (arg0->unk8 != 0) {
            arg0->unk8 += arg1;
        }
        if (arg0->child != NULL) {
            arg0->child = (Node *)((u8 *)arg0->child + arg1);
        }
        if (arg0->unk10 != 0) {
            arg0->unk10 += arg1;
            hob_mesh_list_relocate(arg0->unk10, arg1, arg2, arg3, arg4);
        }
        if (arg0->child != NULL) {
            hob_node_tree_relocate(arg0->child, arg1, arg2, arg3, arg4);
        }
        hal_MtxIdentity(arg0->mtx);
        if (arg0->flags & 1) {
            vec3_add_inplace(arg0->mtx, -arg0->px, -arg0->py, -arg0->pz);
        }
        if (arg0->flags & 2) {
            matrix_scale_mul(arg0->mtx, arg0->rx, arg0->ry, arg0->rz);
        }
        if (arg0->flags & 4) {
            quat_to_matrix_convert_b(arg0->mtx, arg0->unk68);
        }
        if ((arg0->flags & 9) == 9) {
            vec3_add_inplace(arg0->mtx, arg0->tx + arg0->px, arg0->ty + arg0->py, arg0->tz + arg0->pz);
        } else if ((arg0->flags & 9) == 8) {
            vec3_add_inplace(arg0->mtx, arg0->tx, arg0->ty, arg0->tz);
        } else if (arg0->flags & 1) {
            vec3_add_inplace(arg0->mtx, arg0->px, arg0->py, arg0->pz);
        }
        arg0 = arg0->next;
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
void hob_mesh_scale_vertex_colors(HalObj *arg0, ColorScale *arg1) {
    while (arg0 != NULL) {
        if (arg0->meshes != NULL) {
            HalMesh *mesh = arg0->meshes;
            do {
                if (mesh->polys != NULL) {
                    PolyHdr *poly = mesh->polys;
                    u32 i;
                    for (i = 0; i < mesh->numPolys; i++) {
                        u8 *col = (u8 *)poly + ((poly->word1 >> 10) & 0xFC);
                        if (poly->flags & 0x10) {
                            SCALE_CH(col[0], arg1->r);
                            SCALE_CH(col[1], arg1->g);
                            SCALE_CH(col[2], arg1->b);
                            SCALE_CH(col[4], arg1->r);
                            SCALE_CH(col[5], arg1->g);
                            SCALE_CH(col[6], arg1->b);
                            SCALE_CH(col[8], arg1->r);
                            SCALE_CH(col[9], arg1->g);
                            SCALE_CH(col[10], arg1->b);
                            if (poly->flags & 8) {
                                SCALE_CH(col[12], arg1->r);
                                SCALE_CH(col[13], arg1->g);
                                SCALE_CH(col[14], arg1->b);
                            }
                        } else {
                            SCALE_CH(col[0], arg1->r);
                            SCALE_CH(col[1], arg1->g);
                            SCALE_CH(col[2], arg1->b);
                        }
                        poly = (PolyHdr *)((u8 *)poly + ((poly->word1 >> 22) & 0xFC));
                    }
                }
                mesh = mesh->next;
            } while (mesh != NULL);
        }
        arg0 = arg0->next;
    }
}

void hob_model_shutdown(void) {
    extern NodeC g_hob_hash_nodes[];
    extern u16 g_hob_hash_buckets[25];

    s32 i;

    for (i = 0; i < 25; i++) {
        s32 id = g_hob_hash_buckets[i];
        while (id != 0xFFFF) {
            NodeC *node = &g_hob_hash_nodes[id];
            u16 next;
            if (node->unk8 != NULL) {
                heap_free(node->unk8);
            }
            next = node->next;
            g_hob_hash_buckets[i] = next;
            id = next;
            if (((u32)node << 1) & 1U) {
                do {
                    g_hob_hash_buckets[i] = next;
                } while (0);
            }
        }
    }
}

void *hob_inst_create_simple(void *arg0, void *arg1) {
    extern void * heap_alloc();
    extern s32 node_pending_pair_clear();

    void *temp_a0;
    void *var_s0;

    var_s0 = arg1;
    if (var_s0 == NULL) {
        var_s0 = heap_alloc(0xB4, 0);
    }
    (*(s32 **)(var_s0)) = arg0;
    temp_a0 = (unsigned char *)(var_s0) + 0x58;
    (*(u16 *)((s8 *)(arg0) + (0x3A))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x3A))) + 1);
    (*(s32 *)((s8 *)(var_s0) + (4))) = 0;
    (*(s16 *)((s8 *)(var_s0) + (8))) = 1;
    (*(s8 *)((s8 *)(var_s0) + (0xA))) = 0;
    (*(s8 *)((s8 *)(var_s0) + (0xB))) = 0;
    (*(s32 *)((s8 *)(var_s0) + (0x18))) = 0;
    (*(s32 *)((s8 *)(var_s0) + (0x14))) = 0;
    (*(s32 *)((s8 *)(var_s0) + (0xC))) = 0;
    (*(s32 *)((s8 *)(var_s0) + (0x10))) = 0;
    (*(s32 **)((s8 *)(var_s0) + (0x1C))) = temp_a0;
    (*(s32 *)((s8 *)(var_s0) + (0x20))) = 0;
    (*(s32 *)((s8 *)(var_s0) + (0x5C))) = 0;
    (*(s32 *)((s8 *)(var_s0) + (0x58))) = 0;
    (*(s32 *)((s8 *)(var_s0) + (0x60))) = (s32) (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x18)))) + (4)));
    (*(s32 *)((s8 *)(var_s0) + (0x64))) = 4;
    node_pending_pair_clear(temp_a0);
    return var_s0;
}

void hob_inst_set_lod(Container *arg0, s32 arg1) {
    TableInfo *tbl = arg0->hdr->tables[arg1];

    if (tbl != NULL) {
        SubHdr *sub = arg0->hdr->sub;
        s32 *src = tbl->data;

        if (sub->limit >= tbl->limit) {
            s32 count = sub->count;
            s32 i = 0;
            ListItem *cur = (ListItem *)&arg0->slots[count];

            if (count != 0) {
                ListItem **headp = &arg0->slots[0].head;
                s32 *vp = &cur->val;

                do {
                    ListItem *prev = NULL;

                    if (*src != 0) {
                        *headp = cur;
                    inner:
                        cur->next = (src[1] != 0) ? (cur + 1) : NULL;
                        do {
                            *(ListItem **)(vp - 1) = prev;
                            prev = cur;
                        } while (0);
                        cur++;
                        *vp = *src++;
                        vp += 23;
                        if (*src != 0) {
                            goto inner;
                        }
                    } else {
                        *headp = NULL;
                    }
                    i++;
                    headp += 19;
                    src++;
                } while (i < count);
            }
            if ((((u32)count << 1) & 1U)) {
                do { do { do { do {
                    arg0->curTable = count;
                    arg0->padB = count;
                    arg0->pad4[0] = count;
                    arg0->pad4[1] = count;
                    arg0->pad4[2] = count;
                    arg0->pad4[3] = count;
                } while (0); } while (0); } while (0); } while (0);
                do { do { do {
                    arg0->pad4[4] = (s8)(u32)cur;
                    arg0->pad4[5] = (s8)(u32)cur;
                } while (0); } while (0); } while (0);
            }
            arg0->curTable = arg1;
        }
    }
}

u8 Model_IsVisible(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern u8 frustum_sphere_test(s32, s32, s32, s32, s32 *);

    s32 sp18;
    return frustum_sphere_test(arg0, 0, arg2, arg3, &sp18);
}

void *hob_inst_find_node_by_name(Container_u20 *arg0, u8 *arg1, s32 *arg2) {
    EntryA *p = arg0->hdr->unk28;

    if (p == NULL) {
        return NULL;
    }
    while (p->name[0] != 0) {
        s32 i;
        for (i = 0; i < 9; i++) {
            if (p->name[i] != arg1[i]) {
                break;
            }
            if (p->name[i] == 0) {
                if (arg2 != NULL) {
                    *arg2 = *(s32 *)((u8 *)arg0->hdr->unk14 + (p->idx << 3) + 8);
                }
                return &arg0->slots[p->idx];
            }
        }
        p++;
    }
    return NULL;
}

f32 hob_inst_get_bounding_radius(void **arg0) {
    return (*(f32 *)((s8 *)(*arg0) + (0x34)));
}

Named_80050d5c *hob_inst_find_tag_by_name(Inst_80050d5c *arg0, u8 *arg1) {
    Named_80050d5c *cur = arg0->def->list;
    if (cur == NULL) {
        return NULL;
    }
    while (cur->id != 0) {
        u32 i;
        for (i = 0; i < 7; i++) {
            if (cur->name[i] != arg1[i]) {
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

void Model_SetDrawFlags(void **arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 hob_node_tree_set_flags();

    if (arg0 != NULL) {
        hob_node_tree_set_flags((*(s32 *)((s8 *)(*arg0) + (0x10))), arg2, arg3);
        return;
    }
    hob_mesh_list_set_flags(arg1, arg2, arg3);
}

void hob_mesh_replace_material(Obj_80050e04 *arg0, u16 arg1, u32 arg2) {
    Mesh_80050e04 *m = arg0->mesh;
    while (m != NULL) {
        s32 n = m->count;
        Poly_80050e04 *p = m->polys;
        while (n > 0) {
            if (arg1 == 0xFFFF || p->matWord.parts.mat == arg1) {
                p->matWord.word = p->matWord.parts.rest | (arg2 << 16);
            }
            n--;
            p = (Poly_80050e04 *)((u8 *)p + ((p->f4 & 0x3F000000U) >> 22));
        }
        m = m->next;
    }
}

void Particle_UncacheModel(void **arg0) {
    Particle_UncacheModelNodes((*(s32 *)((s8 *)(*arg0) + (0x10))));
}

void Particle_UncacheModelNodes(void *arg0) {
    extern s32 desc_chunk_list_append();

    void *temp_a0;
    void *temp_a0_2;
    void *var_s0;
    void *var_s1;

    var_s1 = arg0;
    if (var_s1 != NULL) {
        do {
            temp_a0 = (*(s32 **)((s8 *)(var_s1) + (0x10)));
            if (temp_a0 != NULL) {
                var_s0 = temp_a0;
                do {
                    if ((*(s32 *)((s8 *)(var_s0) + (0xC))) & 0x10) {
                        desc_chunk_list_append(var_s0);
                        (*(s32 *)((s8 *)(var_s0) + (0xC))) = (s32) ((*(s32 *)((s8 *)(var_s0) + (0xC))) | 8);
                    }
                    var_s0 = (*(s32 **)(var_s0));
                } while (var_s0 != NULL);
            }
            temp_a0_2 = (*(s32 **)((s8 *)(var_s1) + (0xC)));
            if (temp_a0_2 != NULL) {
                Particle_UncacheModelNodes(temp_a0_2);
            }
            var_s1 = (*(s32 **)(var_s1));
        } while (var_s1 != NULL);
    }
}

void hob_node_tree_scale_colors(Node_80050f28 *arg0, s32 arg1) {
    while (arg0 != NULL) {
        if (arg0->unk10 != 0) {
            hob_mesh_scale_vertex_colors(arg0->unk10, arg1);
        }
        if (arg0->child != NULL) {
            hob_node_tree_scale_colors(arg0->child, arg1);
        }
        arg0 = arg0->next;
    }
}

u8 hob_inst_get_hardpoint_count(void **arg0, u8 *arg1, s32 *arg2) {
    u8 *p = *(u8 **)((u8 *)(*arg0) + 0x30);
    s32 idx = 0;

    while (*p != 0) {
        s32 i;
        for (i = 0; i < 6; i++) {
            if (p[i] != arg1[i]) {
                break;
            }
            if (p[i] == 0) {
                break;
            }
        }
        if (p[i] == arg1[i] && p[i] == 0) {
            if (arg2 != NULL) {
                *arg2 = idx;
            }
            return p[7];
        }
        idx++;
        p = p + p[7] * 0x24 + 8;
    }
    return 0;
}

void *hob_inst_get_hardpoint_local(void **arg0, u8 *arg1, s32 arg2) {
    u8 *p = *(u8 **)((u8 *)(*arg0) + 0x30);

    while (*p != 0) {
        s32 i;
        for (i = 0; i < 6; i++) {
            if (p[i] != arg1[i]) {
                break;
            }
            if (p[i] == 0) {
                break;
            }
        }
        if (p[i] == arg1[i] && p[i] == 0) {
            return p + arg2 * 0x24 + 8;
        }
        p = p + p[7] * 0x24 + 8;
    }
    return NULL;
}

s32 hob_hardpoint_iter_begin(void **arg0, void *arg1) {
    extern s32 name_table_entry_walk();

    void *temp_s0;

    (*(s32 **)((s8 *)(arg1) + (8))) = NULL;
    (*(s8 *)(arg1)) = 0;
    (*(s16 *)((s8 *)(arg1) + (6))) = 0;
    temp_s0 = (*(s32 **)((s8 *)(*arg0) + (0x30)));
    if (temp_s0 != NULL) {
        if ((*(u8 *)(temp_s0)) != 0) {
            name_table_entry_walk(arg1, temp_s0);
            (*(s16 *)((s8 *)(arg1) + (6))) = (s16) (*(u8 *)((s8 *)(temp_s0) + (7)));
            (*(s32 **)((s8 *)(arg1) + (8))) = (void *) ((unsigned char *)(((unsigned char *)(temp_s0) + ((*(u8 *)((s8 *)(temp_s0) + (7))) * 0x24))) + 8);
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 hob_hardpoint_iter_next(void *arg0) {
    extern s32 name_table_entry_walk(void *, void *);

    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (8)));
    if ((temp_s0 != NULL) && ((*(u8 *)(temp_s0)) != 0)) {
        name_table_entry_walk(arg0, temp_s0);
        (*(s16 *)((s8 *)(arg0) + (6))) = (s16) (*(u8 *)((s8 *)(temp_s0) + (7)));
        (*(s32 **)((s8 *)(arg0) + (8))) = (void *) ((unsigned char *)(((unsigned char *)(temp_s0) + ((*(u8 *)((s8 *)(temp_s0) + (7))) * 0x24))) + 8);
        return 1;
    }
    (*(s32 **)((s8 *)(arg0) + (8))) = NULL;
    (*(s8 *)(arg0)) = 0;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    return 0;
}

void hob_inst_release_slot(void *arg0) {
    extern u8 g_hob_slot_free_stack[];

    s32 temp_v0;
    if ((*(u8 *)((s8 *)arg0 + 0xB) != 0) && !((*(u16 *)((s8 *)arg0 + 8)) & 0x20)) {
        temp_v0 = g_hob_slot_free_top + 1;
        g_hob_slot_free_top = temp_v0;
        g_hob_slot_free_stack[temp_v0 & 0xFFFF] = *(u8 *)((s8 *)arg0 + 0xB);
        *(u8 *)((s8 *)arg0 + 0xB) = 0;
    }
}

void hob_mesh_list_set_flags(void *arg0, s32 arg1, s32 arg2) {
    void *var_a0;

    var_a0 = arg0;
    if (var_a0 != NULL) {
        do {
            (*(s32 *)((s8 *)(var_a0) + (0xC))) = (s32) (((*(s32 *)((s8 *)(var_a0) + (0xC))) & ~arg2) | arg1);
            var_a0 = (*(s32 **)(var_a0));
        } while (var_a0 != NULL);
    }
}
