#include "f5_main_types.h"
#include "types.h"
#include "bfn_constants.h"
#include "f5_gbi.h"
#define PROF_TIMER_COUNT          32
#define PROF_RM_FILL_MODE         0x0F0A4000U
#define PROF_CYCLE_FILL           0x00300000U
#define PROF_FILL_COLOR_BG_LO     0x42114211U
#define PROF_FILL_COLOR_BG_HI     0x21092109U
#define PROF_BAR_HALF_WIDTH       0x80
#define PROF_BAR_HALF_NEXT        (PROF_BAR_HALF_WIDTH + 1)
#define PROF_BAR_FULL_WIDTH       0x100
#define PROF_BAR_MAX_WIDTH        0x100U
#define PROF_FILLRECT_COORD_MASK  0x3FF
#define PROF_RGBA5551_R_MASK      0xF800
#define PROF_RGBA5551_G_MASK      0x7C0
#define PROF_RGBA5551_B_MASK      0x3E
#define PROF_RGBA5551_ALPHA_BIT   1
#define PROF_FILLRECT_HI(x, y) \
    (G_FILLRECT | (((x) & PROF_FILLRECT_COORD_MASK) << 14) | (((y) & PROF_FILLRECT_COORD_MASK) << 2))
#define PROF_FILLRECT_LO(x, y) \
    ((((x) & PROF_FILLRECT_COORD_MASK) << 14) | (((y) & PROF_FILLRECT_COORD_MASK) << 2))

typedef enum ProfTimerFlags {
    PROF_FLAG_ENABLE     = 1,
    PROF_FLAG_DISABLE    = 2,
    PROF_FLAG_SINGLE_ON  = 4,
    PROF_FLAG_SINGLE_OFF = 8
} ProfTimerFlags;

typedef struct ProfilerTimer {
    /* 0x00 */ u32 start_time;
    /* 0x04 */ u32 accum_time;
    /* 0x08 */ u32 paused_time;
    /* 0x0C */ u32 pause_start;
    /* 0x10 */ u8 active;
    /* 0x11 */ u8 single_sample;
    /* 0x12 */ u8 r;
    /* 0x13 */ u8 g;
    /* 0x14 */ u8 b;
    /* 0x15 */ u8 pad_15[3];
    /* 0x18 */ u32 sample_count;
    /* 0x1C */ u32 target_time;
    /* 0x20 */ u32 label;
    /* 0x24 */ f32 percent;
} ProfilerTimer;

extern ProfilerTimer g_profiler_timers[32];

extern u8 g_profiler_enabled;

extern u32 g_profiler_last_time;

extern u8 g_profiler_rdp_enabled;

extern F5_PTR_CELL(Gfx) dl_capacity_watermark;

extern u32 g_vi_ticks_per_frame;

extern u64 osGetTime(void);

extern Gfx *dl_chunk_new(F5_PTR_CELL(Gfx) *end_out);

extern s32 sprintf(char *dst, const char *fmt, ...);

extern void dbg_font_draw_str(char *str);

extern f32 vi_time_ratio_sample(void);
#define DL_CHECK_END(dl)                               \
    if ((dl) >= F5_PTR_GET(dl_capacity_watermark, Gfx)) { \
        (dl)->words.dl_cmd_word = F5_G_CHUNK_LINK;         \
        (dl)->words.dl_arg_word = 0;                   \
        (dl) = dl_chunk_new(&dl_capacity_watermark);   \
    }
#define EMIT_GFX(dl, hi, lo)                           \
    {                                                  \
        Gfx *_g = (dl)++;                              \
        _g->words.dl_cmd_word = (hi);                  \
        _g->words.dl_arg_word = (lo);                  \
    }

u32 prof_end(u8 id);

Gfx *prof_draw(Gfx *dl_head, u16 x, u16 y);

extern __inline__ void prof_set_color_inline(u8 id, u8 r, u8 g, u8 b);

extern __inline__ void prof_set_rate_inline(u8 id, f32 rate);

void prof_init(void);

void prof_start(u8 id);

void prof_pause(u8 id);

void prof_resume(u8 id);

f32 prof_get_percent(u8 id);

void prof_add_time(u8 id, u32 elapsed);

void prof_set_flags(u8 id, u8 flags);

void prof_set_label(u8 id, u32 label);

void prof_set_rdp_enabled(u8 enabled);

void prof_set_color(u8 id, u8 r, u8 g, u8 b);

void prof_set_rate(u8 id, f32 rate);

void prof_set_enabled(u8 enabled);



u32 prof_get_time(void) {
    return (u32)osGetTime();
}
