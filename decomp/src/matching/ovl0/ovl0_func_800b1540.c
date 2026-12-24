typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
} Vert8;

typedef struct {
    u8 pad0[8];
    void *f8;
} SubObj;

typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x20 - 0x10];
    SubObj *sub;
    Vert8 *verts;
} MeshObj;

typedef struct {
    MeshObj *mesh;
} Holder;

typedef struct {
    u8 pad0[0x20];
    u32 f20;
    u32 f24;
    u32 f28;
    s16 c0;
    s16 c1;
    s16 c2;
    s16 c3;
    s16 uv[8];
} QuadInfo;

void ovl0_func_800b1540(QuadInfo *arg0, Holder *arg1, u8 arg2) {
    Vert8 *verts;
    u32 best;
    u32 i;

    arg1->mesh->flags &= ~8U;
    arg1->mesh->flags |= 0x20000U;
    arg0->f20 = 0xC;
    arg0->f24 = 0x0A0C9005U;
    arg0->f28 = 0;

    verts = arg1->mesh->verts;

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x <= verts[best].x && verts[i].y <= verts[best].y) {
            best = i;
        }
    }
    arg0->c0 = best;

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x >= verts[best].x && verts[i].y <= verts[best].y) {
            best = i;
        }
    }
    arg0->c1 = best;

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x >= verts[best].x && verts[i].y >= verts[best].y) {
            best = i;
        }
    }
    arg0->c2 = best;

    best = 0;
    for (i = 1; i < 4; i++) {
        if (verts[i].x <= verts[best].x && verts[i].y >= verts[best].y) {
            best = i;
        }
    }
    arg0->c3 = best;

    arg0->uv[0] = 0;
    arg0->uv[1] = 0;
    arg0->uv[2] = 0x1000;
    arg0->uv[3] = 0;
    arg0->uv[4] = 0x1000;
    arg0->uv[5] = 0x1000;
    arg0->uv[6] = 0;
    arg0->uv[7] = 0x1000;

    arg0->f20 |= 0x180;
    if (arg2 != 0) {
        arg0->f20 |= 2;
    }
    arg1->mesh->sub->f8 = &arg0->f20;
}
