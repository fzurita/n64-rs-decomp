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

extern void *func_800020c0(s32, s32);
extern void func_80012900(DrawNode *);
extern void c_memcpy(void *, void *, s32);

extern HashEntry D_80129bf0[];
extern u16 D_8012a080[25];
extern u8 *D_8012a0b8;
extern u8 D_8012a0c0[];
extern u8 D_8012a120;
extern s32 D_8012a124;

void *func_8004e714(u8 *arg0) {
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

    idx = D_8012a080[i % 25];
    while (idx != 0xFFFF) {
        u8 *name = D_80129bf0[idx].asset->name;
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
        idx = D_80129bf0[idx].next;
    }

    if (idx != 0xFFFF) {
        ModelAsset *asset = D_80129bf0[idx].asset;
        ModelTree *tree = asset->tree;
        void **drawSrc = asset->drawTable + 1;
        ModelInst *inst;
        InstNode *nodes;
        DrawNode *draws;

        if ((asset->flags & 1) && D_8012a120 != 0) {
            u8 freeIdx = --D_8012a120;
            inst = (ModelInst *)(D_8012a0b8 + D_8012a0c0[freeIdx] * 0xB4);
            inst->flags = 4;
            D_8012a124++;
        } else {
            s32 n = tree->numNodes * 0x4C;
            s32 m = tree->numDraws * 0x5C + 0xC;
            inst = func_800020c0(n + m, 0);
            inst->flags = 0;
        }

        D_80129bf0[idx].asset->refCount++;
        inst->asset = D_80129bf0[idx].asset;
        inst->pad4 = 0;
        inst->unkA = 0;
        inst->unkB = 0;

        nodes = (InstNode *)(inst + 1);
        draws = (DrawNode *)(nodes + tree->numNodes);

        for (idx = 0; idx < tree->numDraws; idx++) {
            draws[idx].flags = 4;
            func_80012900(&draws[idx]);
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
            if (((((u32)draws) << 1) & 1U) != 0) { func_80012900(draws); draws->flags = 4; }
        }
        return inst;
    }
    return NULL;
}
