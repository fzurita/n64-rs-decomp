/* @rodata_f32 0x3f800000=ovl2_D_8009629c */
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

typedef struct CsNode {
    struct CsNode *next;
    struct CsNode *prev;
    struct CsNode *parent;
    struct CsNode *child;
    u8 pad10[0xC];
    u8 local[0x30];
} CsNode;

typedef struct {
    f32 pad0[17];
    f32 sphereScale;
} ModelDef;

typedef struct {
    ModelDef *def;
    u8 pad4[8];
    CsNode nodes[1];
} ModelInst;

typedef struct {
    u8 pad0[0x1F];
    u8 flags;
    u8 pad20[0x2C];
} CsObject;

typedef struct {
    u8 pad0[0x4A];
    u16 numObjects;
    u8 pad4C[0x138C];
    CsObject objects[1];
} CsScript;

typedef struct {
    u8 hidden;
    u8 pad1;
    u8 craft;
    u8 flags;
    CsNode node;
    ModelInst *instance;
    void *simpleInst;
    s32 anim;
    u8 pad5C[4];
    void *craftFX;
    f32 scale;
    f32 animSpeed;
    void *shadow;
    u8 pos[0xC];
    u8 prevPos[0xC];
    u8 world[0x30];
    u8 padB8[0x4C];
    u8 glowsType;
    u8 pad105[0x37];
} CsSlot;

typedef struct {
    CsNode *root;
    u8 pad4[0x28];
    u8 matrix[0x30];
} HalView;

typedef struct {
    u8 pad0[0xC];
    f32 offsetX;
    f32 offsetZ;
} ShadowInfo;

extern u8 func_8001780c(HalView *, void *, void *, f32, s32 *);
extern f32 func_80017dc0(f32, f32);
extern void func_8004b780(void *, void *, f32);
extern void func_80051578(f32 *, void *);
extern void func_80060948(void *, HalView *, f32 *, void *);
extern void func_80066428(void *, ModelInst *, void *);
extern void func_800676e0(void *, ModelInst *, f32);
extern void func_8007aa48(s32, f32);
extern void func_8007aea8(s32);
extern void *ovl2_func_80098688(CsScript *, u8, void *, f32);
extern void ovl2_func_8009a87c(CsScript *);

extern ShadowInfo ovl2_D_800a148c[];
extern u8 ovl2_D_800a19a4[];
extern u8 ovl2_D_800a19e0[];
extern CsSlot *ovl2_D_800a28e0;
extern void *ovl2_D_800a29e8;

static inline void link_node(CsNode *node, CsNode *parent) {
    CsNode *cur;
    node->parent = parent;
    cur = parent->child;
    if (cur == NULL) {
        parent->child = node;
        node->prev = NULL;
        node->next = NULL;
    } else {
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = node;
        node->prev = cur;
    }
}

static inline void unlink_node(CsNode **root, CsNode *node) {
    CsNode *cur = *root;
    if (cur == node) {
        *root = node->next;
        return;
    }
    while (cur != NULL) {
        if (cur == node) {
            if (cur->prev != NULL) {
                cur->prev->next = cur->next;
            }
            if (cur->next != NULL) {
                cur->next->prev = cur->prev;
            }
            return;
        }
        cur = cur->next;
    }
    if (node->parent->child == node) {
        node->parent->child = node->next;
        return;
    }
    cur = node->parent->child;
    while (cur != NULL) {
        if (cur == node) {
            if (cur->prev != NULL) {
                cur->prev->next = cur->next;
            }
            if (cur->next != NULL) {
                cur->next->prev = cur->prev;
            }
            return;
        }
        cur = cur->next;
    }
}

void ovl2_func_800993f0(HalView *view, CsScript *script, f32 dt, f32 glowDt) {
    u32 i;
    f32 frame[12];
    s32 depth;

    for (i = 0; i < script->numObjects; i++) {
        u8 f = script->objects[i].flags & 0x80;
        if (f == 0x80) {
            ovl2_func_80098688(script, (u8)i, ovl2_D_800a28e0[i].instance->nodes[0].local, dt);
        } else {
            ovl2_func_80098688(script, (u8)i, ovl2_D_800a28e0[i].node.local, dt);
        }
    }
    ovl2_func_8009a87c(script);
    if (((u32)view << 1) & 1U) { view->root = (CsNode *)((u32)view->root ^ (u32)view); }
    for (i = 0; i < script->numObjects; i++) {
        ModelInst *inst = ovl2_D_800a28e0[i].instance;
        if (inst != NULL) {
            inst->nodes[0].prev = NULL;
            inst->nodes[0].next = NULL;
            inst->nodes[0].parent = NULL;
        } else {
            ovl2_D_800a28e0[i].node.child = NULL;
            ovl2_D_800a28e0[i].node.prev = NULL;
            ovl2_D_800a28e0[i].node.next = NULL;
            ovl2_D_800a28e0[i].node.parent = NULL;
        }
    }
    for (i = 0; i < script->numObjects; i++) {
        u8 rec = script->objects[i].flags;
        if (rec & 0x80) {
            if ((rec & 0x3F) == 0x3F) {
                CsNode *n = &ovl2_D_800a28e0[i].instance->nodes[0];
                CsNode *oldRoot = view->root;
                n->next = oldRoot;
                if (oldRoot != NULL) {
                    ovl2_D_800a28e0[i].instance->nodes[0].next->prev = &ovl2_D_800a28e0[i].instance->nodes[0];
                }
                ovl2_D_800a28e0[i].instance->nodes[0].prev = NULL;
                view->root = &ovl2_D_800a28e0[i].instance->nodes[0];
            } else {
                link_node(&ovl2_D_800a28e0[i].instance->nodes[0], &ovl2_D_800a28e0[rec & 0x3F].node);
            }
            if ((ovl2_D_800a28e0[i].flags & 4) && ovl2_D_800a28e0[i].hidden == 0) {
                func_80051578(frame, ovl2_D_800a28e0[i].world);
                frame[0] += ovl2_D_800a148c[ovl2_D_800a28e0[i].craft].offsetX;
                frame[2] += ovl2_D_800a148c[ovl2_D_800a28e0[i].craft].offsetZ;
                func_80060948(ovl2_D_800a19a4, view, frame, ovl2_D_800a28e0[i].shadow);
            }
        } else {
            if ((rec & 0x3F) == 0x3F) {
                CsNode *n = &((CsSlot *)((u32)(i * sizeof(CsSlot)) + (u32)ovl2_D_800a28e0))->node;
                n->next = view->root;
                if (n->next != NULL) {
                    n->next->prev = n;
                }
                {
                    CsNode *n2 = &((CsSlot *)((u32)(i * sizeof(CsSlot)) + (u32)ovl2_D_800a28e0))->node;
                    n2->prev = NULL;
                    view->root = n2;
                }
            } else {
                link_node(&ovl2_D_800a28e0[i].node, &ovl2_D_800a28e0[rec & 0x3F].node);
            }
        }
    }
    for (i = 0; i < script->numObjects; i++) {
        if (script->objects[i].flags & 0x80) {
            CsSlot *sl = (CsSlot *)((u32)(i * sizeof(CsSlot)) + (u32)ovl2_D_800a28e0);
            if (!func_8001780c(view, view->matrix, sl->pos,
                               sl->instance->def->sphereScale * sl->scale, &depth) ||
                ovl2_D_800a28e0[i].hidden != 0) {
                unlink_node(&view->root, &ovl2_D_800a28e0[i].instance->nodes[0]);
            } else {
                if (ovl2_D_800a28e0[i].anim != 0xFFFF) {
                    func_8007aa48(ovl2_D_800a28e0[i].anim, func_80017dc0(dt * ovl2_D_800a28e0[i].animSpeed, 1.0f));
                    func_8007aea8(ovl2_D_800a28e0[i].anim);
                }
                if (ovl2_D_800a28e0[i].flags & 1) {
                    func_8004b780(ovl2_D_800a28e0[i].craftFX, ovl2_D_800a29e8, 6.0f);
                }
                if (ovl2_D_800a28e0[i].simpleInst == NULL) {
                    u8 *glows = &ovl2_D_800a28e0[i].glowsType;
                    if (*glows != 0xFF) {
                        func_800676e0(glows, ovl2_D_800a28e0[i].instance, glowDt);
                        func_80066428(&ovl2_D_800a28e0[i].glowsType, ovl2_D_800a28e0[i].instance, ovl2_D_800a19e0);
                    }
                }
            }
        }
    }
}
