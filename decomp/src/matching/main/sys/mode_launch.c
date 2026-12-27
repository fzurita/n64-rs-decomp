/* Merged Pure-C TU: main/sys/mode_launch (9 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct DmaReq {
    s32 len;
    F5_PTR_CELL(void) src;
    F5_PTR_CELL(void) dst;
} DmaReq;
typedef struct {
    u16 modeFlags;
    s16 w;
    s16 h;
    s16 bpp;
    u8 swapMode;
    u8 triple_buf;
} Cfg0;
typedef struct {
    u32 xformStreamBlocks;
    u32 dlArenaSize;
    u32 fifoSize;
    u32 mtxBufSize;
    u16 maxMat;
    u16 maxTex;
    u16 padTop;
    u16 padBottom;
    u32 flags;
} Cfg1;
typedef struct {
    u32 freq;
    u8 voiceNum;
    u8 maxMusic;
    u8 maxSFX;
    u8 pad07;
    u16 flags;
    u16 pad0A;
    u32 hwArg;
} Cfg2;
typedef void (*BootEntryFn)(s32 *);
typedef struct BootCfg {
    s32 useDefaultMode;
    F5_FPTR_CELL(BootEntryFn) entry;
    s32 timer_cb;
    s32 timer_ms;
    Cfg0 cfg0;
    u16 pad1A;
    Cfg2 cfg2;
    Cfg1 cfg1;
} BootCfg;
typedef struct {
    u32 fb[4];
    u32 dlArenaBase;
    u32 fifoBase;
    u32 ringPtrs[2];
    u32 mtxBufBase;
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
extern u8 g_main_bss_start[];
extern u8 g_main_bss_size[];
extern F5_PTR_CELL(BootCfg) mode_starter_fptr_pp;
extern HalMem fb0_base_w;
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
extern s32 src_item_ring_enqueue_batch(void *, s32, void *);
extern void timer_thread_start(s32, s32);
extern void debug_font_init(s32);
extern void osInvalICache(void *, s32);
extern void osStopThread(void *);
extern s32 sndInit(s32, u8, u8, u8, u16, s32);
extern void hwSetHooks(void *);
extern BootCfg *display_mode_latch_ff_screen_cfg_ptr_getter(s32);
extern void heap_region_init_reserve_desc_blocks(u32, void *, void *, void *);
extern void tv_boot_flag_latch_apply(void);
extern u8 overlay_dma_init(void);
extern u8 spawn_boot_asset_tasks(s32, void *);
extern u8 engine_task_roster_and_id_counter_zero(void);
extern s32 engine_task_alloc(s32, s32, s32, void (*)(void));
extern s32 engine_task_start(s32);
extern s32 vi_mode_apply_with_coldtbl(s16, s16, u16, u16, s16, void *, s32, s32, s32, void *, s32, s32, s32, s32, u32, u8, u16, u16);
extern void heap_region_reinit_and_reserve_descs(u32, void *, void *, void *);
extern u8 vi_mode_reinit_with_coldtbl(s16, s16, u16, u16, s16, void *, u32, u32, u32, void *, u32, u32, u32, u32, u32, u8, u16, u16);
extern s32 snd_init_ai_freq_variant(u32, u8, u8, u8, u16, u32);
extern void sndQuitEx(void);
extern void pad_pak_eeprom_reset_all_channels(void);
extern void drive_reset_halt_stub(void);
extern void osSetEventMesg(s32, void *, s32);
extern void osViBlack(u8);
extern void osViSetMode(void *);
extern void osInitialize(void);
extern void mem_zero_dcache(void *, s32);
extern void osSetThreadPri(void *, s32);
extern void osCreateViManager(s32);
extern void osCreateMesgQueue(void *, void *, s32);
extern s32 osRecvMesg(void *, void *, s32);
extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
extern void osStartThread(void *);
s32 vi_retrace_boot_gate_release_thread_entry(void);
void boot_threads_spawn_then_yield_loop(void);

void mode_starter_task_entry_sndinit_dispatch(s32 *fontCtxPtr) {
    s32 sz;
    osStopThread(&boot_threads_then_yield_thread);
    g_boot_debug_font_ctx = *fontCtxPtr;
    debug_font_init(g_boot_debug_font_ctx);
    sz = (s32)(g_main_bss_start - EntryPoint) - 0x100000;
    if (sz > 0) {
        DmaReq req;
        u8 mq[0x18];
        s32 mq_buf[2];
        osCreateMesgQueue(mq, mq_buf, 1);
        req.len = (sz + 0xF) & ~0xF;
        F5_PTR_SET(req.src, void, g_boot_tail_rom_start);
        F5_PTR_SET(req.dst, void, g_boot_high_code_ram_dst);
        src_item_ring_enqueue_batch(&req, 1, mq);
        osRecvMesg(mq, 0, 1);
        osInvalICache(F5_PTR_GET(req.dst, void), req.len);
    }
    pad_gate_msgq_init();
    if (F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->timer_cb != 0) {
        timer_thread_start(F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->timer_cb, F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->timer_ms);
    }
    g_boot_snd_initialized = 0;
    if (F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg2.voiceNum != 0) {
        hwSetHooks(&hw_hooks_fn_table);
        if (sndInit(F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg2.freq, F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg2.voiceNum, F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg2.maxMusic, F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg2.maxSFX, F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg2.flags, F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg2.hwArg) == 0) {
            g_boot_snd_initialized = 1;
        }
    }
    F5_FPTR_GET(F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->entry, BootEntryFn)(fontCtxPtr);
}

u8 fb_mode_cursor_reserve(u32 *out_hi, u32 *out_lo, s16 w, s16 h, s16 bpp, u8 has_zbuf) {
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
    s0_sz = F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg1.xformStreamBlocks << 6;
    s1_sz = (F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg1.dlArenaSize + 0xF) & ~0xF;
    s2_sz = (F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg1.fifoSize + 0xF) & ~0xF;
    s3_sz = (F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg1.mtxBufSize + 0xF) & ~0xF;

    if (F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg1.flags & 0x2000) {
        top = 0x80400000;
    } else {
        top = osMemSize | 0x80000000;
    }
    fb0_base_w.fb[3] = top - zb_sz;
    if ((F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg1.flags & 0x400) || zb_sz == 0) {
        fb0_base_w.fb[0] = (top - zb_sz) - fb_sz;
        gap_sz = 0;
        gap_ptr = 0;
    } else {
        u32 fbPlusGap = fb_sz + 0x100000;
        fb0_base_w.fb[0] = top - fbPlusGap;
        gap_sz = 0x100000 - zb_sz;
        gap_ptr = top - 0x100000;
    }
    fb0_base_w.fb[1] = fb0_base_w.fb[0] - fb_sz;
    if (F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg0.triple_buf != 0) {
        fb0_base_w.fb[2] = fb0_base_w.fb[1] - fb_sz;
    } else {
        fb0_base_w.fb[2] = 0;
    }
    if (F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg1.flags & 0x80) {
        cur = fb0_base_w.fb[0];
    } else if (fb0_base_w.fb[2] != 0) {
        cur = fb0_base_w.fb[2];
    } else {
        cur = fb0_base_w.fb[1];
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
    s32 heapEnd;
    s16 w;
    s16 h;
    s16 bpp;
    u16 padTop;
    u16 padBottom;
    BootCfg *cfg;
    s32 a0;
    void *a1;
    s32 a3; u32 base;

    osCreateMesgQueue(&ai_done_rsp_msgq, &ai_done_rsp_msgq_buf, 1);
    osCreateThread(&boot_threads_then_yield_thread_first, 0, vi_retrace_boot_gate_release_thread_entry, NULL, &g_vi_retrace_thread_stack[0x800], 0x7F);
    osStartThread(&boot_threads_then_yield_thread_first);
    cfg = display_mode_latch_ff_screen_cfg_ptr_getter(0);
    F5_PTR_SET(mode_starter_fptr_pp, BootCfg, cfg);
    if (cfg->useDefaultMode == 0) {
        w = cfg->cfg0.w;
        h = cfg->cfg0.h;
        bpp = cfg->cfg0.bpp;
        padTop = cfg->cfg1.padTop;
        padBottom = cfg->cfg1.padBottom;
    }
    if (bpp == 0x18) {
        bpp = 0x20;
    }
    if (fb_mode_cursor_reserve(g_main_bss_start, &heapEnd, w, h, bpp, ((cfg->cfg1.flags >> 9) ^ 1) & 1)) {
        a0 = 1;
        a1 = g_main_bss_start;
        a3 = g_fb_zbuf_pool_end; base = F5_PTR_ADDR(g_main_bss_start);
    } else {
        a0 = 0;
        a1 = NULL;
        a3 = heapEnd; base = F5_PTR_ADDR(g_main_bss_start);
    }
    heap_region_init_reserve_desc_blocks(a0, a1, F5_PTR(void, base + F5_PTR_ADDR(g_main_bss_size)), F5_PTR(void, a3));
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
    vi_mode_apply_with_coldtbl(w, h, padTop, padBottom, bpp,
                  &fb0_base_w, fb0_base_w.fb[3], fb0_base_w.dlArenaBase, (F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg1.dlArenaSize + 0xF) & ~0xF,
                  fb0_base_w.ringPtrs, fb0_base_w.mtxBufBase, (F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg1.mtxBufSize + 0xF) & ~0xF,
                  fb0_base_w.fifoBase, (F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg1.fifoSize + 0xF) & ~0xF,
                  F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg1.flags, F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg0.swapMode, F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg1.maxMat, F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg1.maxTex);
    if (F5_FPTR_GET(F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->entry, BootEntryFn) != NULL) {
        engine_task_start(engine_task_alloc(8, 0x2000, 0xA, mode_starter_task_entry_sndinit_dispatch));
    }
    F5_IDLE_FOREVER();
}

s32 level_load_core_dispatch(Cfg0 *videoCfg, Cfg1 *gfxCfg, Cfg2 *audioCfg) {
    s32 heapEnd;
    s16 bpp;
    s16 w;
    s16 h;
    u16 padTop;
    u16 padBottom;

    sndQuitEx();
    bpp = videoCfg->bpp;
    w = videoCfg->w;
    h = videoCfg->h;
    padTop = gfxCfg->padTop;
    padBottom = gfxCfg->padBottom;
    if (bpp == 0x18) {
        bpp = 0x20;
    }
    if (fb_mode_cursor_reserve(&g_fb_mode_cursor_desc, &heapEnd, w, h, bpp, ((gfxCfg->flags >> 9) ^ 1) & 1)) {
        heap_region_reinit_and_reserve_descs(1, &g_fb_mode_cursor_desc, F5_PTR(void, F5_PTR_ADDR(g_main_bss_start) + F5_PTR_ADDR(g_main_bss_size)), F5_PTR(void, g_fb_zbuf_pool_end));
    } else {
        heap_region_reinit_and_reserve_descs(0, NULL, F5_PTR(void, F5_PTR_ADDR(g_main_bss_start) + F5_PTR_ADDR(g_main_bss_size)), F5_PTR(void, heapEnd));
    }
    if (vi_mode_reinit_with_coldtbl(w, h, padTop, padBottom, bpp, &fb0_base_w, fb0_base_w.fb[3], fb0_base_w.dlArenaBase,
            (gfxCfg->dlArenaSize + 0xF) & ~0xF, fb0_base_w.ringPtrs, fb0_base_w.mtxBufBase,
            (gfxCfg->mtxBufSize + 0xF) & ~0xF, fb0_base_w.fifoBase, (gfxCfg->fifoSize + 0xF) & ~0xF,
            gfxCfg->flags, videoCfg->swapMode, gfxCfg->maxMat, gfxCfg->maxTex)) {
        if (g_boot_snd_initialized == 0) {
        return_ok:
            return 1;
        }
        if (audioCfg->voiceNum == 0) {
            goto return_ok;
        }
        if (snd_init_ai_freq_variant(audioCfg->freq, audioCfg->voiceNum, audioCfg->maxMusic, audioCfg->maxSFX, audioCfg->flags, audioCfg->hwArg) == 0) {
            F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg0 = *videoCfg;
            F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg1 = *gfxCfg;
            F5_PTR_GET(mode_starter_fptr_pp, BootCfg)->cfg2 = *audioCfg;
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
    osRecvMesg(&ai_done_rsp_msgq_b2, 0, 1);
}

void boot_config_zero_and_aux_pump_spawn(void) {
    u32 r;
    mem_zero_dcache(g_main_bss_start, (s32)boot_bss_clear_len);
    if ((r << 1) & 1U) { r = 1; g_vi_reset_halt_flag_b2 = 1; } else if ((r << 2) & 1U) { r = 2; g_vi_reset_halt_flag_b2 = 2; }
    mem_zero_dcache(g_main_bss_start, (s32)g_main_bss_size);
    osInitialize();
    g_vi_reset_halt_flag_b2 = 0;
    osCreateThread(&boot_config_zero_aux_thread, 0, boot_threads_spawn_then_yield_loop, NULL, &g_boot_aux_thread_stack_top, 10);
    osStartThread(&boot_config_zero_aux_thread);
}

void boot_threads_spawn_then_yield_loop(void) {
    osCreateViManager(0xFE);
    osViBlack(1);
    osCreateThread(&boot_threads_then_yield_thread, 0, &mode_starter_boot_thread_entry, 0, &dl_arena_freelist_pp, 9);
    osStartThread(&boot_threads_then_yield_thread);
    osSetThreadPri(0, 0);
    F5_IDLE_FOREVER();
}
