/* Merged Pure-C TU: main/sys/mode_launch (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct DmaReq {
    s32 len;
    void *src;
    void *dst;
} DmaReq;
typedef struct BootCfg {
    s32 f0;
    void (*entry)(s32 *);
    s32 timer_cb;
    s32 timer_ms;
    u8 pad10[0xC];
    s32 f1c;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 pad23;
    u16 f24;
    u16 pad26;
    s32 f28;
} BootCfg;
typedef struct {
    u8 pad0[0x19];
    u8 triple_buf;
    u8 pad1a[0x12];
    u32 f2c;
    u32 f30;
    u32 f34;
    u32 f38;
    u8 pad3c[8];
    u32 flags;
} BootFbCfg;
typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0xA];
    s16 f12;
    s16 f14;
    s16 f16;
    u8 f18;
    u8 pad19[0x17];
    s32 f30;
    s32 f34;
    s32 f38;
    u16 f3C;
    u16 f3E;
    u16 f40;
    u16 f42;
    u32 f44;
} BootScreenCfg;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} MemCfg;
typedef struct {
    u16 f00;
    s16 w;
    s16 h;
    s16 bpp;
    u8 f08;
    u8 pad09;
} Cfg0;
typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u32 flags;
} Cfg1;
typedef struct {
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u16 f08;
    u16 f0A;
    u32 f0C;
} Cfg2;
typedef struct {
    u8 pad00[0x10];
    Cfg0 cfg0;
    u16 pad1A;
    Cfg2 cfg2;
    Cfg1 cfg1;
} ModeLaunchState;
typedef struct {
    u32 f00[3];
    u32 f0C;
    u32 f10;
    u32 f14;
    u32 f18[2];
    u32 f20;
} HalMem;

extern u8 EntryPoint[];
extern s32 hw_hooks_fn_table;
extern u8 g_boot_snd_initialized;
extern s32 boot_threads_then_yield_thread;
extern s32 g_boot_debug_font_ctx;
extern u8 g_boot_high_code_ram_dst[];
extern u8 g_boot_tail_rom_start[];
extern u32 osMemSize;
extern u32 g_fb_dl_arena_base;
extern u32 g_fb_pal_base;
extern u32 g_fb_xform_stream0_base;
extern u32 g_fb_xform_stream1_base;
extern u32 g_fb_texel_base;
s32 boot_asset_task_noop_cb(void);
extern u8 g_main_bss_size[];
extern s32 ai_done_rsp_msgq;
extern u8 g_vi_retrace_thread_stack[0x800];
extern s32 boot_threads_then_yield_thread_first;
extern s32 ai_done_rsp_msgq_buf;
extern s32 g_fb_zbuf_pool_end;
extern s32 g_fb_mode_cursor_desc;
extern u8 g_vi_reset_halt_flag_b2;
extern s32 osTvType;
extern s32 vi_display_mode_tables;
extern s32 g_vi_boot_blank_mode_pal;
extern s32 g_vi_boot_blank_mode_mpal;
extern s32 vi_retrace_event_msgq_buf;
extern s32 vi_retrace_event_port;
extern s32 ai_done_rsp_msgq_b2;
extern u8 boot_bss_clear_len[];
extern s32 boot_config_zero_aux_thread;
extern s32 g_boot_aux_thread_stack_top;
extern s32 dl_arena_freelist_pp;

extern void pad_gate_msgq_init(void);
extern void src_item_ring_enqueue_batch(DmaReq *, s32, void *);
extern void timer_thread_start(s32, s32);
extern void debug_font_init(s32);
extern void osInvalICache(void *, s32);
extern void osStopThread(void *);
extern s32 sndInit(s32, u8, u8, u8, u16, s32);
extern void hwSetHooks(void *);
extern BootScreenCfg *display_mode_latch_ff_screen_cfg_ptr_getter(s32);
extern void heap_region_init_reserve_desc_blocks(s32, void *, void *, s32);
extern void tv_boot_flag_latch_apply(void);
extern u8 overlay_dma_init(void);
extern u8 spawn_boot_asset_tasks(s32, void *);
extern u8 engine_task_roster_and_id_counter_zero(void);
extern s32 engine_task_alloc(s32, s32, s32, void (*)(void));
extern void engine_task_start(s32);
extern void vi_mode_apply_with_coldtbl(s16, s16, u16, u16, s32, void *, s32, s32, s32, void *, s32, s32, s32, s32, u32, s32, s32, s32);
extern void heap_region_reinit_and_reserve_descs(s32, void *, void *, s32);
extern u8 vi_mode_reinit_with_coldtbl(s16, s16, u16, u16, s16, void *, u32, u32, u32, void *, u32, u32, u32, u32, u32, u8, u16, u16);
extern s32 snd_init_ai_freq_variant(u32, u8, u8, u8, u16, u32);
extern void sndQuitEx(void);
extern s32 pad_pak_eeprom_reset_all_channels();
extern void drive_reset_halt_stub();
extern void osSetEventMesg();
extern s32 osViBlack();
extern s32 osViSetMode();
extern void osInitialize(void);
extern u32 mem_zero_dcache(void *, void *);
extern s32 osSetThreadPri();
extern s32 osCreateViManager();
s32 vi_retrace_boot_gate_release_thread_entry(void);
void boot_threads_spawn_then_yield_loop(void);

void mode_starter_task_entry_sndinit_dispatch(s32 *arg0) {
    extern void osCreateMesgQueue(void *, void *, s32);
    extern s32 osRecvMesg(void *, s32, s32);
    extern u8 g_main_bss_start[];
    extern BootCfg *mode_starter_fptr_pp;

    s32 sz;
    osStopThread(&boot_threads_then_yield_thread);
    g_boot_debug_font_ctx = *arg0;
    debug_font_init(g_boot_debug_font_ctx);
    sz = (s32)(g_main_bss_start - EntryPoint) - 0x100000;
    if (sz > 0) {
        DmaReq req;
        u8 mq[0x18];
        s32 mq_buf[2];
        osCreateMesgQueue(mq, mq_buf, 1);
        req.len = (sz + 0xF) & ~0xF;
        req.src = g_boot_tail_rom_start;
        req.dst = g_boot_high_code_ram_dst;
        src_item_ring_enqueue_batch(&req, 1, mq);
        osRecvMesg(mq, 0, 1);
        osInvalICache(req.dst, req.len);
    }
    pad_gate_msgq_init();
    if (mode_starter_fptr_pp->timer_cb != 0) {
        timer_thread_start(mode_starter_fptr_pp->timer_cb, mode_starter_fptr_pp->timer_ms);
    }
    g_boot_snd_initialized = 0;
    if (mode_starter_fptr_pp->f20 != 0) {
        hwSetHooks(&hw_hooks_fn_table);
        if (sndInit(mode_starter_fptr_pp->f1c, mode_starter_fptr_pp->f20, mode_starter_fptr_pp->f21, mode_starter_fptr_pp->f22, mode_starter_fptr_pp->f24, mode_starter_fptr_pp->f28) == 0) {
            g_boot_snd_initialized = 1;
        }
    }
    mode_starter_fptr_pp->entry(arg0);
}

u8 fb_mode_cursor_reserve(u32 *out_hi, u32 *out_lo, s16 w, s16 h, s16 bpp, u8 has_zbuf) {
    extern BootFbCfg *mode_starter_fptr_pp;
    extern u32 fb0_base_w[4];

    u32 fb_sz;
    u32 zb_sz;
    u32 s0_sz;
    u32 s1_sz;
    u32 s2_sz;
    u32 s3_sz;
    u32 top;
    u32 gap_ptr;
    u32 gap_sz;
    u32 cur;

    if (bpp >= 24) {
        fb_sz = (w * h) * 4;
    } else {
        fb_sz = (w * h) * 2;
    }
    if (has_zbuf) {
        zb_sz = (w * h) * 2;
    } else {
        zb_sz = 0;
    }
    zb_sz = (zb_sz + 0x3F) & ~0x3F;
    fb_sz = (fb_sz + 0x3F) & ~0x3F;
    s0_sz = mode_starter_fptr_pp->f2c << 6;
    s1_sz = (mode_starter_fptr_pp->f30 + 0xF) & ~0xF;
    s2_sz = (mode_starter_fptr_pp->f34 + 0xF) & ~0xF;
    s3_sz = (mode_starter_fptr_pp->f38 + 0xF) & ~0xF;

    if (mode_starter_fptr_pp->flags & 0x2000) {
        top = 0x80400000;
    } else {
        top = osMemSize | 0x80000000;
    }
    fb0_base_w[3] = top - zb_sz;
    if ((mode_starter_fptr_pp->flags & 0x400) || zb_sz == 0) {
        fb0_base_w[0] = (top - zb_sz) - fb_sz;
        gap_sz = 0;
        gap_ptr = 0;
    } else {
        u32 tmp = fb_sz + 0x100000;
        fb0_base_w[0] = top - tmp;
        gap_sz = 0x100000 - zb_sz;
        gap_ptr = top - 0x100000;
    }
    fb0_base_w[1] = fb0_base_w[0] - fb_sz;
    if (mode_starter_fptr_pp->triple_buf != 0) {
        fb0_base_w[2] = fb0_base_w[1] - fb_sz;
    } else {
        fb0_base_w[2] = 0;
    }
    if (mode_starter_fptr_pp->flags & 0x80) {
        cur = fb0_base_w[0];
    } else if (fb0_base_w[2] != 0) {
        cur = fb0_base_w[2];
    } else {
        cur = fb0_base_w[1];
    }

    if (gap_sz > s0_sz) {
        g_fb_xform_stream0_base = gap_ptr;
        gap_ptr += s0_sz;
        gap_sz -= s0_sz;
    } else {
        cur -= s0_sz;
        g_fb_xform_stream0_base = cur;
    }
    if (gap_sz > s0_sz) {
        g_fb_xform_stream1_base = gap_ptr;
        gap_ptr += s0_sz;
        gap_sz -= s0_sz;
    } else {
        cur -= s0_sz;
        g_fb_xform_stream1_base = cur;
    }
    if (gap_sz > s1_sz) {
        g_fb_dl_arena_base = gap_ptr;
        gap_ptr += s1_sz;
        gap_sz -= s1_sz;
    } else {
        cur -= s1_sz;
        g_fb_dl_arena_base = cur;
    }
    if (gap_sz > s3_sz) {
        g_fb_texel_base = gap_ptr;
        gap_ptr += s3_sz;
        gap_sz -= s3_sz;
    } else {
        cur -= s3_sz;
        g_fb_texel_base = cur;
    }
    if (gap_sz > s2_sz) {
        g_fb_pal_base = gap_ptr;
        gap_ptr += s2_sz;
    } else {
        cur -= s2_sz;
        g_fb_pal_base = cur;
    }

    if (gap_ptr != 0) {
        out_hi[0] = cur;
        out_hi[1] = gap_ptr - cur;
        return 1;
    }
    *out_lo = cur;
    return 0;
}

void mode_starter_boot_thread_entry(void) {
    extern void osCreateMesgQueue(void *, void *, s32);
    extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
    extern void osStartThread(void *);
    extern u8 g_main_bss_start[];
    extern BootScreenCfg *mode_starter_fptr_pp;
    extern MemCfg fb0_base_w;

    s32 sp48;
    s16 w;
    s16 h;
    s16 bpp;
    u16 f40;
    u16 f42;
    BootScreenCfg *cfg;
    s32 a0;
    void *a1;
    s32 a3; u32 base;

    osCreateMesgQueue(&ai_done_rsp_msgq, &ai_done_rsp_msgq_buf, 1);
    osCreateThread(&boot_threads_then_yield_thread_first, 0, vi_retrace_boot_gate_release_thread_entry, NULL, &g_vi_retrace_thread_stack[0x800], 0x7F);
    osStartThread(&boot_threads_then_yield_thread_first);
    cfg = display_mode_latch_ff_screen_cfg_ptr_getter(0);
    mode_starter_fptr_pp = cfg;
    if (cfg->f0 == 0) {
        w = cfg->f12;
        h = cfg->f14;
        bpp = cfg->f16;
        f40 = cfg->f40;
        f42 = cfg->f42;
    }
    if (bpp == 0x18) {
        bpp = 0x20;
    }
    if (fb_mode_cursor_reserve(g_main_bss_start, &sp48, w, h, bpp, ((cfg->f44 >> 9) ^ 1) & 1)) {
        a0 = 1;
        a1 = g_main_bss_start;
        a3 = g_fb_zbuf_pool_end; base = (u32)g_main_bss_start;
    } else {
        a0 = 0;
        a1 = NULL;
        a3 = sp48; base = (u32)g_main_bss_start;
    }
    heap_region_init_reserve_desc_blocks(a0, a1, (void *)(base + (u32)g_main_bss_size), a3);
    if (!engine_task_roster_and_id_counter_zero()) {
        while (1);
    }
    if (!spawn_boot_asset_tasks(0, boot_asset_task_noop_cb)) {
        while (1);
    }
    if (!overlay_dma_init()) {
        while (1);
    }
    tv_boot_flag_latch_apply();
    vi_mode_apply_with_coldtbl(w, h, f40, f42, bpp,
                  &fb0_base_w, fb0_base_w.fC, fb0_base_w.f10, (mode_starter_fptr_pp->f30 + 0xF) & ~0xF,
                  &fb0_base_w.f18, fb0_base_w.f20, (mode_starter_fptr_pp->f38 + 0xF) & ~0xF,
                  fb0_base_w.f14, (mode_starter_fptr_pp->f34 + 0xF) & ~0xF,
                  mode_starter_fptr_pp->f44, mode_starter_fptr_pp->f18, mode_starter_fptr_pp->f3C, mode_starter_fptr_pp->f3E);
    if (mode_starter_fptr_pp->f4 != 0) {
        engine_task_start(engine_task_alloc(8, 0x2000, 0xA, mode_starter_task_entry_sndinit_dispatch));
    }
    while (1);
}

s32 level_load_core_dispatch(Cfg0 *arg0, Cfg1 *arg1, Cfg2 *arg2) {
    extern u8 g_main_bss_start[];
    extern ModeLaunchState *mode_starter_fptr_pp;
    extern HalMem fb0_base_w;

    s32 sp48;
    s16 bpp;
    s16 w;
    s16 h;
    u16 f14;
    u16 f16;

    sndQuitEx();
    bpp = arg0->bpp;
    w = arg0->w;
    h = arg0->h;
    f14 = arg1->f14;
    f16 = arg1->f16;
    if (bpp == 0x18) {
        bpp = 0x20;
    }
    if (fb_mode_cursor_reserve(&g_fb_mode_cursor_desc, &sp48, w, h, bpp, ((arg1->flags >> 9) ^ 1) & 1)) {
        heap_region_reinit_and_reserve_descs(1, &g_fb_mode_cursor_desc, g_main_bss_start + (u32)g_main_bss_size, g_fb_zbuf_pool_end);
    } else {
        heap_region_reinit_and_reserve_descs(0, NULL, g_main_bss_start + (u32)g_main_bss_size, sp48);
    }
    if (vi_mode_reinit_with_coldtbl(w, h, f14, f16, bpp, &fb0_base_w, fb0_base_w.f0C, fb0_base_w.f10,
            (arg1->f04 + 0xF) & ~0xF, fb0_base_w.f18, fb0_base_w.f20,
            (arg1->f0C + 0xF) & ~0xF, fb0_base_w.f14, (arg1->f08 + 0xF) & ~0xF,
            arg1->flags, arg0->f08, arg1->f10, arg1->f12)) {
        if (g_boot_snd_initialized == 0) {
        ret1:
            return 1;
        }
        if (arg2->f04 == 0) {
            goto ret1;
        }
        if (snd_init_ai_freq_variant(arg2->f00, arg2->f04, arg2->f05, arg2->f06, arg2->f08, arg2->f0C) == 0) {
            mode_starter_fptr_pp->cfg0 = *arg0;
            mode_starter_fptr_pp->cfg1 = *arg1;
            mode_starter_fptr_pp->cfg2 = *arg2;
            return 1;
        }
        return 0;
    }
    return 0;
}

u8 gsys_IsQuitRequested(void) {
    return g_vi_reset_halt_flag_b2;
}

s32 vi_retrace_boot_gate_release_thread_entry(void) {
    extern s32 osCreateMesgQueue();
    extern s32 osRecvMesg();

    osCreateMesgQueue(&vi_retrace_event_port, &vi_retrace_event_msgq_buf, 1);
    osSetEventMesg(0xE, &vi_retrace_event_port, 0);
    osRecvMesg(&vi_retrace_event_port, 0, 1);
    g_vi_reset_halt_flag_b2 = 1;
    switch (osTvType) {
    case OS_TV_PAL:
        osViSetMode(&g_vi_boot_blank_mode_pal);
        break;
    case OS_TV_NTSC:
        osViSetMode(&vi_display_mode_tables);
        break;
    case OS_TV_MPAL:
        osViSetMode(&g_vi_boot_blank_mode_mpal);
        break;
    }
    osViBlack(1);
    drive_reset_halt_stub();
    pad_pak_eeprom_reset_all_channels();
    while (1) {
    }
    return 0;
}

s32 boot_asset_task_noop_cb(void) {
    return 0;
}

void aux_completion_gate_acquire_once(void) {
    extern s32 osRecvMesg();

    osRecvMesg(&ai_done_rsp_msgq_b2, 0, 1);
}

void boot_config_zero_and_aux_pump_spawn(void) {
    extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
    extern void osStartThread(void *);
    extern s32 g_main_bss_start;

    u32 r = mem_zero_dcache(&g_main_bss_start, boot_bss_clear_len);
    if ((r << 1) & 1U) { g_vi_reset_halt_flag_b2 = 1; } else if ((r << 2) & 1U) { g_vi_reset_halt_flag_b2 = 2; }
    mem_zero_dcache(&g_main_bss_start, g_main_bss_size);
    osInitialize();
    g_vi_reset_halt_flag_b2 = 0;
    osCreateThread(&boot_config_zero_aux_thread, 0, boot_threads_spawn_then_yield_loop, NULL, &g_boot_aux_thread_stack_top, 10);
    osStartThread(&boot_config_zero_aux_thread);
}

void boot_threads_spawn_then_yield_loop(void) {
    extern s32 osCreateThread();
    extern s32 osStartThread();

    osCreateViManager(0xFE);
    osViBlack(1);
    osCreateThread(&boot_threads_then_yield_thread, 0, &mode_starter_boot_thread_entry, 0, &dl_arena_freelist_pp, 9);
    osStartThread(&boot_threads_then_yield_thread);
    osSetThreadPri(0, 0);
    do {

    } while (1);
}
