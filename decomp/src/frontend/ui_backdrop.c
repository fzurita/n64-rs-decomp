/* Merged Pure-C TU: ovl1/ui/ui_backdrop (30 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"

enum HalTexFmt {
    HALTEX_CI4    = 0,
    HALTEX_CI8    = 1,
    HALTEX_RGBA16 = 2,
    HALTEX_RGBA32 = 3,
    HALTEX_I4     = 4,
    HALTEX_I8     = 5
};

typedef struct ImgFmt {
    u16 fmt;
    u16 pad02;
    u16 w;
    u16 h;
    u32 pad08;
    u8 data[4];
} ImgFmt;
typedef struct TileSurf {
    F5_PTR_CELL(struct TileSurf) next;
    F5_PTR_CELL(struct TileSurf) prev;
    u16 cols;
    u16 rows;
    F5_PTR_CELL(u16) tiles;
    u32 pad10;
    s32 flags;
    f32 x;
    f32 y;
    f32 fog;
    f32 scaleX;
    f32 scaleY;
    u8 r, g, b, a;
} TileSurf;
typedef struct Shadow {
    F5_PTR_CELL(TileSurf) l0;
    F5_PTR_CELL(TileSurf) l1;
    F5_PTR_CELL(TileSurf) src;
    f32 size;
    u16 w;
    u16 h;
} Shadow;
typedef struct Backdrop {
    u16 tileW;
    u16 tileH;
    u16 bpp;
    u32 numTiles;
    F5_PTR_CELL(TileSurf) surf;
    F5_PTR_CELL(ImgFmt) fmt;
    F5_PTR_CELL(u16) aux;
    u8 id;
    u32 flags;
    Shadow shadow;
    u16 offX;
    u16 offY;
} Backdrop;
typedef struct JpegDec {
    u8 pad00[0x3C];
    u16 imgW;
    u16 imgH;
} JpegDec;
typedef struct JpegInfo {
    u16 tileW;
    u16 tileH;
    u16 flags;
    s32 fmt;
    s32 reserved0C;
    u8 pad10[0x18];
    u16 offX;
    u16 offY;
} JpegInfo;
typedef struct HalMatDef {
    u16 flags;
    u16 pad02;
    f32 scaleU;
    f32 scaleV;
    u32 blend;
    u32 pad10;
    char name[16];
} HalMatDef;
typedef struct HalTexDef {
    F5_PTR_CELL(void) mip[8];
    F5_PTR_CELL(u8) pal;
    F5_PTR_CELL(char) namePtr;
    u16 w;
    u16 h;
    u8 mipCount;
    u8 alphaShift;
    u16 fmt;
    u32 colorKey;
} HalTexDef;
typedef struct LoadState {
    u32 matName[2];
    u32 texName[2];
    u32 tileIdx;
    HalMatDef mat;
    HalTexDef tex;
    F5_PTR_CELL(JpegDec) dec;
    F5_PTR_CELL(JpegDec) alphaDec;
} LoadState;
typedef struct LoadReq {
    u8 pad00[0x14];
    F5_PTR_CELL(Backdrop) bd;
    char name[0x40];
    s32 replyQueue;
    s32 replyVal;
} LoadReq;
typedef struct ReplyMsg {
    u8 pad00[0x14];
    union {
        s32 val;
#ifdef PC_PORT
        /* N64 BE reads low byte of u32 msg.val at +0x17; on little-endian PC_PORT
         * the low byte sits at +0x14. */
        struct { u8 valLow; u8 pad[3]; } b;
#else
        struct { u8 pad[3]; u8 valLow; } b;
#endif
    } u;
} ReplyMsg;

extern u8 g_BackdropCount;
extern u16 g_BackdropShadowLRMat;
extern u16 g_BackdropShadowTDMat;
extern F5_PTR_CELL(Backdrop) g_FadeTheLayer;
extern F5_PTR_CELL(Backdrop) g_FadeLayerActive;
extern s32 g_jpeg_stream_next_seq;
extern s32 g_jpeg_stream_task_id;
extern s32 g_GameThreadId;
extern s32 g_render_opt_flags;
extern u8 g_FadeFullFrames;
extern f32 g_FadeRate;
extern char g_BackdropAlphaNameBuf[];

extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void * name_table_entry_walk(void *, void *);
extern u16 hal_MaterialCreateAuto(void *, void *, s32);
extern void jpeg_destroy_context(void *);
extern s32 drive_completion_release(s32, s32, void *, s32);
extern void ui_layer_list_insert_sorted(void *, void *, s32);
extern void LayerPool_SetVisible(void *, void *, u8);
extern JpegDec *jpeg_open(char *, JpegInfo *, char *, u32);
extern s32 sprintf(char *, char *, ...);
extern void *memcpy(void *, const void *, u32);
extern void c_memcpy(void *, void *, s32);
extern ImgFmt *asset_load_file(char *);
extern LoadReq *drive_sync_wait_result(s32);
extern s32 engine_task_yield(s32);
extern u16 hal_MaterialReload(s32, void *, void *, s32);
extern s32 jpeg_decode_tile(void *, void *);
extern f32 math_ease_in_out_quad(f32);
extern s32 engine_task_alloc(u16, u32, u8, void *);
extern s32 engine_task_start(s32);
extern void * queue_sync_acquire_gate(s32);
extern s32 engine_task_destroy(s32);
extern s32 attract_state_word_set_b(s32);
extern s32 attract_state_word_set_a(s32);
extern void ui_layer_list_remove(void *, void *);
extern u32 strlen(const char *);
extern u8 ui_layer_list_is_visible(void *, TileSurf *);
void backdrop_jpeg_decode_tiles(Backdrop *bd, LoadState *st, u16 count);
void backdrop_jpeg_close(Backdrop *bd, LoadState *st);
Backdrop *backdrop_page_alloc(s32 fmt, s16 tileW, s16 tileH, s32 flags);
char *Backdrop_MakeAlphaName(const char *path);
void ui_layer_shadow_create(void *pool, Shadow *sh, TileSurf *src, u16 w, s32 h, f32 size, u8 layerOrder);
void ui_layer_shadow_update(void *view, void *pool, Shadow *sh, f32 offset);

static const char s_bd_fmt[] = "backdrop/%s";
static const char s_p_name[] = "P____";
static const char s_q_name[] = "Q_____";

void Backdrop_OpenImages(Backdrop *bd, LoadState *st, char *name, u32 threadId) {
    char path[0x30];
    JpegInfo ji;
    char err[4];
    s32 alphaSz;
    s32 pixelCount;

    ji.tileW = bd->tileW;
    ji.tileH = bd->tileH;
    ji.offX = bd->offX;
    ji.offY = bd->offY;
    ji.fmt = F5_PTR_GET(bd->fmt, ImgFmt)->fmt;
    ji.reserved0C = 0;
    ji.flags = 0x150;
    if (bd->offX != 0 && bd->offY != 0) {
        ji.flags = 0x1D0;
    }

    sprintf(path, (char *)s_bd_fmt, name);
    F5_PTR_SET(st->dec, JpegDec, jpeg_open(path, &ji, err, threadId));
    if (F5_PTR_GET(bd->fmt, ImgFmt)->w == 0) {
        TileSurf *surf;
        u32 i;

        F5_PTR_GET(bd->fmt, ImgFmt)->w = F5_PTR_GET(st->dec, JpegDec)->imgW;
        F5_PTR_GET(bd->fmt, ImgFmt)->h = F5_PTR_GET(st->dec, JpegDec)->imgH;
        switch (F5_PTR_GET(bd->fmt, ImgFmt)->fmt) {
        case HALTEX_RGBA16:
            bd->bpp = 4;
            break;
        case HALTEX_RGBA32:
            bd->bpp = 8;
            break;
        case HALTEX_I8:
            bd->bpp = 2;
            break;
        case HALTEX_I4:
            bd->bpp = 1;
            break;
        }
        bd->numTiles = (((F5_PTR_GET(bd->fmt, ImgFmt)->w + bd->tileW) - 1) / (s32)bd->tileW) *
                       (((F5_PTR_GET(bd->fmt, ImgFmt)->h + bd->tileH) - 1) / (s32)bd->tileH);
        F5_PTR_SET(bd->aux, u16, heap_alloc(bd->numTiles * 2, 0));
        for (i = 0; i < bd->numTiles; i++) {
            F5_PTR_GET(bd->aux, u16)[i] = 0xFFFF;
        }
        if (F5_PTR_GET(bd->surf, TileSurf) == NULL) {
            F5_PTR_SET(bd->surf, TileSurf, heap_alloc(0x30, 0));
            mem_fill_byte_fast(F5_PTR_GET(bd->surf, TileSurf), 0, 0x30);
        }
        surf = F5_PTR_GET(bd->surf, TileSurf);
        F5_PTR_SET(surf->tiles, u16, heap_alloc(bd->numTiles * 2, 0));
        surf->cols = F5_PTR_GET(st->dec, JpegDec)->imgW / bd->tileW;
        surf->rows = F5_PTR_GET(st->dec, JpegDec)->imgH / bd->tileH;
        surf->scaleX = 1.0f;
        surf->scaleY = 1.0f;
        surf->r = 0xFF;
        surf->g = 0xFF;
        surf->b = 0xFF;
        surf->a = 0xFF;
    }

    memcpy(st->matName, s_p_name, 6);
    memcpy(st->texName, s_q_name, 7);
    ((char *)st->matName)[1] = bd->id + 'A';
    ((char *)st->texName)[1] = bd->id + 'A';
    mem_fill_byte_fast(&st->mat, 0, 0x24);
    mem_fill_byte_fast(&st->tex, 0, 0x34);
    name_table_entry_walk(st->mat.name, &st->matName);
    F5_PTR_SET(st->tex.namePtr, char, (char *)&st->texName);
    st->tex.w = bd->tileW;
    st->tex.h = bd->tileH;
    st->tex.mipCount = 1;
    st->tex.fmt = F5_PTR_GET(bd->fmt, ImgFmt)->fmt;

    if (bd->flags & 6) {
        if (bd->flags & 2) {
            st->tex.fmt |= 0x800;
            ji.fmt = 4;
        }
        if (bd->flags & 4) {
            st->tex.fmt |= 0x400;
            ji.fmt = 5;
        }
        ji.tileW = bd->tileW >> 1;
        ji.tileH = bd->tileH >> 1;
        st->tex.alphaShift = 1;
        F5_PTR_SET(st->alphaDec, JpegDec, jpeg_open(Backdrop_MakeAlphaName(path), &ji, err, threadId));
    }

    pixelCount = bd->tileW * bd->tileH;
    {
        s32 texSz = (pixelCount * bd->bpp) / 2;
        alphaSz = (bd->flags & 6) ? (pixelCount / 4) : 0;
        F5_PTR_SET(st->tex.mip[0], void, heap_alloc(texSz, 0));
    }
    if (bd->flags & 6) {
        F5_PTR_SET(st->tex.mip[1], void, heap_alloc(alphaSz, 0));
    }
    st->tileIdx = 0;
}

static __inline__ Backdrop *Backdrop_Alloc(u16 fmt, s16 tileW, s16 tileH, u32 flags) {
    Backdrop *bd = heap_alloc(0x38, 0);
    mem_fill_byte_fast(bd, 0, 0x38);
    F5_PTR_SET(bd->fmt, ImgFmt, heap_alloc(0x10, 0));
    mem_fill_byte_fast(F5_PTR_GET(bd->fmt, ImgFmt), 0, 0x10);
    F5_PTR_GET(bd->fmt, ImgFmt)->fmt = fmt;
    bd->id = g_BackdropCount++;
    bd->flags = flags;
    bd->tileW = tileW;
    bd->tileH = tileH;
    return bd;
}

static const char s_fmt_03ld[] = "%03ld";

Backdrop *Backdrop_CreateSub(Backdrop *src, u16 w, u16 h, s32 flags, s16 offX, s16 offY) {
    Backdrop *bd;
    TileSurf *surf;

    bd = Backdrop_Alloc(F5_PTR_GET(src->fmt, ImgFmt)->fmt, src->tileW, src->tileH, flags);
    g_BackdropCount--;
    bd->id = src->id;
    F5_PTR_GET(bd->fmt, ImgFmt)->w = w;
    F5_PTR_GET(bd->fmt, ImgFmt)->h = h;
    bd->offX = offX;
    bd->offY = offY;

    switch (F5_PTR_GET(bd->fmt, ImgFmt)->fmt) {
    case HALTEX_RGBA16:
        bd->bpp = 4;
        break;
    case HALTEX_RGBA32:
        bd->bpp = 8;
        break;
    case HALTEX_I8:
        bd->bpp = 2;
        break;
    case HALTEX_I4:
        bd->bpp = 1;
        break;
    }

    bd->numTiles = (((F5_PTR_GET(bd->fmt, ImgFmt)->w + bd->tileW) - 1) / (s32)bd->tileW) *
                   (((F5_PTR_GET(bd->fmt, ImgFmt)->h + bd->tileH) - 1) / (s32)bd->tileH);
    F5_PTR_SET(bd->aux, u16, heap_alloc(bd->numTiles * 2, 0));
    F5_PTR_SET(bd->surf, TileSurf, heap_alloc(0x30, 0));
    mem_fill_byte_fast(F5_PTR_GET(bd->surf, TileSurf), 0, 0x30);
    surf = F5_PTR_GET(bd->surf, TileSurf);
    F5_PTR_SET(surf->tiles, u16, heap_alloc(bd->numTiles * 2, 0));
    surf->cols = (u16)((u32)w / (u32)bd->tileW);
    surf->rows = (u16)((u32)h / (u32)bd->tileH);
    surf->scaleX = 1.0f;
    surf->scaleY = 1.0f;
    surf->r = 0xFF;
    surf->g = 0xFF;
    surf->b = 0xFF;
    surf->a = 0xFF;
    return bd;
}

Backdrop *backdrop_load_tiled(char *name, u16 tileW, u16 tileH, u8 useClamp) {
    u32 matName[2];
    u32 texName[2];
    char path[0x40];
    HalTexDef tex;
    HalMatDef mat;
    Backdrop *bd;
    TileSurf *surf;
    s32 palEntries;
    u8 *pixels;
    u32 i;
    u32 y;

    bd = heap_alloc(0x38, 0);
    mem_fill_byte_fast(bd, 0, 0x38);
    sprintf(path, (char *)s_bd_fmt, name);
    F5_PTR_SET(bd->fmt, ImgFmt, asset_load_file(path));
    bd->flags = 0;
    bd->tileW = tileW;
    bd->tileH = tileH;
    bd->bpp = 2;
    bd->id = g_BackdropCount++;

    palEntries = 0x100;
    if ((F5_PTR_GET(bd->fmt, ImgFmt)->fmt & 0xF) == 0) {
        bd->bpp = 1;
        palEntries = 0x10;
    }
    if ((F5_PTR_GET(bd->fmt, ImgFmt)->fmt & 0xF) == 2) {
        bd->bpp = 4;
    }
    if ((F5_PTR_GET(bd->fmt, ImgFmt)->fmt & 0xF) == 3) {
        bd->bpp = 8;
    }

    bd->numTiles = ((F5_PTR_GET(bd->fmt, ImgFmt)->w + bd->tileW) - 1) / (s32)bd->tileW;
    bd->numTiles *= ((F5_PTR_GET(bd->fmt, ImgFmt)->h + bd->tileH) - 1) / (s32)bd->tileH;
    F5_PTR_SET(bd->aux, u16, heap_alloc(bd->numTiles * 2, 0));
    for (i = 0; i < bd->numTiles; i++) {
        F5_PTR_GET(bd->aux, u16)[i] = 0xFFFF;
    }

    surf = heap_alloc(0x30, 0);
    F5_PTR_SET(bd->surf, TileSurf, surf);
    mem_fill_byte_fast(surf, 0, 0x30);
    F5_PTR_SET(F5_PTR_GET(bd->surf, TileSurf)->tiles, u16, heap_alloc(bd->numTiles * 2, 0));

    memcpy(matName, s_p_name, 6);
    memcpy(texName, s_q_name, 7);
    ((char *)matName)[1] = bd->id + 'A';
    ((char *)texName)[1] = bd->id + 'A';
    mem_fill_byte_fast(&mat, 0, 0x24);
    mem_fill_byte_fast(&tex, 0, 0x34);
    name_table_entry_walk(mat.name, matName);
    F5_PTR_SET(tex.namePtr, char, (char *)texName);
    tex.w = bd->tileW;
    tex.h = bd->tileH;
    tex.mipCount = 1;
    tex.fmt = F5_PTR_GET(bd->fmt, ImgFmt)->fmt | (useClamp != 0 ? 0x2000 : 0);
    F5_PTR_SET(tex.pal, u8, F5_PTR_GET(bd->fmt, ImgFmt)->data);
    F5_PTR_SET(tex.mip[0], void, heap_alloc((bd->tileW * bd->tileH * bd->bpp) / 2, 0));

    pixels = F5_PTR_GET(bd->fmt, ImgFmt)->data + ((F5_PTR_GET(bd->fmt, ImgFmt)->fmt & 0x8000) ? (palEntries * 4) : (palEntries * 3));
    if ((F5_PTR_GET(bd->fmt, ImgFmt)->fmt & 0xF) == 4 || (F5_PTR_GET(bd->fmt, ImgFmt)->fmt & 0xF) == 5 || (F5_PTR_GET(bd->fmt, ImgFmt)->fmt & 0xF) == 2 || (F5_PTR_GET(bd->fmt, ImgFmt)->fmt & 0xF) == 3) {
        pixels = F5_PTR_GET(bd->fmt, ImgFmt)->data;
    }

    for (i = 0; i < bd->numTiles; i++) {
        u32 cols;
        u32 baseOff;

        sprintf(&mat.name[2], (char *)s_fmt_03ld, i);
        sprintf(&F5_PTR_GET(tex.namePtr, char)[2], (char *)s_fmt_03ld, i);
        cols = F5_PTR_GET(bd->fmt, ImgFmt)->w / bd->tileW;
        baseOff = (i % cols) * bd->tileW;
        baseOff += (i / cols) * bd->tileH * F5_PTR_GET(bd->fmt, ImgFmt)->w;
        baseOff *= bd->bpp;
        baseOff >>= 1;
        for (y = 0; y < bd->tileH; y++) {
            c_memcpy(F5_PTR_GET(tex.mip[0], u8) + ((y * bd->tileW * bd->bpp) >> 1), pixels + (s32)(baseOff + ((y * F5_PTR_GET(bd->fmt, ImgFmt)->w * bd->bpp) >> 1)), (bd->tileW * bd->bpp) / 2);
        }
        F5_PTR_GET(bd->aux, u16)[i] = F5_PTR_GET(surf->tiles, u16)[i] = hal_MaterialCreateAuto(&mat, &tex, 1);
    }

    heap_free(F5_PTR_GET(tex.mip[0], u8));
    surf->cols = F5_PTR_GET(bd->fmt, ImgFmt)->w / bd->tileW;
    surf->rows = F5_PTR_GET(bd->fmt, ImgFmt)->h / bd->tileH;
    surf->scaleX = 1.0f;
    surf->scaleY = 1.0f;
    surf->r = 0xFF;
    surf->g = 0xFF;
    surf->b = 0xFF;
    surf->a = 0xFF;
    heap_free(F5_PTR_GET(bd->fmt, ImgFmt));
    F5_PTR_SET(bd->fmt, ImgFmt, NULL);
    return bd;
}

static const char s_alpha_ext[] = "alpha";
static const HalMatDef s_fade_mat_template = {1, 0, 1.0f, 1.0f, 0, 0, "P____"};
#ifdef PC_PORT
/* On N64, .ovl1.rodata lives in writable RDRAM so mutating s_p_name[1] in
 * Fade_CreateLayer succeeds. On PC (Win64/ELF), static const lives in
 * read-only .rdata/.rodata and faults (0xC0000005); use writable .data
 * (<4 GiB in PE/no-pie image) so F5_PTR_SET remains 32-bit safe. */
static char s_pc_fade_tex_name[8] = "P____";
static const HalTexDef s_fade_tex_template = {{0}, 0, 0, 0, 0, 1, 0, 4, 0};
#else
static const HalTexDef s_fade_tex_template = {{NULL}, NULL, (char *)s_p_name, 0, 0, 1, 0, 4, 0};
#endif

Backdrop *Fade_CreateLayer(s16 w, s16 h) {
    HalMatDef mat;
    HalTexDef tex;
    Backdrop *bd;
    TileSurf *surf;
    s32 bufSz;
    u16 matId;
    u32 i;

    mat = s_fade_mat_template;
    tex = s_fade_tex_template;
#ifdef PC_PORT
    F5_PTR_SET(tex.namePtr, char, s_pc_fade_tex_name);
#endif

    bd = heap_alloc(0x38, 0);
    mem_fill_byte_fast(bd, 0, 0x38);
    bd->tileW = 0x40;
    bd->tileH = 0x10;
    bd->bpp = 1;
    bd->numTiles = w / (s32)bd->tileW;
    bd->numTiles *= h / (s32)bd->tileH;
    F5_PTR_SET(bd->aux, u16, heap_alloc(bd->numTiles * 2, 0));
    surf = heap_alloc(0x30, 0);
    F5_PTR_SET(bd->surf, TileSurf, surf);
    mem_fill_byte_fast(surf, 0, 0x30);
    F5_PTR_SET(surf->tiles, u16, heap_alloc(bd->numTiles * 2, 0));

    bufSz = (s32)(bd->tileW * bd->tileH * bd->bpp) / 2;
    tex.w = bd->tileW;
    tex.h = bd->tileH;
    tex.mipCount = 1;
    tex.alphaShift = 0;
    F5_PTR_SET(tex.mip[0], void, heap_alloc(bufSz, 0));
    mem_fill_byte_fast(F5_PTR_GET(tex.mip[0], void), 0xFF, bufSz);

    F5_PTR_GET(tex.namePtr, u8)[1] = g_BackdropCount + 'A';
    mat.name[1] = g_BackdropCount + 'A';
    F5_PTR_GET(surf->tiles, u16)[0] = F5_PTR_GET(bd->aux, u16)[0] = hal_MaterialCreateAuto(&mat, &tex, 1);
    heap_free(F5_PTR_GET(tex.mip[0], void));

    surf->cols = w / (s32)bd->tileW;
    surf->rows = h / (s32)bd->tileH;
    surf->scaleY = 1.0f;
    surf->scaleX = 1.0f;

    for (i = 1; i < bd->numTiles; i++) {
        F5_PTR_GET(surf->tiles, u16)[i] = F5_PTR_GET(surf->tiles, u16)[0];
        F5_PTR_GET(bd->aux, u16)[i] = 0xFFFF;
    }

    bd->id = g_BackdropCount++;
    return bd;
}

static __inline__ void Backdrop_DecodeTiles_inline(Backdrop *bd, LoadState *st, u16 numTiles) {
    u32 i;
    for (i = 0; i < numTiles; i++) {
        sprintf(&st->mat.name[2], (char *)s_fmt_03ld, st->tileIdx);
        sprintf(&F5_PTR_GET(st->tex.namePtr, char)[2], (char *)s_fmt_03ld, st->tileIdx);
        jpeg_decode_tile(F5_PTR_GET(st->dec, void), F5_PTR_GET(st->tex.mip[0], void));
        if (bd->flags & 6) {
            jpeg_decode_tile(F5_PTR_GET(st->alphaDec, void), F5_PTR_GET(st->tex.mip[1], void));
        }
        {
            u16 *slot = F5_PTR(u16, (u32)(st->tileIdx * 2) + F5_PTR_ADDR(F5_PTR_GET(bd->aux, u16)));
            *slot = (*slot == 0xFFFF)
                ? hal_MaterialCreateAuto(&st->mat, &st->tex, 0)
                : hal_MaterialReload(*slot, &st->mat, &st->tex, 0);
        }
        F5_PTR_GET(F5_PTR_GET(bd->surf, TileSurf)->tiles, u16)[st->tileIdx] = F5_PTR_GET(bd->aux, u16)[st->tileIdx];
        st->tileIdx++;
    }
}

static __inline__ void Backdrop_CloseImages(Backdrop *bd, LoadState *st) {
    if (bd->flags & 6) {
        heap_free(F5_PTR_GET(st->tex.mip[1], void));
        jpeg_destroy_context(F5_PTR_GET(st->alphaDec, void));
    }
    heap_free(F5_PTR_GET(st->tex.mip[0], void));
    jpeg_destroy_context(F5_PTR_GET(st->dec, void));
}

void Backdrop_DecodeTiles(s32 *threadId) {
    ReplyMsg msg;
    LoadState st;
    LoadReq *req;
    u32 i;

    for (;;) {
        req = drive_sync_wait_result(*threadId);
        Backdrop_OpenImages(F5_PTR_GET(req->bd, Backdrop), &st, req->name, *threadId);
        for (i = 0; i < F5_PTR_GET(req->bd, Backdrop)->numTiles; i++) {
            Backdrop_DecodeTiles_inline(F5_PTR_GET(req->bd, Backdrop), &st, 1);
            engine_task_yield(*threadId);
        }
        Backdrop_CloseImages(F5_PTR_GET(req->bd, Backdrop), &st);
        msg.u.val = req->replyVal;
        drive_completion_release(*threadId, req->replyQueue, &msg, 0);
        heap_free(req);
    }
}

static const HalMatDef s_mat_lr = {1, 0, 1.0f, 1.0f, 0, 0, "GRAD1"};
static const HalMatDef s_mat_td = {1, 0, 1.0f, 1.0f, 0, 0, "GRAD2"};
static const char s_grad1a[] = "GRAD1A";
#ifdef PC_PORT
static const HalTexDef s_tex_lr = {{0}, 0, 0, 64, 8, 1, 0, 0x0405, 0};
static const char s_grad2a[] = "GRAD2A";
static const HalTexDef s_tex_td = {{0}, 0, 0, 8, 64, 1, 0, 0x0405, 0};
#else
static const HalTexDef s_tex_lr = {{NULL}, NULL, (char *)s_grad1a, 64, 8, 1, 0, 0x0405, 0};
static const char s_grad2a[] = "GRAD2A";
static const HalTexDef s_tex_td = {{NULL}, NULL, (char *)s_grad2a, 8, 64, 1, 0, 0x0405, 0};
#endif

void backdrop_gradient_tex_init(f32 scale) {
    u8 opaque[512];
    u8 alphaTD[512];
    u8 alphaLR[512];
    HalMatDef matLR;
    HalMatDef matTD;
    HalTexDef texLR;
    HalTexDef texTD;
    u32 i;
    u32 j;

    matLR = s_mat_lr;
    matTD = s_mat_td;
    texLR = s_tex_lr;
    texTD = s_tex_td;
#ifdef PC_PORT
    F5_PTR_SET(texLR.namePtr, char, (char *)s_grad1a);
    F5_PTR_SET(texTD.namePtr, char, (char *)s_grad2a);
#endif

    for (i = 0; i < 64; i++) {
        for (j = 0; j < 8; j++) {
            f32 v;
            opaque[i * 8 + j] = 0xFF;
            v = math_ease_in_out_quad((f32)i / 64.0f) * 1746.0f;
            if (scale < v) {
                v = scale;
            }
            alphaTD[i * 8 + j] = (u8)(u32)v;
            alphaLR[j * 64 + i] = (u8)(u32)v;
        }
    }

    F5_PTR_SET(texTD.mip[0], void, opaque);
    F5_PTR_SET(texTD.mip[1], void, alphaTD);
    F5_PTR_SET(texLR.mip[0], void, opaque);
    F5_PTR_SET(texLR.mip[1], void, alphaLR);

    g_BackdropShadowLRMat = hal_MaterialCreateAuto(&matLR, &texLR, 1);
    g_BackdropShadowTDMat = hal_MaterialCreateAuto(&matTD, &texTD, 1);
}

Backdrop *backdrop_jpeg_create(char *name, s32 fmt, s16 tileW, s16 tileH, s32 flags, s32 threadId) {
    LoadState ctx;
    Backdrop *bd;
    TileSurf *s;
    u32 i;

    bd = backdrop_page_alloc(fmt, tileW, tileH, flags);
    Backdrop_OpenImages(bd, &ctx, name, threadId);
    backdrop_jpeg_decode_tiles(bd, &ctx, (u16)bd->numTiles);
    s = F5_PTR_GET(bd->surf, TileSurf);
    s->cols = F5_PTR_GET(ctx.dec, JpegDec)->imgW / tileW;
    s->rows = F5_PTR_GET(ctx.dec, JpegDec)->imgH / tileH;
    s->scaleX = 1.0f;
    s->scaleY = 1.0f;
    s->r = 0xFF;
    s->g = 0xFF;
    s->b = 0xFF;
    s->a = 0xFF;
    for (i = 0; i < bd->numTiles; i++) {
        F5_PTR_GET(s->tiles, u16)[i] = F5_PTR_GET(bd->aux, u16)[i];
    }
    backdrop_jpeg_close(bd, &ctx);
    return bd;
}

void Backdrop_Reload(Backdrop *bd, char *name, s32 threadId) {
    LoadState loadCtx;

    Backdrop_OpenImages(bd, &loadCtx, name, threadId);
    backdrop_jpeg_decode_tiles(bd, &loadCtx, (u16)bd->numTiles);
    backdrop_jpeg_close(bd, &loadCtx);
}

void Backdrop_Release(void *bd) {
    g_BackdropCount -= 1;
}

void Backdrop_SetPosition(Backdrop *bd, s16 x, s16 y) {
    F5_PTR_GET(bd->surf, TileSurf)->x = (f32) x;
    F5_PTR_GET(bd->surf, TileSurf)->y = (f32) y;
}

void *Backdrop_GetLayer(Backdrop *bd) {
    return F5_PTR_GET(bd->surf, TileSurf);
}

void backdrop_jpeg_decode_tiles(Backdrop *bd, LoadState *st, u16 count) {
    u32 i;
    for (i = 0; i < count; i++) {
        sprintf(&st->mat.name[2], (char *)s_fmt_03ld, st->tileIdx);
        sprintf(F5_PTR_GET(st->tex.namePtr, char) + 2, (char *)s_fmt_03ld, st->tileIdx);
        jpeg_decode_tile(F5_PTR_GET(st->dec, void), F5_PTR_GET(st->tex.mip[0], void));
        if (bd->flags & 6) {
            jpeg_decode_tile(F5_PTR_GET(st->alphaDec, void), F5_PTR_GET(st->tex.mip[1], void));
        }
        {
            u16 *slot = F5_PTR(u16, (u32)(st->tileIdx * 2) + F5_PTR_ADDR(F5_PTR_GET(bd->aux, u16)));
            *slot = (*slot == 0xFFFF)
                ? hal_MaterialCreateAuto(&st->mat, &st->tex, 0)
                : hal_MaterialReload(*slot, &st->mat, &st->tex, 0);
        }
        F5_PTR_GET(F5_PTR_GET(bd->surf, TileSurf)->tiles, u16)[st->tileIdx] = F5_PTR_GET(bd->aux, u16)[st->tileIdx];
        st->tileIdx++;
    }
}

void backdrop_jpeg_close(Backdrop *bd, LoadState *st) {
    if (bd->flags & 6) {
        heap_free(F5_PTR_GET(st->tex.mip[1], void));
        jpeg_destroy_context(F5_PTR_GET(st->alphaDec, JpegDec));
    }
    heap_free(F5_PTR_GET(st->tex.mip[0], void));
    jpeg_destroy_context(F5_PTR_GET(st->dec, JpegDec));
}

void jpeg_stream_start(u8 priority) {
    s32 taskId;

    g_jpeg_stream_next_seq = 1;
    taskId = engine_task_alloc(8, 0x800, priority, &Backdrop_DecodeTiles);
    g_jpeg_stream_task_id = taskId;
    engine_task_start(taskId);
}

void jpeg_stream_stop(void) {
    engine_task_destroy(g_jpeg_stream_task_id);
    do {

    } while (queue_sync_acquire_gate(g_GameThreadId) != 0);
    g_jpeg_stream_task_id = -1;
}

u8 jpeg_stream_request(void *bd, char *name) {
    LoadReq *obj = (LoadReq *)heap_alloc(0x60, 0);

    mem_fill_byte_fast(obj, 0, 0x60);
    F5_PTR_SET(obj->bd, Backdrop, (Backdrop *)bd);
    obj->replyQueue = g_GameThreadId;
    obj->replyVal = g_jpeg_stream_next_seq;
    name_table_entry_walk(obj->name, name);
    drive_completion_release(g_GameThreadId, g_jpeg_stream_task_id, obj, 0);
    g_jpeg_stream_next_seq++;
    return (u8)obj->replyVal;
}

s32 jpeg_stream_is_done(u8 *outSeq) {
    ReplyMsg *msg;

    msg = queue_sync_acquire_gate(g_GameThreadId);
    if (msg != NULL) {
        *outSeq = msg->u.b.valLow;
    }
    return msg != NULL;
}

void Fade_Init(void) {
    F5_PTR_SET(g_FadeTheLayer, Backdrop, Fade_CreateLayer(0x40, 0x10));
}

void Fade_Begin(void *pool, HalView *view, f32 rate) {
    if (F5_PTR_GET(g_FadeLayerActive, Backdrop) == NULL) {
        Backdrop *theLayer = F5_PTR_GET(g_FadeTheLayer, Backdrop);
        TileSurf *l = F5_PTR_GET(theLayer->surf, TileSurf);
        g_FadeFullFrames = 0;
        g_FadeRate = rate * 30.0f;
        F5_PTR_SET(g_FadeLayerActive, Backdrop, F5_PTR_GET(g_FadeTheLayer, Backdrop));
        l->scaleX = (f32)view->width / 64.0f;
        l->scaleY = (f32)view->height / 16.0f;
        l->x = -((f32)view->width / 2.0f);
        l->y = -((f32)view->height / 2.0f);
        l->fog = -100.0f;
        l->flags |= 0x02400003;
        ui_layer_list_insert_sorted(pool, l, 0);
        LayerPool_SetVisible(pool, l, 1);
    }
    if (!(g_render_opt_flags & 0x80)) {
        attract_state_word_set_b(8);
    }
}

u8 Fade_Update(void *pool, HalView *view, f32 dt) {
    if (F5_PTR_GET(g_FadeLayerActive, Backdrop) != NULL) {
        Backdrop *active = F5_PTR_GET(g_FadeLayerActive, Backdrop);
        f32 val = (g_FadeRate * dt) + (f32)F5_PTR_GET(active->surf, TileSurf)->a;
        if (val >= 255.0f) {
            F5_PTR_GET(active->surf, TileSurf)->a = 255;
            g_FadeFullFrames++;
            if (g_FadeFullFrames >= 7) {
                return 1;
            }
        } else {
            F5_PTR_GET(active->surf, TileSurf)->a = (u8)val;
        }
    }
    return 0;
}

f32 Fade_GetProgress(void) {
    f32 progress;

    progress = 1.0f;
    if (F5_PTR_GET(g_FadeLayerActive, Backdrop) != NULL) {
        Backdrop *active = F5_PTR_GET(g_FadeLayerActive, Backdrop);
        progress = 1.0f - ((f32)(s32)F5_PTR_GET(active->surf, TileSurf)->a / 255.0f);
    }
    return progress;
}

s32 Fade_IsActive(void) {
    return F5_PTR_GET(g_FadeLayerActive, Backdrop) != NULL;
}

void Fade_End(void *pool, HalView *view) {
    if (F5_PTR_GET(g_FadeLayerActive, Backdrop) != NULL) {
        ui_layer_list_remove(pool, F5_PTR_GET(F5_PTR_GET(g_FadeLayerActive, Backdrop)->surf, TileSurf));
        F5_PTR_SET(g_FadeLayerActive, Backdrop, NULL);
        g_BackdropCount -= 1;
        if (!(g_render_opt_flags & 0x80)) {
            attract_state_word_set_a(8);
        }
    }
}

Backdrop *backdrop_page_alloc(s32 fmt, s16 tileW, s16 tileH, s32 flags) {
    Backdrop *obj;
    ImgFmt *sub;

    obj = heap_alloc(0x38, 0);
    mem_fill_byte_fast(obj, 0, 0x38);
    sub = heap_alloc(0x10, 0);
    F5_PTR_SET(obj->fmt, ImgFmt, sub);
    mem_fill_byte_fast(sub, 0, 0x10);
    F5_PTR_GET(obj->fmt, ImgFmt)->fmt = fmt;
    obj->flags = flags;
    obj->tileW = tileW;
    obj->tileH = tileH;
    obj->id = g_BackdropCount++;
    return obj;
}

void Backdrop_CopyTileIds(Backdrop *dst, Backdrop *src, u16 offset) {
    u32 i;

    for (i = 0; i < dst->numTiles; i++) {
        F5_PTR_GET(F5_PTR_GET(dst->surf, TileSurf)->tiles, u16)[i] = F5_PTR_GET(dst->aux, u16)[i] = F5_PTR_GET(src->aux, u16)[i + offset];
    }
}

char *Backdrop_MakeAlphaName(const char *path) {
    const char *ext = s_alpha_ext;
    s32 len;
    u32 i;

    name_table_entry_walk(g_BackdropAlphaNameBuf, path);
    len = strlen(g_BackdropAlphaNameBuf);
    for (i = 0; i < strlen(ext) + 1; i++) {
        g_BackdropAlphaNameBuf[len + i] = ext[i];
    }
    return g_BackdropAlphaNameBuf;
}

void backdrop_shadow_create(void *pool, Backdrop *host, f32 size, u8 layerOrder) {
    ImgFmt *sub = F5_PTR_GET(host->fmt, ImgFmt);
    TileSurf *layer = F5_PTR_GET(host->surf, TileSurf);

    ui_layer_shadow_create(pool, &host->shadow, layer, sub->w, sub->h, size, layerOrder);
}

void backdrop_shadow_update(void *view, void *pool, Backdrop *host, f32 offset) {
    ui_layer_shadow_update(view, pool, &host->shadow, offset);
}

void ui_layer_shadow_create(void *pool, Shadow *sh, TileSurf *src, u16 w, s32 h, f32 size, u8 layerOrder) {
    s32 order;
    TileSurf *l0;
    TileSurf *l1;

    l0 = heap_alloc(0x30, 0);
    F5_PTR_SET(sh->l0, TileSurf, l0);
    l1 = heap_alloc(0x30, 0);
    F5_PTR_SET(sh->l1, TileSurf, l1);
    mem_fill_byte_fast(l0, 0, 0x30);
    mem_fill_byte_fast(l1, 0, 0x30);
    F5_PTR_SET(sh->src, TileSurf, src);
    sh->w = w;
    order = layerOrder;
    sh->size = size;
    sh->h = (u16) h;
    F5_PTR_SET(l0->tiles, u16, &g_BackdropShadowLRMat);
    F5_PTR_SET(l1->tiles, u16, &g_BackdropShadowTDMat);
    l1->rows = 1;
    l1->cols = 1;
    l0->rows = 1;
    l0->cols = 1;
    l1->flags = 0x23;
    l0->flags = 0x23;
    ui_layer_list_insert_sorted(pool, l0, order);
    ui_layer_list_insert_sorted(pool, l1, order);
}

void ui_layer_shadow_update(void *view, void *pool, Shadow *sh, f32 offset) {
    TileSurf *l0 = F5_PTR_GET(sh->l0, TileSurf);
    TileSurf *l1 = F5_PTR_GET(sh->l1, TileSurf);
    TileSurf *src = F5_PTR_GET(sh->src, TileSurf);
    u8 vis;

    l0->scaleX = ((f32)sh->w + sh->size) * 0.015625f;
    l0->scaleY = (sh->size * 0.125f) * 1.25f;
    l1->scaleX = sh->size * 0.125f;
    l1->scaleY = ((f32)sh->h + ((sh->size * 0.0f) * 0.5f)) * 0.015625f;

    l0->scaleX *= src->scaleX;
    l1->scaleX *= src->scaleX;
    l0->scaleY *= src->scaleY;
    l1->scaleY *= src->scaleY;

    l0->x = src->x + offset;
    l0->y = (src->y + offset) + ((f32)sh->h * src->scaleY);
    l1->x = (src->x + offset) + ((f32)sh->w * src->scaleX);
    l1->y = src->y + offset;

    l1->a = src->a;
    l0->a = l1->a;
    vis = (l0->a != 0) ? ui_layer_list_is_visible(view, src) : 0;
    LayerPool_SetVisible(pool, l0, vis);
    LayerPool_SetVisible(pool, l1, vis);
}
