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
extern void func_800188d0(Vec3f *);
extern void func_80018918(Vec3f *, Vec3f *);

extern u16 D_80128680[16];
extern u16 D_801286a0[16];

void func_8004b0f4(MeshObj *arg0, void *arg1, Vec3f *arg2) {
    Vec3f v10;
    Vec3f v20;
    Vec3f norm;
    Vec3f view;
    Vec3f refl;
    s32 i;
    s32 count;
    Poly *poly;

    (void)v20;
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
            Vtx8 *vtx = &arg0->verts[*vtxIdx];
            Vtx8 *nrm = &arg0->norms[*normIdx];
            f32 dot2;

            v10.x = vtx->x * 0.00390625f;
            v10.y = vtx->y * 0.00390625f;
            v10.z = vtx->z * 0.00390625f;
            func_80013e38(arg1, &v10, &view);

            view.x -= arg2->x;
            view.y -= arg2->y;
            view.z -= arg2->z;
            func_800188d0(&view);

            v10.x = nrm->x;
            v10.y = nrm->y;
            v10.z = nrm->z;
            func_80018918(&norm, &v10);

            dot2 = 2.0f * (norm.x * view.x + norm.y * view.y + norm.z * view.z);
            refl.x = view.x - dot2 * norm.x;
            refl.y = view.y - dot2 * norm.y;
            refl.z = view.z - dot2 * norm.z;
            func_800188d0(&refl);

            uv->u = (u16)(refl.x * 4096.0f);
            uv->v = (u16)(refl.z * 4096.0f);

            vtxIdx++;
            normIdx++;
            n--;
            uv++;
        }
        count--;
        poly = (Poly *)((u8 *)poly + ((poly->info >> 22) & 0xFC));
    }
}
