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

extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern s32 func_800051dc(s32, s32, s32, const void *, s32);
extern void func_800053a0(s32, s32);
extern s32 func_8000548c(s32, const void *);
extern void func_800055a0(s32, s32, s32, s32, s32, void *);
extern s32 func_800057b0(s32, const void *);
extern void func_8000fd2c(void *, s32, s32);
extern void c_memcpy(void *, void *, s32);
extern u16 func_8001d284(HalMaterial *, HalTexInfo *, void *);
extern s32 sprintf(void *, const char *, ...);
extern void func_80050054(HalObject *, void *, void *, u16 *, ModelNamedObj *);
extern void func_800501ac(HalNode *, void *, void *, u16 *, ModelNamedObj *);
extern void func_800503a4(HalObject *, void *);
extern void func_80050f28(HalNode *, void *);
extern void func_80051224(HalObject *, u32, s32);
extern void func_80051250(HalNode *, u32, s32);
extern void func_800512e4(void *, ModelNamedObj *);
extern void func_8006edb0(HalTexInfo *);

extern s32 D_801288cc;
extern s16 D_80128c2c;
extern s32 D_8012946c;
extern s32 D_801294f0;
extern ModelDirEntry D_80129bf0[];
extern u16 D_8012a070;
extern u16 D_8012a080[];

void func_8004dcec(char *arg0, void *arg1, u16 arg2, u32 arg3) {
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
    type = D_80128c2c;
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
        if (func_800057b0(D_801288cc, file) != 1) {
            sprintf(file, "%s_HMT", arg0);
            type = 0;
        }
    }

    size = func_8000548c(D_801288cc, file);
    omat = (HmtFile *)func_800020c0(size, 4);
    if (omat == NULL) {
        omat = (HmtFile *)func_800020c0(size, 0);
    }
    h = func_800051dc(D_801294f0, 0, D_801288cc, file, 0);
    func_800055a0(D_801294f0, 0, h, 0, size, omat);
    func_800053a0(D_801294f0, h);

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
                func_8006edb0(&table->tex[i]);
                if (arg2 & 4) {
                    func_8006edb0(&table->tex[i]);
                }
            }
        }
    }

    if (omat->numMaterials == 0) {
        return;
    }

    mat_list = (u16 *)func_800020c0(omat->numMaterials * 2, 4);
    if (mat_list == NULL) {
        mat_list = (u16 *)func_800020c0(omat->numMaterials * 2, 0);
    }
    for (i = 0; i < (s32)omat->numMaterials; i++) {
        if (omat->mat[i].flags & 1) {
            mat_list[i] = func_8001d284(&omat->mat[i], &table->tex[omat->mat[i].texture], NULL);
        } else {
            mat_list[i] = func_8001d284(&omat->mat[i], NULL, NULL);
        }
    }
    func_8000227c(omat);

    sprintf(file, "%s_HOB", arg0);
    if (type > 0) {
        *variant = (u8)(type + '0');
    }
    size = func_8000548c(D_801288cc, file);
    opkg = (HobFile *)func_800020c0(size, compile ? 4 : 0x10);
    if (opkg == NULL) {
        opkg = (HobFile *)func_800020c0(size, 0x10);
    }
    srcBase = (u8 *)opkg;
    base = (u8 *)opkg;
    h = func_800051dc(D_801294f0, 0, D_801288cc, file, 0);
    func_800055a0(D_801294f0, 0, h, 0, size, opkg);
    func_800053a0(D_801294f0, h);

    if (compile) {
        fileBlock = opkg;
        opkg = (HobFile *)func_800020c0(fileBlock->headerSize + 4, 0x10);
        c_memcpy(opkg, fileBlock, fileBlock->headerSize + 4);
        srcBase = (u8 *)fileBlock;
        base = (u8 *)opkg;
    }

    for (i = 0; i < (s32)opkg->numModels; i++) {
        ModelNamedObj *names;
        u16 slot;

        opkg->model[i].flags = 1;
        opkg->model[i].refCount = 0;
        opkg->model[i].blinkFrame = D_8012946c;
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
                            func_80050054(list->obj[k], base, srcBase, mat_list, names);
                            if (arg1 != NULL) {
                                func_800503a4(list->obj[k], arg1);
                            }
                            if (arg3 != 0) {
                                func_80051224(list->obj[k], arg3, 0);
                            }
                        }
                    }
                }
            }
        }

        func_800501ac(opkg->model[i].root, base, srcBase, mat_list, names);
        if (arg3 != 0) {
            func_80051250(opkg->model[i].root, arg3, 0);
        }
        if (arg1 != NULL) {
            func_80050f28(opkg->model[i].root, arg1);
        }
        if (opkg->model[i].lod[1] != NULL) {
            func_80051250(opkg->model[i].root, 0x10000, 0);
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
                            func_8000fd2c(o, 0, 0);
                        }
                        o = o->next;
                    } while (o != NULL);
                }
                if (n->children != NULL) {
                    func_800512e4(n->children, names);
                }
                n = n->next;
            }
            for (lod = 1; lod < 4; lod++) {
                if (opkg->model[i].lod[lod] != NULL) {
                    list = opkg->model[i].lod[lod];
                    for (j = 0, k = 0; j < (s32)list->numNodes; j++, k++) {
                        for (; list->obj[k] != NULL; k++) {
                            func_8000fd2c(list->obj[k], 0, 0);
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
        k = D_8012a070;
        D_8012a070 = D_80129bf0[k].next;
        D_80129bf0[k].next = D_8012a080[j];
        D_8012a080[j] = k;
        D_80129bf0[k].def = &opkg->model[i];
        if (i == 0) {
            D_80129bf0[k].block = opkg;
        } else {
            D_80129bf0[k].block = NULL;
        }
    }

    if (compile) {
        func_8000227c(fileBlock);
    }
    func_8000227c(mat_list);
}
