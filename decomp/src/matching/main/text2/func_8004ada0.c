typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vtx8;

typedef struct {
    u16 u;
    u16 v;
} UV4;

typedef struct {
    u32 flags;
    u32 info;
} Poly;

typedef struct {
    u8 pad0[8];
    Poly *polys;
    s32 count;
} PolyList;

typedef struct {
    u8 pad0[0x20];
    PolyList *polyList;
    Vtx8 *verts;
    Vtx8 *norms;
} MeshObj;

extern void func_80013e38(void *, Vec3f *, Vec3f *);
extern void func_80013ef4(void *, Vec3f *, Vec3f *);
extern void func_800188d0(Vec3f *);

extern u16 D_80128680[16];
extern u16 D_801286a0[16];
extern Vec3f D_801286c0[16];
extern Vec3f D_80128780[16];

void func_8004ada0(MeshObj *arg0, void *arg1, Vec3f *arg2) {
    Vec3f tmp;
    s32 i;
    s32 count;
    Poly *poly;

    for (i = 0; i < 16; i++) {
        D_801286a0[i] = 0xFFFF;
        D_80128680[i] = 0xFFFF;
    }

    count = arg0->polyList->count;
    poly = arg0->polyList->polys;
    while (count > 0) {
        u32 info = poly->info;
        s32 n = 2;
        u16 *normIdx = (u16 *)((u8 *)poly + ((info & 0xFC0) >> 4));
        u16 *vtxIdx = (u16 *)((u8 *)poly + ((info >> 16) & 0xFC));
        UV4 *uv = (UV4 *)((u8 *)poly + ((info & 0x3F) << 2));

        if (poly->flags & 8) {
            n = 3;
        }
        while (n >= 0) {
            u32 ni = *normIdx++;
            s32 nslot = ni & 0xF;
            u32 vi;
            s32 vslot;
            Vec3f *nVec = &D_801286c0[nslot];
            Vec3f *vVec;

            if (D_80128680[nslot] != ni) {
                Vtx8 *nrm;
                D_80128680[nslot] = ni;
                nrm = &arg0->norms[ni];
                tmp.x = nrm->x;
                tmp.y = nrm->y;
                tmp.z = nrm->z;
                func_80013ef4(arg1, &tmp, nVec);
                func_800188d0(nVec);
            }

            vi = *vtxIdx++;
            vslot = vi & 0xF;
            vVec = &D_80128780[vslot];
            if (D_801286a0[vslot] != vi) {
                Vtx8 *vtx;
                D_801286a0[vslot] = vi;
                vtx = &arg0->verts[vi];
                tmp.x = vtx->x * 0.00390625f;
                tmp.y = vtx->y * 0.00390625f;
                tmp.z = vtx->z * 0.00390625f;
                func_80013e38(arg1, &tmp, vVec);
                vVec->x -= arg2->x;
                vVec->y -= arg2->y;
                vVec->z -= arg2->z;
                func_800188d0(vVec);
            }

            uv->u = (u16)((1.0f - vVec->x) * 4.0f * 4096.0f);
            uv->v = (u16)((1.0f - vVec->z) * 4.0f * 4096.0f);

            n--;
            uv++;
        }
        count--;
        poly = (Poly *)((u8 *)poly + ((poly->info >> 22) & 0xFC));
    }
}
