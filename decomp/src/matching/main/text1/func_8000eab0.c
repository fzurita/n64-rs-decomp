#include "types.h"

typedef struct Gfx {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct VtxPos {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} VtxPos;

typedef struct VtxBufState {
    Gfx *group_gfx;
    VtxPos *buf;
    u8 count;
} VtxBufState;

typedef struct HalMatrix {
    f32 m[3][3];
    f32 tx;
    f32 ty;
    f32 tz;
} HalMatrix;

typedef struct HalSprite {
    struct HalSprite *next;
    u32 pad04;
    VtxPos vtx;
    u16 flags;
    u16 mat_idx;
    u8 pad14[0x0c];
    f32 width;
    f32 height;
    u32 pad28;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} HalSprite;

typedef struct HalObject {
    u8 pad00[0x0c];
    u32 flags;
    u8 pad10[0x1c];
    u32 unk2c;
    u32 frame_id;
    Gfx *solid_dl;
    Gfx *trans_dl;
    u32 unk3c;
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u32 unk4c;
    u32 unk50;
    u32 unk54;
    u32 unk58;
} HalObject;

typedef struct StampLink {
    struct StampLink *next;
    HalSprite *rec;
} StampLink;

typedef struct StampTable {
    StampLink **heads;
    u8 *tags;
} StampTable;

typedef struct StampTableB {
    StampLink *heads[1024];
    u8 tags[1024];
} StampTableB;

typedef struct TexMatEntry {
    u16 flags;
    u16 mat_id;
} TexMatEntry;

typedef struct SolidEntry {
    Gfx *dl;
    void *mtx;
    HalObject *obj;
} SolidEntry;

typedef struct TransEntry {
    struct TransEntry *next;
    Gfx *dl;
    void *mtx;
    HalObject *obj;
    u8 no_solid;
    u8 pad[3];
} TransEntry;

typedef struct ColdTblState {
    u8 pad00[0x3b];
    u8 fog_r;
    u8 fog_g;
    u8 fog_b;
    u8 pad3e[0x1e];
    u32 frame_counter;
    u8 pad60[0x20];
    u32 stamp_count;
} ColdTblState;

extern void func_8000e0a0(HalObject *, HalMatrix *, u8 *, u8 *, u8 *, u8 *, u16 *, u16 *);
extern Gfx *func_80008338(void);
extern VtxPos *func_80008418(void);
extern Gfx *func_800089b4(Gfx *, s32);
extern Gfx *func_8000b63c(Gfx *, u32, u8 *, u8 *);
extern void func_8000b8a4(u16, u32, s32, u8 *, u8 *);
extern void func_8000bb50(u32, u32, s32, u8 *);
extern u32 func_8001db88(u32);
extern u32 func_8001dbb0(u32);
extern Gfx *func_8000e334(Gfx *, HalSprite *, HalMatrix *);
extern void func_80008020(void);

extern u32 D_8010c48c;
extern ColdTblState D_8010c430;
extern void *D_80107fec;
extern void *D_8010c3d4;
extern void *D_8010c0b4;
extern void *D_8010c09c;
extern void *D_8010c0ac;
extern void *D_8010c0a8;
extern u8 D_8010ec8c[1];
extern u8 D_80107fac[1];
extern Gfx *D_8010f850;
extern Gfx *D_80107fc4;
extern void *D_8010f854;
extern SolidEntry D_80107ff0[];
extern u32 D_8011a864;
extern VtxBufState D_8010c038;
extern StampTable D_80100498;
extern StampTableB D_801004a0;
extern u8 D_8010c044;
extern u16 D_80105eb0;
extern u8 D_8002e710;
extern u32 D_80105f90;
extern TransEntry D_801097f8[];
extern TransEntry *D_8010f090[][0x60];
extern u32 D_801097f0;
extern TexMatEntry *D_8010c034;

static __inline__ Gfx *emit_vtx(Gfx *dl, u16 *out_idx, VtxPos *v) {
    if (32 - D_8010c038.count <= 0) {
        dl = func_800089b4(dl, 0);
    }
    D_8010c038.buf[D_8010c038.count] = *v;
    *out_idx = D_8010c038.count++;
    return dl;
}

static __inline__ void vtx_open(void) {
    Gfx *p = D_8010f850;
    if (p >= D_80107fc4) {
        p->w0 = 0xB5000000;
        p->w1 = 0;
        p = func_80008338();
    }
    D_8010c038.group_gfx = p++;
    D_8010c038.count = 0;
    D_8010c038.buf = func_80008418();
    D_8010f850 = p;
}

static __inline__ void vtx_flush(void) {
    Gfx *p = D_8010c038.group_gfx;
    u8 cnt = D_8010c038.count;
    p->w0 = 0x04000000 | (((cnt << 10) | ((((cnt * 8) + 15) & 0xFFF0) - 1)) & 0xFFFF);
    p->w1 = (u32)D_8010c038.buf;
    D_80105eb0++;
    if (D_80105eb0 == 0) {
        D_80105eb0 = 1;
    }
}

static __inline__ void emit_sprite_quad_dim(HalSprite *rec, u16 *vtx_idx_p, u32 tex_dim, u8 tri_flags) {
    u32 tf;
    if (D_8010f850 + 3 > D_80107fc4) {
        D_8010f850->w0 = 0xB5000000;
        D_8010f850->w1 = 0;
        D_8010f850 = func_80008338();
    }
    tf = tri_flags;
    if (rec->flags & 0x200) {
        Gfx *out = D_8010f850;
        { u32 _v = (*vtx_idx_p) * 5; u32 _bd; _v &= 0xFF; _v <<= 8; if (((u32)out << 1) & 1U) { _v = 0; _bd = 0; } _bd = 0xBD000000; tf |= _bd; _v |= tf; out[0].w0 = _v; }
        out[0].w1 = ((u32)rec->r << 24) | ((u32)rec->g << 16) | ((u32)rec->b << 8) | rec->a;
        out[1].w0 = ((u32)D_8010c430.fog_r << 24) | ((u32)D_8010c430.fog_g << 16) | ((u32)D_8010c430.fog_b << 8);
        out[1].w1 = ((u32)(rec->width * 256.0f) << 16) | ((u32)(rec->height * 256.0f) & 0xFFFF);
        out[2].w0 = tex_dim;
        out[2].w1 = 0;
    } else {
        Gfx *out = D_8010f850;
        { u32 _v = (*vtx_idx_p) * 5; u32 _bd; _v &= 0xFF; _v <<= 8; if (((u32)out << 1) & 1U) { _v = 0; _bd = 0; } _bd = 0xBD000000; tf |= _bd; _v |= tf; out[0].w0 = _v; }
        out[0].w1 = 0xFFFFFFFF;
        out[1].w0 = ((u32)D_8010c430.fog_r << 24) | ((u32)D_8010c430.fog_g << 16) | ((u32)D_8010c430.fog_b << 8);
        out[1].w1 = ((u32)(rec->width * 256.0f) << 16) | ((u32)(rec->height * 256.0f) & 0xFFFF);
        out[2].w0 = tex_dim;
        out[2].w1 = 0;
    }
    D_8010f850 += 3;
}

static __inline__ void emit_sprite_quad_inst(HalSprite *rec, u16 *vtx_idx_p, u16 inst_idx, u8 tri_flags) {
    u32 tf;
    if (D_8010f850 + 3 > D_80107fc4) {
        D_8010f850->w0 = 0xB5000000;
        D_8010f850->w1 = 0;
        D_8010f850 = func_80008338();
    }
    tf = tri_flags;
    if (rec->flags & 0x200) {
        Gfx *out = D_8010f850;
        { u32 _v = (*vtx_idx_p) * 5; _v &= 0xFF; _v <<= 8; if (((u32)out << 1) & 1U) { _v = 0; } tf |= 0xBD000000; _v |= tf; out[0].w0 = _v; }
        out[0].w1 = ((u32)rec->r << 24) | ((u32)rec->g << 16) | ((u32)rec->b << 8) | rec->a;
        out[1].w0 = ((u32)D_8010c430.fog_r << 24) | ((u32)D_8010c430.fog_g << 16) | ((u32)D_8010c430.fog_b << 8);
        out[1].w1 = ((u32)(rec->width * 256.0f) << 16) | ((u32)(rec->height * 256.0f) & 0xFFFF);
        out[2].w0 = (func_8001db88((u16)inst_idx) << 21) | ((func_8001dbb0((u16)inst_idx) << 5) & 0xFFE0);
        out[2].w1 = 0;
    } else {
        Gfx *out = D_8010f850;
        { u32 _v = (*vtx_idx_p) * 5; _v &= 0xFF; _v <<= 8; if (((u32)out << 1) & 1U) { _v = 0; } tf |= 0xBD000000; _v |= tf; out[0].w0 = _v; }
        out[0].w1 = 0xFFFFFFFF;
        out[1].w0 = ((u32)D_8010c430.fog_r << 24) | ((u32)D_8010c430.fog_g << 16) | ((u32)D_8010c430.fog_b << 8);
        out[1].w1 = ((u32)(rec->width * 256.0f) << 16) | ((u32)(rec->height * 256.0f) & 0xFFFF);
        out[2].w0 = (func_8001db88((u16)inst_idx) << 21) | ((func_8001dbb0((u16)inst_idx) << 5) & 0xFFE0);
        out[2].w1 = 0;
    }
    D_8010f850 += 3;
}

u32 func_8000eab0(HalMatrix *mtx, void *unused, HalObject *obj) {
    u8 has_b_opaque;
    u8 has_b_alpha;
    u8 has_a_opaque;
    u8 has_a_alpha;
    u16 min_bucket;
    u16 max_bucket;
    u8 memo_b;
    u8 memo_a;
    u16 vtx_idx;
    u32 mode_flags;
    u32 i;
    s32 bi;
    s32 prev_mat;
    u16 inst_idx;
    StampLink *link;
    HalSprite *rec;

    obj->frame_id = D_8010c48c;
    if (obj->flags & 8) {
        D_80107fec = &obj->unk3c;
        D_8010c3d4 = &obj->unk40;
        D_8010c0b4 = &obj->unk44;
        D_8010c09c = &obj->unk4c;
        D_8010c0ac = &obj->unk58;
        D_8010c0a8 = &obj->unk54;
        obj->unk3c = 0;
        obj->unk44 = 0;
        obj->unk48 = 0;
        obj->unk4c = 0;
        obj->unk50 = 0;
        obj->unk54 = 0;
        obj->unk58 = 0;
        D_8010ec8c[0] = 0x40;
        D_80107fac[0] = 0x40;
        obj->unk2c |= 0xC0000000;
        obj->flags |= 0x10;
    } else {
        obj->unk2c &= ~0x40000000;
    }

    mode_flags = obj->flags;
    mode_flags |= 0x280000;
    func_8000e0a0(obj, mtx, &has_b_opaque, &has_b_alpha, &has_a_opaque, &has_a_alpha, &min_bucket, &max_bucket);

    if (has_b_alpha != 0 || has_b_opaque != 0) {
        D_8010f850 = func_80008338();
        obj->solid_dl = D_8010f850;
        D_80107ff0[D_8011a864].dl = D_8010f850;
        D_80107ff0[D_8011a864].mtx = D_8010f854;
        D_80107ff0[D_8011a864].obj = obj;
        D_8011a864++;

        D_8010f850 = func_8000b63c(D_8010f850, mode_flags, &memo_b, &memo_a);
        if (D_8010f850 >= D_80107fc4) {
            D_8010f850->w0 = 0xB5000000;
            D_8010f850->w1 = 0;
            D_8010f850 = func_80008338();
        }
        {
            Gfx *gp = D_8010f850++;
            gp->w0 = 0xB6000000;
            gp->w1 = 0x2200;
        }

        if (has_b_opaque != 0) {
            vtx_open();
            for (i = 0; i < D_8010c430.stamp_count; i++) {
                if (D_80100498.tags[i] == D_8010c044) {
                    u32 tex_dim;
                    link = D_80100498.heads[i];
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
                    func_8000b8a4(link->rec->mat_idx, mode_flags, 4, &memo_a, &memo_b);
                    inst_idx = (i >> 1) - 1;
                    tex_dim = (func_8001db88((u16)inst_idx) << 21) | ((func_8001dbb0((u16)inst_idx) << 5) & 0xFFE0);
                    do {
                        rec = link->rec;
                        if (!(rec->flags & 3)) {
                            u8 tri_flags;
                            D_8010f850 = emit_vtx(D_8010f850, &vtx_idx, &rec->vtx);
                            {
                                u16 fl = rec->flags;
                                tri_flags = (fl >> 10) & 1;
                                if (fl & 0x800) {
                                    tri_flags |= 2;
                                }
                                if (fl & 0x1000) {
                                    tri_flags |= 4;
                                }
                            }
                            emit_sprite_quad_dim(rec, &vtx_idx, tex_dim, tri_flags);
                        }
                        link = link->next;
                    } while (link != 0);
                }
            }
            vtx_flush();
        }

        if (has_b_alpha != 0) {
            if (D_8010f850 >= D_80107fc4) {
                D_8010f850->w0 = 0xB5000000;
                D_8010f850->w1 = 0;
                D_8010f850 = func_80008338();
            }
            {
                Gfx *gp = D_8010f850++;
                gp->w0 = 0x01020040;
                gp->w1 = (u32)&D_8002e710;
            }
            vtx_open();
            for (i = 0; i < D_8010c430.stamp_count; i++) {
                if (D_80100498.tags[i] == D_8010c044) {
                    link = D_80100498.heads[i];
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
                    func_8000b8a4(link->rec->mat_idx, mode_flags, 0x14, &memo_a, &memo_b);
                    do {
                        HalSprite *r2 = link->rec;
                        if (r2->flags & 3) {
                            D_8010f850 = func_8000e334(D_8010f850, r2, mtx);
                        }
                        link = link->next;
                    } while (link != 0);
                }
            }
            vtx_flush();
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
    } else {
        obj->solid_dl = 0;
    }

    if (has_a_alpha != 0 || has_a_opaque != 0) {
        s32 b;
        TransEntry *te;
        {
            Gfx *dl = func_80008338();
            obj->trans_dl = dl;
            D_8010f850 = dl;
        }
        bi = (s32)((256.0f * mtx->tz) * (1.0f / 512.0f));
        b = (bi < 0) ? 0 : ((bi >= 0x40) ? 0x3F : bi);
        te = &D_801097f8[D_80105f90];
        D_80105f90++;
        te->next = D_8010f090[D_801097f0][b];
        D_8010f090[D_801097f0][b] = te;
        te->dl = D_8010f850;
        te->mtx = D_8010f854;
        te->obj = obj;
        te->no_solid = (has_b_alpha == 0 && has_b_opaque == 0);

        mode_flags |= 0x280000;
        D_8010f850 = func_8000b63c(D_8010f850, mode_flags, &memo_b, &memo_a);
        if (D_8010f850 >= D_80107fc4) {
            D_8010f850->w0 = 0xB5000000;
            D_8010f850->w1 = 0;
            D_8010f850 = func_80008338();
        }
        {
            Gfx *gp = D_8010f850++;
            gp->w0 = 0xB6000000;
            gp->w1 = 0x2200;
        }

        if (has_a_opaque != 0) {
            vtx_open();
            prev_mat = -1;
            for (bi = max_bucket; bi >= min_bucket; bi--) {
                if (D_801004a0.tags[bi] == D_8010c044) {
                    link = D_801004a0.heads[(u32)bi | (((u32)bi << 1) & 1U)];
                    do {
                        rec = link->rec;
                        if (!(rec->flags & 3)) {
                                    u8 tri_flags;
                            Gfx *dl;
                            i = rec->mat_idx;
                            if ((s32)i != prev_mat) {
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
                                func_8000bb50((u16)i, mode_flags, 4, &memo_a);
                                prev_mat = i;
                            }
                            {
                                Gfx *dl = D_8010f850;
                                if (32 - D_8010c038.count <= 0) {
                                    dl = func_800089b4(dl, 0);
                                }
                                D_8010c038.buf[D_8010c038.count] = rec->vtx;
                                vtx_idx = D_8010c038.count++;
                                D_8010f850 = dl;
                            }
                            inst_idx = D_8010c034[prev_mat].mat_id;
                            {
                                u16 fl = rec->flags;
                                tri_flags = (fl >> 10) & 1;
                                if (fl & 0x800) {
                                    tri_flags |= 2;
                                }
                                if (fl & 0x1000) {
                                    tri_flags |= 4;
                                }
                            }
                            emit_sprite_quad_inst(rec, &vtx_idx, inst_idx, tri_flags);
                        }
                        link = link->next;
                    } while (link != 0);
                }
            }
            vtx_flush();
        }

        if (has_a_alpha != 0) {
            if (D_8010f850 >= D_80107fc4) {
                D_8010f850->w0 = 0xB5000000;
                D_8010f850->w1 = 0;
                D_8010f850 = func_80008338();
            }
            {
                Gfx *gp = D_8010f850++;
                gp->w0 = 0x01020040;
                gp->w1 = (u32)&D_8002e710;
            }
            vtx_open();
            prev_mat = -1;
            for (bi = max_bucket; bi >= min_bucket; bi--) {
                if (D_801004a0.tags[bi] == D_8010c044) {
                    link = D_801004a0.heads[bi];
                    do {
                        rec = link->rec;
                        if (rec->flags & 3) {
                            i = rec->mat_idx;
                            if ((s32)i != prev_mat) {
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
                                func_8000bb50((u16)i, mode_flags, 0x14, &memo_a);
                                prev_mat = i;
                            }
                            D_8010f850 = func_8000e334(D_8010f850, rec, mtx);
                        }
                        link = link->next;
                    } while (link != 0);
                }
            }
            vtx_flush();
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
    } else {
        obj->trans_dl = 0;
    }

    func_80008020();
    return 1;
}
