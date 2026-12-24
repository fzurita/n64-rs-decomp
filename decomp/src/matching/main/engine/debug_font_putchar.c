#include "f5_main_ext_types.h"
#include "f5_main_types.h"
#include "types.h"
#include "f5_gbi.h"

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

typedef struct TexDesc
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
} TexDesc;

extern F5_PTR_CELL(Gfx) dl_capacity_watermark;

extern s16 g_dbg_font_char_count;

extern u8 g_dbg_font_ready;

extern DbgFontChar g_dbg_font_chars[2048];

extern s16 g_dbg_font_cursor_x;

extern s16 g_dbg_font_y;

extern u16 g_boot_texmat_slot_index;

extern u32 texmat_table;

extern F5_PTR_CELL(const char) s_dbg_font_charset;

extern s16 g_dbg_font_cursor_y;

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

extern u16 tex_desc_relay(TexRelayArg *relay, TexDesc *desc);

Gfx *debug_font_dl_flush(Gfx *dl);

extern __inline__ void dbg_putchar_inline(s16 x, s16 y, u8 ch);

void debug_font_puts(u8 *str);

void debug_font_init(void);

void debug_font_set_cursor(s16 col, s16 row);



void debug_font_putchar(s16 x, s16 y, u8 ch) {
    if (g_dbg_font_char_count < 0x800 && g_dbg_font_ready != 0) {
        g_dbg_font_chars[g_dbg_font_char_count].x = x;
        g_dbg_font_chars[g_dbg_font_char_count].y = y;
        g_dbg_font_chars[g_dbg_font_char_count].ch = ch;
        g_dbg_font_char_count++;
    }
}
