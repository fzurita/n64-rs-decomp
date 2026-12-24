#include "types.h"

typedef struct Gfx {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct CoordPair {
    s16 x;
    s16 y;
} CoordPair;

typedef struct HalBitmap {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    CoordPair *coords;
    u32 flags;
    f32 pos_x;
    f32 pos_y;
    f32 depth;
    f32 scale_x;
    f32 scale_y;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} HalBitmap;

typedef struct HalView {
    u8 pad00[0x18];
    s32 origin_x;
    s32 origin_y;
} HalView;

typedef struct TexMatEntry {
    u16 flags;
    u16 mat_id;
} TexMatEntry;

typedef struct StampNode {
    struct StampNode *next;
    u16 x;
    u16 y;
} StampNode;

typedef struct StampTable {
    StampNode **heads;
    u8 *tags;
} StampTable;

typedef struct BitmapNode {
    struct BitmapNode *next;
    Gfx *dl;
} BitmapNode;

typedef struct TransBucketView {
    void *pad[0x40];
    BitmapNode *bm[0x20];
} TransBucketView;

extern StampNode *func_8000be18(void);
extern Gfx *func_80008338(void);
extern Gfx *func_8000b63c(Gfx *, u32, u8 *, u8 *);
extern void func_8000b8a4(u16, u32, s32, u8 *, u8 *);
extern void func_8000bb50(u16, u32, s32, u8 *);
extern u16 func_8001db88(u32);
extern u16 func_8001dbb0(u32);
extern void func_800103c4(Gfx *, s16, s16, s16, s16, u16, u16);

extern TexMatEntry *D_8010c034;
extern StampTable D_80100498;
extern u8 D_8010c044;
extern Gfx *D_8010f850;
extern Gfx *D_80107fc4;
extern f32 D_8010c4c4;
extern f32 D_8010c3cc;
extern f32 D_80107fb0;
extern f32 D_8010ec80;
extern u32 D_8010c050;
extern Gfx *D_8010c0c8[];
extern u32 D_8010c098;
extern BitmapNode D_8010c1c8[];
extern TransBucketView D_8010f090[];
extern u32 D_801097f0;

void func_80010588(HalBitmap *bm, HalView *view) {
    u8 out_a;
    u8 out_b;
    u16 dsdx;
    u16 dtdy;
    u16 max_mat;
    u16 tile;
    Gfx *dl_start;
    StampNode *node;
    u16 min_mat;
    u16 row;
    u16 col;
    u32 idx;
    StampNode *cursor;
    u16 mat;
    u32 state_mode;
    u16 base_x;
    u16 base_y;
    CoordPair *coords;
    u16 w;
    u16 h;

    cursor = func_8000be18();
    min_mat = 0xFFFF;
    max_mat = 0;
    idx = 0;
    for (row = 0; row < bm->rows; row++) {
        for (col = 0; col < bm->cols; col++) {
            tile = bm->tiles[idx];
            if (tile != 0xFFFF) {
                if (D_8010c034[tile].flags & 1) {
                    mat = D_8010c034[tile].mat_id + 1;
                } else {
                    mat = 0;
                }
                if (mat < min_mat) {
                    min_mat = mat;
                }
                if (max_mat < mat) {
                    max_mat = mat;
                }
                node = cursor++;
                node->x = col;
                node->y = row;
                if (D_80100498.tags[mat] == D_8010c044) {
                    node->next = D_80100498.heads[mat];
                } else {
                    node->next = 0;
                    D_80100498.tags[mat] = D_8010c044;
                }
                D_80100498.heads[mat] = node;
            }
            idx++;
        }
    }

    D_8010f850 = func_80008338();
    dl_start = D_8010f850;

    state_mode = 0x210000;
    if (!(bm->flags & 4)) {
        state_mode = 0x230000;
    }
    if (!(bm->flags & 8)) {
        state_mode |= 0x40000;
    }
    if (bm->flags & 0x20) {
        state_mode |= 0x8000;
    }
    state_mode |= bm->flags & 0x1C00000;
    state_mode |= bm->flags & 0xE000000;
    if (bm->flags & 0xC) {
        f32 z;
        f32 *prim_z_p;
        if (D_8010f850 >= D_80107fc4) {
            D_8010f850->w0 = 0xB5000000;
            D_8010f850->w1 = 0;
            D_8010f850 = func_80008338();
        }
        prim_z_p = &D_8010ec80;
        if (bm->depth <= D_8010c4c4) {
            z = D_8010c4c4 * 256.0f;
        } else {
            z = bm->depth * 256.0f;
        }
        *prim_z_p = (f32)((u16)(u32)(((((D_8010c3cc * z + D_80107fb0) / z) * 511.0f) + 511.0f) * 32.0f));
        state_mode |= 0x80000;
    }

    D_8010f850 = func_8000b63c(D_8010f850, state_mode, &out_a, &out_b);
    if (D_8010f850 >= D_80107fc4) {
        D_8010f850->w0 = 0xB5000000;
        D_8010f850->w1 = 0;
        D_8010f850 = func_80008338();
    }

    if (bm->flags & 2) {
        Gfx *gp = D_8010f850++;
        gp->w0 = 0xFA008000;
        gp->w1 = ((u32)bm->r << 24) | ((u32)bm->g << 16) | ((u32)bm->b << 8) | (u32)bm->a;
    } else {
        Gfx *gp = D_8010f850++;
        gp->w0 = 0xFA008000;
        gp->w1 = 0xFFFFFFFF;
    }

    base_x = (s32)((bm->pos_x + (f32)view->origin_x) * 4.0f);
    base_y = (s32)((bm->pos_y + (f32)view->origin_y) * 4.0f);
    dsdx = (u32)(1024.0f / bm->scale_x);
    dtdy = (u32)(1024.0f / bm->scale_y);

    if (bm->flags & 0x10) {
        coords = bm->coords;
    } else {
        u32 mat_id;
        idx = 0;
        while (bm->tiles[idx] == 0xFFFF) {
            idx++;
        }
        mat_id = D_8010c034[bm->tiles[idx]].mat_id;
        w = (u32)((f32)func_8001db88(mat_id) * bm->scale_x * 4.0f);
        h = (u32)((f32)func_8001dbb0(mat_id) * bm->scale_y * 4.0f);
    }

    if (!(bm->flags & 1)) {
        D_8010c0c8[D_8010c050++] = dl_start;
        for (mat = min_mat; mat <= max_mat; mat++) {
            if (D_80100498.tags[mat] == D_8010c044) {
                node = D_80100498.heads[mat];
                idx = node->x + node->y * bm->cols;
                tile = bm->tiles[idx];
                if (D_8010f850 >= D_80107fc4) {
                    D_8010f850->w0 = 0xB5000000;
                    D_8010f850->w1 = 0;
                    D_8010f850 = func_80008338();
                }
                {
                    Gfx *gp = D_8010f850++;
                    gp->w0 = 0xE7000000;
                    gp->w1 = 0;
                }
                func_8000b8a4(tile, state_mode, 4, &out_b, &out_a);
                while (node != 0) {
                    s16 qx;
                    s16 qy;
                    if (bm->flags & 0x10) {
                        u32 mat_id = D_8010c034[tile].mat_id;
                        idx = node->x + node->y * bm->cols;
                        w = (u32)((f32)func_8001db88(mat_id) * bm->scale_x * 4.0f);
                        h = (u32)((f32)func_8001dbb0(mat_id) * bm->scale_y * 4.0f);
                        qx = base_x + (s32)((f32)coords[idx].x * bm->scale_x * 4.0f);
                        qy = base_y + (s32)((f32)coords[idx].y * bm->scale_y * 4.0f);
                    } else {
                        qx = base_x + w * node->x;
                        qy = base_y + h * node->y;
                    }
                    func_800103c4(D_8010f850, qx, qy, (s16)(qx + w), (s16)(qy + h), dsdx, dtdy);
                    node = node->next;
                }
            }
        }
    } else {
        BitmapNode *bn;
        idx = 0;
        if (bm->flags & 0xC) {
            idx = (s32)(bm->depth * 256.0f * (1.0f / 1024.0f));
            idx = (idx >= 32) ? 31 : idx;
        }
        bn = &D_8010c1c8[D_8010c098];
        D_8010c098++;
        bn->next = D_8010f090[D_801097f0].bm[idx];
        D_8010f090[D_801097f0].bm[idx] = bn;
        bn->dl = dl_start;

        for (mat = min_mat; mat <= max_mat; mat++) {
            if (D_80100498.tags[mat] == D_8010c044) {
                node = D_80100498.heads[mat];
                idx = node->x + node->y * bm->cols;
                tile = bm->tiles[idx];
                if (D_8010f850 >= D_80107fc4) {
                    D_8010f850->w0 = 0xB5000000;
                    D_8010f850->w1 = 0;
                    D_8010f850 = func_80008338();
                }
                {
                    Gfx *gp = D_8010f850++;
                    gp->w0 = 0xE7000000;
                    gp->w1 = 0;
                }
                func_8000bb50(tile, state_mode, 4, &out_b);
                while (node != 0) {
                    s16 qx;
                    s16 qy;
                    if (bm->flags & 0x10) {
                        u32 mat_id = D_8010c034[tile].mat_id;
                        idx = node->x + node->y * bm->cols;
                        w = (u32)((f32)func_8001db88(mat_id) * bm->scale_x * 4.0f);
                        h = (u32)((f32)func_8001dbb0(mat_id) * bm->scale_y * 4.0f);
                        qx = base_x + (s32)((f32)coords[idx].x * bm->scale_x * 4.0f);
                        qy = base_y + (s32)((f32)coords[idx].y * bm->scale_y * 4.0f);
                    } else {
                        qx = base_x + w * node->x;
                        qy = base_y + h * node->y;
                    }
                    func_800103c4(D_8010f850, qx, qy, (s16)(qx + w), (s16)(qy + h), dsdx, dtdy);
                    node = node->next;
                }
            }
        }
    }

    if (D_8010f850 >= D_80107fc4) {
        D_8010f850->w0 = 0xB5000000;
        D_8010f850->w1 = 0;
        D_8010f850 = func_80008338();
    }
    {
        Gfx *gp = D_8010f850++;
        gp->w0 = 0xB8000000;
        gp->w1 = 0;
    }
}
