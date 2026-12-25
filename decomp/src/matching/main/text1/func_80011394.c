#include "types.h"

typedef struct Gfx {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct FixedMtx {
    s16 i[4][4];
    u16 f[4][4];
} FixedMtx;

typedef struct Vp_t {
    s16 vscale[4];
    s16 vtrans[4];
} Vp_t;

typedef struct SolidEntry {
    Gfx *dl;
    void *m1;
    void *m2;
} SolidEntry;

typedef struct ViewRec {
    u16 first_solid;
    u16 end_solid;
    u16 pad[4];
} ViewRec;

typedef struct HalView {
    void *root;
    u32 unk04;
    void *bm1;
    void *bm0;
    s32 width;
    s32 height;
    u16 pad18;
    u16 center_x;
    u16 pad1c;
    u16 center_y;
    f32 fov;
    f32 near_z;
    f32 far_z;
    u8 mtx[0x34];
} HalView;

typedef struct ColdTblState {
    u32 w;
    u32 h;
    f32 aspect;
    u32 full_h;
    s16 bpp;
    u16 pad12;
    u32 zbuf;
    u8 pad18[0x14];
    u8 dup_fb;
    u8 pad2d[0x0b];
    u8 clear_en;
    u8 clear_depth;
    u8 clear_color;
    u8 fog_r;
    u8 fog_g;
    u8 fog_b;
    u8 pad3e[2];
    f32 fog_start;
    f32 fog_end;
    u8 pad48[0x14];
    u32 frame_counter;
} ColdTblState;

extern void func_800271a0(FixedMtx *, u16 *, f32, f32, f32, f32, f32);
extern void guScale(FixedMtx *, f32, f32, f32);
extern void guMtxCatL(FixedMtx *, FixedMtx *, FixedMtx *);
extern Gfx *func_80008338(void);
extern void func_80008e1c(u8, u8);
extern void func_800093a8(void);
extern void func_8001700c(void *, void *);
extern u8 func_80010234(void *, void *, s32, HalView *);
extern void func_8001121c(void *, HalView *, u8);

extern ColdTblState D_8010c430;
extern FixedMtx *D_8010f854;
extern f32 D_8010c4c4;
extern f32 D_8010c0b8;
extern s16 D_8010c502;
extern s16 D_8010c504;
extern s16 D_8010c506;
extern s16 D_8010c508;
extern ViewRec D_8010c060[];
extern u32 D_801097f0;
extern u32 D_8011a864;
extern f32 D_8010c3cc;
extern f32 D_80107fb0;
extern Gfx *D_8010f850;
extern SolidEntry D_80107ff0[];
extern u16 D_800ff18c;
extern Gfx *D_800ffb40[];
extern u16 D_800ffbc6;
extern Gfx *D_800ffc00[];
extern u8 D_8002e5e0;
extern Gfx *D_80107fc4;
extern u8 D_80105ec0;

u8 func_80011394(HalView *view) {
    FixedMtx scale_mtx;
    Vp_t vp;
    u16 persp_norm;
    f64 frame_pad;
    f32 z0;
    f32 fog_near;
    f32 z1;
    f32 fog_far;
    f32 diff;
    f32 asp;
    f32 fz_val;
    f32 wf;
    f32 blk;
    f64 wd;
    f64 d0;

    func_800271a0(
        D_8010f854,
        &persp_norm,
        view->fov,
        asp,
        (asp = ((f32)view->width / (f32)view->height) * (wf = (f32)D_8010c430.full_h / (wf = (f32)(wd = (f64)D_8010c430.w))), view->near_z * 256.0f),
        (((((u32)view << 1) & 1U) ? (D_8010c502 = 0) : 0),
         asp = asp * D_8010c430.aspect,
         ((((u32)&D_8010c430 << 1) & 1U) ? (D_8010c504 = 0) : 0),
         fz_val = view->far_z,
         ((((u32)D_8010f854 << 1) & 1U) ? (blk = view->fov, D_8010c4c4 = fz_val, D_8010c0b8 = blk) : 0.0f),
         (fz_val = fz_val * 256.0f)),
        1.0f
    );
    guScale(&scale_mtx, 1.0f, 1.0f, -1.0f);
    guMtxCatL(&scale_mtx, D_8010f854, D_8010f854);

    D_8010c4c4 = view->near_z;
    D_8010c0b8 = view->far_z;

    D_8010c502 = view->center_x - view->width / 2;
    D_8010c504 = view->center_y - view->height / 2;
    D_8010c506 = view->center_x + view->width / 2 - 1;

    D_8010c3cc = (f32)(((s32)D_8010f854->i[2][2] << 16) | D_8010f854->f[2][2]) * (1.0f / 65536.0f);
    D_80107fb0 = (f32)(((s32)D_8010f854->i[3][2] << 16) | D_8010f854->f[3][2]) * (1.0f / 65536.0f);
    D_8010c508 = view->center_y + view->height / 2 - 1;

    D_8010c060[D_801097f0].first_solid = (u16)D_8011a864;

    vp.vscale[0] = (view->width * 4) >> 1;
    vp.vscale[1] = (view->height * 4) >> 1;
    vp.vscale[2] = 511;
    vp.vscale[3] = 0;
    vp.vtrans[0] = view->center_x << 2;
    vp.vtrans[1] = view->center_y << 2;
    vp.vtrans[2] = 511;
    vp.vtrans[3] = 0;

    D_8010f850 = func_80008338();
    D_80107ff0[D_8011a864].dl = D_8010f850;
    D_80107ff0[D_8011a864].m1 = 0;
    D_80107ff0[D_8011a864].m2 = 0;
    D_8011a864++;

    {
        Gfx *gp;
        gp = D_8010f850++;
        gp->w0 = 0xE7000000;
        gp->w1 = 0;

        gp = D_8010f850++;
        gp->w0 = 0xE6000000;
        gp->w1 = 0;

        gp = D_8010f850++;
        gp->w0 = 0xE8000000;
        gp->w1 = 0;

        gp = D_8010f850++;
        gp->w0 = 0x01030040;
        gp->w1 = (u32)D_8010f854++;

        gp = D_8010f850++;
        gp->w0 = 0xBC00000E;
        gp->w1 = persp_norm;

        gp = D_8010f850;
        gp->w0 = 0x03800000;
        gp->w1 = 0;
        gp[1].w0 = ((u32)(u16)vp.vscale[0] << 16) | (u16)vp.vscale[1];
        gp[1].w1 = ((u32)(u16)vp.vscale[2] << 16) | (u16)vp.vscale[3];
        gp[2].w0 = ((u32)(u16)vp.vtrans[0] << 16) | (u16)vp.vtrans[1];
        gp[2].w1 = ((u32)(u16)vp.vtrans[2] << 16) | (u16)vp.vtrans[3];
        D_8010f850 += 3;
    }

    z0 = D_8010c430.fog_start;
    if (z0 <= D_8010c4c4) {
        z0 = D_8010c4c4 * 256.0f;
    } else {
        z0 = z0 * 256.0f;
    }
    z0 = (D_8010c3cc * z0 + D_80107fb0) / z0;
    if (z0 < -1.0f) {
        fog_near = 0.0f;
    } else {
        fog_near = (z0 + 1.0f) * 0.5f;
    }

    z1 = D_8010c430.fog_end;
    if (z1 <= D_8010c4c4) {
        z1 = D_8010c4c4 * 256.0f;
    } else {
        z1 = z1 * 256.0f;
    }
    z1 = (D_8010c3cc * z1 + D_80107fb0) / z1;
    if (z1 < -1.0f) {
        fog_far = 0.0f;
    } else {
        fog_far = (z1 + 1.0f) * 0.5f;
    }

    if (fog_far <= fog_near) {
        fog_near = fog_far - 0.0001;
    }
    diff = fog_far - fog_near;

    {
        Gfx *gp;
        gp = D_8010f850++;
        gp->w0 = 0xBC000008;
        gp->w1 = (s32)((0.5f / diff) * 65536.0f);

        gp = D_8010f850++;
        gp->w0 = 0xBC00000A;
        gp->w1 = (s32)(((0.5f - fog_near) / diff) * 65536.0f);

        gp = D_8010f850++;
        gp->w0 = 0xF8000000;
        gp->w1 = ((u32)D_8010c430.fog_r << 24) | ((u32)D_8010c430.fog_g << 16) | ((u32)D_8010c430.fog_b << 8) | 0xFF;
    }

    if (D_8010c430.dup_fb != 0) {
        D_800ffb40[D_800ff18c++] = D_8010f850;
    }

    {
        Gfx *gp = D_8010f850++;
        gp->w0 = 0xED000000;
        gp->w1 = (((s32)((f32)D_8010c430.w * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_8010c430.h * 4.0f) & 0xFFF);
    }

    if (D_8010c430.clear_en != 0 && (*(u32 *)&D_8010c430.clear_en & 0x00FFFF00) != 0) {
        func_80008e1c(D_8010c430.clear_color, D_8010c430.clear_depth);
    } else {
        Gfx *gp = D_8010f850++;
        gp->w0 = 0xFE000000;
        gp->w1 = D_8010c430.zbuf + 0x80000000;

        D_800ffc00[D_800ffbc6++] = D_8010f850;
        if (D_8010c430.bpp >= 24) {
            Gfx *gp2 = D_8010f850++;
            gp2->w0 = 0xFF180000 | ((D_8010c430.w - 1) & 0xFFF);
            gp2->w1 = 0;
        } else {
            Gfx *gp2 = D_8010f850++;
            gp2->w0 = 0xFF100000 | ((D_8010c430.w - 1) & 0xFFF);
            gp2->w1 = 0;
        }
    }

    if (D_8002e5e0 != 0) {
        D_8002e5e0 = 0;
        func_800093a8();
    }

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
    if (D_8010f850 >= D_80107fc4) {
        D_8010f850->w0 = 0xB5000000;
        D_8010f850->w1 = 0;
        D_8010f850 = func_80008338();
    }

    if (D_8010c430.dup_fb != 0) {
        D_800ffb40[D_800ff18c++] = D_8010f850;
    }

    {
        Gfx *gp = D_8010f850++;
        gp->w0 = 0xED000000
            | ((D_8010c502 >= 0) ? (((s32)((f32)(u16)D_8010c502 * 4.0f) & 0xFFF) << 12) : 0)
            | ((D_8010c504 >= 0) ? ((s32)((f32)(u16)D_8010c504 * 4.0f) & 0xFFF) : 0);
        gp->w1 = (((s32)((((u16)D_8010c506 < D_8010c430.w) ? (f32)(u16)D_8010c506 : (f32)(D_8010c430.w - 1)) * 4.0f) & 0xFFF) << 12)
            | ((s32)((((u16)D_8010c508 < D_8010c430.h) ? (f32)(u16)D_8010c508 : (f32)(D_8010c430.h - 1)) * 4.0f) & 0xFFF);
    }

    {
        Gfx *gp = D_8010f850++;
        gp->w0 = 0xB8000000;
        gp->w1 = 0;
    }

    if (view->root != 0) {
        func_8001700c(&D_80105ec0, view->mtx);
        if (!func_80010234(view->root, view->mtx, 0, view)) {
            return 0;
        }
    }

    if (((u32)view << 1) & 1U) {
        func_8001700c(&frame_pad, &frame_pad);
        d0 = (f64)view->fov;
        wd = (f64)view->near_z;
        wf = (f32)(d0 + wd);
        D_8010c4c4 = wf;
    }
    D_8010c060[D_801097f0].end_solid = (u16)D_8011a864;
    func_8001121c(view->bm0, view, 0);
    func_8001121c(view->bm1, view, 1);

    D_801097f0++;
    D_8010c430.frame_counter++;
    if (D_8010c430.frame_counter == 0) {
        D_8010c430.frame_counter = 1;
    }
    return 1;
}
