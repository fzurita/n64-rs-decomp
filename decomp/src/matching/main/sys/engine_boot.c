/* Merged Pure-C TU: main/sys/engine_boot (5 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "f5_main_ext_types.h"
#include "f5_main_types.h"
#include "types.h"
#include "f5_gbi.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx_u0;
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
} DbgChar_u1;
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
  void *pixels;
  u8 pad4[0x1C];
  void *pal;
  void *name;
  u16 w;
  u16 h;
  u8 f2c;
  u8 pad2d;
  u16 flags;
  u8 f30;
  u8 f31;
  u8 f32;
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
typedef struct TexDesc_u3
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
} TexDesc_u3;

extern char *D_8002fc80;
extern Gfx_u0 *D_80107fc4;
extern MatSlot *D_8010c034;
extern u16 D_8011ab22;
extern s16 g_dbg_font_char_count;
extern u16 D_8011db2a;
extern u16 D_8011db2c;
extern u8 g_dbg_font_ready;
extern const char D_80000a0c[];
extern const char D_80000a18[];
extern const char D_80000a24[];
extern Vec3W D_80000a30;
extern F5_PTR_CELL(Gfx) dl_capacity_watermark;
extern s16 g_dbg_font_cursor_x;
extern s16 g_dbg_font_y;
extern u16 g_boot_texmat_slot_index;
extern u32 texmat_table;
extern F5_PTR_CELL(const char) s_dbg_font_charset;
extern s16 g_dbg_font_cursor_y;

extern Gfx_u0 *func_80008338(void);
extern Gfx_u0 *func_8001c8c4(Gfx_u0 *, u16, s32);
extern char *func_8002bcc4(const char *, s32);
extern s32 func_80004f24(const char *);
extern u32 func_8000548c(s32, const char *);
extern FontImg *func_800020c0(u32, u16);
extern s32 func_800051dc(s32, void *, s32, const char *, u16);
extern volatile unsigned short func_800055a0(s32, void *, s32, s32, u32, void *);
extern unsigned short func_800053a0(s32, s32);
extern u16 func_8001d284(MatDesc *, TexDesc *, s32);
extern void func_8000227c(void *);
extern s32 func_800050c4(s32);
extern Gfx *dl_chunk_new(Gfx **end_out);
extern Gfx *dl_instance_material_state_emit(Gfx *, u16, u32, u32, Gfx **, s32);
extern char *strchr(const char *, int);
extern s32 drive_mount_load(const char *name);
extern s32 drive_entry_stored_size(s32 drive, const char *name);
extern void *heap_alloc(u32 size, u32 flags);
extern void heap_free(void *ptr);
extern s32 drive_ring_post_open(void *async_reply, s32 drive_idx, const char *name, u16 flags);
extern u8 drive_ring_post_read(void *async_reply, s32 fd, s32 offset, s32 size, void *buf);
extern void drive_ring_post_close(s32 fd);
extern void drive_mount_release(s32 drive);
extern u16 tex_desc_relay(TexRelayArg *relay, TexDesc_u3 *desc);
Gfx *debug_font_dl_flush(Gfx *dl);
extern __inline__ void dbg_putchar_inline(s16 x, s16 y, u8 ch);
void debug_font_puts(u8 *str);
void debug_font_init(void);
void debug_font_set_cursor(s16 col, s16 row);

#define DL_CHECK(dl) \
    if ((dl) >= D_80107fc4) { \
        (dl)->w0 = 0xB5000000; \
        (dl)->w1 = 0; \
        (dl) = func_80008338(); \
    }
#define DL_EMIT(dl, a, b) \
    { \
        Gfx_u0 *_g = (dl)++; \
        _g->w0 = (a); \
        _g->w1 = (b); \
    }
Gfx_u0 *func_8001e380(Gfx_u0 *dl) {
    extern DbgChar g_dbg_font_chars[];

    if (g_dbg_font_char_count != 0) {
        s16 i;

        DL_CHECK(dl);
        DL_EMIT(dl, 0xE7000000, 0);
        dl = func_8001c8c4(dl, D_8010c034[D_8011ab22].texIdx, 2);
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
            DbgChar *dc = &g_dbg_font_chars[i];
            u8 ch = dc->ch;
            char *found;
            if (ch >= 'a' && ch <= 'z') {
                ch -= 0x20;
            }
            found = func_8002bcc4(D_8002fc80, ch);
            if (found != NULL) {
                u8 row;
                s32 col, ty;
                ch = found - D_8002fc80;
                col = (u8)(ch % 21);
                row = ch / 21;
                ty = row * 7;
                if (dl + 1 >= D_80107fc4) {
                    dl->w0 = 0xB5000000;
                    dl->w1 = 0;
                    dl = func_80008338();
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
    D_8011db2a = 0x28;
    D_8011db2c = 0x10;
    return dl;
}

static __inline__ void put_dbg_char(u16 x, u16 y, u8 ch) {
    extern DbgChar_u1 g_dbg_font_chars[0x800];

    if (g_dbg_font_char_count < 0x800 && g_dbg_font_ready != 0) {
        DbgChar_u1 *c = &g_dbg_font_chars[g_dbg_font_char_count];
        c->ch = ch;
        c->x = x;
        c->y = y;
        g_dbg_font_char_count++;
    }
}

void func_8001e73c(u8 *s) {
    while (*s != 0) {
        switch (*s) {
        case '\n':
            D_8011db2c += 8;
            D_8011db2a = 0x28;
            break;
        case '\t':
            D_8011db2a = (((D_8011db2a >> 3) & 0x1FF8) + 8) << 3;
            break;
        case ' ':
            D_8011db2a += 8;
            break;
        default:
            put_dbg_char(D_8011db2a, D_8011db2c, *s);
            D_8011db2a += 8;
            break;
        }
        s++;
    }
    D_8011db2c += 8;
    D_8011db2a = 0x28;
}

void func_8001e844(s32 arg0)
{
  MatDesc mat;
  TexDesc tex;
  s32 drive;
  u16 tmp2;
  u32 sz;
  FontImg *buf;
  int tmp0;
  s32 fd;
  tmp0 = 0;
  g_dbg_font_ready = tmp0;
  g_dbg_font_char_count = 0;
  drive = func_80004f24(D_80000a0c);
  if (drive != (-1))
  {
    sz = func_8000548c(drive, D_80000a18);
    buf = func_800020c0(sz, 8);
    fd = func_800051dc(arg0, (void *) 0, drive, D_80000a18, 0);
    func_800055a0(arg0, (void *) 0, fd, 0, sz, buf);
    func_800053a0(arg0, fd);
    tex.pixels = buf->pixels;
    tex.pal = buf->pal;
    tex.name = (void *) D_80000a24;
    tex.w = buf->w;
    tmp2 = buf->h;
    tex.f2c = 1;
    tex.h = tmp2;
    tex.flags = buf->fmt | 0x4000;
    tex.f30 = 0;
    tex.f31 = 0;
    tex.f32 = 0;
    mat.v = D_80000a30;
    D_8011ab22 = func_8001d284(&mat, &tex, 1);
    func_8000227c(buf);
    func_800050c4(drive);
    D_8011db2a = 0x28;
    D_8011db2c = 0x10;
    g_dbg_font_ready = 1;
  }
}

void debug_font_putchar(s16 x, s16 y, u8 ch) {
    extern DbgFontChar g_dbg_font_chars[2048];

    if (g_dbg_font_char_count < 0x800 && g_dbg_font_ready != 0) {
        g_dbg_font_chars[g_dbg_font_char_count].x = x;
        g_dbg_font_chars[g_dbg_font_char_count].y = y;
        g_dbg_font_chars[g_dbg_font_char_count].ch = ch;
        g_dbg_font_char_count++;
    }
}

void func_8001ea24(s32 arg0, s32 arg1) {
    D_8011db2a = ((s32) (arg0 << 0x10) >> 0xD) + 0x28;
    D_8011db2c = ((s32) (arg1 << 0x10) >> 0xD) + 0x10;
}
