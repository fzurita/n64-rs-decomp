typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    f32 m[3][3];
    Vec3 t;
} HalMatrix;

typedef struct ModelNode {
    struct ModelNode *next;
    struct ModelNode *prev;
    struct ModelNode *parent;
    u8 pad[0x10];
    HalMatrix local;
} ModelNode;

typedef struct {
    u8 pad[0xC];
    ModelNode nodes[1];
} ModelInst;

typedef struct {
    u8 pad0[0x50];
    ModelInst *instance;
    u8 pad1[0x1C];
    Vec3 pos;
    u8 pad2[0xC];
    HalMatrix world;
    u8 pad3[0x84];
} CsSlot;

typedef struct {
    u8 pad[0x1F];
    u8 flags;
    u8 pad2[0x2C];
} CsObject;

typedef struct {
    u8 pad0[0x4A];
    u16 numObjects;
    u8 pad1[0x138C];
    CsObject objects[1];
} CsScript;

extern void func_80013c14(HalMatrix *, HalMatrix *, HalMatrix *);
extern void func_80017e0c(HalMatrix *);
extern CsSlot *ovl2_D_800a28e0;

void ovl2_func_8009a87c(CsScript *script) {
    s16 i;

    for (i = 0; i < script->numObjects; i++) {
        HalMatrix *mats[8];
        s16 n;
        ModelNode *node;
        s16 k;

        if (!(script->objects[i].flags & 0x80)) {
            ovl2_D_800a28e0[i].pos.x = 0.0f;
            ovl2_D_800a28e0[i].pos.y = 0.0f;
            ovl2_D_800a28e0[i].pos.z = 0.0f;
            func_80017e0c(&ovl2_D_800a28e0[i].world);
            continue;
        }
        node = ovl2_D_800a28e0[i].instance->nodes;
        for (n = 0; ; n++) {
            mats[n] = &node->local;
            if (node->parent == NULL) break;
            node = node->parent;
        }
        func_80017e0c(&ovl2_D_800a28e0[i].world);
        for (k = n; k >= 0; k--) {
            HalMatrix tmp = ovl2_D_800a28e0[i].world;
            func_80013c14(&tmp, mats[k], &ovl2_D_800a28e0[i].world);
        }
        ovl2_D_800a28e0[i].pos.x = ovl2_D_800a28e0[i].world.t.x;
        ovl2_D_800a28e0[i].pos.y = ovl2_D_800a28e0[i].world.t.y;
        ovl2_D_800a28e0[i].pos.z = ovl2_D_800a28e0[i].world.t.z;
    }
}
