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
} BootCfg_u1;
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
} BootCfg_u2;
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
} State18a0;
typedef struct {
    u32 f00[3];
    u32 f0C;
    u32 f10;
    u32 f14;
    u32 f18[2];
    u32 f20;
} HalMem;

extern u8 EntryPoint[];
extern s32 D_8002e590;
extern u8 D_800fee00;
extern s32 D_800fefc0;
extern s32 D_800ffbf8;
extern u8 D_80100400[];
extern u8 D_b0101000[];
extern u32 osMemSize;
extern u32 D_80107fd8;
extern u32 D_80107fdc;
extern u32 D_80107fe0;
extern u32 D_80107fe4;
extern u32 D_80107fe8;
s32 D_80001e60(void);
extern u8 D_00046fa0[];
extern s32 D_800ff170;
extern u8 D_800ff190[0x800];
extern s32 D_800ff990;
extern s32 D_800ffbc0;
extern s32 D_80107fd4;
extern s32 D_800fedf8;
extern u8 D_8010c0bc;
extern s32 osTvType;
extern s32 D_800302e0;
extern s32 D_80030740;
extern s32 D_80030ba0;
extern s32 D_800ff188;
extern s32 D_800ffbc8;
extern s32 D_8010c3f8;
extern u8 D_0002286b[];
extern s32 D_800fee08;
extern s32 D_80101ac8;
extern s32 D_80107fa0;

extern void pad_gate_msgq_init(void);
extern void src_item_ring_enqueue_batch(DmaReq *, s32, void *);
extern void timer_thread_start(s32, s32);
extern void debug_font_init(s32);
extern void osInvalICache(void *, s32);
extern void osStopThread(void *);
extern s32 sndInit(s32, u8, u8, u8, u16, s32);
extern void hwSetHooks(void *);
extern BootCfg_u2 *display_mode_latch_ff_screen_cfg_ptr_getter(s32);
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
    extern u8 D_800fedf0[];
    extern BootCfg *D_801018a0;

    s32 sz;
    osStopThread(&D_800fefc0);
    D_800ffbf8 = *arg0;
    debug_font_init(D_800ffbf8);
    sz = (s32)(D_800fedf0 - EntryPoint) - 0x100000;
    if (sz > 0) {
        DmaReq req;
        u8 mq[0x18];
        s32 mq_buf[2];
        osCreateMesgQueue(mq, mq_buf, 1);
        req.len = (sz + 0xF) & ~0xF;
        req.src = D_b0101000;
        req.dst = D_80100400;
        src_item_ring_enqueue_batch(&req, 1, mq);
        osRecvMesg(mq, 0, 1);
        osInvalICache(req.dst, req.len);
    }
    pad_gate_msgq_init();
    if (D_801018a0->timer_cb != 0) {
        timer_thread_start(D_801018a0->timer_cb, D_801018a0->timer_ms);
    }
    D_800fee00 = 0;
    if (D_801018a0->f20 != 0) {
        hwSetHooks(&D_8002e590);
        if (sndInit(D_801018a0->f1c, D_801018a0->f20, D_801018a0->f21, D_801018a0->f22, D_801018a0->f24, D_801018a0->f28) == 0) {
            D_800fee00 = 1;
        }
    }
    D_801018a0->entry(arg0);
}

u8 fb_mode_cursor_reserve(u32 *out_hi, u32 *out_lo, s16 w, s16 h, s16 bpp, u8 has_zbuf) {
    extern BootCfg_u1 *D_801018a0;
    extern u32 D_80107fc8[4];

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
    s0_sz = D_801018a0->f2c << 6;
    s1_sz = (D_801018a0->f30 + 0xF) & ~0xF;
    s2_sz = (D_801018a0->f34 + 0xF) & ~0xF;
    s3_sz = (D_801018a0->f38 + 0xF) & ~0xF;

    if (D_801018a0->flags & 0x2000) {
        top = 0x80400000;
    } else {
        top = osMemSize | 0x80000000;
    }
    D_80107fc8[3] = top - zb_sz;
    if ((D_801018a0->flags & 0x400) || zb_sz == 0) {
        D_80107fc8[0] = (top - zb_sz) - fb_sz;
        gap_sz = 0;
        gap_ptr = 0;
    } else {
        u32 tmp = fb_sz + 0x100000;
        D_80107fc8[0] = top - tmp;
        gap_sz = 0x100000 - zb_sz;
        gap_ptr = top - 0x100000;
    }
    D_80107fc8[1] = D_80107fc8[0] - fb_sz;
    if (D_801018a0->triple_buf != 0) {
        D_80107fc8[2] = D_80107fc8[1] - fb_sz;
    } else {
        D_80107fc8[2] = 0;
    }
    if (D_801018a0->flags & 0x80) {
        cur = D_80107fc8[0];
    } else if (D_80107fc8[2] != 0) {
        cur = D_80107fc8[2];
    } else {
        cur = D_80107fc8[1];
    }

    if (gap_sz > s0_sz) {
        D_80107fe0 = gap_ptr;
        gap_ptr += s0_sz;
        gap_sz -= s0_sz;
    } else {
        cur -= s0_sz;
        D_80107fe0 = cur;
    }
    if (gap_sz > s0_sz) {
        D_80107fe4 = gap_ptr;
        gap_ptr += s0_sz;
        gap_sz -= s0_sz;
    } else {
        cur -= s0_sz;
        D_80107fe4 = cur;
    }
    if (gap_sz > s1_sz) {
        D_80107fd8 = gap_ptr;
        gap_ptr += s1_sz;
        gap_sz -= s1_sz;
    } else {
        cur -= s1_sz;
        D_80107fd8 = cur;
    }
    if (gap_sz > s3_sz) {
        D_80107fe8 = gap_ptr;
        gap_ptr += s3_sz;
        gap_sz -= s3_sz;
    } else {
        cur -= s3_sz;
        D_80107fe8 = cur;
    }
    if (gap_sz > s2_sz) {
        D_80107fdc = gap_ptr;
        gap_ptr += s2_sz;
    } else {
        cur -= s2_sz;
        D_80107fdc = cur;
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
    extern u8 D_800fedf0[];
    extern BootCfg_u2 *D_801018a0;
    extern MemCfg D_80107fc8;

    s32 sp48;
    s16 w;
    s16 h;
    s16 bpp;
    u16 f40;
    u16 f42;
    BootCfg_u2 *cfg;
    s32 a0;
    void *a1;
    s32 a3; u32 base;

    osCreateMesgQueue(&D_800ff170, &D_800ffbc0, 1);
    osCreateThread(&D_800ff990, 0, vi_retrace_boot_gate_release_thread_entry, NULL, &D_800ff190[0x800], 0x7F);
    osStartThread(&D_800ff990);
    cfg = display_mode_latch_ff_screen_cfg_ptr_getter(0);
    D_801018a0 = cfg;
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
    if (fb_mode_cursor_reserve(D_800fedf0, &sp48, w, h, bpp, ((cfg->f44 >> 9) ^ 1) & 1)) {
        a0 = 1;
        a1 = D_800fedf0;
        a3 = D_80107fd4; base = (u32)D_800fedf0;
    } else {
        a0 = 0;
        a1 = NULL;
        a3 = sp48; base = (u32)D_800fedf0;
    }
    heap_region_init_reserve_desc_blocks(a0, a1, (void *)(base + (u32)D_00046fa0), a3);
    if (!engine_task_roster_and_id_counter_zero()) {
        while (1);
    }
    if (!spawn_boot_asset_tasks(0, D_80001e60)) {
        while (1);
    }
    if (!overlay_dma_init()) {
        while (1);
    }
    tv_boot_flag_latch_apply();
    vi_mode_apply_with_coldtbl(w, h, f40, f42, bpp,
                  &D_80107fc8, D_80107fc8.fC, D_80107fc8.f10, (D_801018a0->f30 + 0xF) & ~0xF,
                  &D_80107fc8.f18, D_80107fc8.f20, (D_801018a0->f38 + 0xF) & ~0xF,
                  D_80107fc8.f14, (D_801018a0->f34 + 0xF) & ~0xF,
                  D_801018a0->f44, D_801018a0->f18, D_801018a0->f3C, D_801018a0->f3E);
    if (D_801018a0->f4 != 0) {
        engine_task_start(engine_task_alloc(8, 0x2000, 0xA, mode_starter_task_entry_sndinit_dispatch));
    }
    while (1);
}

s32 level_load_core_dispatch(Cfg0 *arg0, Cfg1 *arg1, Cfg2 *arg2) {
    extern u8 D_800fedf0[];
    extern State18a0 *D_801018a0;
    extern HalMem D_80107fc8;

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
    if (fb_mode_cursor_reserve(&D_800fedf8, &sp48, w, h, bpp, ((arg1->flags >> 9) ^ 1) & 1)) {
        heap_region_reinit_and_reserve_descs(1, &D_800fedf8, D_800fedf0 + (u32)D_00046fa0, D_80107fd4);
    } else {
        heap_region_reinit_and_reserve_descs(0, NULL, D_800fedf0 + (u32)D_00046fa0, sp48);
    }
    if (vi_mode_reinit_with_coldtbl(w, h, f14, f16, bpp, &D_80107fc8, D_80107fc8.f0C, D_80107fc8.f10,
            (arg1->f04 + 0xF) & ~0xF, D_80107fc8.f18, D_80107fc8.f20,
            (arg1->f0C + 0xF) & ~0xF, D_80107fc8.f14, (arg1->f08 + 0xF) & ~0xF,
            arg1->flags, arg0->f08, arg1->f10, arg1->f12)) {
        if (D_800fee00 == 0) {
        ret1:
            return 1;
        }
        if (arg2->f04 == 0) {
            goto ret1;
        }
        if (snd_init_ai_freq_variant(arg2->f00, arg2->f04, arg2->f05, arg2->f06, arg2->f08, arg2->f0C) == 0) {
            D_801018a0->cfg0 = *arg0;
            D_801018a0->cfg1 = *arg1;
            D_801018a0->cfg2 = *arg2;
            return 1;
        }
        return 0;
    }
    return 0;
}

u8 gsys_IsQuitRequested(void) {
    return D_8010c0bc;
}

s32 vi_retrace_boot_gate_release_thread_entry(void) {
    extern s32 osCreateMesgQueue();
    extern s32 osRecvMesg();

    osCreateMesgQueue(&D_800ffbc8, &D_800ff188, 1);
    osSetEventMesg(0xE, &D_800ffbc8, 0);
    osRecvMesg(&D_800ffbc8, 0, 1);
    D_8010c0bc = 1;
    switch (osTvType) {
    case 0:
        osViSetMode(&D_80030740);
        break;
    case 1:
        osViSetMode(&D_800302e0);
        break;
    case 2:
        osViSetMode(&D_80030ba0);
        break;
    }
    osViBlack(1);
    drive_reset_halt_stub();
    pad_pak_eeprom_reset_all_channels();
    while (1) {
    }
    return 0;
}

s32 D_80001e60(void) {
    return 0;
}

void aux_completion_gate_acquire_once(void) {
    extern s32 osRecvMesg();

    osRecvMesg(&D_8010c3f8, 0, 1);
}

void boot_config_zero_and_aux_pump_spawn(void) {
    extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
    extern void osStartThread(void *);
    extern s32 D_800fedf0;

    u32 r = mem_zero_dcache(&D_800fedf0, D_0002286b);
    if ((r << 1) & 1U) { D_8010c0bc = 1; } else if ((r << 2) & 1U) { D_8010c0bc = 2; }
    mem_zero_dcache(&D_800fedf0, D_00046fa0);
    osInitialize();
    D_8010c0bc = 0;
    osCreateThread(&D_800fee08, 0, boot_threads_spawn_then_yield_loop, NULL, &D_80101ac8, 10);
    osStartThread(&D_800fee08);
}

void boot_threads_spawn_then_yield_loop(void) {
    extern s32 osCreateThread();
    extern s32 osStartThread();

    osCreateViManager(0xFE);
    osViBlack(1);
    osCreateThread(&D_800fefc0, 0, &mode_starter_boot_thread_entry, 0, &D_80107fa0, 9);
    osStartThread(&D_800fefc0);
    osSetThreadPri(0, 0);
    do {

    } while (1);
}
