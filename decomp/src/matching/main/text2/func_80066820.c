#include "types.h"

typedef struct {
    u32 flags;
    u32 offsets;
    u16 material;
    u16 pad_0x0a;
    u8 pad_0x0c[8];
    s16 uv[4][2];
    u8 rgba[4][4];
} SfxTrailQuad;

typedef struct {
    void *next;
    void *prev;
    void *parent;
    void *children;
    void *objects;
    u32 unk_14;
    u8 pad_0x18[4];
    u8 local[0x30];
    void *obj_prev;
    void *obj_next;
    void *obj_source;
    u32 obj_flags;
    u32 obj_fogDist;
    void *obj_lights;
    u32 obj_numVerts;
    u32 obj_numNormals;
    void *obj_prims;
    void *obj_verts;
    void *obj_normals;
    u8 pad_0x78[0x30];
    void *mesh_prev;
    void *mesh_next;
    SfxTrailQuad *mesh_polys;
    u32 mesh_numPolys;
    SfxTrailQuad quads[7];
} SfxTrailBody;

typedef struct {
    char *name;
    u32 glows;
} GlowModelEntry;

typedef struct {
    u8 pad_0x00[0x18];
    u32 glowFlags;
} ModelRoot;

typedef struct {
    u8 pad_0x00[0x10];
    ModelRoot *root;
} ModelDef;

typedef struct {
    ModelDef *def;
} ModelInst;

extern SfxTrailBody D_8012b210;
extern u16 *D_801217d8;
extern u32 D_8012b434;
extern GlowModelEntry D_80093e1c[];
extern u8 D_80121733;
extern s32 D_80121740;
extern u8 D_8012b438;
extern u8 *D_8012b43c;
extern void *D_8012b440;

extern void func_8004dcec(char *, void *, s32, s32);
extern void func_80017e0c(void *);
extern void func_80012900(void *);
extern u8 func_8004e608(char *);
extern ModelInst *func_8004e714(char *);
extern void func_8004f000(ModelInst *);
extern void *func_800020c0(s32, s32);

void func_80066820(void) {
    SfxTrailQuad *q;
    u16 tex;
    s32 i;
    s32 j;

    func_8004dcec("gnrc_stuff/sfx", NULL, 0, 0);
    D_8012b210.next = D_8012b210.prev = D_8012b210.parent = D_8012b210.children = NULL;
    D_8012b210.objects = &D_8012b210.obj_prev;
    D_8012b210.unk_14 = 0;
    func_80017e0c(D_8012b210.local);

    D_8012b210.obj_prev = D_8012b210.obj_next = NULL;
    D_8012b210.obj_source = NULL;
    D_8012b210.obj_flags = 0x100000;
    D_8012b210.obj_fogDist = D_8012b210.obj_numNormals = 0;
    D_8012b210.obj_lights = NULL;
    D_8012b210.obj_numVerts = 0;
    D_8012b210.obj_prims = &D_8012b210.mesh_prev;
    D_8012b210.obj_verts = NULL;
    D_8012b210.obj_normals = NULL;
    func_80012900(&D_8012b210.obj_prev);

    D_8012b210.mesh_prev = D_8012b210.mesh_next = NULL;
    D_8012b210.mesh_polys = D_8012b210.quads;
    D_8012b210.mesh_numPolys = 0;

    q = D_8012b210.quads;
    tex = D_801217d8[0x22 / 2];
    for (i = 0; i < 7; i++) {
        q->flags = 0x9E;
        q->offsets = 0x0d0c9005;
        *(u32 *)&q->material = (u32)tex << 16;
        q->uv[0][1] = q->uv[1][1] = ((7 - i) << 12) / 7;
        q->uv[2][1] = q->uv[3][1] = ((7 - i - 1) << 12) / 7;
        q->uv[0][0] = q->uv[3][0] = 0;
        q->uv[1][0] = q->uv[2][0] = 0x1000;
        q->rgba[0][0] = 0xFF;
        q->rgba[0][1] = 0xFF;
        q->rgba[0][2] = 0xFF;
        q->rgba[0][3] = 0xFF;
        q->rgba[1][0] = 0xFF;
        q->rgba[1][1] = 0xFF;
        q->rgba[1][2] = 0xFF;
        q->rgba[1][3] = 0xFF;
        q->rgba[2][0] = 0xFF;
        q->rgba[2][1] = 0xFF;
        q->rgba[2][2] = 0xFF;
        q->rgba[2][3] = 0xFF;
        q->rgba[3][0] = 0xFF;
        q->rgba[3][1] = 0xFF;
        q->rgba[3][2] = 0xFF;
        q->rgba[3][3] = 0xFF;
        q++;
    }

    D_8012b434 = 0;
    for (j = 0; D_80093e1c[j].name != NULL; j++) {
        if (func_8004e608(D_80093e1c[j].name)) {
            ModelInst *mi = func_8004e714(D_80093e1c[j].name);
            mi->def->root->glowFlags |= D_80093e1c[j].glows;
            func_8004f000(mi);
        }
    }

    if (D_80121733 != 0) {
        D_8012b438 = 0xFF;
    } else {
        switch (D_80121740) {
            case 0:
            case 4:
            case 9:
            case 10:
                D_8012b438 = 0xAA;
                break;
            default:
                D_8012b438 = 0;
                break;
        }
    }

    if (D_8012b438 != 0) {
        D_8012b43c = (u8 *)func_800020c0(D_8012b438, 0);
        D_8012b440 = func_800020c0(D_8012b438 * 0x30, 0);
        for (i = 0; i < D_8012b438; i++) {
            D_8012b43c[i] = (u8)i;
        }
    }
}
