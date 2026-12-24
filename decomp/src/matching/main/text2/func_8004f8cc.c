typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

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
} ModelDef;

typedef struct MeshNode {
    struct MeshNode *next;
    struct MeshNode *prev;
    s32 mesh;
    u8 padC[0x50];
} MeshNode;

typedef struct PartNode {
    struct PartNode *next;
    struct PartNode *prev;
    u8 pad8[8];
    MeshNode *meshes;
    u8 pad14[0x38];
} PartNode;

typedef struct {
    ModelDef *def;
    f32 *lodDists;
    u16 flags;
    u8 lod;
    u8 fB;
    PartNode parts[1];
} ModelInst;

typedef struct {
    PartNode *head;
    u8 pad4[0x24];
    f32 f28;
} DrawList;

extern u8 func_8001780c(DrawList *, s32, s32, f32, f32 *);
extern void func_80051250(s32, s32, s32);
extern void func_800513b0(void *, s32, f32);

extern f32 D_80092d80[];
extern u32 D_8012946c;
extern u16 D_8012b030;
extern u8 D_8012b038[];

s32 func_8004f8cc(DrawList *arg0, ModelInst *arg1, s32 arg2, f32 arg3, f32 arg4) {
    f32 dist;
    ModelDef *def = arg1->def;

    if (arg1->fB != 0 && !(arg1->flags & 0x20)) {
        D_8012b038[++D_8012b030] = arg1->fB;
        arg1->fB = 0;
    }

    if (func_8001780c(arg0, 0, arg2, def->f44 * (arg3 + arg4), &dist)) {
        if (def->lods[1] != NULL) {
            f32 *dists = arg1->lodDists;
            s32 lod = 0;

            if (dists == NULL) {
                dists = D_80092d80;
            }
            do {
                if (def->lods[lod + 1] == NULL || dist < dists[lod]) {
                    break;
                }
                lod++;
            } while (lod < 4);
            if (lod != arg1->lod) {
                ModelDef *d = arg1->def;
                LodTable *tbl = d->lods[lod];
                if (tbl != NULL && d->baseLod->maxMeshes >= tbl->maxMeshes) {
                    s32 *item = tbl->items;
                    s32 numParts = d->baseLod->count;
                    MeshNode *mesh = (MeshNode *)&arg1->parts[numParts];
                    s32 i;
                    PartNode *part = arg1->parts;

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

        if ((arg1->flags & 8) && arg1->lod == 0 && def->f3C <= D_8012946c) {
            def->f3C = D_8012946c + 1;
            def->f38 ^= 0x10;
            if (def->f38 & 0x10) {
                func_80051250(def->f10, 0x120, 0x100000);
            } else {
                func_80051250(def->f10, 0xA0, 0x100000);
            }
        }

        dist /= arg0->f28;
        if (dist > 1.0f) {
            dist = arg4;
        } else {
            dist *= arg4;
        }
        func_800513b0((u8 *)arg1 + 0x28, arg2, arg3 + dist);

        {
            PartNode *head = arg0->head;
            arg1->parts[0].next = head;
            if (head != NULL) {
                head->prev = &arg1->parts[0];
            }
            arg1->parts[0].prev = NULL;
            arg0->head = &arg1->parts[0];
        }
        return 1;
    }

    func_800513b0((u8 *)arg1 + 0x28, arg2, arg3);
    return 0;
}
