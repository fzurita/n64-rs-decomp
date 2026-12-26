/* Merged Pure-C TU: ovl1/ui/ui_backdrop (30 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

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
    u8 pad08[8];
} ImgFmt;
typedef struct TileSurf {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    F5_PTR_CELL(u16) tiles;
    u8 pad10[0x14];
    f32 scaleX;
    f32 scaleY;
    u8 r, g, b, a;
} TileSurf;
typedef struct Backdrop {
    u16 tileW;
    u16 tileH;
    u16 bpp;
    u16 pad06;
    u32 numTiles;
    F5_PTR_CELL(TileSurf) surf;
    F5_PTR_CELL(ImgFmt) fmt;
    F5_PTR_CELL(u16) aux;
    u8 id;
    u8 pad19[3];
    u32 flags;
    u8 pad20[0x14];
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
    u16 pad06;
    s32 fmt;
    s32 pad0C;
    u8 pad10[0x18];
    u16 offX;
    u16 offY;
} JpegInfo;
typedef struct LoadState {
    u32 matName[2];
    u32 texName[2];
    u32 f10;
    u8 mat[0x14];
    char matStr[0x10];
    F5_PTR_CELL(void) texData;
    F5_PTR_CELL(void) alphaData;
    u8 pad40[0x1C];
    F5_PTR_CELL(void) texNamePtr;
    u16 w;
    u16 h;
    u8 f64;
    u8 f65;
    u16 texFmt;
    u8 pad68[4];
    F5_PTR_CELL(JpegDec) dec;
    F5_PTR_CELL(JpegDec) alphaDec;
} LoadState;
typedef struct BackdropSub {
    u16 tileW;
    u16 tileH;
    u16 bpp;
    u16 pad06;
    s32 numTiles;
    F5_PTR_CELL(TileSurf) surf;
    F5_PTR_CELL(ImgFmt) fmt;
    F5_PTR_CELL(u16) aux;
    u8 id;
    u8 pad19[3];
    s32 flags;
    u8 pad20[0x14];
    s16 offX;
    s16 offY;
} BackdropSub;
typedef struct ImgHdr {
    u16 fmt;
    u16 pad02;
    u16 w;
    u16 h;
    u8 pad08[4];
    u8 data[1];
} ImgHdr;
typedef struct TiledBackdrop {
    u16 tileW;
    u16 tileH;
    u16 bpp;
    u16 pad06;
    u32 numTiles;
    F5_PTR_CELL(TileSurf) surf;
    F5_PTR_CELL(ImgHdr) img;
    F5_PTR_CELL(u16) aux;
    u8 id;
    u8 pad19[3];
    u32 flags;
    u8 pad20[0x18];
} TiledBackdrop;
typedef struct MatDef {
    u8 pad00[0x14];
    char name[0x10];
} MatDef;
typedef struct TexDef {
    F5_PTR_CELL(u8) data;
    u8 pad04[0x1C];
    F5_PTR_CELL(u8) pal;
    F5_PTR_CELL(char) namePtr;
    u16 w;
    u16 h;
    u8 f2C;
    u8 pad2D;
    u16 fmt;
    u8 pad30[4];
} TexDef;
typedef struct FadeMatDef {
    u16 flags;
    u16 pad02;
    f32 scaleU;
    f32 scaleV;
    u32 blend;
    u32 pad10;
    u8 f14;
    u8 nameChar;
    u8 pad16[0xE];
} FadeMatDef;
typedef struct FadeTexDef {
    F5_PTR_CELL(void) data;
    u32 words[8];
    F5_PTR_CELL(u8) namePtr;
    u16 w;
    u16 h;
    u8 f2C;
    u8 f2D;
    u16 flags;
    u8 pad30[4];
} FadeTexDef;
typedef struct FadeBackdrop {
    u16 tileW;
    u16 tileH;
    u16 bpp;
    u16 pad06;
    u32 numTiles;
    F5_PTR_CELL(TileSurf) surf;
    F5_PTR_CELL(void) fmt;
    F5_PTR_CELL(u16) aux;
    u8 id;
    u8 pad19[0x1F];
} FadeBackdrop;
typedef struct DecodeBackdrop {
    u8 pad00[8];
    u32 numTiles;
    F5_PTR_CELL(TileSurf) surf;
    F5_PTR_CELL(void) fmt;
    F5_PTR_CELL(u16) aux;
    u8 pad18[4];
    u32 flags;
} DecodeBackdrop;
typedef struct LoadReq {
    u8 pad00[0x14];
    F5_PTR_CELL(DecodeBackdrop) bd;
    char name[0x40];
    s32 replyQueue;
    s32 replyVal;
} LoadReq;
typedef struct ReplyMsg {
    u8 pad00[0x14];
    s32 val;
} ReplyMsg;
typedef struct DecodeLoadState {
    char matName[8];
    char texName[8];
    u32 tileIdx;
    u8 mat[0x14];
    char matStr[0x10];
    F5_PTR_CELL(void) texData;
    F5_PTR_CELL(void) alphaData;
    u8 pad40[0x1C];
    F5_PTR_CELL(char) texNamePtr;
    u8 pad60[0xC];
    F5_PTR_CELL(void) dec;
    F5_PTR_CELL(void) alphaDec;
} DecodeLoadState;
typedef struct GradMatDef {
    u16 flags;
    u16 pad02;
    f32 scaleU;
    f32 scaleV;
    u32 blend;
    u32 pad10;
    char name[16];
} GradMatDef;
typedef struct GradTexDef {
    F5_PTR_CELL(u8) mip[2];
    u32 words[7];
    F5_PTR_CELL(const char) name;
    u16 w;
    u16 h;
    u8 mipCount;
    u8 pad2D;
    u16 flags;
    u32 colorKey;
} GradTexDef;
typedef struct {
    u8 pad0[0x3C];
    u16 w;
    u16 h;
} JpegHdr;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(JpegHdr) jpeg;
    u8 pad70[8];
} LoadCtx;
typedef struct {
    u8 pad0[8];
    s16 cols;
    s16 rows;
    F5_PTR_CELL(u16) mats;
    u8 pad10[0x14];
    f32 scaleX;
    f32 scaleY;
    u8 r, g, b, a;
} Sprite;
typedef struct {
    u8 pad0[8];
    u32 count;
    F5_PTR_CELL(Sprite) sprite;
    u8 pad10[4];
    F5_PTR_CELL(u16) mats;
} JpegCreateBackdrop;
typedef struct BdMap {
    u8 pad00[0x0C];
    F5_PTR_CELL(u16) tiles;
} BdMap;
typedef struct JpegDecodeBackdrop {
    u8 pad00[0x0C];
    F5_PTR_CELL(BdMap) map;
    u8 pad10[0x04];
    F5_PTR_CELL(u16) ids;
    u8 pad18[0x04];
    u32 flags;
} JpegDecodeBackdrop;
typedef struct BdLoadState {
    u8 pad00[0x10];
    s32 tileIdx;
    u8 info14[0x16];
    char name2A[0x0E];
    F5_PTR_CELL(void) mip38;
    F5_PTR_CELL(void) mip3C;
    u8 pad40[0x1C];
    F5_PTR_CELL(char) str5C;
    u8 pad60[0x0C];
    F5_PTR_CELL(void) dec6C;
    F5_PTR_CELL(void) dec70;
} BdLoadState;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(void) f14;
    char name[0x40];
    s32 f58;
    s32 id;
} JpegStreamReq;
typedef struct {
    u8 pad0[0x10];
    s32 width;
    s32 height;
} HalView;
typedef struct {
    u8 pad0[0x14];
    s32 flags;
    f32 x;
    f32 y;
    f32 fog;
    f32 scaleX;
    f32 scaleY;
} FontLayer;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(FontLayer) layer;
} FadeObj;
typedef struct FadeSub {
    u8 pad00[0x2F];
    u8 alpha;
} FadeSub;
typedef struct FadeActiveObj {
    u8 pad00[0x0C];
    F5_PTR_CELL(FadeSub) sub;
} FadeActiveObj;
typedef struct {
    s16 f00;
    u8 pad02[0xE];
} BackdropFmtHdr;
typedef struct {
    s16 f00;
    s16 f02;
    u8 pad04[0xC];
    F5_PTR_CELL(BackdropFmtHdr) f10;
    u8 pad14[4];
    u8 f18;
    u8 pad19[3];
    s32 f1C;
} BackdropPage;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(u16) mats;
} SpriteInner;
typedef struct {
    u8 pad0[8];
    u32 count;
    F5_PTR_CELL(SpriteInner) sprite;
    u8 pad10[4];
    F5_PTR_CELL(u16) mats;
} SpriteWrap;
typedef struct {
    u8 pad[4];
    u16 w;
    u16 h;
} BackdropSizeInfo;
typedef struct Layer {
    u8 pad00[0x08];
    s16 cols;
    s16 rows;
    F5_PTR_CELL(u16) tiles;
    u8 pad10[0x04];
    s32 flags;
    f32 x;
    f32 y;
    u8 pad20[0x04];
    f32 sx;
    f32 sy;
    u8 pad2C[0x03];
    u8 alpha;
} Layer;
typedef struct Shadow {
    F5_PTR_CELL(Layer) l0;
    F5_PTR_CELL(Layer) l1;
    F5_PTR_CELL(Layer) src;
    f32 size;
    u16 w;
    u16 h;
} Shadow;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(Layer) layer;
    F5_PTR_CELL(BackdropSizeInfo) sizeInfo;
    u8 pad14[0xC];
    Shadow shadow;
} BackdropShadowHost;

extern u8 g_BackdropCount;
extern u16 g_BackdropShadowLRMat;
extern u16 g_BackdropShadowTDMat;
extern F5_PTR_CELL(FadeBackdrop) g_FadeTheLayer;
extern F5_PTR_CELL(FadeBackdrop) g_FadeLayerActive;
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
extern ImgHdr *asset_load_file(char *);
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
extern u8 ui_layer_list_is_visible(void *, Layer *);
void backdrop_jpeg_decode_tiles(JpegDecodeBackdrop *bd, BdLoadState *st, u16 count);
void backdrop_jpeg_close(void *arg0, void *arg1);
BackdropPage *backdrop_page_alloc(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
char *Backdrop_MakeAlphaName(const char *arg0);
void ui_layer_shadow_create(void *arg0, Shadow *arg1, Layer *arg2, u16 arg3, s32 arg4, f32 arg5, u8 arg6);
void ui_layer_shadow_update(void *arg0, void *pool, Shadow *sh, f32 offset);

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
    ji.pad0C = 0;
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
    mem_fill_byte_fast(st->mat, 0, 0x24);
    mem_fill_byte_fast(&st->texData, 0, 0x34);
    name_table_entry_walk(st->matStr, &st->matName);
    F5_PTR_SET(st->texNamePtr, void, &st->texName);
    st->w = bd->tileW;
    st->h = bd->tileH;
    st->f64 = 1;
    st->texFmt = F5_PTR_GET(bd->fmt, ImgFmt)->fmt;

    if (bd->flags & 6) {
        if (bd->flags & 2) {
            st->texFmt |= 0x800;
            ji.fmt = 4;
        }
        if (bd->flags & 4) {
            st->texFmt |= 0x400;
            ji.fmt = 5;
        }
        ji.tileW = bd->tileW >> 1;
        ji.tileH = bd->tileH >> 1;
        st->f65 = 1;
        F5_PTR_SET(st->alphaDec, JpegDec, jpeg_open(Backdrop_MakeAlphaName(path), &ji, err, threadId));
    }

    pixelCount = bd->tileW * bd->tileH;
    {
        s32 texSz = (pixelCount * bd->bpp) / 2;
        alphaSz = (bd->flags & 6) ? (pixelCount / 4) : 0;
        F5_PTR_SET(st->texData, void, heap_alloc(texSz, 0));
    }
    if (bd->flags & 6) {
        F5_PTR_SET(st->alphaData, void, heap_alloc(alphaSz, 0));
    }
    st->f10 = 0;
}

static __inline__ BackdropSub *Backdrop_Alloc(u16 fmt, s16 tileW, s16 tileH, u32 flags) {
    BackdropSub *bd = heap_alloc(0x38, 0);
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

BackdropSub *Backdrop_CreateSub(BackdropSub *src, u16 w, u16 h, s32 flags, s16 offX, s16 offY) {
    BackdropSub *bd;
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

TiledBackdrop *backdrop_load_tiled(char *name, u16 tileW, u16 tileH, u8 arg3) {
    u32 matName[2];
    u32 texName[2];
    char path[0x40];
    TexDef tex;
    MatDef mat;
    TiledBackdrop *bd;
    TileSurf *surf;
    s32 palEntries;
    u8 *pixels;
    u32 i;
    u32 y;

    bd = heap_alloc(0x38, 0);
    mem_fill_byte_fast(bd, 0, 0x38);
    sprintf(path, (char *)s_bd_fmt, name);
    F5_PTR_SET(bd->img, ImgHdr, asset_load_file(path));
    bd->flags = 0;
    bd->tileW = tileW;
    bd->tileH = tileH;
    bd->bpp = 2;
    bd->id = g_BackdropCount++;

    palEntries = 0x100;
    if ((F5_PTR_GET(bd->img, ImgHdr)->fmt & 0xF) == 0) {
        bd->bpp = 1;
        palEntries = 0x10;
    }
    if ((F5_PTR_GET(bd->img, ImgHdr)->fmt & 0xF) == 2) {
        bd->bpp = 4;
    }
    if ((F5_PTR_GET(bd->img, ImgHdr)->fmt & 0xF) == 3) {
        bd->bpp = 8;
    }

    bd->numTiles = ((F5_PTR_GET(bd->img, ImgHdr)->w + bd->tileW) - 1) / (s32)bd->tileW;
    bd->numTiles *= ((F5_PTR_GET(bd->img, ImgHdr)->h + bd->tileH) - 1) / (s32)bd->tileH;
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
    tex.f2C = 1;
    tex.fmt = F5_PTR_GET(bd->img, ImgHdr)->fmt | (arg3 != 0 ? 0x2000 : 0);
    F5_PTR_SET(tex.pal, u8, F5_PTR_GET(bd->img, ImgHdr)->data);
    F5_PTR_SET(tex.data, u8, heap_alloc((bd->tileW * bd->tileH * bd->bpp) / 2, 0));

    pixels = F5_PTR_GET(bd->img, ImgHdr)->data + ((F5_PTR_GET(bd->img, ImgHdr)->fmt & 0x8000) ? (palEntries * 4) : (palEntries * 3));
    if ((F5_PTR_GET(bd->img, ImgHdr)->fmt & 0xF) == 4 || (F5_PTR_GET(bd->img, ImgHdr)->fmt & 0xF) == 5 || (F5_PTR_GET(bd->img, ImgHdr)->fmt & 0xF) == 2 || (F5_PTR_GET(bd->img, ImgHdr)->fmt & 0xF) == 3) {
        pixels = F5_PTR_GET(bd->img, ImgHdr)->data;
    }

    for (i = 0; i < bd->numTiles; i++) {
        u32 cols;
        u32 baseOff;

        sprintf(&mat.name[2], (char *)s_fmt_03ld, i);
        sprintf(&F5_PTR_GET(tex.namePtr, char)[2], (char *)s_fmt_03ld, i);
        cols = F5_PTR_GET(bd->img, ImgHdr)->w / bd->tileW;
        baseOff = (i % cols) * bd->tileW;
        baseOff += (i / cols) * bd->tileH * F5_PTR_GET(bd->img, ImgHdr)->w;
        baseOff *= bd->bpp;
        baseOff >>= 1;
        for (y = 0; y < bd->tileH; y++) {
            c_memcpy(F5_PTR_GET(tex.data, u8) + ((y * bd->tileW * bd->bpp) >> 1), pixels + (s32)(baseOff + ((y * F5_PTR_GET(bd->img, ImgHdr)->w * bd->bpp) >> 1)), (bd->tileW * bd->bpp) / 2);
        }
        F5_PTR_GET(bd->aux, u16)[i] = F5_PTR_GET(surf->tiles, u16)[i] = hal_MaterialCreateAuto(&mat, &tex, 1);
    }

    heap_free(F5_PTR_GET(tex.data, u8));
    surf->cols = F5_PTR_GET(bd->img, ImgHdr)->w / bd->tileW;
    surf->rows = F5_PTR_GET(bd->img, ImgHdr)->h / bd->tileH;
    surf->scaleX = 1.0f;
    surf->scaleY = 1.0f;
    surf->r = 0xFF;
    surf->g = 0xFF;
    surf->b = 0xFF;
    surf->a = 0xFF;
    heap_free(F5_PTR_GET(bd->img, ImgHdr));
    F5_PTR_SET(bd->img, ImgHdr, NULL);
    return bd;
}

static const char s_alpha_ext[] = "alpha";
static const FadeMatDef s_mat_a4424 = {1, 0, 1.0f, 1.0f, 0, 0, 'P', '_', {'_', '_', '_', 0}};
#ifdef PC_PORT
/* On N64, .ovl1.rodata lives in writable RDRAM so mutating s_p_name[1] in
 * Fade_CreateLayer succeeds. On PC (Win64/ELF), static const lives in
 * read-only .rdata/.rodata and faults (0xC0000005); use writable .data
 * (<4 GiB in PE/no-pie image) so F5_PTR_SET remains 32-bit safe. */
static char s_pc_fade_tex_name[8] = "P____";
static const FadeTexDef s_tex_a4424 = {0, {0}, 0, 0, 0, 1, 0, 4, {0, 0, 0, 0}};
#else
static const FadeTexDef s_tex_a4424 = {NULL, {0}, (u8 *)s_p_name, 0, 0, 1, 0, 4, {0, 0, 0, 0}};
#endif

FadeBackdrop *Fade_CreateLayer(s16 w, s16 h) {
    FadeMatDef mat;
    FadeTexDef tex;
    FadeBackdrop *bd;
    TileSurf *surf;
    s32 bufSz;
    u16 matId;
    u32 i;

    mat = s_mat_a4424;
    tex = s_tex_a4424;
#ifdef PC_PORT
    F5_PTR_SET(tex.namePtr, u8, (u8 *)s_pc_fade_tex_name);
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
    tex.f2C = 1;
    tex.f2D = 0;
    F5_PTR_SET(tex.data, void, heap_alloc(bufSz, 0));
    mem_fill_byte_fast(F5_PTR_GET(tex.data, void), 0xFF, bufSz);

    F5_PTR_GET(tex.namePtr, u8)[1] = g_BackdropCount + 'A';
    mat.nameChar = g_BackdropCount + 'A';
    F5_PTR_GET(surf->tiles, u16)[0] = F5_PTR_GET(bd->aux, u16)[0] = hal_MaterialCreateAuto(&mat, &tex, 1);
    heap_free(F5_PTR_GET(tex.data, void));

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

static __inline__ void Backdrop_DecodeTiles_inline(DecodeBackdrop *bd, DecodeLoadState *st, u16 numTiles) {
    u32 i;
    for (i = 0; i < numTiles; i++) {
        sprintf(&st->matStr[2], (char *)s_fmt_03ld, st->tileIdx);
        sprintf(&F5_PTR_GET(st->texNamePtr, char)[2], (char *)s_fmt_03ld, st->tileIdx);
        jpeg_decode_tile(F5_PTR_GET(st->dec, void), F5_PTR_GET(st->texData, void));
        if (bd->flags & 6) {
            jpeg_decode_tile(F5_PTR_GET(st->alphaDec, void), F5_PTR_GET(st->alphaData, void));
        }
        {
            u16 *slot = F5_PTR(u16, (u32)(st->tileIdx * 2) + F5_PTR_ADDR(F5_PTR_GET(bd->aux, u16)));
            *slot = (*slot == 0xFFFF)
                ? hal_MaterialCreateAuto(st->mat, &st->texData, 0)
                : hal_MaterialReload(*slot, st->mat, &st->texData, 0);
        }
        F5_PTR_GET(F5_PTR_GET(bd->surf, TileSurf)->tiles, u16)[st->tileIdx] = F5_PTR_GET(bd->aux, u16)[st->tileIdx];
        st->tileIdx++;
    }
}

static __inline__ void Backdrop_CloseImages(DecodeBackdrop *bd, DecodeLoadState *st) {
    if (bd->flags & 6) {
        heap_free(F5_PTR_GET(st->alphaData, void));
        jpeg_destroy_context(F5_PTR_GET(st->alphaDec, void));
    }
    heap_free(F5_PTR_GET(st->texData, void));
    jpeg_destroy_context(F5_PTR_GET(st->dec, void));
}

void Backdrop_DecodeTiles(s32 *threadId) {
    ReplyMsg msg;
    DecodeLoadState st;
    LoadReq *req;
    u32 i;

    for (;;) {
        req = drive_sync_wait_result(*threadId);
        Backdrop_OpenImages(F5_PTR_GET(req->bd, DecodeBackdrop), &st, req->name, *threadId);
        for (i = 0; i < F5_PTR_GET(req->bd, DecodeBackdrop)->numTiles; i++) {
            Backdrop_DecodeTiles_inline(F5_PTR_GET(req->bd, DecodeBackdrop), &st, 1);
            engine_task_yield(*threadId);
        }
        Backdrop_CloseImages(F5_PTR_GET(req->bd, DecodeBackdrop), &st);
        msg.val = req->replyVal;
        drive_completion_release(*threadId, req->replyQueue, &msg, 0);
        heap_free(req);
    }
}

static const GradMatDef s_mat_lr = {1, 0, 1.0f, 1.0f, 0, 0, "GRAD1"};
static const GradMatDef s_mat_td = {1, 0, 1.0f, 1.0f, 0, 0, "GRAD2"};
static const char s_grad1a[] = "GRAD1A";
#ifdef PC_PORT
static const GradTexDef s_tex_lr = {{0, 0}, {0}, 0, 64, 8, 1, 0, 0x0405, 0};
static const char s_grad2a[] = "GRAD2A";
static const GradTexDef s_tex_td = {{0, 0}, {0}, 0, 8, 64, 1, 0, 0x0405, 0};
#else
static const GradTexDef s_tex_lr = {{NULL, NULL}, {0}, s_grad1a, 64, 8, 1, 0, 0x0405, 0};
static const char s_grad2a[] = "GRAD2A";
static const GradTexDef s_tex_td = {{NULL, NULL}, {0}, s_grad2a, 8, 64, 1, 0, 0x0405, 0};
#endif

void backdrop_gradient_tex_init(f32 scale) {
    u8 opaque[512];
    u8 alphaTD[512];
    u8 alphaLR[512];
    GradMatDef matLR;
    GradMatDef matTD;
    GradTexDef texLR;
    GradTexDef texTD;
    u32 i;
    u32 j;

    matLR = s_mat_lr;
    matTD = s_mat_td;
    texLR = s_tex_lr;
    texTD = s_tex_td;
#ifdef PC_PORT
    F5_PTR_SET(texLR.name, const char, s_grad1a);
    F5_PTR_SET(texTD.name, const char, s_grad2a);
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

    F5_PTR_SET(texTD.mip[0], u8, opaque);
    F5_PTR_SET(texTD.mip[1], u8, alphaTD);
    F5_PTR_SET(texLR.mip[0], u8, opaque);
    F5_PTR_SET(texLR.mip[1], u8, alphaLR);

    g_BackdropShadowLRMat = hal_MaterialCreateAuto(&matLR, &texLR, 1);
    g_BackdropShadowTDMat = hal_MaterialCreateAuto(&matTD, &texTD, 1);
}

JpegCreateBackdrop *backdrop_jpeg_create(char *arg0, s32 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5) {
    LoadCtx ctx;
    JpegCreateBackdrop *bd;
    Sprite *s;
    u32 i;

    bd = backdrop_page_alloc(arg1, arg2, arg3, arg4);
    Backdrop_OpenImages(bd, &ctx, arg0, arg5);
    backdrop_jpeg_decode_tiles(bd, &ctx, (u16)bd->count);
    s = F5_PTR_GET(bd->sprite, Sprite);
    s->cols = F5_PTR_GET(ctx.jpeg, JpegHdr)->w / arg2;
    s->rows = F5_PTR_GET(ctx.jpeg, JpegHdr)->h / arg3;
    s->scaleX = 1.0f;
    s->scaleY = 1.0f;
    s->r = 0xFF;
    s->g = 0xFF;
    s->b = 0xFF;
    s->a = 0xFF;
    for (i = 0; i < bd->count; i++) {
        F5_PTR_GET(s->mats, u16)[i] = F5_PTR_GET(bd->mats, u16)[i];
    }
    backdrop_jpeg_close(bd, &ctx);
    return bd;
}

void Backdrop_Reload(void *arg0, char *arg1, s32 arg2) {
    u8 sp10[120];

    Backdrop_OpenImages(arg0, sp10, arg1, arg2);
    backdrop_jpeg_decode_tiles(arg0, sp10, F5_U32_LO16((s8 *)arg0 + 8));
    backdrop_jpeg_close(arg0, sp10);
}

void Backdrop_Release(void *arg0) {
    g_BackdropCount -= 1;
}

void Backdrop_SetPosition(void *arg0, s16 arg1, s16 arg2) {
    (*(f32 *)((s8 *)(F5_PTR_LOAD((s8 *)(arg0) + 0xC, s32)) + (0x18))) = (f32) arg1;
    (*(f32 *)((s8 *)(F5_PTR_LOAD((s8 *)(arg0) + 0xC, s32)) + (0x1C))) = (f32) arg2;
}

void *Backdrop_GetLayer(void *arg0) {
    return F5_PTR_GET(((Backdrop *)arg0)->surf, TileSurf);
}

void backdrop_jpeg_decode_tiles(JpegDecodeBackdrop *bd, BdLoadState *st, u16 count) {
    u32 i;
    for (i = 0; i < count; i++) {
        sprintf(st->name2A, (char *)s_fmt_03ld, st->tileIdx);
        sprintf(F5_PTR_GET(st->str5C, char) + 2, (char *)s_fmt_03ld, st->tileIdx);
        jpeg_decode_tile(F5_PTR_GET(st->dec6C, void), F5_PTR_GET(st->mip38, void));
        if (bd->flags & 6) {
            jpeg_decode_tile(F5_PTR_GET(st->dec70, void), F5_PTR_GET(st->mip3C, void));
        }
        {
            u16 *slot = F5_PTR(u16, (u32)(st->tileIdx * 2) + F5_PTR_ADDR(F5_PTR_GET(bd->ids, u16)));
            *slot = (*slot == 0xFFFF)
                ? hal_MaterialCreateAuto(st->info14, &st->mip38, 0)
                : hal_MaterialReload(*slot, st->info14, &st->mip38, 0);
        }
        F5_PTR_GET(F5_PTR_GET(bd->map, BdMap)->tiles, u16)[st->tileIdx] = F5_PTR_GET(bd->ids, u16)[st->tileIdx];
        st->tileIdx++;
    }
}

void backdrop_jpeg_close(void *arg0, void *arg1) {
    if ((*(s32 *)((s8 *)(arg0) + (0x1C))) & 6) {
        heap_free(F5_PTR(void, *(s32 *)((s8 *)(arg1) + (0x3C))));
        jpeg_destroy_context(F5_PTR(void, *(s32 *)((s8 *)(arg1) + (0x70))));
    }
    heap_free(F5_PTR(void, *(s32 *)((s8 *)(arg1) + (0x38))));
    jpeg_destroy_context(F5_PTR(void, *(s32 *)((s8 *)(arg1) + (0x6C))));
}

void jpeg_stream_start(u8 arg0) {
    s32 temp_v0;

    g_jpeg_stream_next_seq = 1;
    temp_v0 = engine_task_alloc(8, 0x800, arg0, &Backdrop_DecodeTiles);
    g_jpeg_stream_task_id = temp_v0;
    engine_task_start(temp_v0);
}

void jpeg_stream_stop(void) {
    engine_task_destroy(g_jpeg_stream_task_id);
    do {

    } while (queue_sync_acquire_gate(g_GameThreadId) != 0);
    g_jpeg_stream_task_id = -1;
}

u8 jpeg_stream_request(void *arg0, char *arg1) {
    JpegStreamReq *obj = (JpegStreamReq *)heap_alloc(0x60, 0);

    mem_fill_byte_fast(obj, 0, 0x60);
    F5_PTR_SET(obj->f14, void, arg0);
    obj->f58 = g_GameThreadId;
    obj->id = g_jpeg_stream_next_seq;
    name_table_entry_walk(obj->name, arg1);
    drive_completion_release(g_GameThreadId, g_jpeg_stream_task_id, obj, 0);
    g_jpeg_stream_next_seq++;
    return (u8)obj->id;
}

s32 jpeg_stream_is_done(u8 *arg0) {
    void *temp_v0;

    temp_v0 = queue_sync_acquire_gate(g_GameThreadId);
    if (temp_v0 != NULL) {
#ifdef PC_PORT
        /* N64 BE reads low byte of u32 msg.val at +0x17; on little-endian PC_PORT
         * the low byte sits at +0x14. */
        *arg0 = (*(u8 *)((s8 *)(temp_v0) + (0x14)));
#else
        *arg0 = (*(u8 *)((s8 *)(temp_v0) + (0x17)));
#endif
    }
    return temp_v0 != NULL;
}

void Fade_Init(void) {
    F5_PTR_SET(g_FadeTheLayer, FadeBackdrop, Fade_CreateLayer(0x40, 0x10));
}

void Fade_Begin(void *arg0, HalView *arg1, f32 arg2) {
    if (F5_PTR_GET(g_FadeLayerActive, FadeBackdrop) == NULL) {
        FadeObj *theLayer = (FadeObj *)F5_PTR_GET(g_FadeTheLayer, FadeBackdrop);
        FontLayer *l = F5_PTR_GET(theLayer->layer, FontLayer);
        g_FadeFullFrames = 0;
        g_FadeRate = arg2 * 30.0f;
        F5_PTR_SET(g_FadeLayerActive, FadeBackdrop, F5_PTR_GET(g_FadeTheLayer, FadeBackdrop));
        l->scaleX = (f32)arg1->width / 64.0f;
        l->scaleY = (f32)arg1->height / 16.0f;
        l->x = -((f32)arg1->width / 2.0f);
        l->y = -((f32)arg1->height / 2.0f);
        l->fog = -100.0f;
        l->flags |= 0x02400003;
        ui_layer_list_insert_sorted(arg0, l, 0);
        LayerPool_SetVisible(arg0, l, 1);
    }
    if (!(g_render_opt_flags & 0x80)) {
        attract_state_word_set_b(8);
    }
}

u8 Fade_Update(void *arg0, HalView *arg1, f32 arg2) {
    if (F5_PTR_GET(g_FadeLayerActive, FadeBackdrop) != NULL) {
        FadeActiveObj *active = (FadeActiveObj *)F5_PTR_GET(g_FadeLayerActive, FadeBackdrop);
        f32 val = (g_FadeRate * arg2) + (f32)F5_PTR_GET(active->sub, FadeSub)->alpha;
        if (val >= 255.0f) {
            F5_PTR_GET(active->sub, FadeSub)->alpha = 255;
            g_FadeFullFrames++;
            if (g_FadeFullFrames >= 7) {
                return 1;
            }
        } else {
            F5_PTR_GET(active->sub, FadeSub)->alpha = (u8)val;
        }
    }
    return 0;
}

f32 Fade_GetProgress(void) {
    f32 var_f4;

    var_f4 = 1.0f;
    if (F5_PTR_GET(g_FadeLayerActive, FadeBackdrop) != NULL) {
        FadeActiveObj *active = (FadeActiveObj *)F5_PTR_GET(g_FadeLayerActive, FadeBackdrop);
        var_f4 = 1.0f - ((f32)(s32)F5_PTR_GET(active->sub, FadeSub)->alpha / 255.0f);
    }
    return var_f4;
}

s32 Fade_IsActive(void) {
    return F5_PTR_GET(g_FadeLayerActive, FadeBackdrop) != NULL;
}

void Fade_End(void *arg0, HalView *arg1) {
    if (F5_PTR_GET(g_FadeLayerActive, FadeBackdrop) != NULL) {
        ui_layer_list_remove(arg0, F5_PTR_GET(F5_PTR_GET(g_FadeLayerActive, FadeBackdrop)->surf, TileSurf));
        F5_PTR_SET(g_FadeLayerActive, FadeBackdrop, NULL);
        g_BackdropCount -= 1;
        if (!(g_render_opt_flags & 0x80)) {
            attract_state_word_set_a(8);
        }
    }
}

BackdropPage *backdrop_page_alloc(s32 arg0, s16 arg1, s16 arg2, s32 arg3) {
    BackdropPage *obj;
    BackdropFmtHdr *sub;

    obj = heap_alloc(0x38, 0);
    mem_fill_byte_fast(obj, 0, 0x38);
    sub = heap_alloc(0x10, 0);
    F5_PTR_SET(obj->f10, BackdropFmtHdr, sub);
    mem_fill_byte_fast(sub, 0, 0x10);
    F5_PTR_GET(obj->f10, BackdropFmtHdr)->f00 = arg0;
    obj->f1C = arg3;
    obj->f00 = arg1;
    obj->f02 = arg2;
    obj->f18 = g_BackdropCount++;
    return obj;
}

void Backdrop_CopyTileIds(SpriteWrap *dst, SpriteWrap *src, u16 offset) {
    u32 i;

    for (i = 0; i < dst->count; i++) {
        F5_PTR_GET(F5_PTR_GET(dst->sprite, SpriteInner)->mats, u16)[i] = F5_PTR_GET(dst->mats, u16)[i] = F5_PTR_GET(src->mats, u16)[i + offset];
    }
}

char *Backdrop_MakeAlphaName(const char *arg0) {
    const char *ext = s_alpha_ext;
    s32 len;
    u32 i;

    name_table_entry_walk(g_BackdropAlphaNameBuf, arg0);
    len = strlen(g_BackdropAlphaNameBuf);
    for (i = 0; i < strlen(ext) + 1; i++) {
        g_BackdropAlphaNameBuf[len + i] = ext[i];
    }
    return g_BackdropAlphaNameBuf;
}

void backdrop_shadow_create(void *arg0, BackdropShadowHost *arg1, f32 arg2, u8 arg3) {
    BackdropSizeInfo *sub = F5_PTR_GET(arg1->sizeInfo, BackdropSizeInfo);
    Layer *f0c = F5_PTR_GET(arg1->layer, Layer);

    ui_layer_shadow_create(arg0, &arg1->shadow, f0c, sub->w, sub->h, arg2, arg3);
}

void backdrop_shadow_update(void *arg0, void *arg1, BackdropShadowHost *arg2, f32 arg3) {
    ui_layer_shadow_update(arg0, arg1, &arg2->shadow, arg3);
}

void ui_layer_shadow_create(void *arg0, Shadow *arg1, Layer *arg2, u16 arg3, s32 arg4, f32 arg5, u8 arg6) {
    s32 temp_s3;
    Layer *temp_v0;
    Layer *temp_v0_2;

    temp_v0 = heap_alloc(0x30, 0);
    F5_PTR_SET(arg1->l0, Layer, temp_v0);
    temp_v0_2 = heap_alloc(0x30, 0);
    F5_PTR_SET(arg1->l1, Layer, temp_v0_2);
    mem_fill_byte_fast(temp_v0, 0, 0x30);
    mem_fill_byte_fast(temp_v0_2, 0, 0x30);
    F5_PTR_SET(arg1->src, Layer, arg2);
    arg1->w = arg3;
    temp_s3 = arg6;
    arg1->size = arg5;
    arg1->h = (u16) arg4;
    F5_PTR_SET(temp_v0->tiles, u16, &g_BackdropShadowLRMat);
    F5_PTR_SET(temp_v0_2->tiles, u16, &g_BackdropShadowTDMat);
    temp_v0_2->rows = 1;
    temp_v0_2->cols = 1;
    temp_v0->rows = 1;
    temp_v0->cols = 1;
    temp_v0_2->flags = 0x23;
    temp_v0->flags = 0x23;
    ui_layer_list_insert_sorted(arg0, temp_v0, temp_s3);
    ui_layer_list_insert_sorted(arg0, temp_v0_2, temp_s3);
}

void ui_layer_shadow_update(void *arg0, void *pool, Shadow *sh, f32 offset) {
    Layer *l0 = F5_PTR_GET(sh->l0, Layer);
    Layer *l1 = F5_PTR_GET(sh->l1, Layer);
    Layer *src = F5_PTR_GET(sh->src, Layer);
    u8 vis;

    l0->sx = ((f32)sh->w + sh->size) * 0.015625f;
    l0->sy = (sh->size * 0.125f) * 1.25f;
    l1->sx = sh->size * 0.125f;
    l1->sy = ((f32)sh->h + ((sh->size * 0.0f) * 0.5f)) * 0.015625f;

    l0->sx *= src->sx;
    l1->sx *= src->sx;
    l0->sy *= src->sy;
    l1->sy *= src->sy;

    l0->x = src->x + offset;
    l0->y = (src->y + offset) + ((f32)sh->h * src->sy);
    l1->x = (src->x + offset) + ((f32)sh->w * src->sx);
    l1->y = src->y + offset;

    l1->alpha = src->alpha;
    l0->alpha = l1->alpha;
    vis = (l0->alpha != 0) ? ui_layer_list_is_visible(arg0, src) : 0;
    LayerPool_SetVisible(pool, l0, vis);
    LayerPool_SetVisible(pool, l1, vis);
}
