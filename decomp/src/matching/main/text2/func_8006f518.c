#include "types.h"
#include "f5_fpu_intrinsics.h"

typedef struct {
    s16 x, y, z, pad;
} Vec3s;

typedef struct {
    u8 r, g, b, a;
    f32 dr, dg, db, da;
    f32 threshold;
    s16 nx, ny, nz;
    u16 pad_0x1e;
    u16 flags;
    u8 pad_0x22[0x1a];
} LightInfo;

typedef struct {
    u8 pad_0x00[0x0c];
    u32 flags;
    u8 pad_0x10[4];
    s32 numVerts;
    u8 pad_0x18[0x0c];
    Vec3s *normals;
} MeshObj;

typedef struct {
    u32 **colorLists;
    MeshObj *mesh;
    LightInfo lights[4];
} LightCtx;

void func_8006f518(LightCtx *ctx) {
    MeshObj *mesh = ctx->mesh;
    u32 **lists = ctx->colorLists;
    s32 count = mesh->numVerts;
    Vec3s *norm = mesh->normals;

    while (count > 0) {
        f32 r, g, b, a;
        s32 i;
        u32 rgba;

        r = g = b = a = 0.0f;

        {
            LightInfo *l;
            for (i = 0, l = ctx->lights; i < 4; l++, i++) {
            f32 dot;

            if (l->flags == 0) {
                continue;
            }
            if (l->flags & 2) {
                s32 nx = norm->x;
                s32 nz = norm->z;
                dot = sqrtf((f32)(nx * nx + nz * nz));
                if (dot > 0.0f) {
                    dot = (f32)(l->nx * nx + l->nz * nz) * 256.0f / dot;
                }
            } else if (l->flags & 4) {
                s32 dy = (norm->y < l->ny) ? (l->ny - norm->y) : (norm->y - l->ny);
                dot = (256.0f - (f32)dy) * 256.0f;
            } else {
                dot = (f32)(l->nx * norm->x + l->ny * norm->y + l->nz * norm->z);
            }

            dot -= l->threshold;
            if (dot <= 0.0f) {
                continue;
            }
            {
                dot /= (65536.0f - l->threshold);
                { s32 da = (s32)l ^ 1; s32 db = (s32)ctx ^ 2; da ^= db; db ^= da; }
                r += (f32)l->r + l->dr * dot;
                g += (f32)l->g + l->dg * dot;
                b += (f32)l->b + l->db * dot;
                a += (f32)l->a + l->da * dot;
            }
            }
        }

        r = (r < 0.0f) ? 0.0f : ((r > 255.0f) ? 255.0f : r);
        g = (g < 0.0f) ? 0.0f : ((g > 255.0f) ? 255.0f : g);
        b = (b < 0.0f) ? 0.0f : ((b > 255.0f) ? 255.0f : b);
        a = (a < 0.0f) ? 0.0f : ((a > 255.0f) ? 255.0f : a);

        rgba = ((s32)r << 24) | ((s32)g << 16) | ((s32)b << 8) | (s32)a;
        while (*lists != NULL) {
            **lists = rgba;
            lists++;
        }
        count--;
        norm++;
        lists++;
    }

    ctx->mesh->flags |= 0x20;
    ctx->mesh->flags &= ~0x180;
}
