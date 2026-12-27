/* Merged Pure-C TU: main/sys/engine_boot (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "f5_main_ext_types.h"
#include "f5_main_types.h"
#include "types.h"
#include "f5_gbi.h"

typedef struct {
    u32 w0;
    u32 w1;
} GfxCmd;
typedef struct {
    u16 flags;
    u16 texIdx;
} MatSlot;
typedef struct {
    s16 x;
    s16 y;
    u8 ch;
} DbgChar;
typedef struct {
    u16 x;
    u16 y;
    u8 ch;
    u8 pad5;
} DbgCharSlot;
typedef struct 
{
  u8 fmt;
  u8 pad1[3];
  u16 w;
  u16 h;
  u32 pad8;
  u8 pal[0x30];
  u8 pixels[1];
} FontImg;
typedef struct 
{
  u32 w[3];
} Vec3W;
typedef struct 
{
  u8 pad0[0x14];
  Vec3W v;
  u8 pad20[8];
} MatDesc;
typedef struct 
{
  F5_PTR_CELL(void) pixels;
  u8 pad4[0x1C];
  F5_PTR_CELL(void) pal;
  F5_PTR_CELL(void) name;
  u16 w;
  u16 h;
  u8 mipCount;
  u8 pad2d;
  u16 flags;
  u8 keyR;
  u8 keyG;
  u8 keyB;
  u8 pad33[5];
} TexDesc;
typedef struct DbgFontChar
{
    s16 x;
    s16 y;
    u8 ch;
    u8 pad_05;
} DbgFontChar;
typedef struct DbgFontAsset
{
    u32 flags;
    u32 pad_04;
    u16 tile_w;
    u16 tile_h;
    u8 pad_0c[4];
    u8 palette[0x30];
    u8 pixels[1];
} DbgFontAsset;
typedef struct TexMatSlot
{
    u16 flags;
    u16 inst_idx;
} TexMatSlot;
typedef struct TexRelayDesc
{
    F5_PTR_CELL(void) pixels;
    F5_PTR_CELL(void) aux_pixels;
    u32 pad_08;
    u8 pad_0c[0xC];
    u32 pad_18;
    u8 pad_1c[0x4];
    F5_PTR_CELL(void) palette;
    F5_PTR_CELL(const char) name_ptr;
    u16 tile_w;
    u16 tile_h;
    s8 mips;
    u8 fmt;
    u8 pad_2e[0x2];
    s32 flags;
    F5ColorRGBA color;
    u8 pad_38[0x4];
    s32 ref_count;
} TexRelayDesc;

extern F5_PTR_CELL(char) g_dbg_font_charset;
extern F5_PTR_CELL(GfxCmd) dl_capacity_watermark;
extern F5_PTR_CELL(MatSlot) texmat_table;
extern u16 g_boot_texmat_slot_index;
extern s16 g_dbg_font_char_count;
extern u16 g_dbg_font_cursor_x;
extern u16 g_dbg_font_cursor_y;
extern u8 g_dbg_font_ready;
extern const char k_str_dbg_data[];
extern const char k_str_dbg_font[];
extern const char k_str_dbg_fonttex[];
extern Vec3W k_str_dbg_fontmat;
extern s16 g_dbg_font_y;
extern F5_PTR_CELL(const char) s_dbg_font_charset;
extern DbgFontChar g_dbg_font_chars[2048];

extern GfxCmd *dl_chunk_new(void);
extern GfxCmd *dl_instance_material_state_emit(GfxCmd *, u16, s32);
extern char *strchr(const char *, s32);
extern s32 drive_mount_load(const char *);
extern u32 drive_entry_stored_size(s32, const char *);
extern FontImg *heap_alloc(u32, u16);
extern s32 drive_ring_post_open(s32, void *, s32, const char *, u16);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);
extern unsigned short gsys_UnloadResource(s32, s32);
extern u16 hal_MaterialCreateAuto(MatDesc *, TexDesc *, s32);
extern void heap_free(void *);
extern void drive_ring_post_close(s32 fd);
extern s32 drive_mount_release(s32);
extern u16 tex_desc_relay(TexRelayArg *relay, TexRelayDesc *desc);
extern __inline__ void dbg_putchar_inline(s16 x, s16 y, u8 ch);
void debug_font_puts(u8 *str);
void debug_font_set_cursor(s32 col, s32 row);

#define DL_CHECK(dl) \
    if ((dl) >= F5_PTR_GET(dl_capacity_watermark, GfxCmd)) { \
        (dl)->w0 = 0xB5000000; \
        (dl)->w1 = 0; \
        (dl) = dl_chunk_new(); \
    }
#define DL_EMIT(dl, a, b) \
    { \
        GfxCmd *_g = (dl)++; \
        _g->w0 = (a); \
        _g->w1 = (b); \
    }
GfxCmd *debug_font_dl_flush(GfxCmd *dl) {
    if (g_dbg_font_char_count != 0) {
        s16 i;

        DL_CHECK(dl);
        DL_EMIT(dl, 0xE7000000, 0);
        dl = dl_instance_material_state_emit(dl, F5_PTR_GET(texmat_table, MatSlot)[g_boot_texmat_slot_index].texIdx, 2);
        DL_CHECK(dl);
        DL_EMIT(dl, 0xB900031D, 0);
        DL_CHECK(dl);
        DL_EMIT(dl, 0xBA001402, 0x200000);
        DL_CHECK(dl);
        DL_EMIT(dl, 0xBA000C02, 0);
        DL_CHECK(dl);
        DL_EMIT(dl, 0xBA001301, 0);
        DL_CHECK(dl);
        DL_EMIT(dl, 0xB9000002, 1);
        DL_CHECK(dl);
        DL_EMIT(dl, 0xF9000000, 0);

        for (i = 0; i < g_dbg_font_char_count; i++) {
            DbgFontChar *dc = &g_dbg_font_chars[i];
            u8 ch = dc->ch;
            char *found;
            if (ch >= 'a' && ch <= 'z') {
                ch -= 0x20;
            }
            found = strchr(F5_PTR_GET(g_dbg_font_charset, char), ch);
            if (found != NULL) {
                u8 row;
                s32 col, ty;
                ch = found - F5_PTR_GET(g_dbg_font_charset, char);
                col = (u8)(ch % 21);
                row = ch / 21;
                ty = row * 7;
                if (dl + 1 >= F5_PTR_GET(dl_capacity_watermark, GfxCmd)) {
                    dl->w0 = 0xB5000000;
                    dl->w1 = 0;
                    dl = dl_chunk_new();
                }
                dl[0].w0 = 0xE4000000 | ((((dc->x + 7) * 4) & 0xFFF) << 12) | (((dc->y + 6) * 4) & 0xFFF);
                dl[0].w1 = (((dc->x * 4) & 0xFFF) << 12) | ((dc->y * 4) & 0xFFF);
                dl[1].w0 = ((u32)col << 24) | ((ty << 5) & 0xFFFF);
                dl[1].w1 = 0x10000400;
                dl += 2;
            }
        }
        g_dbg_font_char_count = 0;
    }
    g_dbg_font_cursor_x = 0x28;
    g_dbg_font_cursor_y = 0x10;
    return dl;
}

static __inline__ void put_dbg_char(u16 x, u16 y, u8 ch) {
    if (g_dbg_font_char_count < 0x800 && g_dbg_font_ready != 0) {
        DbgFontChar *c = &g_dbg_font_chars[g_dbg_font_char_count];
        c->ch = ch;
        c->x = x;
        c->y = y;
        g_dbg_font_char_count++;
    }
}

void debug_font_puts(u8 *s) {
    while (*s != 0) {
        switch (*s) {
        case '\n':
            g_dbg_font_cursor_y += 8;
            g_dbg_font_cursor_x = 0x28;
            break;
        case '\t':
            g_dbg_font_cursor_x = (((g_dbg_font_cursor_x >> 3) & 0x1FF8) + 8) << 3;
            break;
        case ' ':
            g_dbg_font_cursor_x += 8;
            break;
        default:
            put_dbg_char(g_dbg_font_cursor_x, g_dbg_font_cursor_y, *s);
            g_dbg_font_cursor_x += 8;
            break;
        }
        s++;
    }
    g_dbg_font_cursor_y += 8;
    g_dbg_font_cursor_x = 0x28;
}

void debug_font_init(s32 threadId)
{
  MatDesc mat;
  TexDesc tex;
  s32 drive;
  u16 height;
  u32 sz;
  FontImg *buf;
  int ready;
  s32 fd;
  ready = 0;
  g_dbg_font_ready = ready;
  g_dbg_font_char_count = 0;
  drive = drive_mount_load(k_str_dbg_data);
  if (drive != (-1))
  {
    sz = drive_entry_stored_size(drive, k_str_dbg_font);
    buf = heap_alloc(sz, 8);
    fd = drive_ring_post_open(threadId, (void *) 0, drive, k_str_dbg_font, 0);
    drive_ring_post_read(threadId, (void *) 0, fd, 0, sz, buf);
    gsys_UnloadResource(threadId, fd);
    F5_PTR_SET(tex.pixels, void, buf->pixels);
    F5_PTR_SET(tex.pal, void, buf->pal);
    F5_PTR_SET(tex.name, void, (void *) k_str_dbg_fonttex);
    tex.w = buf->w;
    height = buf->h;
    tex.mipCount = 1;
    tex.h = height;
    tex.flags = buf->fmt | 0x4000;
    tex.keyR = 0;
    tex.keyG = 0;
    tex.keyB = 0;
    mat.v = k_str_dbg_fontmat;
    g_boot_texmat_slot_index = hal_MaterialCreateAuto(&mat, &tex, 1);
    heap_free(buf);
    drive_mount_release(drive);
    g_dbg_font_cursor_x = 0x28;
    g_dbg_font_cursor_y = 0x10;
    g_dbg_font_ready = 1;
  }
}

void debug_font_putchar(s16 x, s16 y, u8 ch) {
    if (g_dbg_font_char_count < 0x800 && g_dbg_font_ready != 0) {
        g_dbg_font_chars[g_dbg_font_char_count].x = x;
        g_dbg_font_chars[g_dbg_font_char_count].y = y;
        g_dbg_font_chars[g_dbg_font_char_count].ch = ch;
        g_dbg_font_char_count++;
    }
}

void debug_font_set_cursor(s32 col, s32 row) {
    g_dbg_font_cursor_x = ((s32) (col << 0x10) >> 0xD) + 0x28;
    g_dbg_font_cursor_y = ((s32) (row << 0x10) >> 0xD) + 0x10;
}
