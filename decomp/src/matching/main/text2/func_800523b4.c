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
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SkyVert;

typedef struct {
    u32 pad0;
    u32 pad4;
    u32 *polys;
    u32 numPolys;
} HalMesh;

typedef struct {
    void *next;
    void *prev;
    u32 pad8;
    u32 flags;
    u32 pad10;
    u32 numVerts;
    u32 pad18;
    f32 fogDist;
    HalMesh *prims;
    SkyVert *verts;
    u8 pad28[0x34];
} HalObject;

typedef struct {
    u8 pad0[0x10];
    HalObject *objects;
} HalNode;

typedef struct {
    u8 pad0[0x10];
    HalNode *root;
} ModelDef;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;

typedef struct {
    u32 flags;
    u32 word1;
    u32 material;
    u16 v[4];
    Color4 rgba[4];
} SkyQuad;

typedef struct {
    u8 pad0[0x10];
    f32 horizonY;
    f32 horizonR;
    u32 pad18;
    HalObject seg[16];
    HalMesh mesh[16];
    SkyQuad strips[30];
    SkyVert stripVerts[30][4];
} SkyVars;

extern void *func_800020c0(u32, s32);
extern void func_8000227c(void *);
extern void func_80012900(HalObject *);
extern void c_memcpy(void *, void *, u32);
extern f32 func_80016e8c(f32, f32);
extern void func_8001cda4(const char *);
extern ModelDef *func_8004f3b0(const char *);
extern u32 func_8005ff38(void);
extern u32 func_8005ff64(void);
extern void func_8006004c(Color4 *);
extern s32 func_80060084(void);
extern int abs(int);

extern s32 D_80121740;
extern Color4 D_801279e8;

void func_800523b4(SkyVars *arg0) {
    u16 *pie_faces[16];
    u16 count[16];
    SkyVert mid;
    Color4 horizonColor;
    ModelDef *def;
    u8 *nf;
    u32 domeFlags;
    u32 stripFlags;
    s32 maxY = -20000;
    s32 maxX = -20000;
    HalMesh *mesh;
    SkyVert *verts;
    s32 i;
    s32 j;
    s32 k;
    u32 *poly;
    u16 *idx;
    u16 ofs;
    s32 n;

    domeFlags = func_8005ff38() | 0x3D0008;
    stripFlags = func_8005ff64() | 0x3D0008;
    func_8006004c(&horizonColor);
    def = func_8004f3b0("sky");
    mesh = def->root->objects->prims;
    verts = def->root->objects->verts;
    func_8001cda4("sky_horizon");

    for (i = 0; i < 16; i++) {
        pie_faces[i] = func_800020c0(mesh->numPolys * 2, 0);
        count[i] = 0;
    }

    poly = mesh->polys;
    for (i = 0; i < mesh->numPolys; i++) {
        idx = (u16 *)((u8 *)poly + ((poly[1] & 0xFC0000) >> 16));
        if (poly[0] & 8) {
            for (j = 0; j < 4; j++) {
                if (verts[idx[j]].y > maxY) {
                    maxY = verts[idx[j]].y;
                }
                if (verts[idx[j]].x > maxX) {
                    maxX = verts[idx[j]].x;
                }
            }
        }
        poly = (u32 *)((u8 *)poly + ((poly[1] & 0x3F000000) >> 22));
    }

    ofs = 0;
    n = 0;
    arg0->horizonY = (f32)maxY * 0.00390625f;
    arg0->horizonR = (f32)maxX * 0.00390625f;

    poly = mesh->polys;
    for (i = 0; i < mesh->numPolys; i++) {
        idx = (u16 *)((u8 *)poly + ((poly[1] & 0xFC0000) >> 16));
        mid.x = verts[idx[0]].x + ((verts[idx[1]].x + verts[idx[2]].x) - verts[idx[0]].x * 2) / 2;
        mid.z = verts[idx[0]].z + ((verts[idx[1]].z + verts[idx[2]].z) - verts[idx[0]].z * 2) / 2;
        j = (s32)(func_80016e8c((f32)mid.x, (f32)mid.z) / 0.7853982f) & 7;
        pie_faces[j][count[j]] = ofs;
        count[j]++;
        if ((poly[0] & 8) && n < 30) {
            for (k = 0; k < 4; k++) {
                if (abs(maxY - verts[idx[k]].y) < 10) {
                    pie_faces[j + 8][count[j + 8]] = ofs;
                    n++;
                    count[j + 8]++;
                    break;
                }
            }
        }
        ofs += (poly[1] & 0x3F000000) >> 22;
        poly = (u32 *)((u8 *)poly + ((poly[1] & 0x3F000000) >> 22));
    }

    nf = func_800020c0(ofs, 0);
    c_memcpy(nf, mesh->polys, ofs);
    maxX = func_80060084();

    n = 0;
    poly = mesh->polys;
    for (i = 0; i < 16; i++) {
        c_memcpy(&arg0->seg[i], def->root->objects, sizeof(HalObject));
        arg0->seg[i].next = NULL;
        arg0->seg[i].prev = NULL;
        if (i < 8) {
            arg0->seg[i].flags = domeFlags;
        } else {
            arg0->seg[i].flags = stripFlags;
        }
        arg0->seg[i].prims = &arg0->mesh[i];
        arg0->seg[i].fogDist = 1.0f;
        func_80012900(&arg0->seg[i]);
        arg0->mesh[i].pad0 = 0;
        arg0->mesh[i].pad4 = 0;
        arg0->mesh[i].polys = poly;
        arg0->mesh[i].numPolys = count[i];

        if (i < 8) {
            for (j = 0; j < count[i]; j++) {
                u32 *src = (u32 *)(nf + pie_faces[i][j]);
                c_memcpy(poly, src, (src[1] & 0x3F000000) >> 22);
                poly = (u32 *)((u8 *)poly + ((poly[1] & 0x3F000000) >> 22));
            }
        } else {
            SkyVert *v;
            if (D_80121740 != 10) {
                arg0->mesh[i].polys = (u32 *)&arg0->strips[n];
                arg0->mesh[i].numPolys = count[i];
                v = arg0->stripVerts[n];
                arg0->seg[i].verts = v;
                for (j = 0; j < count[i]; v += 4, j++, n++) {
                    poly = (u32 *)(nf + pie_faces[i][j]);
                    idx = (u16 *)((u8 *)poly + ((poly[1] & 0xFC0000) >> 16));
                    poly = (u32 *)&arg0->strips[n];
                    ((SkyQuad *)poly)->flags = 0x18;
                    ((SkyQuad *)poly)->word1 = 0x090C5000;
                    ((SkyQuad *)poly)->flags |= 0x80;
                    ((SkyQuad *)poly)->material = 0;
                    ((SkyQuad *)poly)->rgba[0] = D_801279e8;
                    ((SkyQuad *)poly)->rgba[1] = D_801279e8;
                    ((SkyQuad *)poly)->rgba[2] = horizonColor;
                    ((SkyQuad *)poly)->rgba[3] = horizonColor;
                    ((SkyQuad *)poly)->v[0] = j * 4 + 3;
                    ((SkyQuad *)poly)->v[1] = j * 4 + 2;
                    ((SkyQuad *)poly)->v[2] = j * 4 + 1;
                    ((SkyQuad *)poly)->v[3] = j * 4;
                    for (k = 0; k < 4; k++) {
                        if (abs(maxY - verts[idx[k]].y) < 10) {
                            v[3] = verts[idx[k]];
                            v[0] = v[3];
                            v[2] = verts[idx[k + 1]];
                            v[1] = v[2];
                            v[2].y += maxX;
                            v[3].y += maxX;
                            break;
                        }
                    }
                }
                arg0->seg[i].numVerts = j * 4;
            } else {
                arg0->mesh[i].polys = (u32 *)&arg0->strips[n];
                arg0->mesh[i].numPolys = 0;
                v = arg0->stripVerts[n];
                arg0->seg[i].verts = v;
            }
        }
    }

    func_8000227c(nf);
    for (i = 0; i < 16; i++) {
        func_8000227c(pie_faces[i]);
    }
}
