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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vtx3s;

typedef struct {
    f32 m[12];
} Mat3x4;

typedef struct {
    void *next;
    void *prev;
    u32 *polys;
    u32 numPolys;
} HalMesh;

typedef struct {
    void *next;
    void *prev;
    void *src;
    s32 flags;
    s32 fog;
    s32 numVerts;
    s32 numNorms;
    s32 lights;
    HalMesh *prims;
    Vtx3s *verts;
    void *norms;
} HalObj;

typedef struct {
    HalObj *obj;
} NamedNode;

typedef struct {
    u32 flags;
    u32 offsets;
    u32 mat;
    s16 v0;
    s16 v1;
    s16 v2;
    s16 pad12;
    s16 uv0_u;
    s16 uv0_v;
    s16 uv1_u;
    s16 uv1_v;
    s16 uv2_u;
    s16 uv2_v;
    u8 rgba[4];
} RadarTri;

typedef struct {
    u8 image[0x800];
    s16 mat_flags;
    s16 mat_pad2;
    f32 mat_scaleU;
    f32 mat_scaleV;
    s32 mat_unk0C;
    s8 mat_unk10;
    s8 mat_pad11[3];
    char mat_name[0x10];
    void *tex_mip0;
    u8 tex_pad[0x1C];
    void *tex_pal;
    char *tex_name;
    s16 tex_w;
    s16 tex_h;
    s8 tex_mipCount;
    s8 tex_pad51;
    s16 tex_flags;
    u8 tex_pad54[4];
    u16 material;
    u16 dirMaterial;
    s16 cellX;
    s16 cellZ;
    Mat3x4 screenMtx;
    void *node_next;
    void *node_prev;
    void *node_parent;
    void *node_children;
    HalObj *node_objects;
    s32 node_unk14;
    u8 node_pad[0x34];
    HalObj obj;
    u8 obj_pad[0x30];
    HalMesh mesh;
    Vtx3s verts[11];
    Vtx3s ckpVerts[11];
    RadarTri tris[16];
    u8 blips[0x180];
    s16 numBlips;
    u8 padDBA[0xE];
    s16 marker;
    u16 padDCA;
    f32 markerFade;
    s8 hasCockpitRim;
    u8 padDD1[3];
} Radar;

extern char *strcpy(char *, const char *);
extern Radar *func_800020c0(s32, s32);
extern void func_80012900(HalObj *);
extern f32 func_80016e8c(f32, f32);
extern void func_80017e4c(Mat3x4 *, f32, f32, f32);
extern void func_800180f0(Mat3x4 *, f32, f32, f32);
extern f32 func_800188d0(Vec3f *);
extern u16 func_8001d284(void *, void *, s32);
extern f32 func_80025000(f32);
extern f32 func_8002b2e0(f32);
extern u16 func_8004ccd8(const char *, void *, s32);
extern void ovl0_func_800b5a60(Radar *, s32);
extern NamedNode *ovl0_func_800b8b04(const char *);

extern u8 ovl0_D_800fbbe8[];
extern u8 ovl0_D_800fbc18[];
extern u8 ovl0_D_800fbc48[];
extern Radar *ovl0_D_800fdbd0;
extern u32 ovl0_D_800fe60c;
extern s32 D_80121740;

Radar *ovl0_func_800b5d80(void **arg0, Mat3x4 **arg1) {
    Radar *r;
    s32 i;
    RadarTri *t;
    NamedNode *ckp;

    ovl0_D_800fdbd0 = r = func_800020c0(sizeof(Radar), 0);
    r->cellZ = 0;
    r->cellX = 0;
    for (i = 0; i < 0x20; i++) {
        ovl0_func_800b5a60(r, i);
    }

    r->mat_flags = 1;
    r->mat_unk10 = 1;
    r->mat_unk0C = 0;
    r->mat_scaleU = 0.2f;
    r->mat_scaleV = 1.0f;
    strcpy(r->mat_name, "radar_disp");
    r->tex_mip0 = r->image;
    if (ovl0_D_800fe60c & 0x200) {
        r->tex_pal = ovl0_D_800fbc18;
    } else {
        r->tex_pal = ovl0_D_800fbbe8;
    }
    if (D_80121740 == 0x14) {
        r->tex_pal = ovl0_D_800fbc48;
    }
    r->tex_mipCount = 1;
    r->tex_h = 0x40;
    r->tex_w = 0x40;
    r->tex_flags = 0x300;
    r->tex_name = r->mat_name;
    r->material = func_8001d284(&r->mat_flags, &r->tex_mip0, 0);
    r->dirMaterial = func_8004ccd8("ov/ov_rdir", NULL, 0);

    r->node_children = NULL;
    r->node_parent = NULL;
    r->node_prev = NULL;
    r->node_next = NULL;
    r->node_objects = &r->obj;
    r->node_unk14 = 0;

    r->obj.flags = 0x02770000;
    r->obj.numVerts = 0xB;
    r->obj.prims = &r->mesh;
    r->obj.prev = NULL;
    r->obj.next = NULL;
    r->obj.src = NULL;
    r->obj.lights = 0;
    r->obj.fog = 0;
    r->obj.numNorms = 0;
    r->obj.verts = r->verts;
    r->obj.norms = NULL;
    func_80012900(&r->obj);

    r->mesh.prev = NULL;
    r->mesh.next = NULL;
    r->mesh.polys = (u32 *)r->tris;
    r->mesh.numPolys = 8;

    t = r->tris;
    for (i = 0; i < 0x10; t++, i++) {
        t->flags = 4;
        t->offsets = 0x090C8005;
        t->mat = 0;
        t->flags |= 0x82;
        t->v0 = 10;
        t->v1 = i % 8;
        t->v2 = (i + 1) % 8;
        t->uv0_u = 0x800;
        t->uv0_v = 0x1000;
        t->uv1_u = 0;
        t->uv1_v = 0;
        t->uv2_u = 0x1000;
        t->uv2_v = 0;
        if (i >= 8) {
            t->mat = (u32)r->material << 16;
            t->rgba[0] = 0xFF;
            t->rgba[1] = 0xFF;
            t->rgba[2] = 0xFF;
            t->rgba[3] = 0xD2;
        } else {
            t->mat = (u32)r->dirMaterial << 16;
            t->rgba[0] = 0xFF;
            t->rgba[1] = 0x8F;
            t->rgba[2] = 0x20;
            t->rgba[3] = 0xFF;
        }
    }

    for (i = 0; i < 8; i++) {
        f32 ang = (f32)i * 3.1415927f * 2.0f / 8.0f - 0.3926991f;
        r->verts[i].x = (s16)(func_8002b2e0(ang) * 256.0f);
        r->verts[i].y = (s16)(-func_80025000(ang) * 256.0f);
        r->verts[i].z = 0;
    }
    r->verts[10].x = 0;
    r->verts[10].y = 0;
    r->verts[10].z = 0;

    ckp = ovl0_func_800b8b04("ckp_ra");
    if (ckp != NULL) {
        Vec3f dv;
        Vec3f avg;
        Vec3f diff;
        Vtx3s last;
        f32 angles[8];
        f32 bestD;
        u32 centre;
        u32 u;
        u32 count;
        HalMesh *mesh;
        u32 *p;

        r->hasCockpitRim = 1;
        avg.x = avg.y = avg.z = 0.0f;
        for (u = 0; u < 9; u++) {
            avg.x += (f32)ckp->obj->verts[u].x;
            avg.y += (f32)ckp->obj->verts[u].y;
            avg.z += (f32)ckp->obj->verts[u].z;
        }
        avg.x /= 9.0f;
        avg.y /= 9.0f;
        avg.z /= 9.0f;

        r->ckpVerts[10].x = ckp->obj->verts[0].x;
        r->ckpVerts[10].y = ckp->obj->verts[0].y;
        r->ckpVerts[10].z = ckp->obj->verts[0].z;
        diff.x = (f32)ckp->obj->verts[0].x - avg.x;
        diff.y = (f32)ckp->obj->verts[0].y - avg.y;
        diff.z = (f32)ckp->obj->verts[0].z - avg.z;
        bestD = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        centre = 0;
        for (u = 1; u < 9; u++) {
            f32 d;
            diff.x = (f32)ckp->obj->verts[u].x - avg.x;
            diff.y = (f32)ckp->obj->verts[u].y - avg.y;
            diff.z = (f32)ckp->obj->verts[u].z - avg.z;
            d = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
            if (d < bestD) {
                bestD = d;
                r->ckpVerts[10].x = ckp->obj->verts[u].x;
                r->ckpVerts[10].y = ckp->obj->verts[u].y;
                r->ckpVerts[10].z = ckp->obj->verts[u].z;
                centre = u;
            }
        }

        count = 0;
        for (u = 0; u < 9; u++) {
            if (u != centre) {
                f32 a;
                u32 at;
                u32 k;
                dv.x = (f32)(ckp->obj->verts[u].x - ckp->obj->verts[centre].x);
                dv.y = (f32)(ckp->obj->verts[u].y - ckp->obj->verts[centre].y);
                dv.z = 0.0f;
                func_800188d0(&dv);
                a = func_80016e8c(dv.x, -dv.y);
                for (at = 0; at < count; at++) {
                    if (a < angles[at]) {
                        break;
                    }
                }
                for (k = count; k != at; k--) {
                    r->ckpVerts[k] = r->ckpVerts[k - 1];
                    angles[k] = angles[k - 1];
                }
                r->ckpVerts[at] = ckp->obj->verts[u];
                angles[at] = a;
                count++;
            }
        }

        last = r->ckpVerts[count - 1];
        for (u = count - 1; u != 0; u--) {
            r->ckpVerts[u] = r->ckpVerts[u - 1];
        }
        r->ckpVerts[0] = last;

        mesh = ckp->obj->prims;
        p = mesh->polys;
        for (u = 0; u < mesh->numPolys; u++) {
            *p |= 0x100;
            p = (u32 *)((u8 *)p + ((p[1] & 0x3F000000) >> 0x16));
        }
    } else {
        r->hasCockpitRim = 0;
    }

    *arg0 = &r->node_next;
    *arg1 = &r->screenMtx;
    func_800180f0(&r->screenMtx, 0.2f, 0.2f, 0.2f);
    func_80017e4c(&r->screenMtx, 0.0f, -0.25f, 1.0f);
    r->numBlips = 0;
    r->marker = -1;
    r->markerFade = 2.0f;
    return r;
}
