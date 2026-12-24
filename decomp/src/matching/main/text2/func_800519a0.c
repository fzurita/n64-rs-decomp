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
    void *next;
    void *prev;
    void *parent;
    void *children;
    void *objects;
    s32 unk14;
    u8 pad18[0x34];
} HalNode;

typedef struct {
    void *next;
    void *prev;
    void *source;
    u32 flags;
    f32 fogDist;
    u32 numVerts;
    void *lights;
    u32 numNormals;
    void *prims;
    void *verts;
    void *normals;
    u8 pad2C[0x30];
} HalObject;

typedef struct {
    void *next;
    void *prev;
    void *polys;
    s32 numPolys;
} HalMesh;

typedef struct {
    u32 flags;
    u32 word1;
    u32 material;
    u16 v[4];
    u16 uv[4][2];
    u8 rgba[4];
} CloudQuad;

typedef struct {
    f32 height;
    f32 speed;
    f32 offX;
    f32 offZ;
    f32 lastX;
    f32 lastZ;
    u8 cells[16];
    u8 pad28[0x10];
} CloudLayer;

typedef struct {
    HalNode nodes[50];
    HalObject objs[50];
    HalObject shapes[14];
    HalMesh meshes[14];
    CloudQuad quads[14];
    u8 pad28E8[0x25C];
    u16 *c_mat;
    u8 unk2B48[50];
    u8 freeNodes[50];
    s8 numFree;
    u8 pad2BAD[3];
    CloudLayer layers[4];
} CloudVars;

typedef struct {
    u8 pad0[0xF00];
    CloudVars *clouds;
} SkyVars;

extern void *func_800020c0(s32, s32);
extern void func_80012900(HalObject *);
extern u16 *func_8004c6f0(const char *, void *, void *, s32, s32);

extern s32 D_80092d90;

static inline void InitMesh(HalMesh *m, void *polys, s32 n) {
    m->prev = NULL;
    m->next = NULL;
    m->polys = polys;
    m->numPolys = n;
}

void func_800519a0(SkyVars *arg0) {
    CloudVars *cv = func_800020c0(sizeof(CloudVars), 0);
    s32 i;
    s32 l;

    arg0->clouds = cv;
    cv->c_mat = func_8004c6f0("gnrc_stuff/tl_clouds", NULL, NULL, 0, 0);

    for (i = 0; i < 50; i++) {
        cv->nodes[i].children = NULL;
        cv->nodes[i].parent = NULL;
        cv->nodes[i].prev = NULL;
        cv->nodes[i].next = NULL;
        cv->nodes[i].objects = &cv->objs[i];
        cv->nodes[i].unk14 = 0;
        cv->objs[i].prev = NULL;
        cv->objs[i].next = NULL;
        cv->objs[i].source = NULL;
        cv->objs[i].flags = 4;
        cv->objs[i].numNormals = 0;
        cv->objs[i].fogDist = 0.0f;
        cv->objs[i].numVerts = 4;
        cv->objs[i].lights = NULL;
        cv->objs[i].prims = NULL;
        cv->objs[i].verts = &D_80092d90;
        cv->objs[i].normals = NULL;
        func_80012900(&cv->objs[i]);
        cv->freeNodes[i] = (u8)i;
        cv->unk2B48[i] = 0xFF;
    }

    {
    CloudQuad *q;
    for (i = 0, q = cv->quads; i < 14; i++, q++) {
        cv->objs[i].prev = NULL;
        cv->shapes[i].next = NULL;
        cv->shapes[i].source = NULL;
        cv->shapes[i].flags = 0x02970008;
        cv->shapes[i].numNormals = 0;
        cv->shapes[i].fogDist = 0.0f;
        cv->shapes[i].numVerts = 4;
        cv->shapes[i].lights = NULL;
        cv->shapes[i].prims = &cv->meshes[i];
        cv->shapes[i].verts = &D_80092d90;
        cv->shapes[i].normals = NULL;
        func_80012900(&cv->shapes[i]);
        cv->meshes[i].prev = NULL;
        cv->meshes[i].next = NULL;
        cv->meshes[i].polys = &cv->quads[i];
        cv->meshes[i].numPolys = 1;
        (&cv->quads[i])->flags = 0xC;
        (&cv->quads[i])->word1 = 0x0A0C9005;
        (&cv->quads[i])->material = 0;
        q->flags |= 0x82;
        q->material = (u32)cv->c_mat[i % 7] << 16;
        q->v[0] = 0;
        q->v[3] = 1;
        q->v[2] = 2;
        q->v[1] = 3;
        q->uv[0][0] = 0;
        q->uv[0][1] = 0;
        q->uv[3][0] = 0x1000;
        q->uv[3][1] = 0;
        q->uv[2][0] = 0x1000;
        q->uv[2][1] = 0x1000;
        q->uv[1][0] = 0;
        q->uv[1][1] = 0x1000;
        if (i < 7) {
            q->rgba[0] = 0xC3;
            q->rgba[1] = 0xA3;
            q->rgba[2] = 0x77;
        } else {
            q->rgba[0] = 0xB6;
            q->rgba[1] = 0x8C;
            q->rgba[2] = 0x57;
        }
        q->rgba[3] = 0xFF;
    }
    }

    for (l = 0; l < 4; l++) {
        CloudLayer *layer = &cv->layers[l];
        layer->height = (l == 0) ? 5.0f : ((l == 1) ? -5.0f : ((l == 2) ? 15.0f : -15.0f));
        layer->speed = (l == 0 || l == 1) ? 1.0f : 0.5f;
        layer->lastX = layer->lastZ = layer->offX = layer->offZ = 0.0f;
        for (i = 0; i < 16; i++) {
            layer->cells[i] = 0xFF;
        }
    }
    cv->numFree = 49;
}
