#include "types.h"
#include "f5_fpu_intrinsics.h"

typedef struct Gfx {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct F5Vec3f {
    f32 x;
    f32 y;
    f32 z;
} F5Vec3f;

typedef struct VtxPos {
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 pad;
} VtxPos;

typedef struct VtxBufState {
    u32 unk0;
    VtxPos *buf;
    u8 count;
} VtxBufState;

typedef struct HalSprite {
    u8 pad00[8];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u16 pad0e;
    u16 flags;
    u16 pad12;
    s16 dir_x;
    s16 dir_y;
    s16 dir_z;
    u16 pad1a;
    f32 angle_deg;
    f32 width;
    f32 height;
    u16 pivot_x;
    u16 pivot_y;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} HalSprite;

extern Gfx *func_80008338(void);
extern Gfx *func_800089b4(Gfx *, s32);
extern void func_80013e38(void *, F5Vec3f *, F5Vec3f *);
extern void func_80013ef4(void *, F5Vec3f *, F5Vec3f *);
extern f32 func_800188d0(F5Vec3f *);
extern f32 func_80018960(F5Vec3f *, F5Vec3f *);
extern f32 func_80018990(F5Vec3f *, F5Vec3f *);
extern f32 __cosf(f32);
extern f32 __sinf(f32);

extern VtxBufState D_8010c038;
extern Gfx *D_80107fc4;
extern f32 D_8010c4c4;
extern f32 D_8010c3cc;
extern f32 D_80107fb0;

static __inline__ Gfx *emit_vtx(Gfx *dl, u16 *out_idx, VtxPos *v) {
    if (32 - D_8010c038.count <= 0) {
        dl = func_800089b4(dl, 0);
    }
    D_8010c038.buf[D_8010c038.count] = *v;
    *out_idx = D_8010c038.count++;
    return dl;
}

Gfx *func_8000e334(Gfx *dl, HalSprite *spr, void *mtx) {
    F5Vec3f pos_xf;
    F5Vec3f pos_in;
    F5Vec3f dir_xf;
    F5Vec3f dir_in;
    VtxPos vtx;
    u16 idx[4];
    f32 cos_a;
    f32 sin_a;
    f32 w;
    f32 h;
    f32 w0;
    f32 h0;
    u16 flags;

    pos_in.x = (f32)spr->pos_x * (1.0f / 256.0f);
    pos_in.y = (f32)spr->pos_y * (1.0f / 256.0f);
    pos_in.z = (f32)spr->pos_z * (1.0f / 256.0f);
    func_80013e38(mtx, &pos_in, &pos_xf);

    flags = spr->flags;
    if (flags & 2) {
        dir_in.x = (f32)spr->dir_x * (1.0f / 256.0f);
        dir_in.y = (f32)spr->dir_y * (1.0f / 256.0f);
        dir_in.z = (f32)spr->dir_z * (1.0f / 256.0f);
        func_80013ef4(mtx, &dir_in, &dir_xf);
        dir_xf.z = 0.0f;
        if (dir_xf.x == dir_xf.z && dir_xf.y == dir_xf.z) {
            return dl;
        }
        func_800188d0(&dir_xf);
        pos_in.x = 0.0f;
        pos_in.z = 0.0f;
        pos_in.y = -1.0f;
        cos_a = func_80018960(&pos_in, &dir_xf);
        sin_a = sqrtf(1.0f - cos_a * cos_a);
        if (func_80018990(&pos_in, &dir_xf) > 0.0f) {
            sin_a = -sin_a;
        }
    } else {
        f32 angle = 0.0f;
        if (flags & 1) {
            angle += spr->angle_deg * 0.017453292f;
        }
        if (flags & 0x400) {
            angle += 1.5707964f;
        }
        sin_a = __sinf(angle);
        cos_a = __cosf(angle);
    }

    vtx.pos_z = (s16)(s32)(pos_xf.z * 256.0f);
    w = spr->width;
    w0 = w * ((f32)spr->pivot_x * (1.0f / 256.0f) + 0.5f);
    h = spr->height;
    h0 = h * ((f32)spr->pivot_y * (1.0f / 256.0f) + 0.5f);

    vtx.pos_x = (s16)(s32)((pos_xf.x - w0 * cos_a - h0 * sin_a) * 256.0f);
    vtx.pos_y = (s16)(s32)((pos_xf.y + w0 * sin_a - h0 * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[0], &vtx);

    vtx.pos_x = (s16)(s32)((pos_xf.x + (w - w0) * cos_a - h0 * sin_a) * 256.0f);
    vtx.pos_y = (s16)(s32)((pos_xf.y - (w - w0) * sin_a - h0 * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[1], &vtx);

    vtx.pos_x = (s16)(s32)((pos_xf.x + (w - w0) * cos_a + (h - h0) * sin_a) * 256.0f);
    vtx.pos_y = (s16)(s32)((pos_xf.y - (w - w0) * sin_a + (h - h0) * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[2], &vtx);

    vtx.pos_x = (s16)(s32)((pos_xf.x - w0 * cos_a + (h - h0) * sin_a) * 256.0f);
    vtx.pos_y = (s16)(s32)((pos_xf.y + w0 * sin_a + (h - h0) * cos_a) * 256.0f);
    dl = emit_vtx(dl, &idx[3], &vtx);

    if (dl >= D_80107fc4) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = func_80008338();
    }

    if (spr->flags & 0x200) {
        Gfx *gp = dl++;
        gp->w0 = 0xFA008000;
        gp->w1 = ((u32)spr->red << 24) | ((u32)spr->green << 16) | ((u32)spr->blue << 8) | (u32)spr->alpha;
    } else {
        Gfx *gp = dl++;
        gp->w0 = 0xFA008000;
        gp->w1 = 0xFFFFFFFF;
    }

    if (dl >= D_80107fc4) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = func_80008338();
    }

    {
        Gfx *gp = dl++;
        f32 z_scaled;
        gp->w0 = 0xEE000000;
        if (pos_xf.z <= D_8010c4c4) {
            z_scaled = D_8010c4c4 * 256.0f;
        } else {
            z_scaled = pos_xf.z * 256.0f;
        }
        gp->w1 = (u32)(((((D_8010c3cc * z_scaled + D_80107fb0) / z_scaled) * 511.0f) + 511.0f) * 32.0f) << 16;
    }

    if (dl + 4 > D_80107fc4) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = func_80008338();
    }
    dl[0].w0 = 0xB4000006;
    dl[0].w1 = (((u32)(u8)(idx[3] * 5)) << 24) | (((u32)(u8)(idx[0] * 5)) << 16) | (((u32)(u8)(idx[1] * 5)) << 8) | ((u32)(u8)(idx[2] * 5));
    dl[1].w0 = 0;
    dl[1].w1 = 0;
    dl[2].w0 = 0;
    dl[2].w1 = 0x10000000;
    dl[3].w0 = 0x10001000;
    dl[3].w1 = 0x00001000;
    dl += 4;

    return dl;
}
