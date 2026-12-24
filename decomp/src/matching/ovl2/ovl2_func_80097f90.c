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
    s32 count;
    void *rects;
} ClearRectList;

typedef struct {
    void *next;
    void *prev;
    void *source;
    u32 flags;
    void *lights;
    s32 numVerts;
    s32 numNormals;
    s32 unk_1c;
    void *prims;
} HalObject;

typedef struct {
    void *next;
    void *prev;
    void *parent;
    void *children;
    HalObject *objects;
    s32 unk_14;
    s32 unk_18;
    u8 local[0x40];
} HalNode;

typedef struct {
    void *view;
    void **drawList[4];
    ClearRectList *clear;
    Vec3 camPos;
    u8 pad_24[0x24];
    HalObject *overlay;
} DrawMsgArgs;

typedef struct {
    void *root;
} HalView;

extern s32 func_80012900(HalObject *);
extern s32 func_800180b0(void *, f32, f32, f32);
extern void func_80051578(void *, void *);
extern void *ovl2_D_800a19a0[4];
extern ClearRectList ovl2_D_800a19b0;
extern s32 ovl2_D_800a19c0[];
extern DrawMsgArgs ovl2_D_800a19e0;
extern HalObject ovl2_D_800a1a30;
extern HalNode ovl2_D_800a1a90;

void ovl2_func_80097f90(HalView *view, void *m) {
    u8 i;
    HalNode *node;
    HalObject *obj;

    view->root = NULL;
    for (i = 0; i < 4; i++) {
        ovl2_D_800a19a0[i] = NULL;
    }
    ovl2_D_800a19e0.view = view;
    ovl2_D_800a19e0.drawList[0] = &ovl2_D_800a19a0[0];
    ovl2_D_800a19e0.drawList[1] = &ovl2_D_800a19a0[1];
    ovl2_D_800a19e0.drawList[2] = &ovl2_D_800a19a0[2];
    ovl2_D_800a19e0.drawList[3] = &ovl2_D_800a19a0[3];
    ovl2_D_800a19e0.clear = &ovl2_D_800a19b0;
    ovl2_D_800a19e0.overlay = &ovl2_D_800a1a30;
    ovl2_D_800a19b0.count = 0;
    ovl2_D_800a19b0.rects = ovl2_D_800a19c0;
    func_80051578(&ovl2_D_800a19e0.camPos, m);
    node = &ovl2_D_800a1a90;
    node->children = NULL;
    node->parent = NULL;
    node->prev = NULL;
    node->next = NULL;
    node->unk_14 = 0;
    node->objects = &ovl2_D_800a1a30;
    func_800180b0(node->local, ovl2_D_800a19e0.camPos.x, ovl2_D_800a19e0.camPos.y, ovl2_D_800a19e0.camPos.z);
    obj = &ovl2_D_800a1a30;
    obj->source = NULL;
    obj->prev = NULL;
    obj->next = NULL;
    obj->flags = 0x49000000;
    obj->lights = NULL;
    obj->numNormals = 0;
    obj->numVerts = 0;
    obj->prims = NULL;
    func_80012900(obj);
}
