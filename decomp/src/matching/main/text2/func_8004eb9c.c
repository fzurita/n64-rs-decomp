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
extern void *func_800020c0(u32, s32);
extern void func_80012900(void *);
extern void c_memcpy(void *, void *, u32);
extern DirEntry_8004eb9c D_80129bf0[];
extern u16 D_8012a080[25];
ModelInst_8004eb9c *func_8004eb9c(u8 *name) {
    s32 sum = 0;
    u8 *p = name;
    s32 e;
    while (*p != 0) {
        sum += *p++;
    }
    e = D_8012a080[sum % 25];
    while (e != 0xFFFF) {
        u8 *b = D_80129bf0[e].def->name;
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
        e = D_80129bf0[e].next;
    }
    if (e != 0xFFFF) {
        u8 *src = (u8 *)D_80129bf0[e].def->lod[0]->obj[0];
        ModelInst_8004eb9c *in = func_800020c0(((u32 *)src)[-1] + 0x58, 0);
        HalObj_8004eb9c *obj = &in->obj;
        c_memcpy(obj, src, ((u32 *)src)[-1]);
        in->def = D_80129bf0[e].def;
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
        func_80012900(obj);
        return in;
    }
    return NULL;
}
