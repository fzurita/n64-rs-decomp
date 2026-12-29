/* Merged Pure-C TU: main/engine/sys/hob_model (34 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"

typedef struct {
    F5_PTR_CELL(void) mip[8];
    F5_PTR_CELL(void) palette;
    F5_PTR_CELL(void) name;
    u8 pad28[0x0C];
} HalTexInfo;

typedef struct {
    u16 numTex;
    HalTexInfo tex[1];
} TexTable;

typedef struct {
    u16 flags;
    u16 texture;
    u8 pad04[0x20];
} HalMaterial;

typedef struct {
    u16 numMaterials;
    F5_PTR_CELL(TexTable) textures;
    HalMaterial mat[1];
} HmtFile;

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
        u16 rawIdx;
        u32 word;
    } mat;
} HobPoly;

typedef struct HobMesh HobMesh;
struct HobMesh {
    F5_PTR_CELL(HobMesh) next;
    F5_PTR_CELL(u8) prev;
    F5_PTR_CELL(HobPoly) polys;
    u32 numPolys;
};

typedef struct HobObj HobObj;
struct HobObj {
    F5_PTR_CELL(HobObj) next;
    F5_PTR_CELL(u8) prev;
    s32 parent;
    u32 flags;
    u8 pad10[0x10];
    F5_PTR_CELL(HobMesh) meshes;
    F5_PTR_CELL(u8) verts;
    F5_PTR_CELL(u8) normals;
};

typedef struct HobDrawNode HobDrawNode;
struct HobDrawNode {
    F5_PTR_CELL(HobDrawNode) next;
    F5_PTR_CELL(HobDrawNode) prev;
    F5_PTR_CELL(void) data;
    s32 flags;
    u8 pad10[0x4C];
};

typedef struct HobNode HobNode;
struct HobNode {
    F5_PTR_CELL(HobNode) next;
    F5_PTR_CELL(HobNode) prev;
    F5_PTR_CELL(HobNode) parent;
    F5_PTR_CELL(HobNode) children;
    F5_PTR_CELL(void) objects;
    s32 flags;
    s32 extra;
    Mat3x4 local;
};

typedef struct {
    HobNode base;
    u32 trsFlags;
    Vec3f pivot;
    Vec3f scale;
    u8 quat[0x10];
    Vec3f trans;
} HobFileNode;

typedef struct {
    F5_PTR_CELL(void) ptr;
    u8 name[8];
} ModelNamedObj;

typedef struct {
    u32 links;
    F5_PTR_CELL(HobNode) node;
} SkelEntry;

typedef struct {
    u16 numNodes;
    u16 numObjects;
    SkelEntry entry[1];
} ModelSkeleton;

typedef struct {
    u16 numNodes;
    u16 maxDraws;
    F5_PTR_CELL(HobObj) obj[1];
} ModelLodList;

typedef struct {
    u16 numModels;
    s32 headerSize;
    ModelDef model[1];
} HobFile;

typedef struct {
    u16 next;
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(HobFile) block;
} ModelDirEntry;

typedef struct {
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(f32) lodDist;
    u16 flags;
    u8 lod;
    u8 sphereSlot;
    HobNode nodes[1];
} HobInst;

typedef struct {
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(f32) lodDist;
    u16 flags;
    u8 lod;
    u8 sphereSlot;
    HobNode node;
    HobDrawNode draw;
} SimpleModelInst;

typedef struct {
    F5_PTR_CELL(ModelDef) def;
    F5_PTR_CELL(f32) lodDist;
    u16 flags;
    u8 lod;
    u8 sphereSlot;
    HobNode node;
    HobObj obj;
} CloneModelInst;

typedef struct {
    F5_PTR_CELL(HobNode) head;
    u8 pad04[0x24];
    f32 lodScale;
} DrawList;

typedef struct {
    f32 r;
    f32 g;
    f32 b;
} ColorScale;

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

typedef struct {
    u8 name[9];
    u8 idx;
} NodeNameEntry;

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
void hob_mesh_list_relocate(HobObj *mesh, s32 baseOff, s32 srcOff, u16 *matList, ModelNamedObj *namedObjs);
void hob_node_tree_relocate(HobFileNode *node, s32 baseOff, s32 srcOff, s32 matList, s32 namedObjs);
void hob_mesh_scale_vertex_colors(HobObj *obj, ColorScale *scale);
void Particle_UncacheModelNodes(HobNode *node);
void hob_node_tree_scale_colors(HobNode *node, s32 scale);
void hob_mesh_list_set_flags(HobObj *obj, s32 setFlags, s32 clearFlags);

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
            while (F5_PTR_GET(n->ptr, void) != NULL) {
                F5_PTR_SET(n->ptr, void, (u8 *)F5_PTR_GET(n->ptr, void) + F5_PTR_ADDR(base));
                n++;
            }
        }
        F5_PTR_SET(opkg->model[i].locators, void, (u8 *)F5_PTR_GET(opkg->model[i].locators, void) + F5_PTR_ADDR(base));
        F5_PTR_SET(opkg->model[i].shapes, void, (u8 *)F5_PTR_GET(opkg->model[i].shapes, void) + F5_PTR_ADDR(base));
        if (F5_PTR_GET(opkg->model[i].root, HobNode) != NULL) {
            F5_PTR_SET(opkg->model[i].root, HobNode, (HobNode *)((u8 *)F5_PTR_GET(opkg->model[i].root, HobNode) + F5_PTR_ADDR(base)));
        }
        if (F5_PTR_GET(opkg->model[i].skeleton, ModelSkeleton) != NULL) {
            ModelSkeleton *skel = (ModelSkeleton *)((u8 *)F5_PTR_GET(opkg->model[i].skeleton, ModelSkeleton) + F5_PTR_ADDR(base));
            F5_PTR_SET(opkg->model[i].skeleton, ModelSkeleton, skel);
            for (k = 0; k < (s32)skel->numNodes; k++) {
                F5_PTR_SET(skel->entry[k].node, HobNode, (HobNode *)((u8 *)F5_PTR_GET(skel->entry[k].node, HobNode) + F5_PTR_ADDR(base)));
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
                    for (; F5_PTR_GET(list->obj[k], HobObj) != NULL; k++) {
                        F5_PTR_SET(list->obj[k], HobObj, (HobObj *)((u8 *)F5_PTR_GET(list->obj[k], HobObj) + F5_PTR_ADDR(base)));
                        if (lod > 0) {
                            F5_PTR_SET(F5_PTR_GET(list->obj[k], HobObj)->next, HobObj, NULL);
                            hob_mesh_list_relocate(F5_PTR_GET(list->obj[k], HobObj), (s32)F5_PTR_ADDR(base), (s32)F5_PTR_ADDR(srcBase), mat_list, names);
                            if (colorScale != NULL) {
                                hob_mesh_scale_vertex_colors(F5_PTR_GET(list->obj[k], HobObj), colorScale);
                            }
                            if (nodeFlags != 0) {
                                hob_mesh_list_set_flags(F5_PTR_GET(list->obj[k], HobObj), nodeFlags, 0);
                            }
                        }
                    }
                }
            }
        }

        hob_node_tree_relocate((HobFileNode *)F5_PTR_GET(opkg->model[i].root, HobNode), (s32)F5_PTR_ADDR(base), (s32)F5_PTR_ADDR(srcBase), (s32)F5_PTR_ADDR(mat_list), (s32)F5_PTR_ADDR(names));
        if (nodeFlags != 0) {
            hob_node_tree_set_flags(F5_PTR_GET(opkg->model[i].root, HobNode), nodeFlags, 0);
        }
        if (colorScale != NULL) {
            hob_node_tree_scale_colors(F5_PTR_GET(opkg->model[i].root, HobNode), (s32)F5_PTR_ADDR(colorScale));
        }
        if (F5_PTR_GET(opkg->model[i].lod[1], ModelLodList) != NULL) {
            hob_node_tree_set_flags(F5_PTR_GET(opkg->model[i].root, HobNode), 0x10000, 0);
        }

        if (compile) {
            HobNode *n = F5_PTR_GET(opkg->model[i].root, HobNode);
            while (n != NULL) {
                if (F5_PTR_GET(n->objects, HobObj) != NULL) {
                    HobObj *o = F5_PTR_GET(n->objects, HobObj);
                    do {
                        s32 idx = 0;
                        while (F5_PTR_GET(names[idx].ptr, void) != NULL && o != F5_PTR_GET(names[idx].ptr, HobObj)) {
                            idx++;
                        }
                        if (F5_PTR_GET(names[idx].ptr, void) == NULL) {
                            record_emit_driver(o, 0, 0);
                        }
                        o = F5_PTR_GET(o->next, HobObj);
                    } while (o != NULL);
                }
                if (F5_PTR_GET(n->children, HobNode) != NULL) {
                    hob_node_tree_emit_meshes(F5_PTR_GET(n->children, HobNode), names);
                }
                n = F5_PTR_GET(n->next, HobNode);
            }
            for (lod = 1; lod < 4; lod++) {
                if (F5_PTR_GET(opkg->model[i].lod[lod], ModelLodList) != NULL) {
                    list = F5_PTR_GET(opkg->model[i].lod[lod], ModelLodList);
                    for (j = 0, k = 0; j < (s32)list->numNodes; j++, k++) {
                        for (; F5_PTR_GET(list->obj[k], HobObj) != NULL; k++) {
                            record_emit_driver(F5_PTR_GET(list->obj[k], HobObj), 0, 0);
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
        ModelDef *asset = F5_PTR_GET(g_hob_hash_nodes[idx].def, ModelDef);
        ModelSkeleton *tree = F5_PTR_GET(asset->skeleton, ModelSkeleton);
        F5_PTR_CELL(void) *drawSrc = (F5_PTR_CELL(void) *)F5_PTR_GET(asset->lod[0], ModelLodList)->obj;
        HobInst *inst;
        HobNode *nodes;
        HobDrawNode *draws;

        if ((asset->flags & 1) && g_hob_inst_free_count != 0) {
            u8 freeIdx = --g_hob_inst_free_count;
            inst = (HobInst *)(F5_PTR_GET(g_hob_inst_pool, u8) + g_hob_inst_free_stack[freeIdx] * 0xB4);
            inst->flags = 4;
            g_hob_pool_active_count++;
        } else {
            s32 n = tree->numNodes * 0x4C;
            s32 m = tree->numObjects * 0x5C + 0xC;
            inst = heap_alloc(n + m, 0);
            inst->flags = 0;
        }

        F5_PTR_GET(g_hob_hash_nodes[idx].def, ModelDef)->refCount++;
        F5_PTR_SET(inst->def, ModelDef, F5_PTR_GET(g_hob_hash_nodes[idx].def, ModelDef));
        F5_PTR_SET(inst->lodDist, f32, NULL);
        inst->lod = 0;
        inst->sphereSlot = 0;

        nodes = inst->nodes;
        draws = (HobDrawNode *)(nodes + tree->numNodes);

        for (idx = 0; idx < tree->numObjects; idx++) {
            draws[idx].flags = 4;
            node_pending_pair_clear(&draws[idx]);
        }

        for (i = 0; i < tree->numNodes; i++) {
            u32 links = tree->entry[i].links;
            HobNode *src;
            HobDrawNode *prev;

            if (links & 0x3F000000) {
                F5_PTR_SET(nodes[i].next, HobNode, &nodes[((links >> 24) & 0x3F) - 1]);
            } else {
                F5_PTR_SET(nodes[i].next, HobNode, NULL);
            }
            if (links & 0x00FC0000) {
                F5_PTR_SET(nodes[i].prev, HobNode, &nodes[((links >> 18) & 0x3F) - 1]);
            } else {
                F5_PTR_SET(nodes[i].prev, HobNode, NULL);
            }
            if (links & 0x0003F000) {
                F5_PTR_SET(nodes[i].parent, HobNode, &nodes[((links >> 12) & 0x3F) - 1]);
            } else {
                F5_PTR_SET(nodes[i].parent, HobNode, NULL);
            }
            if (links & 0x00000FC0) {
                F5_PTR_SET(nodes[i].children, HobNode, &nodes[((links >> 6) & 0x3F) - 1]);
            } else {
                F5_PTR_SET(nodes[i].children, HobNode, NULL);
            }

            src = F5_PTR_GET(tree->entry[i].node, HobNode);
            nodes[i].flags = src->flags;
            nodes[i].extra = src->extra;
            c_memcpy(&nodes[i].local, &src->local, 0x30);

            if (F5_PTR_GET(*drawSrc, void) != NULL) {
                F5_PTR_SET(nodes[i].objects, HobDrawNode, draws);
                prev = NULL;
            draw_loop:
                    F5_PTR_SET(draws->next, HobDrawNode, (F5_PTR_GET(drawSrc[1], void) != NULL) ? (draws + 1) : NULL);
                    F5_PTR_SET(draws->prev, HobDrawNode, prev);
                    prev = draws;
                    F5_PTR_SET(draws->data, void, F5_PTR_GET(*drawSrc, void));
                    draws->flags = 4;
                    draws++;
                    drawSrc++;
                    if (F5_PTR_GET(*drawSrc, void) != NULL) goto draw_loop;
            } else {
                F5_PTR_SET(nodes[i].objects, HobDrawNode, NULL);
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
        u8 *src = (u8 *)F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(g_hob_hash_nodes[e].def, ModelDef)->lod[0], ModelLodList)->obj[0], HobObj);
        CloneModelInst *in = heap_alloc(((u32 *)src)[-1] + 0x58, 0);
        HobObj *obj = &in->obj;
        c_memcpy(obj, src, ((u32 *)src)[-1]);
        F5_PTR_SET(in->def, ModelDef, F5_PTR_GET(g_hob_hash_nodes[e].def, ModelDef));
        in->obj.flags &= ~8;
        in->flags = 0x1001;
        F5_PTR_SET(in->lodDist, f32, NULL);
        in->lod = 0;
        in->sphereSlot = 0;
        F5_PTR_SET(in->node.children, HobNode, NULL);
        F5_PTR_SET(in->node.parent, HobNode, NULL);
        F5_PTR_SET(in->node.next, HobNode, NULL);
        F5_PTR_SET(in->node.prev, HobNode, NULL);
        F5_PTR_SET(in->node.objects, HobObj, obj);
        in->node.flags = 0;
        F5_PTR_SET(in->obj.prev, u8, NULL);
        F5_PTR_SET(in->obj.next, HobObj, NULL);
        F5_PTR_SET(in->obj.meshes, HobMesh, (HobMesh *)((u8 *)&in->obj + ((u8 *)F5_PTR_GET(in->obj.meshes, HobMesh) - src)));
        F5_PTR_SET(F5_PTR_GET(in->obj.meshes, HobMesh)->polys, HobPoly, (HobPoly *)((u8 *)&in->obj + ((u8 *)F5_PTR_GET(F5_PTR_GET(in->obj.meshes, HobMesh)->polys, HobPoly) - src)));
        node_pending_pair_clear(obj);
        return in;
    }
    return NULL;
}

void hob_inst_tint_vertex_colors(CloneModelInst *inst, Color4 *tint) {
    s32 scaleA;
    s32 scaleB;
    s32 scaleG;
    s32 scaleR;
    s32 polyRem;
    u8 *srcPoly;
    u32 off;
    u8 *srcCol;
    HobMesh *dstMesh;
    u8 *dstCol;
    HobPoly *dstPoly;

    dstMesh = F5_PTR_GET(F5_PTR_GET(inst->node.objects, HobObj)->meshes, HobMesh);
    dstPoly = F5_PTR_GET(dstMesh->polys, HobPoly);
    polyRem = dstMesh->numPolys;
    srcPoly = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->root, HobNode)->objects, HobObj)->meshes, HobMesh)->polys, u8);
    scaleR = (tint->r << 8) / 255;
    scaleG = (tint->g << 8) / 255;
    scaleB = (tint->b << 8) / 255;
    scaleA = (tint->a << 8) / 255;
    if (polyRem > 0) {
        do {
            off = (dstPoly->layout & 0x3F000) >> 0xA;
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
            off = (dstPoly->layout & 0x3F000000) >> 0x16;
            dstPoly = (HobPoly *)((u8 *)dstPoly + off);
            srcPoly += off;
        } while (polyRem > 0);
    }
}

void hob_inst_destroy(HobInst *inst) {
    ModelDef *def = F5_PTR_GET(inst->def, ModelDef);
    if ((inst->flags & 0x1000) == 0) {
        def->refCount--;
        if ((u16)def->refCount == 0) {
            s32 lod;
            for (lod = 0; lod < 4 && F5_PTR_GET(def->lod[lod], ModelLodList) != NULL; lod++) {
                F5_PTR_CELL(HobObj) *entry = F5_PTR_GET(def->lod[lod], ModelLodList)->obj;
                s32 n;
                for (n = F5_PTR_GET(def->lod[lod], ModelLodList)->numNodes; n > 0; n--) {
                    HobObj *obj;
                    while ((obj = F5_PTR_GET(*entry, HobObj)) != NULL) {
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

static inline void uncache_def(ModelDef *def) {
    s32 lod;
    for (lod = 0; lod < 4 && F5_PTR_GET(def->lod[lod], ModelLodList) != NULL; lod++) {
        F5_PTR_CELL(HobObj) *entry = F5_PTR_GET(def->lod[lod], ModelLodList)->obj;
        s32 n;
        for (n = F5_PTR_GET(def->lod[lod], ModelLodList)->numNodes; n > 0; n--) {
            HobObj *obj;
            while ((obj = F5_PTR_GET(*entry, HobObj)) != NULL) {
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

void hob_model_evict_chunks(HobInst *inst) {
    if (inst == NULL) {
        s32 b;
        for (b = 0; b < 25; b++) {
            s32 e = g_hob_hash_buckets[b];
            while (e != 0xFFFF) {
                ModelDef *def = F5_PTR_GET(g_hob_hash_nodes[e].def, ModelDef);
                if ((def->flags & 2) == 0) {
                    uncache_def(def);
                }
                e = g_hob_hash_nodes[e].next;
            }
        }
    } else {
        uncache_def(F5_PTR_GET(inst->def, ModelDef));
    }
}

ModelDef *hob_model_find_simple(u8 *name) {
    s32 e = lookup(name);
    if (e != 0xFFFF) {
        ModelDef *def = F5_PTR_GET(g_hob_hash_nodes[e].def, ModelDef);
        if (def->flags & 1) {
            return def;
        }
    }
    return NULL;
}

s32 Model_Draw(F5_PTR_CELL(HobNode) *drawList, HobInst *inst, void *pos, f32 radius) {
    f32 dist;
    ModelDef *def = F5_PTR_GET(inst->def, ModelDef);
    s32 lod = -1;

    if (inst->sphereSlot != 0) {
        if (!(inst->flags & 0x20)) {
            u16 idx = ++g_hob_slot_free_top;
            g_hob_slot_free_stack[idx] = inst->sphereSlot;
            inst->sphereSlot = 0;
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
        if (F5_PTR_GET(def->lod[1], ModelLodList) != NULL && lod == 0) {
            f32 *dists = F5_PTR_GET(inst->lodDist, f32);
            if (dists == NULL) {
                dists = k_hob_default_lod_dist_sq;
            }
            while (lod < 4) {
                if (F5_PTR_GET(def->lod[lod + 1], ModelLodList) == NULL) {
                    break;
                }
                if (dist < dists[lod]) {
                    break;
                }
                lod++;
            }
            if (lod != inst->lod) {
                ModelDef *mdef = F5_PTR_GET(inst->def, ModelDef);
                ModelLodList *newLod = F5_PTR_GET(mdef->lod[lod], ModelLodList);
                if (newLod != NULL) {
                    ModelSkeleton *baseLod = F5_PTR_GET(mdef->skeleton, ModelSkeleton);
                    if (baseLod->numObjects >= newLod->maxDraws) {
                        F5_PTR_CELL(HobObj) *src = newLod->obj;
                        s32 count = baseLod->numNodes;
                        HobDrawNode *dst = (HobDrawNode *)&inst->nodes[count];
                        HobNode *part = inst->nodes;
                        s32 i;

                        for (i = 0; i < count; i++, part++, src++) {
                            HobDrawNode *prev = NULL;
                            if (F5_PTR_GET(*src, HobObj) != NULL) {
                                F5_PTR_SET(part->objects, HobDrawNode, dst);
                            draw_loop:
                                    F5_PTR_SET(dst->next, HobDrawNode, (F5_PTR_GET(src[1], HobObj) != NULL) ? dst + 1 : NULL);
                                    F5_PTR_SET(dst->prev, HobDrawNode, prev);
                                    prev = dst;
                                    F5_PTR_SET(dst->data, HobObj, F5_PTR_GET(*src, HobObj));
                                    dst++;
                                    src++;
                                    if (F5_PTR_GET(*src, HobObj) != NULL) goto draw_loop;
                                    if ((((u32)i << 1) & 1U) != 0U) {
                                        s32 z2 = (s32)F5_PTR_ADDR(prev);
                                        z2 += (s32)F5_PTR_ADDR(prev);
                                        *(s32 *)prev = z2;
                                    }
                            } else {
                                F5_PTR_SET(part->objects, HobDrawNode, NULL);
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

        if ((inst->flags & 8) && inst->lod == 0 && (u32)def->blinkFrame <= g_RenderFrameCount) {
            def->blinkFrame = g_RenderFrameCount + 1;
            def->flags ^= 0x10;
            if (def->flags & 0x10) {
                hob_node_tree_set_flags(F5_PTR_GET(def->root, void), 0x120, 0x100000);
            } else {
                hob_node_tree_set_flags(F5_PTR_GET(def->root, void), 0xA0, 0x100000);
            }
        }

        {
            HobNode *head = F5_PTR_GET(*drawList, HobNode);
            F5_PTR_SET(inst->nodes[0].next, HobNode, head);
            if (head != NULL) {
                F5_PTR_SET(head->prev, HobNode, &inst->nodes[0]);
            }
            F5_PTR_SET(inst->nodes[0].prev, HobNode, NULL);
            F5_PTR_SET(*drawList, HobNode, &inst->nodes[0]);
        }
        return 1;
    }
    return 0;
}

s32 hob_inst_submit_scaled_visible(DrawList *drawList, HobInst *inst, void *pose, f32 baseScale, f32 distScale) {
    f32 dist;
    ModelDef *def = F5_PTR_GET(inst->def, ModelDef);

    if (inst->sphereSlot != 0 && !(inst->flags & 0x20)) {
        g_hob_slot_free_stack[++g_hob_slot_free_top] = inst->sphereSlot;
        inst->sphereSlot = 0;
    }

    if (frustum_sphere_test(drawList, NULL, pose, def->boundRadius * (baseScale + distScale), &dist)) {
        if (F5_PTR_GET(def->lod[1], ModelLodList) != NULL) {
            f32 *dists = F5_PTR_GET(inst->lodDist, f32);
            s32 lod = 0;

            if (dists == NULL) {
                dists = k_hob_default_lod_dist_sq;
            }
            do {
                if (F5_PTR_GET(def->lod[lod + 1], ModelLodList) == NULL || dist < dists[lod]) {
                    break;
                }
                lod++;
            } while (lod < 4);
            if (lod != inst->lod) {
                ModelDef *d = F5_PTR_GET(inst->def, ModelDef);
                ModelLodList *tbl = F5_PTR_GET(d->lod[lod], ModelLodList);
                if (tbl != NULL && F5_PTR_GET(d->skeleton, ModelSkeleton)->numObjects >= tbl->maxDraws) {
                    F5_PTR_CELL(HobObj) *item = tbl->obj;
                    s32 numParts = F5_PTR_GET(d->skeleton, ModelSkeleton)->numNodes;
                    HobDrawNode *mesh = (HobDrawNode *)&inst->nodes[numParts];
                    s32 i;
                    HobNode *part = inst->nodes;

                    for (i = 0; i < numParts; ) {
                        HobDrawNode *prev = NULL;
                        if (F5_PTR_GET(*item, HobObj) != NULL) {
                            F5_PTR_SET(part->objects, HobDrawNode, mesh);
                        mesh_loop:
                                F5_PTR_SET(mesh->next, HobDrawNode, (F5_PTR_GET(item[1], HobObj) != NULL) ? (mesh + 1) : NULL);
                                F5_PTR_SET(mesh->prev, HobDrawNode, prev);
                                prev = mesh;
                                F5_PTR_SET(mesh->data, HobObj, F5_PTR_GET(*item, HobObj));
                                mesh++;
                                item++;
                                if (F5_PTR_GET(*item, HobObj) != NULL) goto mesh_loop;
                                if ((((u32)i << 1) & 1U) != 0U) {
                                    s32 z2 = (s32)F5_PTR_ADDR(prev);
                                    z2 += (s32)F5_PTR_ADDR(prev);
                                    *(s32 *)prev = z2;
                                }
                        } else {
                            F5_PTR_SET(part->objects, HobDrawNode, NULL);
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

        if ((inst->flags & 8) && inst->lod == 0 && (u32)def->blinkFrame <= g_RenderFrameCount) {
            def->blinkFrame = g_RenderFrameCount + 1;
            def->flags ^= 0x10;
            if (def->flags & 0x10) {
                hob_node_tree_set_flags(F5_PTR_GET(def->root, void), 0x120, 0x100000);
            } else {
                hob_node_tree_set_flags(F5_PTR_GET(def->root, void), 0xA0, 0x100000);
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
            HobNode *head = F5_PTR_GET(drawList->head, HobNode);
            F5_PTR_SET(inst->nodes[0].next, HobNode, head);
            if (head != NULL) {
                F5_PTR_SET(head->prev, HobNode, &inst->nodes[0]);
            }
            F5_PTR_SET(inst->nodes[0].prev, HobNode, NULL);
            F5_PTR_SET(drawList->head, HobNode, &inst->nodes[0]);
        }
        return 1;
    }

    pose_to_mtx34_scaled((u8 *)inst + 0x28, pose, baseScale);
    return 0;
}

s32 hob_inst_get_hardpoint(HobInst *inst, u8 *name, s32 pointIdx, u8 *outFrame, Mat3x4 *outMtx, s32 useCachedMtx) {
    Mat3x4 scratch[2];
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
            u8 *pt;
            Mat3x4 *mat;
            if (pointIdx < p[7]) {
                pt = p + pointIdx * 0x24 + 8;
            } else {
                pt = p + (p[7] - 1) * 0x24 + 8;
            }
            if (outMtx != NULL && useCachedMtx != 0) {
                mat = outMtx;
            } else {
                HobNode *node = &inst->nodes[p[6]];
                if (F5_PTR_GET(node->parent, HobNode) == NULL) {
                    if (outMtx != NULL) {
                        mat = outMtx;
                        c_memcpy(mat, &node->local, 0x30);
                    } else {
                        mat = &node->local;
                    }
                } else {
                    Mat3x4 *cur = &node->local;
                    node = F5_PTR_GET(node->parent, HobNode);
                    do {
                        if (F5_PTR_GET(node->parent, HobNode) == NULL && outMtx != NULL) {
                            mat = outMtx;
                        } else {
                            i++;
                            mat = &scratch[i & 1];
                        }
                        hal_MtxMul(&node->local, cur, mat);
                        node = F5_PTR_GET(node->parent, HobNode);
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

s32 hob_inst_get_hardpoint_indexed(HobInst *inst, u8 *name, s32 pointIdx, s32 *inOutIdx, u8 *outFrame, Mat3x4 *outMtx, s32 useCachedMtx) {
    Mat3x4 scratch[2];
    u8 *p = F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->locators, u8);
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
            Mat3x4 *mat;
        found:
            if (pointIdx < p[7]) {
                pt = p + pointIdx * 0x24 + 8;
            } else {
                pt = p + (p[7] - 1) * 0x24 + 8;
            }
            if (outMtx != NULL && useCachedMtx != 0) {
                mat = outMtx;
            } else {
                HobNode *node = &inst->nodes[p[6]];
                if (F5_PTR_GET(node->parent, HobNode) == NULL) {
                    if (outMtx != NULL) {
                        mat = outMtx;
                        c_memcpy(mat, &node->local, 0x30);
                    } else {
                        mat = &node->local;
                    }
                } else {
                    Mat3x4 *cur = &node->local;
                    node = F5_PTR_GET(node->parent, HobNode);
                    do {
                        if (F5_PTR_GET(node->parent, HobNode) == NULL && outMtx != NULL) {
                            mat = outMtx;
                        } else {
                            i++;
                            mat = &scratch[i & 1];
                        }
                        hal_MtxMul(&node->local, cur, mat);
                        node = F5_PTR_GET(node->parent, HobNode);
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

void hob_mesh_list_relocate(HobObj *mesh, s32 baseOff, s32 srcOff, u16 *matList, ModelNamedObj *namedObjs) {
    while (mesh != NULL) {
        s32 off = srcOff;
        if (F5_PTR_GET(namedObjs->ptr, void) != NULL) {
            ModelNamedObj *t = namedObjs;
            while (F5_PTR_GET(t->ptr, void) != NULL) {
                if (mesh == F5_PTR_GET(t->ptr, HobObj)) {
                    off = baseOff;
                    break;
                }
                t++;
            }
        }
        ((u32 *)mesh)[-1] -= F5_PTR_ADDR(mesh) - baseOff;
        mesh->flags |= 0x100008;
        if (F5_PTR_GET(mesh->next, HobObj) != NULL) {
            F5_PTR_SET(mesh->next, HobObj, (HobObj *)((u8 *)F5_PTR_GET(mesh->next, HobObj) + baseOff));
        }
        if (F5_PTR_GET(mesh->prev, u8) != NULL) {
            F5_PTR_ADD(mesh->prev, u8, baseOff);
        }
        if (F5_PTR_GET(mesh->meshes, HobMesh) != NULL) {
            HobMesh *sm;
            F5_PTR_SET(mesh->meshes, HobMesh, (HobMesh *)((u8 *)F5_PTR_GET(mesh->meshes, HobMesh) + off));
            for (sm = F5_PTR_GET(mesh->meshes, HobMesh); sm != NULL; sm = F5_PTR_GET(sm->next, HobMesh)) {
                if (F5_PTR_GET(sm->next, HobMesh) != NULL) {
                    F5_PTR_SET(sm->next, HobMesh, (HobMesh *)((u8 *)F5_PTR_GET(sm->next, HobMesh) + off));
                }
                if (F5_PTR_GET(sm->prev, u8) != NULL) {
                    F5_PTR_ADD(sm->prev, u8, off);
                }
                if (F5_PTR_GET(sm->polys, HobPoly) != NULL && matList != NULL) {
                    HobPoly *poly;
                    u32 i;
                    F5_PTR_SET(sm->polys, HobPoly, (HobPoly *)((u8 *)F5_PTR_GET(sm->polys, HobPoly) + off));
                    poly = F5_PTR_GET(sm->polys, HobPoly);
                    for (i = 0; i < sm->numPolys; i++) {
                        u32 stride = (poly->layout & 0x3F000000) >> 22;
                        /* Reads u16 at +8 before writing u32 at +8; paired with pc_asset_endian.c */
                        poly->mat.word = matList[poly->mat.rawIdx] << 16;
                        poly = (HobPoly *)((u8 *)poly + stride);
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
        mesh = F5_PTR_GET(mesh->next, HobObj);
    }
}

void hob_node_tree_relocate(HobFileNode *node, s32 baseOff, s32 srcOff, s32 matList, s32 namedObjs) {
    while (node != NULL) {
        if (F5_PTR_GET(node->base.next, HobFileNode) != NULL) {
            F5_PTR_SET(node->base.next, HobNode, (HobNode *)((u8 *)F5_PTR_GET(node->base.next, HobNode) + baseOff));
        }
        if (F5_PTR_GET(node->base.prev, HobNode) != NULL) {
            F5_PTR_SET(node->base.prev, HobNode, (HobNode *)((u8 *)F5_PTR_GET(node->base.prev, HobNode) + baseOff));
        }
        if (F5_PTR_GET(node->base.parent, HobNode) != NULL) {
            F5_PTR_SET(node->base.parent, HobNode, (HobNode *)((u8 *)F5_PTR_GET(node->base.parent, HobNode) + baseOff));
        }
        if (F5_PTR_GET(node->base.children, HobNode) != NULL) {
            F5_PTR_SET(node->base.children, HobNode, (HobNode *)((u8 *)F5_PTR_GET(node->base.children, HobNode) + baseOff));
        }
        if (F5_PTR_GET(node->base.objects, HobObj) != NULL) {
            F5_PTR_SET(node->base.objects, HobObj, (HobObj *)((u8 *)F5_PTR_GET(node->base.objects, HobObj) + baseOff));
            hob_mesh_list_relocate(F5_PTR_GET(node->base.objects, HobObj), baseOff, srcOff, F5_PTR(u16, matList), F5_PTR(ModelNamedObj, namedObjs));
        }
        if (F5_PTR_GET(node->base.children, HobNode) != NULL) {
            hob_node_tree_relocate((HobFileNode *)F5_PTR_GET(node->base.children, HobNode), baseOff, srcOff, matList, namedObjs);
        }
        hal_MtxIdentity(&node->base.local);
        if (node->trsFlags & 1) {
            vec3_add_inplace(&node->base.local, -node->pivot.x, -node->pivot.y, -node->pivot.z);
        }
        if (node->trsFlags & 2) {
            matrix_scale_mul(&node->base.local, node->scale.x, node->scale.y, node->scale.z);
        }
        if (node->trsFlags & 4) {
            quat_to_matrix_convert_b(&node->base.local, node->quat);
        }
        if ((node->trsFlags & 9) == 9) {
            vec3_add_inplace(&node->base.local, node->trans.x + node->pivot.x, node->trans.y + node->pivot.y, node->trans.z + node->pivot.z);
        } else if ((node->trsFlags & 9) == 8) {
            vec3_add_inplace(&node->base.local, node->trans.x, node->trans.y, node->trans.z);
        } else if (node->trsFlags & 1) {
            vec3_add_inplace(&node->base.local, node->pivot.x, node->pivot.y, node->pivot.z);
        }
        node = (HobFileNode *)F5_PTR_GET(node->base.next, HobNode);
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
void hob_mesh_scale_vertex_colors(HobObj *obj, ColorScale *scale) {
    while (obj != NULL) {
        if (F5_PTR_GET(obj->meshes, HobMesh) != NULL) {
            HobMesh *mesh = F5_PTR_GET(obj->meshes, HobMesh);
            do {
                if (F5_PTR_GET(mesh->polys, HobPoly) != NULL) {
                    HobPoly *poly = F5_PTR_GET(mesh->polys, HobPoly);
                    u32 i;
                    for (i = 0; i < mesh->numPolys; i++) {
                        u8 *col = (u8 *)poly + ((poly->layout >> 10) & 0xFC);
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
                        poly = (HobPoly *)((u8 *)poly + ((poly->layout >> 22) & 0xFC));
                    }
                }
                mesh = F5_PTR_GET(mesh->next, HobMesh);
            } while (mesh != NULL);
        }
        obj = F5_PTR_GET(obj->next, HobObj);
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
    HobDrawNode *draw;
    SimpleModelInst *inst;

    inst = instBuf;
    if (inst == NULL) {
        inst = heap_alloc(0xB4, 0);
    }
    F5_PTR_SET(inst->def, ModelDef, def);
    draw = &inst->draw;
    def->refCount++;
    F5_PTR_SET(inst->lodDist, f32, NULL);
    inst->flags = 1;
    inst->lod = 0;
    inst->sphereSlot = 0;
    F5_PTR_SET(inst->node.children, HobNode, NULL);
    F5_PTR_SET(inst->node.parent, HobNode, NULL);
    F5_PTR_SET(inst->node.next, HobNode, NULL);
    F5_PTR_SET(inst->node.prev, HobNode, NULL);
    F5_PTR_SET(inst->node.objects, HobDrawNode, draw);
    inst->node.flags = 0;
    F5_PTR_SET(inst->draw.prev, HobDrawNode, NULL);
    F5_PTR_SET(inst->draw.next, HobDrawNode, NULL);
    F5_PTR_SET(inst->draw.data, HobObj, F5_PTR_GET(F5_PTR_GET(def->lod[0], ModelLodList)->obj[0], HobObj));
    inst->draw.flags = 4;
    node_pending_pair_clear(draw);
    return inst;
}

void hob_inst_set_lod(HobInst *inst, s32 lod) {
    ModelLodList *tbl = F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->lod[lod], ModelLodList);

    if (tbl != NULL) {
        ModelSkeleton *sub = F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->skeleton, ModelSkeleton);
        F5_PTR_CELL(HobObj) *src = tbl->obj;

        if (sub->numObjects >= tbl->maxDraws) {
            s32 count = sub->numNodes;
            s32 i = 0;
            HobDrawNode *cur = (HobDrawNode *)&inst->nodes[count];

            if (count != 0) {
                F5_PTR_CELL(void) *headp = &inst->nodes[0].objects;
                F5_PTR_CELL(void) *vp = &cur->data;

                do {
                    HobDrawNode *prev = NULL;

                    if (F5_PTR_GET(*src, HobObj) != NULL) {
                        F5_PTR_SET(*headp, HobDrawNode, cur);
                    inner:
                        F5_PTR_SET(cur->next, HobDrawNode, (F5_PTR_GET(src[1], HobObj) != NULL) ? (cur + 1) : NULL);
                        do {
                            F5_PTR_STORE(vp - 1, HobDrawNode, prev);
                            prev = cur;
                        } while (0);
                        cur++;
                        F5_PTR_SET(*vp, HobObj, F5_PTR_GET(*src, HobObj));
                        src++;
                        vp += 23;
                        if (F5_PTR_GET(*src, HobObj) != NULL) {
                            goto inner;
                        }
                    } else {
                        F5_PTR_SET(*headp, HobDrawNode, NULL);
                    }
                    i++;
                    headp += 19;
                    src++;
                } while (i < count);
            }
            if ((((u32)count << 1) & 1U)) {
                do { do { do { do {
                    inst->lod = count;
                    inst->sphereSlot = count;
                    ((u8 *)inst)[4] = count;
                    ((u8 *)inst)[5] = count;
                    ((u8 *)inst)[6] = count;
                    ((u8 *)inst)[7] = count;
                } while (0); } while (0); } while (0); } while (0);
                do { do { do {
                    ((u8 *)inst)[8] = (s8)F5_PTR_ADDR(cur);
                    ((u8 *)inst)[9] = (s8)F5_PTR_ADDR(cur);
                } while (0); } while (0); } while (0);
            }
            inst->lod = lod;
        }
    }
}

u8 Model_IsVisible(void *view, void *inst, void *pos, f32 radius) {
    f32 dist;
    return frustum_sphere_test(view, NULL, pos, radius, &dist);
}

void *hob_inst_find_node_by_name(HobInst *inst, u8 *name, s32 *outNode) {
    NodeNameEntry *p = F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->nodeNames, NodeNameEntry);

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
                    *outNode = (s32)F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->skeleton, ModelSkeleton)->entry[p->idx].node, HobNode));
                }
                return &inst->nodes[p->idx];
            }
        }
        p++;
    }
    return NULL;
}

f32 hob_inst_get_bounding_radius(HobInst *inst) {
    return F5_PTR_GET(inst->def, ModelDef)->boundingRadius;
}

ModelNamedObj *hob_inst_find_tag_by_name(HobInst *inst, u8 *name) {
    ModelNamedObj *cur = F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->namedObjs, ModelNamedObj);
    if (cur == NULL) {
        return NULL;
    }
    while (F5_PTR_GET(cur->ptr, void) != NULL) {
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

void Model_SetDrawFlags(HobInst *inst, HobObj *obj, s32 setFlags, s32 clearFlags) {
    if (inst != NULL) {
        hob_node_tree_set_flags(F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->root, HobNode), setFlags, clearFlags);
        return;
    }
    hob_mesh_list_set_flags(obj, setFlags, clearFlags);
}

void hob_mesh_replace_material(HobObj *obj, u16 oldMat, u32 newMat) {
    HobMesh *m = F5_PTR_GET(obj->meshes, HobMesh);
    while (m != NULL) {
        s32 n = m->numPolys;
        HobPoly *p = F5_PTR_GET(m->polys, HobPoly);
        while (n > 0) {
            if (oldMat == 0xFFFF || p->mat.parts.mat == oldMat) {
                p->mat.word = p->mat.parts.rest | (newMat << 16);
            }
            n--;
            p = (HobPoly *)((u8 *)p + ((p->layout & 0x3F000000U) >> 22));
        }
        m = F5_PTR_GET(m->next, HobMesh);
    }
}

void Particle_UncacheModel(HobInst *inst) {
    Particle_UncacheModelNodes(F5_PTR_GET(F5_PTR_GET(inst->def, ModelDef)->root, HobNode));
}

void Particle_UncacheModelNodes(HobNode *node) {
    HobObj *firstObj;
    HobNode *child;
    HobObj *obj;

    if (node != NULL) {
        do {
            firstObj = F5_PTR_GET(node->objects, HobObj);
            if (firstObj != NULL) {
                obj = firstObj;
                do {
                    if (obj->flags & 0x10) {
                        desc_chunk_list_append(obj);
                        obj->flags |= 8;
                    }
                    obj = F5_PTR_GET(obj->next, HobObj);
                } while (obj != NULL);
            }
            child = F5_PTR_GET(node->children, HobNode);
            if (child != NULL) {
                Particle_UncacheModelNodes(child);
            }
            node = F5_PTR_GET(node->next, HobNode);
        } while (node != NULL);
    }
}

void hob_node_tree_scale_colors(HobNode *node, s32 scale) {
    while (node != NULL) {
        if (F5_PTR_GET(node->objects, HobObj) != NULL) {
            hob_mesh_scale_vertex_colors(F5_PTR_GET(node->objects, HobObj), F5_PTR(ColorScale, scale));
        }
        if (F5_PTR_GET(node->children, HobNode) != NULL) {
            hob_node_tree_scale_colors(F5_PTR_GET(node->children, HobNode), scale);
        }
        node = F5_PTR_GET(node->next, HobNode);
    }
}

u8 hob_inst_get_hardpoint_count(HobInst *inst, u8 *name, s32 *outIdx) {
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

void *hob_inst_get_hardpoint_local(HobInst *inst, u8 *name, s32 pointIdx) {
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

s32 hob_hardpoint_iter_begin(HobInst *inst, HardpointIter *iter) {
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

void hob_inst_release_slot(HobInst *inst) {
    if (inst->sphereSlot != 0 && !(inst->flags & 0x20)) {
        u16 idx = ++g_hob_slot_free_top;
        g_hob_slot_free_stack[idx] = inst->sphereSlot;
        inst->sphereSlot = 0;
    }
}

void hob_mesh_list_set_flags(HobObj *obj, s32 setFlags, s32 clearFlags) {
    while (obj != NULL) {
        obj->flags = (obj->flags & ~clearFlags) | setFlags;
        obj = F5_PTR_GET(obj->next, HobObj);
    }
}
