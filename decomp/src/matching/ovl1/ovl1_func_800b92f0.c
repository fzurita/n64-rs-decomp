/* @rodata_f32 0x3b800000=ovl1_D_80099ed8 0x3f800000=ovl1_D_80099edc 0x45800000=ovl1_D_80099ee0 0x4f000000=ovl1_D_80099ee4 */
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

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct S16Vec {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} S16Vec;

typedef struct UvPair {
    u16 u;
    u16 v;
} UvPair;

typedef struct PolyHdr {
    u32 flags;
    u32 layout;
} PolyHdr;

typedef struct PolyList {
    u8 pad00[8];
    PolyHdr *polys;
    s32 count;
} PolyList;

typedef struct MeshObj {
    u8 pad00[0x20];
    PolyList *polyList;
    S16Vec *verts;
    S16Vec *norms;
} MeshObj;

extern void func_80013e38(void *, Vec3 *, Vec3 *);
extern void func_80013ef4(void *, Vec3 *, Vec3 *);
extern void func_800188d0(Vec3 *);

extern u16 ovl1_D_800c1270[64];
extern Vec3 ovl1_D_800c1300[64];

void ovl1_func_800b92f0(MeshObj *obj, void *mtx, Vec3 *cam, f32 scale) {
    Vec3 tmp;
    Vec3 view;
    s32 i;
    s32 count;
    PolyHdr *poly;

    for (i = 0; i < 64; i++) {
        ovl1_D_800c1270[i] = 0xFFFF;
    }

    count = obj->polyList->count;
    poly = obj->polyList->polys;
    while (count > 0) {
        u32 layout = poly->layout;
        u32 flags = poly->flags;
        u16 *normIdx = (u16 *)((u8 *)poly + ((layout & 0xFC0) >> 4));
        u16 *vertIdx = (u16 *)((u8 *)poly + ((layout >> 16) & 0xFC));
        UvPair *uv = (UvPair *)((u8 *)poly + ((layout & 0x3F) * 4));

        if (flags & 4) {
            s32 n = (flags & 8) ? 3 : 2;
            while (n >= 0) {
                s32 slot;
                Vec3 *nrm;
                f32 dot2;
                i = *normIdx++;
                slot = i & 0x3F;
                nrm = &ovl1_D_800c1300[slot];

                if (ovl1_D_800c1270[slot] != i) {
                    S16Vec *srcN;
                    ovl1_D_800c1270[slot] = i;
                    srcN = &obj->norms[i];
                    tmp.x = (f32)srcN->x;
                    tmp.y = (f32)srcN->y;
                    tmp.z = (f32)srcN->z;
                    func_80013ef4(mtx, &tmp, nrm);
                    func_800188d0(nrm);
                }

                {
                    S16Vec *srcV = &obj->verts[*vertIdx++];
                    tmp.x = (f32)srcV->x * 0.00390625f;
                    tmp.y = (f32)srcV->y * 0.00390625f;
                    tmp.z = (f32)srcV->z * 0.00390625f;
                }
                func_80013e38(mtx, &tmp, &view);
                view.x -= cam->x;
                view.y -= cam->y;
                view.z -= cam->z;
                func_800188d0(&view);

                dot2 = 2.0f * (nrm->x * view.x + nrm->y * view.y + nrm->z * view.z);
                view.x -= dot2 * nrm->x;
                view.y -= dot2 * nrm->y;
                view.z -= dot2 * nrm->z;

                uv->u = (u16)((scale * (1.0f - view.x)) * 4096.0f);
                uv->v = (u16)((scale * (1.0f - view.z)) * 4096.0f);
                uv++;
                n--;
            }
        }
        poly = (PolyHdr *)((u8 *)poly + ((poly->layout >> 22) & 0xFC));
        count--;
    }
}
