/* Merged Pure-C TU: ovl1/ui/ui_backdrop (30 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct ImgFmt {
    u16 fmt;
    u16 pad02;
    u16 w;
    u16 h;
} ImgFmt;
typedef struct TileSurf {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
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
    TileSurf *surf;
    ImgFmt *fmt;
    u16 *aux;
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
    void *texData;
    void *alphaData;
    u8 pad40[0x1C];
    void *texNamePtr;
    u16 w;
    u16 h;
    u8 f64;
    u8 f65;
    u16 texFmt;
    u8 pad68[4];
    JpegDec *dec;
    JpegDec *alphaDec;
} LoadState;
typedef struct ImgFmt_u1 {
    u16 fmt;
    u16 pad02;
    u16 w;
    u16 h;
    u8 pad08[8];
} ImgFmt_u1;
typedef struct TileSurf_u1 {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    u8 pad10[0x14];
    f32 scaleX;
    f32 scaleY;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} TileSurf_u1;
typedef struct Backdrop_u1 {
    u16 tileW;
    u16 tileH;
    u16 bpp;
    u16 pad06;
    s32 numTiles;
    TileSurf_u1 *surf;
    ImgFmt_u1 *fmt;
    u16 *aux;
    u8 id;
    u8 pad19[3];
    s32 flags;
    u8 pad20[0x14];
    s16 offX;
    s16 offY;
} Backdrop_u1;
typedef struct ImgHdr {
    u16 fmt;
    u16 pad02;
    u16 w;
    u16 h;
    u8 pad08[4];
    u8 data[1];
} ImgHdr;
typedef struct Backdrop_u2 {
    u16 tileW;
    u16 tileH;
    u16 bpp;
    u16 pad06;
    u32 numTiles;
    TileSurf *surf;
    ImgHdr *img;
    u16 *aux;
    u8 id;
    u8 pad19[3];
    u32 flags;
    u8 pad20[0x18];
} Backdrop_u2;
typedef struct MatDef {
    u8 pad00[0x14];
    char name[0x10];
} MatDef;
typedef struct TexDef {
    u8 *data;
    u8 pad04[0x1C];
    u8 *pal;
    char *namePtr;
    u16 w;
    u16 h;
    u8 f2C;
    u8 pad2D;
    u16 fmt;
    u8 pad30[4];
} TexDef;
typedef struct MatDef_u3 {
    u32 words[5];
    u8 f14;
    u8 nameChar;
    u8 pad16[0xE];
} MatDef_u3;
typedef struct TexDef_u3 {
    void *data;
    u32 words[8];
    u8 *namePtr;
    u16 w;
    u16 h;
    u8 f2C;
    u8 f2D;
    u8 pad2E[6];
} TexDef_u3;
typedef struct TileSurf_u3 {
    u8 pad00[8];
    u16 cols;
    u16 rows;
    u16 *tiles;
    u8 pad10[0x14];
    f32 scaleX;
    f32 scaleY;
    u8 pad2C[4];
} TileSurf_u3;
typedef struct Backdrop_u3 {
    u16 tileW;
    u16 tileH;
    u16 bpp;
    u16 pad06;
    u32 numTiles;
    TileSurf_u3 *surf;
    void *fmt;
    u16 *aux;
    u8 id;
    u8 pad19[0x1F];
} Backdrop_u3;
typedef struct TileSurf_u4 {
    u8 pad00[0xC];
    u16 *tiles;
} TileSurf_u4;
typedef struct Backdrop_u4 {
    u8 pad00[8];
    u32 numTiles;
    TileSurf_u4 *surf;
    void *fmt;
    u16 *aux;
    u8 pad18[4];
    u32 flags;
} Backdrop_u4;
typedef struct LoadReq {
    u8 pad00[0x14];
    Backdrop_u4 *bd;
    char name[0x40];
    s32 replyQueue;
    s32 replyVal;
} LoadReq;
typedef struct ReplyMsg {
    u8 pad00[0x14];
    s32 val;
} ReplyMsg;
typedef struct LoadState_u4 {
    char matName[8];
    char texName[8];
    u32 tileIdx;
    u8 mat[0x14];
    char matStr[0x10];
    void *texData;
    void *alphaData;
    u8 pad40[0x1C];
    char *texNamePtr;
    u8 pad60[0xC];
    void *dec;
    void *alphaDec;
} LoadState_u4;
typedef struct MatDef_u5 {
    u32 words[9];
} MatDef_u5;
typedef struct TexDef_u5 {
    u8 *mip[2];
    u32 words[7];
    const char *name;
    u32 tail[3];
} TexDef_u5;
typedef struct {
    u8 pad0[0x3C];
    u16 w;
    u16 h;
} JpegHdr;
typedef struct {
    u8 pad0[0x6C];
    JpegHdr *jpeg;
    u8 pad70[8];
} LoadCtx;
typedef struct {
    u8 pad0[8];
    s16 cols;
    s16 rows;
    u16 *mats;
    u8 pad10[0x14];
    f32 scaleX;
    f32 scaleY;
    u8 r, g, b, a;
} Sprite;
typedef struct {
    u8 pad0[8];
    u32 count;
    Sprite *sprite;
    u8 pad10[4];
    u16 *mats;
} Backdrop_u6;
typedef struct BdMap {
    u8 pad00[0x0C];
    u16 *tiles;
} BdMap;
typedef struct Backdrop_u11 {
    u8 pad00[0x0C];
    BdMap *map;
    u8 pad10[0x04];
    u16 *ids;
    u8 pad18[0x04];
    u32 flags;
} Backdrop_u11;
typedef struct BdLoadState {
    u8 pad00[0x10];
    s32 tileIdx;
    u8 info14[0x16];
    char name2A[0x0E];
    void *mip38;
    void *mip3C;
    u8 pad40[0x1C];
    char *str5C;
    u8 pad60[0x0C];
    void *dec6C;
    void *dec70;
} BdLoadState;
typedef struct {
    u8 pad0[0x14];
    s32 f14;
    char name[0x40];
    s32 f58;
    s32 id;
} Obj5078;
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
    FontLayer *layer;
} FadeObj;
typedef struct FadeSub {
    u8 pad00[0x2F];
    u8 alpha;
} FadeSub;
typedef struct FadeObj_u19 {
    u8 pad00[0x0C];
    FadeSub *sub;
} FadeObj_u19;
typedef struct {
    s16 f00;
    u8 pad02[0xE];
} SubA5;
typedef struct {
    s16 f00;
    s16 f02;
    u8 pad04[0xC];
    SubA5 *f10;
    u8 pad14[4];
    u8 f18;
    u8 pad19[3];
    s32 f1C;
} ObjA5;
typedef struct {
    u8 pad0[0xC];
    u16 *mats;
} SpriteInner;
typedef struct {
    u8 pad0[8];
    u32 count;
    SpriteInner *sprite;
    u8 pad10[4];
    u16 *mats;
} SpriteWrap;
typedef struct {
    u8 pad[4];
    u16 f04;
    u16 f06;
} Unk800a55e0Sub;
typedef struct {
    u8 pad0[0xC];
    s32 f0C;
    Unk800a55e0Sub *f10;
    u8 pad14[0xC];
    s32 f20;
} Unk800a55e0;
typedef struct Layer {
    u8 pad00[0x18];
    f32 x;
    f32 y;
    u8 pad20[0x04];
    f32 sx;
    f32 sy;
    u8 pad2C[0x03];
    u8 alpha;
} Layer;
typedef struct Shadow {
    Layer *l0;
    Layer *l1;
    Layer *src;
    f32 size;
    u16 w;
    u16 h;
} Shadow;

extern u8 g_BackdropCount;
extern u16 g_BackdropShadowTDMat;
extern s32 g_jpeg_stream_next_seq;
extern s32 g_jpeg_stream_task_id;
extern s32 g_GameThreadId;
extern s32 g_render_opt_flags;
extern u8 g_FadeFullFrames;
extern f32 g_FadeRate;
extern char g_BackdropAlphaNameBuf[];

extern JpegDec *jpeg_open(char *, JpegInfo *, char *, u32);
extern s32 sprintf(char *, char *, ...);
extern void *memcpy(void *, const void *, u32);
extern void c_memcpy(void *, void *, s32);
extern ImgHdr *asset_load_file(char *);
extern LoadReq *drive_sync_wait_result(s32);
extern void engine_task_yield(s32);
extern u16 hal_MaterialReload(s32, void *, void *, s32);
extern void jpeg_decode_tile(void *, void *);
extern f32 math_ease_in_out_quad(f32);
extern s32 engine_task_alloc();
extern s32 engine_task_start();
extern s32 queue_sync_acquire_gate();
extern s32 engine_task_destroy();
extern s32 attract_state_word_set_b(s32);
extern void attract_state_word_set_a(s32);
extern void ui_layer_list_remove(s32, s32);
extern u32 strlen(const char *);
extern u8 ui_layer_list_is_visible(void *, Layer *);
void backdrop_jpeg_decode_tiles(Backdrop_u11 *bd, BdLoadState *st, u16 count);
void backdrop_jpeg_close(void *arg0, void *arg1);
ObjA5 *backdrop_page_alloc(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
char *Backdrop_MakeAlphaName(const char *arg0);
void ui_layer_shadow_create(s32 arg0, void *arg1, s32 arg2, u16 arg3, s32 arg4, f32 arg5, u8 arg6);
void ui_layer_shadow_update(void *arg0, void *pool, Shadow *sh, f32 offset);

static const char s_bd_fmt[] = "backdrop/%s";
static const char s_p_name[] = "P____";
static const char s_q_name[] = "Q_____";

void Backdrop_OpenImages(Backdrop *bd, LoadState *st, char *name, u32 threadId) {
    extern void *heap_alloc(s32, s32);
    extern void name_table_entry_walk(char *, void *);
    extern void mem_fill_byte_fast(void *, s32, s32);

    char path[0x30];
    JpegInfo ji;
    char err[4];
    s32 alphaSz;
    s32 pixelCount;

    ji.tileW = bd->tileW;
    ji.tileH = bd->tileH;
    ji.offX = bd->offX;
    ji.offY = bd->offY;
    ji.fmt = bd->fmt->fmt;
    ji.pad0C = 0;
    ji.flags = 0x150;
    if (bd->offX != 0 && bd->offY != 0) {
        ji.flags = 0x1D0;
    }

    sprintf(path, (char *)s_bd_fmt, name);
    st->dec = jpeg_open(path, &ji, err, threadId);
    if (bd->fmt->w == 0) {
        TileSurf *surf;
        u32 i;

        bd->fmt->w = st->dec->imgW;
        bd->fmt->h = st->dec->imgH;
        switch (bd->fmt->fmt) {
        case 2:
            bd->bpp = 4;
            break;
        case 3:
            bd->bpp = 8;
            break;
        case 5:
            bd->bpp = 2;
            break;
        case 4:
            bd->bpp = 1;
            break;
        }
        bd->numTiles = (((bd->fmt->w + bd->tileW) - 1) / (s32)bd->tileW) *
                       (((bd->fmt->h + bd->tileH) - 1) / (s32)bd->tileH);
        bd->aux = heap_alloc(bd->numTiles * 2, 0);
        for (i = 0; i < bd->numTiles; i++) {
            bd->aux[i] = 0xFFFF;
        }
        if (bd->surf == NULL) {
            bd->surf = heap_alloc(0x30, 0);
            mem_fill_byte_fast(bd->surf, 0, 0x30);
        }
        surf = bd->surf;
        surf->tiles = heap_alloc(bd->numTiles * 2, 0);
        surf->cols = st->dec->imgW / bd->tileW;
        surf->rows = st->dec->imgH / bd->tileH;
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
    st->texNamePtr = &st->texName;
    st->w = bd->tileW;
    st->h = bd->tileH;
    st->f64 = 1;
    st->texFmt = bd->fmt->fmt;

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
        st->alphaDec = jpeg_open(Backdrop_MakeAlphaName(path), &ji, err, threadId);
    }

    pixelCount = bd->tileW * bd->tileH;
    {
        s32 texSz = (pixelCount * bd->bpp) / 2;
        alphaSz = (bd->flags & 6) ? (pixelCount / 4) : 0;
        st->texData = heap_alloc(texSz, 0);
    }
    if (bd->flags & 6) {
        st->alphaData = heap_alloc(alphaSz, 0);
    }
    st->f10 = 0;
}

static __inline__ Backdrop_u1 *Backdrop_Alloc(u16 fmt, s16 tileW, s16 tileH, u32 flags) {
    extern void *heap_alloc(s32, s32);
    extern void mem_fill_byte_fast(void *, s32, s32);

    Backdrop_u1 *bd = heap_alloc(0x38, 0);
    mem_fill_byte_fast(bd, 0, 0x38);
    bd->fmt = heap_alloc(0x10, 0);
    mem_fill_byte_fast(bd->fmt, 0, 0x10);
    bd->fmt->fmt = fmt;
    bd->id = g_BackdropCount++;
    bd->flags = flags;
    bd->tileW = tileW;
    bd->tileH = tileH;
    return bd;
}

static const char s_fmt_03ld[] = "%03ld";

Backdrop_u1 *Backdrop_CreateSub(Backdrop_u1 *src, u16 w, u16 h, s32 flags, s16 offX, s16 offY) {
    extern void *heap_alloc(s32, s32);
    extern void mem_fill_byte_fast(void *, s32, s32);

    Backdrop_u1 *bd;
    TileSurf_u1 *surf;

    bd = Backdrop_Alloc(src->fmt->fmt, src->tileW, src->tileH, flags);
    g_BackdropCount--;
    bd->id = src->id;
    bd->fmt->w = w;
    bd->fmt->h = h;
    bd->offX = offX;
    bd->offY = offY;

    switch (bd->fmt->fmt) {
    case 2:
        bd->bpp = 4;
        break;
    case 3:
        bd->bpp = 8;
        break;
    case 5:
        bd->bpp = 2;
        break;
    case 4:
        bd->bpp = 1;
        break;
    }

    bd->numTiles = (((bd->fmt->w + bd->tileW) - 1) / (s32)bd->tileW) *
                   (((bd->fmt->h + bd->tileH) - 1) / (s32)bd->tileH);
    bd->aux = heap_alloc(bd->numTiles * 2, 0);
    bd->surf = heap_alloc(0x30, 0);
    mem_fill_byte_fast(bd->surf, 0, 0x30);
    surf = bd->surf;
    surf->tiles = heap_alloc(bd->numTiles * 2, 0);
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

Backdrop_u2 *backdrop_load_tiled(char *name, u16 tileW, u16 tileH, u8 arg3) {
    extern void *heap_alloc(s32, s32);
    extern void heap_free(void *);
    extern void name_table_entry_walk(char *, void *);
    extern void mem_fill_byte_fast(void *, s32, s32);
    extern u16 hal_MaterialCreateAuto(MatDef *, TexDef *, s32);

    u32 matName[2];
    u32 texName[2];
    char path[0x40];
    TexDef tex;
    MatDef mat;
    Backdrop_u2 *bd;
    TileSurf *surf;
    s32 palEntries;
    u8 *pixels;
    u32 i;
    u32 y;

    bd = heap_alloc(0x38, 0);
    mem_fill_byte_fast(bd, 0, 0x38);
    sprintf(path, (char *)s_bd_fmt, name);
    bd->img = asset_load_file(path);
    bd->flags = 0;
    bd->tileW = tileW;
    bd->tileH = tileH;
    bd->bpp = 2;
    bd->id = g_BackdropCount++;

    palEntries = 0x100;
    if ((bd->img->fmt & 0xF) == 0) {
        bd->bpp = 1;
        palEntries = 0x10;
    }
    if ((bd->img->fmt & 0xF) == 2) {
        bd->bpp = 4;
    }
    if ((bd->img->fmt & 0xF) == 3) {
        bd->bpp = 8;
    }

    bd->numTiles = ((bd->img->w + bd->tileW) - 1) / (s32)bd->tileW;
    bd->numTiles *= ((bd->img->h + bd->tileH) - 1) / (s32)bd->tileH;
    bd->aux = heap_alloc(bd->numTiles * 2, 0);
    for (i = 0; i < bd->numTiles; i++) {
        bd->aux[i] = 0xFFFF;
    }

    surf = heap_alloc(0x30, 0);
    bd->surf = surf;
    mem_fill_byte_fast(surf, 0, 0x30);
    bd->surf->tiles = heap_alloc(bd->numTiles * 2, 0);

    memcpy(matName, s_p_name, 6);
    memcpy(texName, s_q_name, 7);
    ((char *)matName)[1] = bd->id + 'A';
    ((char *)texName)[1] = bd->id + 'A';
    mem_fill_byte_fast(&mat, 0, 0x24);
    mem_fill_byte_fast(&tex, 0, 0x34);
    name_table_entry_walk(mat.name, matName);
    tex.namePtr = (char *)texName;
    tex.w = bd->tileW;
    tex.h = bd->tileH;
    tex.f2C = 1;
    tex.fmt = bd->img->fmt | (arg3 != 0 ? 0x2000 : 0);
    tex.pal = bd->img->data;
    tex.data = heap_alloc((bd->tileW * bd->tileH * bd->bpp) / 2, 0);

    pixels = bd->img->data + ((bd->img->fmt & 0x8000) ? (palEntries * 4) : (palEntries * 3));
    if ((bd->img->fmt & 0xF) == 4 || (bd->img->fmt & 0xF) == 5 || (bd->img->fmt & 0xF) == 2 || (bd->img->fmt & 0xF) == 3) {
        pixels = bd->img->data;
    }

    for (i = 0; i < bd->numTiles; i++) {
        u32 cols;
        u32 baseOff;

        sprintf(&mat.name[2], (char *)s_fmt_03ld, i);
        sprintf(&tex.namePtr[2], (char *)s_fmt_03ld, i);
        cols = bd->img->w / bd->tileW;
        baseOff = (i % cols) * bd->tileW;
        baseOff += (i / cols) * bd->tileH * bd->img->w;
        baseOff *= bd->bpp;
        baseOff >>= 1;
        for (y = 0; y < bd->tileH; y++) {
            c_memcpy(tex.data + ((y * bd->tileW * bd->bpp) >> 1), pixels + (s32)(baseOff + ((y * bd->img->w * bd->bpp) >> 1)), (bd->tileW * bd->bpp) / 2);
        }
        bd->aux[i] = surf->tiles[i] = hal_MaterialCreateAuto(&mat, &tex, 1);
    }

    heap_free(tex.data);
    surf->cols = bd->img->w / bd->tileW;
    surf->rows = bd->img->h / bd->tileH;
    surf->scaleX = 1.0f;
    surf->scaleY = 1.0f;
    surf->r = 0xFF;
    surf->g = 0xFF;
    surf->b = 0xFF;
    surf->a = 0xFF;
    heap_free(bd->img);
    bd->img = NULL;
    return bd;
}

static const char s_alpha_ext[] = "alpha";
static const MatDef_u3 s_mat_a4424 = {{0x00010000, 0x3f800000, 0x3f800000, 0, 0}, 'P', '_', {'_', '_', '_', 0}};
static const TexDef_u3 s_tex_a4424 = {NULL, {0}, (u8 *)s_p_name, 0, 0, 1, 0, {0, 4, 0, 0, 0, 0}};

Backdrop_u3 *Fade_CreateLayer(s16 w, s16 h) {
    extern void *heap_alloc(s32, s32);
    extern void heap_free(void *);
    extern void mem_fill_byte_fast(void *, s32, s32);
    extern u16 hal_MaterialCreateAuto(MatDef_u3 *, TexDef_u3 *, s32);

    MatDef_u3 mat;
    TexDef_u3 tex;
    Backdrop_u3 *bd;
    TileSurf_u3 *surf;
    s32 bufSz;
    u16 matId;
    u32 i;

    mat = s_mat_a4424;
    tex = s_tex_a4424;

    bd = heap_alloc(0x38, 0);
    mem_fill_byte_fast(bd, 0, 0x38);
    bd->tileW = 0x40;
    bd->tileH = 0x10;
    bd->bpp = 1;
    bd->numTiles = w / (s32)bd->tileW;
    bd->numTiles *= h / (s32)bd->tileH;
    bd->aux = heap_alloc(bd->numTiles * 2, 0);
    surf = heap_alloc(0x30, 0);
    bd->surf = surf;
    mem_fill_byte_fast(surf, 0, 0x30);
    surf->tiles = heap_alloc(bd->numTiles * 2, 0);

    bufSz = (s32)(bd->tileW * bd->tileH * bd->bpp) / 2;
    tex.w = bd->tileW;
    tex.h = bd->tileH;
    tex.f2C = 1;
    tex.f2D = 0;
    tex.data = heap_alloc(bufSz, 0);
    mem_fill_byte_fast(tex.data, 0xFF, bufSz);

    tex.namePtr[1] = g_BackdropCount + 'A';
    mat.nameChar = g_BackdropCount + 'A';
    surf->tiles[0] = bd->aux[0] = hal_MaterialCreateAuto(&mat, &tex, 1);
    heap_free(tex.data);

    surf->cols = w / (s32)bd->tileW;
    surf->rows = h / (s32)bd->tileH;
    surf->scaleY = 1.0f;
    surf->scaleX = 1.0f;

    for (i = 1; i < bd->numTiles; i++) {
        surf->tiles[i] = surf->tiles[0];
        bd->aux[i] = 0xFFFF;
    }

    bd->id = g_BackdropCount++;
    return bd;
}

static __inline__ void Backdrop_DecodeTiles_inline(Backdrop_u4 *bd, LoadState_u4 *st, u16 numTiles) {
    extern u16 hal_MaterialCreateAuto(void *, void *, s32);

    u32 i;
    for (i = 0; i < numTiles; i++) {
        sprintf(&st->matStr[2], (char *)s_fmt_03ld, st->tileIdx);
        sprintf(&st->texNamePtr[2], (char *)s_fmt_03ld, st->tileIdx);
        jpeg_decode_tile(st->dec, st->texData);
        if (bd->flags & 6) {
            jpeg_decode_tile(st->alphaDec, st->alphaData);
        }
        {
            u16 *slot = (u16 *)((u32)(st->tileIdx * 2) + (u32)bd->aux);
            *slot = (*slot == 0xFFFF)
                ? hal_MaterialCreateAuto(st->mat, &st->texData, 0)
                : hal_MaterialReload(*slot, st->mat, &st->texData, 0);
        }
        bd->surf->tiles[st->tileIdx] = bd->aux[st->tileIdx];
        st->tileIdx++;
    }
}

static __inline__ void Backdrop_CloseImages(Backdrop_u4 *bd, LoadState_u4 *st) {
    extern void heap_free(void *);
    extern void jpeg_destroy_context(void *);

    if (bd->flags & 6) {
        heap_free(st->alphaData);
        jpeg_destroy_context(st->alphaDec);
    }
    heap_free(st->texData);
    jpeg_destroy_context(st->dec);
}

void Backdrop_DecodeTiles(s32 *threadId) {
    extern void heap_free(void *);
    extern void drive_completion_release(s32, s32, ReplyMsg *, s32);

    ReplyMsg msg;
    LoadState_u4 st;
    LoadReq *req;
    u32 i;

    for (;;) {
        req = drive_sync_wait_result(*threadId);
        Backdrop_OpenImages(req->bd, &st, req->name, *threadId);
        for (i = 0; i < req->bd->numTiles; i++) {
            Backdrop_DecodeTiles_inline(req->bd, &st, 1);
            engine_task_yield(*threadId);
        }
        Backdrop_CloseImages(req->bd, &st);
        msg.val = req->replyVal;
        drive_completion_release(*threadId, req->replyQueue, &msg, 0);
        heap_free(req);
    }
}

static const MatDef_u5 s_mat_lr = {{0x00010000, 0x3f800000, 0x3f800000, 0, 0, 0x47524144, 0x31000000, 0, 0}};
static const MatDef_u5 s_mat_td = {{0x00010000, 0x3f800000, 0x3f800000, 0, 0, 0x47524144, 0x32000000, 0, 0}};
static const char s_grad1a[] = "GRAD1A";
static const TexDef_u5 s_tex_lr = {{NULL, NULL}, {0}, s_grad1a, {0x00400008, 0x01000405, 0}};
static const char s_grad2a[] = "GRAD2A";
static const TexDef_u5 s_tex_td = {{NULL, NULL}, {0}, s_grad2a, {0x00080040, 0x01000405, 0}};

void backdrop_gradient_tex_init(f32 scale) {
    extern u16 hal_MaterialCreateAuto(MatDef_u5 *, TexDef_u5 *, s32);
    extern u16 g_BackdropShadowLRMat;

    u8 opaque[512];
    u8 alphaTD[512];
    u8 alphaLR[512];
    MatDef_u5 matLR;
    MatDef_u5 matTD;
    TexDef_u5 texLR;
    TexDef_u5 texTD;
    u32 i;
    u32 j;

    matLR = s_mat_lr;
    matTD = s_mat_td;
    texLR = s_tex_lr;
    texTD = s_tex_td;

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

    texTD.mip[0] = opaque;
    texTD.mip[1] = alphaTD;
    texLR.mip[0] = opaque;
    texLR.mip[1] = alphaLR;

    g_BackdropShadowLRMat = hal_MaterialCreateAuto(&matLR, &texLR, 1);
    g_BackdropShadowTDMat = hal_MaterialCreateAuto(&matTD, &texTD, 1);
}

Backdrop_u6 *backdrop_jpeg_create(s32 arg0, s32 arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5) {
    LoadCtx ctx;
    Backdrop_u6 *bd;
    Sprite *s;
    u32 i;

    bd = backdrop_page_alloc(arg1, arg2, arg3, arg4);
    Backdrop_OpenImages(bd, &ctx, arg0, arg5);
    backdrop_jpeg_decode_tiles(bd, &ctx, (u16)bd->count);
    s = bd->sprite;
    s->cols = ctx.jpeg->w / arg2;
    s->rows = ctx.jpeg->h / arg3;
    s->scaleX = 1.0f;
    s->scaleY = 1.0f;
    s->r = 0xFF;
    s->g = 0xFF;
    s->b = 0xFF;
    s->a = 0xFF;
    for (i = 0; i < bd->count; i++) {
        s->mats[i] = bd->mats[i];
    }
    backdrop_jpeg_close(bd, &ctx);
    return bd;
}

void Backdrop_Reload(void *arg0, s32 arg1, s32 arg2) {
    u8 sp10[120];

    Backdrop_OpenImages(arg0, sp10, arg1, arg2);
    backdrop_jpeg_decode_tiles(arg0, sp10, *(u16 *)((s8 *)arg0 + 0xA));
    backdrop_jpeg_close(arg0, sp10);
}

void Backdrop_Release(void) {
    g_BackdropCount -= 1;
}

void Backdrop_SetPosition(void *arg0, s16 arg1, s16 arg2) {
    (*(f32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0xC)))) + (0x18))) = (f32) arg1;
    (*(f32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0xC)))) + (0x1C))) = (f32) arg2;
}

s32 Backdrop_GetLayer(void *arg0) {
    return (*(s32 *)((s8 *)(arg0) + (0xC)));
}

void backdrop_jpeg_decode_tiles(Backdrop_u11 *bd, BdLoadState *st, u16 count) {
    extern u16 hal_MaterialCreateAuto(void *, void *, s32);

    u32 i;
    for (i = 0; i < count; i++) {
        sprintf(st->name2A, (char *)s_fmt_03ld, st->tileIdx);
        sprintf(st->str5C + 2, (char *)s_fmt_03ld, st->tileIdx);
        jpeg_decode_tile(st->dec6C, st->mip38);
        if (bd->flags & 6) {
            jpeg_decode_tile(st->dec70, st->mip3C);
        }
        {
            u16 *slot = (u16 *)((u32)(st->tileIdx * 2) + (u32)bd->ids);
            *slot = (*slot == 0xFFFF)
                ? hal_MaterialCreateAuto(st->info14, &st->mip38, 0)
                : hal_MaterialReload(*slot, st->info14, &st->mip38, 0);
        }
        bd->map->tiles[st->tileIdx] = bd->ids[st->tileIdx];
        st->tileIdx++;
    }
}

void backdrop_jpeg_close(void *arg0, void *arg1) {
    extern s32 heap_free();
    extern s32 jpeg_destroy_context();

    if ((*(s32 *)((s8 *)(arg0) + (0x1C))) & 6) {
        heap_free((*(s32 *)((s8 *)(arg1) + (0x3C))));
        jpeg_destroy_context((*(s32 *)((s8 *)(arg1) + (0x70))));
    }
    heap_free((*(s32 *)((s8 *)(arg1) + (0x38))));
    jpeg_destroy_context((*(s32 *)((s8 *)(arg1) + (0x6C))));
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

u8 jpeg_stream_request(s32 arg0, char *arg1) {
    extern void *heap_alloc(s32, s32);
    extern s32 drive_completion_release(s32, s32, Obj5078 *, s32);
    extern s32 name_table_entry_walk(char *, char *);
    extern s32 mem_fill_byte_fast(void *, s32, s32);

    Obj5078 *obj = (Obj5078 *)heap_alloc(0x60, 0);

    mem_fill_byte_fast(obj, 0, 0x60);
    obj->f14 = arg0;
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
        *arg0 = (*(u8 *)((s8 *)(temp_v0) + (0x17)));
    }
    return temp_v0 != NULL;
}

void Fade_Init(void) {
    extern Backdrop_u3 *g_FadeTheLayer;

    g_FadeTheLayer = Fade_CreateLayer(0x40, 0x10);
}

void Fade_Begin(s32 arg0, HalView *arg1, f32 arg2) {
    extern void ui_layer_list_insert_sorted(s32, FontLayer *, s32);
    extern void LayerPool_SetVisible(s32, FontLayer *, s32);
    extern FadeObj *g_FadeLayerActive;
    extern FadeObj *g_FadeTheLayer;

    if (g_FadeLayerActive == NULL) {
        FontLayer *l = g_FadeTheLayer->layer;
        g_FadeFullFrames = 0;
        g_FadeRate = arg2 * 30.0f;
        g_FadeLayerActive = g_FadeTheLayer;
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

s32 Fade_Update(s32 arg0, s32 arg1, f32 arg2) {
    extern FadeObj_u19 *g_FadeLayerActive;

    if (g_FadeLayerActive != NULL) {
        f32 val = (g_FadeRate * arg2) + (f32)g_FadeLayerActive->sub->alpha;
        if (val >= 255.0f) {
            g_FadeLayerActive->sub->alpha = 255;
            g_FadeFullFrames++;
            if (g_FadeFullFrames >= 7) {
                return 1;
            }
        } else {
            g_FadeLayerActive->sub->alpha = (u8)val;
        }
    }
    return 0;
}

f32 Fade_GetProgress(void) {
    extern s32 g_FadeLayerActive;

    f32 var_f4;

    var_f4 = 1.0f;
    if (g_FadeLayerActive != 0) {
        var_f4 = 1.0f - ((f32) (s32) (*(u8 *)((s8 *)((*(s32 **)((s8 *)(g_FadeLayerActive) + (0xC)))) + (0x2F))) / 255.0f);
    }
    return var_f4;
}

s32 Fade_IsActive(void) {
    extern s32 g_FadeLayerActive;

    return g_FadeLayerActive != 0;
}

void Fade_End(s32 arg0) {
    extern s32 g_FadeLayerActive;

    if (g_FadeLayerActive != 0) {
        ui_layer_list_remove(arg0, (*(s32 *)((s8 *)(g_FadeLayerActive) + 0xC)));
        g_FadeLayerActive = 0;
        g_BackdropCount -= 1;
        if (!(g_render_opt_flags & 0x80)) {
            attract_state_word_set_a(8);
        }
    }
}

ObjA5 *backdrop_page_alloc(s32 arg0, s16 arg1, s16 arg2, s32 arg3) {
    extern void *heap_alloc(s32, s32);
    extern s32 mem_fill_byte_fast(void *, s32, s32);

    ObjA5 *obj;
    SubA5 *sub;

    obj = heap_alloc(0x38, 0);
    mem_fill_byte_fast(obj, 0, 0x38);
    sub = heap_alloc(0x10, 0);
    obj->f10 = sub;
    mem_fill_byte_fast(sub, 0, 0x10);
    obj->f10->f00 = arg0;
    obj->f1C = arg3;
    obj->f00 = arg1;
    obj->f02 = arg2;
    obj->f18 = g_BackdropCount++;
    return obj;
}

void Backdrop_CopyTileIds(SpriteWrap *dst, SpriteWrap *src, u16 offset) {
    u32 i;

    for (i = 0; i < dst->count; i++) {
        dst->sprite->mats[i] = dst->mats[i] = src->mats[i + offset];
    }
}

char *Backdrop_MakeAlphaName(const char *arg0) {
    extern s32 name_table_entry_walk(char *, const char *);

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

void backdrop_shadow_create(s32 arg0, Unk800a55e0 *arg1, f32 arg2, u8 arg3) {
    Unk800a55e0Sub *sub = arg1->f10;
    s32 f0c = arg1->f0C;

    ui_layer_shadow_create(arg0, &arg1->f20, f0c, sub->f04, sub->f06, arg2, arg3);
}

void backdrop_shadow_update(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
    ui_layer_shadow_update(arg0, arg1, (Shadow *)(arg2 + 0x20), arg3);
}

void ui_layer_shadow_create(s32 arg0, void *arg1, s32 arg2, u16 arg3, s32 arg4, f32 arg5, u8 arg6) {
    extern s32 heap_alloc();
    extern s32 mem_fill_byte_fast();
    extern s32 ui_layer_list_insert_sorted();
    extern s32 g_BackdropShadowLRMat;

    s32 temp_s3;
    void *temp_v0;
    void *temp_v0_2;

    temp_v0 = heap_alloc(0x30, 0);
    (*(s32 **)(arg1)) = temp_v0;
    temp_v0_2 = heap_alloc(0x30, 0);
    (*(s32 **)((s8 *)(arg1) + (4))) = temp_v0_2;
    mem_fill_byte_fast(temp_v0, 0, 0x30);
    mem_fill_byte_fast(temp_v0_2, 0, 0x30);
    (*(s32 *)((s8 *)(arg1) + (8))) = arg2;
    (*(s16 *)((s8 *)(arg1) + (0x10))) = arg3;
    temp_s3 = arg6;
    (*(f32 *)((s8 *)(arg1) + (0xC))) = arg5;
    (*(s16 *)((s8 *)(arg1) + (0x12))) = (s16) arg4;
    (*(s32 **)((s8 *)(temp_v0) + (0xC))) = &g_BackdropShadowLRMat;
    (*(u16 **)((s8 *)(temp_v0_2) + (0xC))) = &g_BackdropShadowTDMat;
    (*(s16 *)((s8 *)(temp_v0_2) + (0xA))) = 1;
    (*(s16 *)((s8 *)(temp_v0_2) + (8))) = 1;
    (*(s16 *)((s8 *)(temp_v0) + (0xA))) = 1;
    (*(s16 *)((s8 *)(temp_v0) + (8))) = 1;
    (*(s32 *)((s8 *)(temp_v0_2) + (0x14))) = 0x23;
    (*(s32 *)((s8 *)(temp_v0) + (0x14))) = 0x23;
    ui_layer_list_insert_sorted(arg0, temp_v0, temp_s3);
    ui_layer_list_insert_sorted(arg0, temp_v0_2, temp_s3);
}

void ui_layer_shadow_update(void *arg0, void *pool, Shadow *sh, f32 offset) {
    extern void LayerPool_SetVisible(void *, Layer *, u8);

    Layer *l0 = sh->l0;
    Layer *l1 = sh->l1;
    Layer *src = sh->src;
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
