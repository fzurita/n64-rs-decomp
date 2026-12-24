/* @rodata_f32 0x3b800000=ovl2_D_80096b20 0x3f800000=ovl2_D_80096b24 0x45800000=ovl2_D_80096b28 0x4f000000=ovl2_D_80096b2c */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad0[8];
    u32 *polys;
    s32 numPolys;
} HalMesh;

typedef struct {
    u8 pad0[0x20];
    HalMesh *prims;
    void *verts;
    void *normals;
} HalObject;

extern void func_80013e38(void *, Vec3 *, Vec3 *);
extern void func_80013ef4(void *, Vec3 *, Vec3 *);
extern void func_800188d0(Vec3 *);

extern u16 ovl2_D_800a2b00[0x40];
extern Vec3 ovl2_D_800a2b80[0x40];

void ovl2_func_8009ebd8(HalObject *a, void *m, f32 *p, f32 scale) {
    s32 i;
    HalMesh *mesh;
    u32 *dl;
    s32 count;

    for (i = 0; i < 0x40; i++) {
        ovl2_D_800a2b00[i] = 0xFFFF;
    }
    mesh = a->prims;
    dl = mesh->polys;
    count = mesh->numPolys;
    while (count > 0) {
        u32 info = dl[1];
        u16 *vidx = (u16 *)((u8 *)dl + ((info & 0xFC0) >> 4));
        u16 *nidx = (u16 *)((u8 *)dl + ((info & 0xFC0000) >> 16));
        s16 *uv = (s16 *)(dl + (info & 0x3F));
        if (dl[0] & 4) {
            s32 k = (dl[0] & 8) ? 3 : 2;
            while (k >= 0) {
                s32 slot;
                Vec3 *out;
                Vec3 in;
                Vec3 t;
                f32 d;
                i = *vidx++;
                slot = i & 0x3F;
                out = &ovl2_D_800a2b80[slot];

                if (ovl2_D_800a2b00[slot] != i) {
                    s16 *vp;
                    ovl2_D_800a2b00[slot] = i;
                    vp = (s16 *)((u8 *)a->normals + i * 8);
                    in.x = (f32)vp[0];
                    in.y = (f32)vp[1];
                    in.z = (f32)vp[2];
                    func_80013ef4(m, &in, out);
                    func_800188d0(out);
                }
                {
                    s16 *np = (s16 *)((u8 *)a->verts + (*nidx++) * 8);
                    in.x = (f32)np[0] / 256.0f;
                    in.y = (f32)np[1] / 256.0f;
                    in.z = (f32)np[2] / 256.0f;
                }
                func_80013e38(m, &in, &t);
                t.x -= p[0];
                t.y -= p[1];
                t.z -= p[2];
                func_800188d0(&t);
                d = 2.0f * (out->x * t.x + out->y * t.y + out->z * t.z);
                t.x -= d * out->x;
                t.y -= d * out->y;
                t.z -= d * out->z;
                uv[0] = (u32)(scale * (1.0f - t.x) * 4096.0f);
                uv[1] = (u32)(scale * (1.0f - t.z) * 4096.0f);
                uv += 2;
                k--;
            }
        }
        count--;
        dl = (u32 *)((u8 *)dl + ((dl[1] & 0x3F000000) >> 0x16));
    }
}
