/* boot_main.c — RS64 native matched-source boot harness.
 *
 * Brings up Rogue Squadron 64 natively on host x86_64:
 *   1. Reserves & backs the 32-bit guest VA mirror (pc_guestmem_init);
 *   2. Loads the user-supplied retail .z64 ROM into host memory;
 *   3. Loads main segments (.main.rodata1, .main.data1, .main.data2, .main.text,
 *      .main.rsp_ucode, .main.bss) with typed endian spans & fnptr fixups;
 *   4. Intercepts overlay_load_by_id(0/1/2) via --wrap=overlay_load_by_id to
 *      hot-swap ovl0/ovl1/ovl2 .rodata/.data/.bss + overlay fnptr table;
 *   5. Runs the virtual-tick hardware device poller (PI DMA from retail ROM,
 *      VI retrace ticks + __osViSwapContext, SI PIF joybus/EEPROM, AI audio,
 *      SP graphics/MusyX task execution);
 *   6. Launches RS64's retail entry point boot_config_zero_and_aux_pump_spawn().
 */
#define _GNU_SOURCE
#include <execinfo.h>
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#ifndef _WIN32
#include <ucontext.h>
#else
#include <windows.h>
#include <mmsystem.h>
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "pc_config.h"
#include "pc_gfx.h"
#include "pc_guestmem.h"
#include "pc_hle.h"
#ifdef PC_PORT_INTERACTIVE
#include "pc_interactive.h"
#endif
#include "pc_loader.h"
#include "pc_persistence.h"
#include "pc_savestate.h"

#define REG32(va) (*(volatile uint32_t *)(uintptr_t)(va))

/* N64 MMIO shadow registers in KSEG1 mirror */
#define PI_DRAM_ADDR         0xA4600000u
#define PI_CART_ADDR         0xA4600004u
#define PI_RD_LEN            0xA4600008u
#define PI_WR_LEN            0xA460000Cu
#define PI_STATUS            0xA4600010u

#define AI_DRAM_ADDR         0xA4500000u
#define AI_LEN               0xA4500004u
#define AI_STATUS            0xA450000Cu
#define AI_DACRATE           0xA4500010u

#define SI_DRAM_ADDR         0xA4800000u
#define SI_PIF_ADDR_RD64B    0xA4800004u
#define SI_PIF_ADDR_WR64B    0xA4800010u
#define SI_STATUS            0xA4800018u

#define SP_STATUS            0xA4040010u
#define SP_DMEM_TASK_VA      0xA4000FC0u
#define SP_DMEM_TASK_UCODE   0xA4000FD0u
#define SP_DMEM_TASK_DATA    0xA4000FF0u
#define SP_DMEM_TASK_DSIZE   0xA4000FF4u
#define OS_TASK_TYPE_GFX     1u
#define OS_TASK_TYPE_AUDIO   2u

#define VI_ORIGIN            0xA4400004u
#define VI_WIDTH             0xA4400008u

/* RS64 guest OS event table & hardware cells */
#define RS_EVENT_STATE_TAB_VA 0x80120380u
#define OS_EVENT_SP           4u
#define OS_EVENT_SI           5u
#define OS_EVENT_AI           6u
#define OS_EVENT_VI           7u
#define OS_EVENT_PI           8u
#define OS_EVENT_DP           9u

#define PC_IPL3_TV_TYPE_VA    0x80000300u
#define PC_IPL3_RESET_TYPE_VA 0x8000030Cu
#define PC_IPL3_MEMSIZE_VA    0x80000318u

/* External RS64 game & libultra functions */
extern void boot_config_zero_and_aux_pump_spawn(void);
extern int32_t osSendMesg(void *mq, void *msg, int32_t flags);
extern void __osViSwapContext(void);
extern void *__osViGetCurrentContext(void);
extern void pc_spdma_service_pending(void);
extern void pc_spdma_service_pending_with_host(void *host_dram_ptr);
extern void pc_spdma_flush_charge(void);
extern int pc_spdma_exec_audio_task(uint32_t data_ptr, uint32_t data_size);
extern void pc_spdma_set_audio_sink(void (*fn)(uint32_t phys, uint32_t len, uint32_t rate_hz));
extern unsigned pc_hle_threads_created(void);
extern unsigned pc_hle_threads_started(void);
extern unsigned pc_spdma_rd_count(void);
extern unsigned pc_spdma_wr_count(void);
extern void pc_rs_on_pi_dma_complete(uint32_t dev_addr, uint32_t dram_va, uint32_t len);
extern void pc_hle_timers_tick(uint64_t delta_counts);

/* Weak token-scheduler hooks from pc_hle_thread.c */
extern void pc_hle_token_on_vi_field(int driver_pass) __attribute__((weak));
extern void pc_hle_token_note_io(void) __attribute__((weak));
extern void pc_hle_token_set_poller_cb(void (*cb)(void)) __attribute__((weak));
extern int pc_hle_token_enabled(void) __attribute__((weak));

/* Retail ROM buffer */
static uint8_t *g_rom_buf;
static size_t g_rom_size;

/* Device poller statistics */
static volatile int g_stop_poller;
static unsigned g_pi_dmas, g_vi_ticks, g_vi_posts, g_si_dmas, g_sp_gfx, g_sp_aud, g_ai_bufs;

/* Helper: post an OS event message from __osEventStateTab[ev] */
static int post_os_event(uint32_t ev)
{
    uint32_t mq_va = REG32(RS_EVENT_STATE_TAB_VA + ev * 8u + 0u);
    uint32_t msg   = REG32(RS_EVENT_STATE_TAB_VA + ev * 8u + 4u);
    if (mq_va >= 0x80000000u && mq_va < 0x81000000u) {
        osSendMesg((void *)(uintptr_t)mq_va, (void *)(uintptr_t)msg, 0);
        return 1;
    }
    return 0;
}

/* ---------------- Linker --wrap hooks ------------------------------------ */

/* 1. Overlay hot-swap hook: intercept overlay_load_by_id(ovl) */
extern int32_t g_current_overlay_id;
extern void __real_overlay_load_by_id(int32_t ovl);
void __wrap_overlay_load_by_id(int32_t ovl)
{
    if (ovl == g_current_overlay_id && pc_loader_active_overlay() == ovl)
        return;
    fprintf(stderr, "[rs_boot] overlay_load_by_id(%d) (prev=%d)\n", ovl, g_current_overlay_id);
    if (pc_loader_load_overlay(ovl) == 0) {
        g_current_overlay_id = ovl;
        pc_gfx_reset_sideband();
        /* Keep RT64's logical guest refresh rate locked across overlay transitions:
         * frontend/cutscenes (ovl 1, 2) always run at 60 Hz; gameplay (ovl 0) runs
         * at 60 Hz when physics_fps >= 60, or 30 Hz in 30 FPS mode. */
        pc_gfx_set_game_refresh_rate((pc_physics_fps_mode() >= 60 || ovl != 0) ? 60u : 30u);
    } else {
        fprintf(stderr, "[rs_boot] FATAL: pc_loader_load_overlay(%d) failed!\n", ovl);
    }
}

/* 2. SP DMA synchronous service hook */
extern int32_t __real___osSpRawStartDma(int32_t, uint32_t, void *, uint32_t);
int32_t __wrap___osSpRawStartDma(int32_t dir, uint32_t sp_addr, void *dram_addr, uint32_t len)
{
    int32_t r = __real___osSpRawStartDma(dir, sp_addr, dram_addr, len);
    if (r == 0)
        pc_spdma_service_pending_with_host(dram_addr);
    return r;
}

/* 3. SP Status kick hook (executes GFX / MusyX Audio OSTask immediately when unhalted) */
extern void __real___osSpSetStatus(uint32_t status);
void __wrap___osSpSetStatus(uint32_t status)
{
    __real___osSpSetStatus(status);
    /* Bit 0 (0x01) = SP_CLR_HALT: game just started an RSP task! */
    if (status & 0x00000001u) {
        uint32_t task_type = REG32(SP_DMEM_TASK_VA);
        if (task_type == OS_TASK_TYPE_GFX) {
            uint32_t dl_phys = REG32(SP_DMEM_TASK_DATA) & 0x1FFFFFFFu;
            g_sp_gfx++;
            /* Factor 5 chunk-chain DLs terminate on 0xB8 G_ENDDL, not linear data_size */
            pc_gfx_submit_dl(dl_phys, 0);
            /* Mark SP halted + broke + taskdone and post SP + DP completion events */
            REG32(SP_STATUS) = 0x00000203u;
            post_os_event(OS_EVENT_SP);
            post_os_event(OS_EVENT_DP);
        } else if (task_type == OS_TASK_TYPE_AUDIO) {
            uint32_t data_ptr  = REG32(SP_DMEM_TASK_DATA);
            uint32_t data_size = REG32(SP_DMEM_TASK_DSIZE);
            g_sp_aud++;
            pc_spdma_exec_audio_task(data_ptr, data_size);
            REG32(SP_STATUS) = 0x00000203u;
            post_os_event(OS_EVENT_SP);
        } else {
            REG32(SP_STATUS) = 0x00000203u;
            post_os_event(OS_EVENT_SP);
        }
    }
}

/* 4. PI DMA synchronous ROM copy hook */
static void service_pi_dma(int32_t dir, uint32_t dev_addr, void *dram_ptr, uint32_t size)
{
    if (pc_hle_token_note_io)
        pc_hle_token_note_io();
    if (dir == 0 /* OS_READ: ROM -> RDRAM */ && g_rom_buf) {
        uint32_t rom_off = dev_addr & 0x0FFFFFFFu;
        uint32_t dram_va = (uint32_t)(uintptr_t)dram_ptr;
        if (dram_va < 0x80000000u)
            dram_va = 0x80000000u | (dram_va & 0x1FFFFFFFu);
        if ((uint64_t)rom_off + size <= g_rom_size) {
            memcpy(pc_guest_ptr(dram_va), g_rom_buf + rom_off, size);
            g_pi_dmas++;
            pc_rs_on_pi_dma_complete(dev_addr, dram_va, size);
            if (g_pi_dmas <= 10 || (g_pi_dmas % 200) == 0) {
                fprintf(stderr, "[rs_pi] #%u ROM 0x%08x -> RAM 0x%08x (%u B)\n",
                        g_pi_dmas, rom_off, dram_va, size);
            }
        } else {
            fprintf(stderr, "[rs_pi] OOB read ROM 0x%08x len=%u (rom_size=%zu)\n",
                    rom_off, size, g_rom_size);
        }
    }
    REG32(PI_STATUS) = 0;
    post_os_event(OS_EVENT_PI);
}

extern int32_t __real___osPiRawStartDma(int32_t, uint32_t, void *, uint32_t);
int32_t __wrap___osPiRawStartDma(int32_t dir, uint32_t dev_addr, void *dram_ptr, uint32_t size)
{
    int32_t r = __real___osPiRawStartDma(dir, dev_addr, dram_ptr, size);
    if (r == 0)
        service_pi_dma(dir, dev_addr, dram_ptr, size);
    return r;
}

extern int32_t __real_osEPiRawStartDma(void *, int32_t, uint32_t, void *, uint32_t);
int32_t __wrap_osEPiRawStartDma(void *h, int32_t dir, uint32_t dev_addr, void *dram_ptr, uint32_t size)
{
    int32_t r = __real_osEPiRawStartDma(h, dir, dev_addr, dram_ptr, size);
    if (r == 0)
        service_pi_dma(dir, dev_addr, dram_ptr, size);
    return r;
}

/* 5. SI DMA synchronous PIF controller/EEPROM service hook + RS_PAD_SCRIPT / RS_PAD_SCRIPT_CSV */
struct rs_pad_entry {
    unsigned start_vi, end_vi;
    uint16_t buttons;
    int8_t sx, sy;
};
static struct rs_pad_entry g_pad_script[256];
static int g_pad_script_n = 0;
static int g_pad_script_parsed = 0;
static uint8_t g_pif_ram[64];

/* Unified Ares-compatible CSV pad script (t_emu_seconds,node_name,value) */
struct rs_csv_pad_ev {
    double t_sec;
    int kind; /* 0..13 = button bit index, 14 = X-Axis, 15 = Y-Axis */
    long val;
};
static struct rs_csv_pad_ev g_csv_pad[1024];
static int g_csv_pad_n = 0;

static int rs_csv_node_to_kind(const char *nm)
{
    if (!strcmp(nm, "A"))       return 0;
    if (!strcmp(nm, "B"))       return 1;
    if (!strcmp(nm, "Z"))       return 2;
    if (!strcmp(nm, "Start"))   return 3;
    if (!strcmp(nm, "Up"))      return 4;
    if (!strcmp(nm, "Down"))    return 5;
    if (!strcmp(nm, "Left"))    return 6;
    if (!strcmp(nm, "Right"))   return 7;
    if (!strcmp(nm, "L"))       return 8;
    if (!strcmp(nm, "R"))       return 9;
    if (!strcmp(nm, "C-Up"))    return 10;
    if (!strcmp(nm, "C-Down"))  return 11;
    if (!strcmp(nm, "C-Left"))  return 12;
    if (!strcmp(nm, "C-Right")) return 13;
    if (!strcmp(nm, "X-Axis"))  return 14;
    if (!strcmp(nm, "Y-Axis"))  return 15;
    return -1;
}

static const uint16_t k_csv_btn_bits[14] = {
    0x8000u, 0x4000u, 0x2000u, 0x1000u,
    0x0800u, 0x0400u, 0x0200u, 0x0100u,
    0x0020u, 0x0010u, 0x0008u, 0x0004u, 0x0002u, 0x0001u
};

static void rs_pad_script_parse(void)
{
    if (g_pad_script_parsed) return;
    g_pad_script_parsed = 1;
    const char *csv_path = getenv("RS_PAD_SCRIPT_CSV");
    if (csv_path && csv_path[0]) {
        FILE *f = fopen(csv_path, "rb");
        if (f) {
            char line[256];
            while (fgets(line, sizeof(line), f) && g_csv_pad_n < 1024) {
                char *h = strchr(line, '#');
                if (h) *h = '\0';
                double t = 0.0;
                char node[32] = {0};
                long val = 0;
                if (sscanf(line, " %lf , %31[^, \t\r\n] , %ld", &t, node, &val) == 3) {
                    int k = rs_csv_node_to_kind(node);
                    if (k >= 0) {
                        g_csv_pad[g_csv_pad_n].t_sec = t;
                        g_csv_pad[g_csv_pad_n].kind = k;
                        g_csv_pad[g_csv_pad_n].val = val;
                        g_csv_pad_n++;
                    }
                }
            }
            fclose(f);
            fprintf(stderr, "[rs_pad] parsed %d CSV pad events from %s\n", g_csv_pad_n, csv_path);
        }
    }
    const char *env = getenv("RS_PAD_SCRIPT");
    if (!env || !env[0]) return;
    const char *p = env;
    while (*p && g_pad_script_n < 256) {
        while (*p == ';' || *p == ' ') p++;
        if (!*p) break;
        unsigned s = 0, e = 0, btn = 0;
        int sx = 0, sy = 0;
        int matched = sscanf(p, "%u-%u=%x,%d,%d", &s, &e, &btn, &sx, &sy);
        if (matched >= 3) {
            g_pad_script[g_pad_script_n].start_vi = s;
            g_pad_script[g_pad_script_n].end_vi = e;
            g_pad_script[g_pad_script_n].buttons = (uint16_t)btn;
            g_pad_script[g_pad_script_n].sx = (int8_t)sx;
            g_pad_script[g_pad_script_n].sy = (int8_t)sy;
            g_pad_script_n++;
        }
        while (*p && *p != ';') p++;
    }
    fprintf(stderr, "[rs_pad] parsed %d RS_PAD_SCRIPT entries\n", g_pad_script_n);
}

static void rs_pad_sample(uint16_t *out_btn, int8_t *out_sx, int8_t *out_sy)
{
    static uint16_t s_last_btn = 0;
    rs_pad_script_parse();
    uint16_t btn = 0;
    int8_t sx = 0, sy = 0;
    unsigned vi = g_vi_ticks;
    if (g_csv_pad_n > 0) {
        double t_emu = (double)vi / 60.0;
        long state[16] = {0};
        for (int i = 0; i < g_csv_pad_n; i++) {
            if (g_csv_pad[i].t_sec <= t_emu)
                state[g_csv_pad[i].kind] = g_csv_pad[i].val;
        }
        for (int k = 0; k < 14; k++) {
            if (state[k]) btn |= k_csv_btn_bits[k];
        }
        if (state[14]) {
            long ax = (state[14] * 85L) / 32767L;
            if (ax > 85) ax = 85;
            if (ax < -85) ax = -85;
            sx = (int8_t)ax;
        }
        if (state[15]) {
            long ay = -(state[15] * 85L) / 32767L;
            if (ay > 85) ay = 85;
            if (ay < -85) ay = -85;
            sy = (int8_t)ay;
        }
    }
    for (int i = 0; i < g_pad_script_n; i++) {
        if (vi >= g_pad_script[i].start_vi && vi <= g_pad_script[i].end_vi) {
            btn |= g_pad_script[i].buttons;
            if (g_pad_script[i].sx) sx = g_pad_script[i].sx;
            if (g_pad_script[i].sy) sy = g_pad_script[i].sy;
        }
    }
#ifdef PC_PORT_INTERACTIVE
    {
        uint16_t lb = 0;
        int8_t lx = 0, ly = 0;
        int have = 0;
        pc_interactive_pad_state(&lb, &lx, &ly, &have);
        if (have) {
            btn |= lb;
            if (lx) sx = lx;
            if (ly) sy = ly;
        }
    }
#endif
    if (btn != s_last_btn && (g_pad_script_n > 0 || g_csv_pad_n > 0)) {
        fprintf(stderr, "[rs_pad] vi=%u t=%.2fs btn=0x%04x sx=%d sy=%d\n", vi, (double)vi / 60.0, btn, (int)sx, (int)sy);
        s_last_btn = btn;
    }
    *out_btn = btn;
    *out_sx = sx;
    *out_sy = sy;
}

static void rs_pif_process(uint8_t pif[64])
{
    int ch = 0;
    int i = 0;
    while (i < 63 && ch < 5) {
        uint8_t tx = pif[i];
        if (tx == 0xFEu) break;
        if (tx == 0xFFu) { i++; continue; }
        if (tx == 0x00u) { i++; ch++; continue; }
        if (i + 1 >= 63) break;
        uint8_t rx = pif[i + 1];
        if (rx == 0xFEu) break;
        int tx_len = tx & 0x3Fu;
        int rx_len = rx & 0x3Fu;
        if (i + 2 + tx_len + rx_len > 63) break;
        uint8_t cmd = (tx_len > 0) ? pif[i + 2] : 0;
        uint8_t *res = &pif[i + 2 + tx_len];
        if (ch == 0) {
            if ((cmd == 0x00u || cmd == 0xFFu) && rx_len >= 3) {
                /* Standard N64 controller present (0x0005), no pak */
                res[0] = 0x05u;
                res[1] = 0x00u;
                res[2] = 0x02u;
            } else if (cmd == 0x01u && rx_len >= 4) {
                uint16_t btn = 0;
                int8_t sx = 0, sy = 0;
                rs_pad_sample(&btn, &sx, &sy);
                res[0] = (uint8_t)(btn >> 8);
                res[1] = (uint8_t)(btn & 0xFFu);
                res[2] = (uint8_t)sx;
                res[3] = (uint8_t)sy;
            }
        } else if (ch >= 1 && ch <= 3) {
            /* Channels 1..3 disconnected */
            pif[i + 1] = rx | 0x80u;
        }
        i += 2 + tx_len + rx_len;
        ch++;
    }
    pif[63] = 0;
}

extern int32_t __real___osSiRawStartDma(int32_t, void *);
int32_t __wrap___osSiRawStartDma(int32_t dir, void *dram_ptr)
{
    int32_t r = __real___osSiRawStartDma(dir, dram_ptr);
    if (r == 0) {
        g_si_dmas++;
        uint32_t va = (uint32_t)(uintptr_t)dram_ptr;
        if (va < 0x80000000u) va = 0x80000000u | (va & 0x1FFFFFFFu);
        uint8_t *buf = (uint8_t *)pc_guest_ptr(va);
        if (dir == 1) { /* OS_WRITE: RDRAM -> PIF */
            memcpy(g_pif_ram, buf, 64);
        } else { /* OS_READ: re-execute PIF command buffer & return fresh pad state */
            rs_pif_process(g_pif_ram);
            memcpy(buf, g_pif_ram, 64);
        }
        REG32(SI_STATUS) = 0;
        post_os_event(OS_EVENT_SI);
    }
    return r;
}

/* 6. AI buffer submit hook (paced by poller at AI DAC sample rate).
 * Audio samples are fed directly from pc_spdma_exec_audio_task (chronological
 * MusyX DSP output) so RT64 frame stalls can never lap the 8-slot AI ring
 * buffer and replay stale audio slots. */
static uint32_t g_ai_last_len = 0x300u;
extern int32_t __real_osAiSetNextBuffer(void *, uint32_t);
int32_t __wrap_osAiSetNextBuffer(void *buf, uint32_t len)
{
    g_ai_bufs++;
    /* Clear AI_STATUS busy bit before calling libultra's osAiSetNextBuffer so
     * a stale busy bit set on thread park (pc_hle_thread.c) never rejects a
     * legitimate ring slot submission (e.g. slot 1 at startup). */
    REG32(AI_STATUS) = 0;
    int32_t r = __real_osAiSetNextBuffer(buf, len);
    if (r == 0 && buf && len > 0) {
        g_ai_last_len = len;
    }
    REG32(AI_STATUS) = 0;
    return r;
}

/* ---------------- VI Retrace / Virtual-Tick Device Poller ---------------- */
/* [oracle] Exact-timestamp RDRAM + PNG snapshot coordination (inert unless RS_ORACLE_DUMP_DIR set) */
static volatile int g_oracle_png_pending = 0;
static char g_oracle_png_prefix[512];
static volatile unsigned g_oracle_png_seq = 0;
static volatile int g_oracle_stop = 0;
static double g_oracle_max_sec = 0.0;

static uint32_t rs_ai_rate_hz(void)
{
    uint32_t dac = REG32(AI_DACRATE);
    return (dac > 0u && dac < 8192u) ? (48681812u / (dac + 1u)) : 22050u;
}

static void rs_poller_ai_step(void)
{
#ifdef PC_PORT_INTERACTIVE
    if (pc_interactive_paused()) return;
#endif
    REG32(AI_STATUS) = 0;
    post_os_event(OS_EVENT_AI);
}

static void rs_poller_vi_step(int post_ai_inline)
{
#ifdef PC_PORT_INTERACTIVE
    if (pc_interactive_paused()) return;
#endif
    pc_spdma_flush_charge();
    g_vi_ticks++;
    __osViSwapContext();
    {
        static uint16_t s_vi_retrace = 1;
        uint8_t *vc = (uint8_t *)__osViGetCurrentContext();
        if (vc) {
            if (s_vi_retrace > 0) s_vi_retrace--;
            if (s_vi_retrace == 0) {
                uint32_t mq_va = 0, msg = 0;
                uint16_t rc = 1;
                memcpy(&rc, vc + 2, 2);
                memcpy(&mq_va, vc + 16, 4);
                memcpy(&msg, vc + 20, 4);
                if (mq_va >= 0x80000000u && mq_va < 0x81000000u) {
                    osSendMesg((void *)(uintptr_t)mq_va, (void *)(uintptr_t)msg, 0);
                    g_vi_posts++;
                }
                s_vi_retrace = (rc > 0) ? rc : 1;
            }
        }
    }
    /* Advance OS timers (781250 counts/field @ 60Hz). In fast headless soak
     * mode (post_ai_inline=1), post OS_EVENT_AI proportionally per VI tick;
     * in real-time mode, poller_thread_fn paces OS_EVENT_AI smoothly at the
     * exact per-buffer period (~6.0 ms @ 32 kHz / ~8.7 ms @ 22 kHz) so
     * hwDaemonThread advances 1 slot at a time without 3-buffer bursts. */
    pc_hle_timers_tick(781250ull);
    if (post_ai_inline) {
        static uint64_t s_ai_frame_accum = 0;
        static uint32_t s_ai_last_hz = 0;
        uint32_t hz = rs_ai_rate_hz();
        if (hz != s_ai_last_hz) {
            s_ai_last_hz = hz;
            s_ai_frame_accum = 0;
        }
        uint32_t buf_frames = (g_ai_last_len >= 4u) ? (g_ai_last_len / 4u) : 192u;
        uint64_t step_ticks = (uint64_t)buf_frames * 60ull;
        s_ai_frame_accum += (uint64_t)hz;
        int posts = 0;
        while (s_ai_frame_accum >= step_ticks && posts < 4) {
            s_ai_frame_accum -= step_ticks;
            rs_poller_ai_step();
            posts++;
        }
    }
    if (pc_hle_token_on_vi_field)
        pc_hle_token_on_vi_field(1);
    {
        /* [oracle] Inert RDRAM snapshot hook (RS_ORACLE_DUMP_DIR + RS_ORACLE_DUMP_SECONDS) */
        static int s_init = 0;
        static const char *s_dir = NULL;
        static double s_secs[64];
        static int s_done[64];
        static int s_n = 0;
        if (!s_init) {
            s_init = 1;
            s_dir = getenv("RS_ORACLE_DUMP_DIR");
            const char *es = getenv("RS_ORACLE_DUMP_SECONDS");
            if (s_dir && s_dir[0] && es && es[0]) {
                const char *p = es;
                while (*p && s_n < 64) {
                    while (*p == ',' || *p == ' ') p++;
                    if (!*p) break;
                    char *endp = NULL;
                    double v = strtod(p, &endp);
                    if (endp == p) break;
                    s_secs[s_n++] = v;
                    p = endp;
                }
            }
        }
        if (s_n > 0) {
            double t = (double)g_vi_ticks / 60.0;
            for (int i = 0; i < s_n; i++) {
                if (!s_done[i] && t >= s_secs[i]) {
                    s_done[i] = 1;
                    char path[512];
                    snprintf(path, sizeof(path), "%s/rdram_f%05u_t%06.2fs.bin", s_dir, g_vi_ticks, t);
                    FILE *f = fopen(path, "wb");
                    if (f) {
                        uint8_t *ram = (uint8_t *)pc_guest_ptr(0x80000000u);
                        size_t sz = 0x00800000u;
                        fwrite(ram, 1, sz, f);
                        fclose(f);
                        fprintf(stderr, "[rs_oracle] RDRAM dump vi=%u t=%.2fs -> %s\n", g_vi_ticks, t, path);
                    }
                    snprintf(g_oracle_png_prefix, sizeof(g_oracle_png_prefix), "%s/frame_f%05u_t%06.2fs", s_dir, g_vi_ticks, t);
                    g_oracle_png_seq = (unsigned)i;
                    g_oracle_png_pending = 1;
                }
            }
            if (g_oracle_max_sec > 0.0 && t >= g_oracle_max_sec) {
                g_oracle_stop = 1;
            }
        }
    }
}

static void rs_poller_step(void)
{
    rs_poller_vi_step(1);
}

static uint64_t monotonic_ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
}

static void poller_sleep_until_ns(uint64_t target_ns)
{
#ifdef _WIN32
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif
    static HANDLE s_timer = NULL;
    static int s_timer_init = 0;
    if (!s_timer_init) {
        s_timer_init = 1;
        s_timer = CreateWaitableTimerExW(
            NULL, NULL, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
        if (!s_timer)
            s_timer = CreateWaitableTimerW(NULL, TRUE, NULL);
    }
    for (;;) {
        uint64_t now_ns = monotonic_ns();
        if (now_ns >= target_ns)
            return;
        uint64_t rem_ns = target_ns - now_ns;
        if (s_timer && rem_ns > 600000ull) {
            LARGE_INTEGER due;
            due.QuadPart = -(LONGLONG)((rem_ns - 500000ull) / 100ull);
            if (due.QuadPart < 0 &&
                SetWaitableTimer(s_timer, &due, 0, NULL, NULL, FALSE)) {
                WaitForSingleObject(s_timer, INFINITE);
                continue;
            }
        }
        YieldProcessor();
    }
#else
    struct timespec ts;
    ts.tv_sec = (time_t)(target_ns / 1000000000ull);
    ts.tv_nsec = (long)(target_ns % 1000000000ull);
    clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &ts, NULL);
#endif
}

static void *poller_thread_fn(void *arg)
{
    (void)arg;
    const char *env_us = getenv("RS_VI_USLEEP");
    if (env_us && env_us[0]) {
        int v = atoi(env_us);
        unsigned vi_us = (v >= 500 && v <= 100000) ? (unsigned)v : 16667u;
        while (!g_stop_poller) {
            rs_poller_vi_step(1);
            usleep(vi_us); /* RS_VI_USLEEP override for fast headless soak */
        }
        return NULL;
    }
#ifdef _WIN32
    timeBeginPeriod(1);
#endif
    uint64_t next_vi_ns = 0;
    uint64_t next_ai_ns = 0;
    int prev_mult = 1;
    uint32_t prev_hz = 0;
    while (!g_stop_poller) {
#ifdef PC_PORT_INTERACTIVE
        if (pc_interactive_paused()) {
            pc_hle_timers_tick(0);
            next_vi_ns = 0;
            next_ai_ns = 0;
            usleep(4000);
            continue;
        }
        int mult = pc_interactive_speed();
#else
        int mult = 1;
#endif
        if (mult == 0) {
            /* Turbo: run fast without starving UI/GPU threads. */
            next_vi_ns = 0;
            next_ai_ns = 0;
            prev_mult = 0;
            rs_poller_vi_step(1);
            usleep(1000);
            continue;
        }
        if (mult < 1) mult = 1;
        if (mult > 4) mult = 4;
        uint32_t hz = rs_ai_rate_hz();
        uint32_t buf_frames = (g_ai_last_len >= 4u) ? (g_ai_last_len / 4u) : 192u;
        uint64_t vi_step_ns = 16666667ull / (uint64_t)mult;
        uint64_t ai_step_ns = ((uint64_t)buf_frames * 1000000000ull) / ((uint64_t)hz * (uint64_t)mult);
        if (ai_step_ns < 500000ull) ai_step_ns = 500000ull;

        uint64_t now_ns = monotonic_ns();
        if (next_vi_ns == 0 || mult != prev_mult) {
            next_vi_ns = now_ns;
            next_ai_ns = now_ns;
            prev_mult = mult;
            prev_hz = hz;
        } else if (hz != prev_hz) {
            next_ai_ns = now_ns;
            prev_hz = hz;
        }
        if (now_ns > next_vi_ns + 100000000ull) {
            /* Clamp catch-up after an OS stall so gameplay/audio never burst wildly. */
            next_vi_ns = now_ns;
        }
        if (now_ns > next_ai_ns + 100000000ull) {
            next_ai_ns = now_ns;
        }

        int vi_steps = 0;
        while (!g_stop_poller && now_ns >= next_vi_ns && vi_steps < mult) {
            rs_poller_vi_step(0);
            next_vi_ns += vi_step_ns;
            vi_steps++;
        }
        int ai_steps = 0;
        int max_ai_steps = mult * 2;
        while (!g_stop_poller && now_ns >= next_ai_ns && ai_steps < max_ai_steps) {
            rs_poller_ai_step();
            next_ai_ns += ai_step_ns;
            ai_steps++;
        }

        now_ns = monotonic_ns();
        uint64_t soonest = (next_vi_ns < next_ai_ns) ? next_vi_ns : next_ai_ns;
        if (soonest > now_ns) {
            uint64_t cap_ns = now_ns + 8000000ull;
            poller_sleep_until_ns(soonest < cap_ns ? soonest : cap_ns);
        }
    }
#ifdef _WIN32
    timeEndPeriod(1);
#endif
    return NULL;
}

/* ---------------- Main Entry --------------------------------------------- */
static uint8_t *load_file(const char *path, size_t *out_sz)
{
    FILE *f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "[rs_boot] open %s: %s\n", path, strerror(errno));
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *buf = malloc((size_t)sz);
    if (!buf || fread(buf, 1, (size_t)sz, f) != (size_t)sz) {
        fclose(f);
        free(buf);
        return NULL;
    }
    fclose(f);
    *out_sz = (size_t)sz;
    return buf;
}

#ifndef _WIN32
static void crash_handler(int sig, siginfo_t *si, void *ucv)
{
    void *bt[32];
    int n = backtrace(bt, 32);
    unsigned long rip = 0, rsp = 0, caller = 0;
#ifdef __x86_64__
    if (ucv) {
        rip = (unsigned long)((ucontext_t *)ucv)->uc_mcontext.gregs[REG_RIP];
        rsp = (unsigned long)((ucontext_t *)ucv)->uc_mcontext.gregs[REG_RSP];
        if (rip == 0 && rsp > 0x10000) caller = *(unsigned long *)rsp;
    }
#endif
    fprintf(stderr, "\n[CRASH] sig=%d addr=%p rip=0x%lx rsp=0x%lx caller=0x%lx ovl=%d\n",
            sig, si ? si->si_addr : NULL, rip, rsp, caller, pc_loader_active_overlay());
#ifdef __x86_64__
    if (ucv) {
        const greg_t *g = ((ucontext_t *)ucv)->uc_mcontext.gregs;
        fprintf(stderr, "  rax=0x%lx rbx=0x%lx rbp=0x%lx r12=0x%lx r13=0x%lx r14=0x%lx r15=0x%lx\n",
                (unsigned long)g[REG_RAX], (unsigned long)g[REG_RBX], (unsigned long)g[REG_RBP],
                (unsigned long)g[REG_R12], (unsigned long)g[REG_R13], (unsigned long)g[REG_R14], (unsigned long)g[REG_R15]);
        if (rsp > 0x10000) {
            const unsigned long *st = (const unsigned long *)rsp;
            fprintf(stderr, "  stk: [0]=0x%lx [1]=0x%lx [2]=0x%lx [3]=0x%lx\n", st[0], st[1], st[2], st[3]);
        }
    }
#endif
    backtrace_symbols_fd(bt, n, 2);
    fflush(stderr);
    _exit(128 + sig);
}
#else
static LONG WINAPI win_crash_veh(EXCEPTION_POINTERS *ep)
{
    DWORD code = ep && ep->ExceptionRecord ? ep->ExceptionRecord->ExceptionCode : 0;
    /* Ignore benign C++ / MSVC thread-naming / RPC exceptions */
    if (code == 0x406D1388u || code == 0xE06D7363u || (code & 0xC0000000u) != 0xC0000000u)
        return EXCEPTION_CONTINUE_SEARCH;
    const CONTEXT *ctx = ep ? ep->ContextRecord : NULL;
    void *addr = ep && ep->ExceptionRecord ? ep->ExceptionRecord->ExceptionAddress : NULL;
    fprintf(stderr, "\n[pc_win_veh] code=0x%08lx addr=%p ovl=%d\n",
            (unsigned long)code, addr, pc_loader_active_overlay());
    if (ctx) {
        fprintf(stderr,
                "[pc_win_veh] rip=0x%016llx rsp=0x%016llx rbp=0x%016llx\n"
                "[pc_win_veh] rax=0x%016llx rbx=0x%016llx rcx=0x%016llx rdx=0x%016llx\n"
                "[pc_win_veh] rsi=0x%016llx rdi=0x%016llx r8 =0x%016llx r9 =0x%016llx\n",
                (unsigned long long)ctx->Rip, (unsigned long long)ctx->Rsp, (unsigned long long)ctx->Rbp,
                (unsigned long long)ctx->Rax, (unsigned long long)ctx->Rbx,
                (unsigned long long)ctx->Rcx, (unsigned long long)ctx->Rdx,
                (unsigned long long)ctx->Rsi, (unsigned long long)ctx->Rdi,
                (unsigned long long)ctx->R8,  (unsigned long long)ctx->R9);
        HMODULE mod = NULL;
        char mname[512];
        HMODULE self = GetModuleHandleA(NULL);
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               (LPCSTR)(uintptr_t)ctx->Rip, &mod) &&
            GetModuleFileNameA(mod, mname, sizeof(mname))) {
            fprintf(stderr, "[pc_win_veh] mod=%s base=0x%016llx rva=0x%llx (self=0x%016llx)\n",
                    mname,
                    (unsigned long long)(uintptr_t)mod,
                    (unsigned long long)(ctx->Rip - (uintptr_t)mod),
                    (unsigned long long)(uintptr_t)self);
        }
        const uint64_t *sp = (const uint64_t *)(uintptr_t)ctx->Rsp;
        if (sp && !IsBadReadPtr(sp, 128)) {
            fprintf(stderr, "[pc_win_veh] stack:");
            for (int i = 0; i < 16; i++)
                fprintf(stderr, " %016llx", (unsigned long long)sp[i]);
            fprintf(stderr, "\n");
        }
    }
    fflush(stderr);
    return EXCEPTION_CONTINUE_SEARCH;
}
#endif

/* ---------------- Phase 4 inert runtime audit hooks ---------------------- */

extern volatile uint32_t g_pc_audit_unhandled_assets;
extern uint32_t g_LevelParams[];

static int g_audit_level = -1;
static int g_audit_craft = -1;
static int g_audit_cutscene_lvl = -1;
static int g_audit_cutscene_type = -1;
static int g_audit_4mb = 0;
static int g_audit_invariants = 0;
static volatile uint32_t g_audit_oob_obj_get = 0;
static volatile uint32_t g_audit_null_models = 0;
static volatile uint32_t g_audit_sfx_total = 0;
static volatile uint32_t g_audit_sfx_zero = 0;
extern volatile uint32_t g_pc_audit_oob_mat;

static void rs_audit_init_env(void)
{
    const char *el = getenv("RS_AUDIT_LEVEL");
    if (el && el[0]) g_audit_level = atoi(el);
    const char *ec = getenv("RS_AUDIT_CRAFT");
    if (ec && ec[0]) g_audit_craft = atoi(ec);
    const char *ecs = getenv("RS_AUDIT_CUTSCENE");
    if (ecs && ecs[0]) {
        int cl = -1, ct = 0;
        if (sscanf(ecs, "%d,%d", &cl, &ct) >= 1) {
            g_audit_cutscene_lvl = cl;
            g_audit_cutscene_type = ct;
        }
    }
    const char *e4 = getenv("RS_AUDIT_4MB");
    if (e4 && atoi(e4) != 0) g_audit_4mb = 1;
    const char *ei = getenv("RS_AUDIT_INVARIANTS");
    if (ei && atoi(ei) != 0) g_audit_invariants = 1;
    if (g_audit_level >= 0 || g_audit_cutscene_lvl >= 0 || g_audit_invariants || g_audit_4mb) {
        fprintf(stderr, "[rs_audit] enabled: level=%d craft=%d cutscene=%d,%d mem=%s invariants=%d\n",
                g_audit_level, g_audit_craft, g_audit_cutscene_lvl, g_audit_cutscene_type,
                g_audit_4mb ? "4MB" : "8MB", g_audit_invariants);
    }
}

extern void __real_Frontend_Run(void *game_info, int32_t a1, int32_t param);
void __wrap_Frontend_Run(void *game_info, int32_t a1, int32_t param)
{
    if (g_audit_cutscene_lvl >= 0) {
        return;
    }
    if (g_audit_level >= 0) {
        uint8_t *gi = (uint8_t *)game_info;
        int lvl = g_audit_level;
        int craft = (g_audit_craft >= 0) ? g_audit_craft
                    : (lvl < 21 ? (int)(g_LevelParams[lvl] & 0xFFu) : 0);
        gi[0] = (uint8_t)lvl;   /* g_GameInfo.level */
        gi[1] = (uint8_t)craft; /* g_GameInfo.craft */
        uint32_t flags1 = 0;
        memcpy(&flags1, gi + 0x10, 4);
        flags1 |= 0x100u; /* skip intro cutscene straight into ovl0 gameplay */
        if (g_audit_4mb) flags1 &= ~1u; else flags1 |= 1u;
        memcpy(gi + 0x10, &flags1, 4);
        /* On boot intro call (a1 == 9), clear showIntro so main_GameStateLoop jumps to level */
        return;
    }
    __real_Frontend_Run(game_info, a1, param);
}

extern void __real_FettMain_FruteLoop(int32_t a, int32_t b, int32_t c);
void __wrap_FettMain_FruteLoop(int32_t a, int32_t b, int32_t c)
{
    if (g_audit_cutscene_lvl >= 0) {
        __real_FettMain_FruteLoop(g_audit_cutscene_lvl, g_audit_cutscene_type, 0);
        return;
    }
    if (g_audit_level >= 0)
        return;
    __real_FettMain_FruteLoop(a, b, c);
}

extern int32_t __real_sndFXStart(int32_t fxId, int32_t vol, int32_t pan);
int32_t __wrap_sndFXStart(int32_t fxId, int32_t vol, int32_t pan)
{
    if (g_audit_invariants) {
        g_audit_sfx_total++;
        if ((fxId & 0xFFFF) == 0) {
            uint32_t n = ++g_audit_sfx_zero;
            if (n <= 5) {
                fprintf(stderr, "[rs_audit] sndFXStart(fxId=0, vol=%d, pan=%d) #%u\n", vol, pan, n);
            }
        }
    }
    return __real_sndFXStart(fxId, vol, pan);
}

extern void *__real_Obj_Get(uint16_t idx);
void *__wrap_Obj_Get(uint16_t idx)
{
    if (g_audit_invariants && idx >= 0x800u) {
        uint32_t n = ++g_audit_oob_obj_get;
        if (n <= 5) {
            fprintf(stderr, "[rs_audit] OOB Obj_Get(0x%04x) #%u\n", idx, n);
        }
        return NULL;
    }
    return __real_Obj_Get(idx);
}

extern void *__real_hob_inst_create(void *name);
void *__wrap_hob_inst_create(void *name)
{
    void *ret = __real_hob_inst_create(name);
    if (g_audit_invariants && ret == NULL) {
        uint32_t n = ++g_audit_null_models;
        if (n <= 5) {
            fprintf(stderr, "[rs_audit] NULL hob_inst_create('%s') #%u\n",
                    name ? (const char *)name : "<null>", n);
        }
    }
    return ret;
}

int main(int argc, char **argv)
{
    pc_guestmem_ensure_low_brk(argv);
#ifndef _WIN32
    {
        struct sigaction sa;
        memset(&sa, 0, sizeof(sa));
        sa.sa_sigaction = crash_handler;
        sa.sa_flags = SA_SIGINFO;
        sigaction(SIGSEGV, &sa, NULL);
        sigaction(SIGABRT, &sa, NULL);
        sigaction(SIGBUS, &sa, NULL);
        sigaction(SIGFPE, &sa, NULL);
    }
#else
    AddVectoredExceptionHandler(1, win_crash_veh);
#endif

    const char *rom_path = NULL;
    const char *capture_prefix = NULL;
    int capture_every = 2;
#ifdef PC_PORT_INTERACTIVE
    int run_seconds = 0; /* 0 = interactive until window close */
#else
    int run_seconds = 5;
#endif
    for (int i = 1; i < argc; i++) {
        if (strncmp(argv[i], "--rom=", 6) == 0)
            rom_path = argv[i] + 6;
        else if (strncmp(argv[i], "--seconds=", 10) == 0)
            run_seconds = atoi(argv[i] + 10);
        else if (strncmp(argv[i], "--capture=", 10) == 0)
            capture_prefix = argv[i] + 10;
        else if (strncmp(argv[i], "--capture-every=", 16) == 0)
            capture_every = atoi(argv[i] + 16);
    }
    if (capture_every < 1) capture_every = 1;
    if (!rom_path) {
        fprintf(stderr, "Usage: %s --rom=<path/to/rs.z64> [--seconds=N] [--capture=PREFIX] [--capture-every=S]\n", argv[0]);
        return 2;
    }

    pc_config_init_once();
    {
        const char *e43 = getenv("RS_ORACLE_43");
        if (e43 && atoi(e43) != 0) {
            pc_config_mut()->widescreen = 0;
        }
    }
    rs_audit_init_env();

    if (pc_guestmem_init() != 0) {
        fprintf(stderr, "[rs_boot] pc_guestmem_init failed\n");
        return 1;
    }

    g_rom_buf = load_file(rom_path, &g_rom_size);
    if (!g_rom_buf)
        return 1;
    fprintf(stderr, "[rs_boot] ROM loaded: %s (%zu bytes)\n", rom_path, g_rom_size);

#ifdef PC_PORT_INTERACTIVE
    /* Enable EEPROM persistence by default in interactive play (env
     * IJIM_SAVES=0 or IJIM_EEPROM_PATH=off still overrides). */
    pc_persist_set_interactive_default(1);
#endif
    pc_persist_init_once();

    pc_loader_stats_t stats;
    if (pc_loader_load_embedded(g_rom_buf, g_rom_size, NULL, 0, &stats) < 0) {
        fprintf(stderr, "[rs_boot] pc_loader_load_embedded failed\n");
        return 1;
    }

    /* Populate IPL3 hardware detect words in KSEG0 low RAM */
    REG32(PC_IPL3_TV_TYPE_VA)    = 1u;                                  /* OS_TV_NTSC */
    REG32(PC_IPL3_RESET_TYPE_VA) = 0u;                                  /* cold reset */
    REG32(PC_IPL3_MEMSIZE_VA)    = g_audit_4mb ? 0x00400000u : 0x00800000u;
    g_current_overlay_id         = -1;

#ifdef PC_PORT_INTERACTIVE
    pc_interactive_init();
    pc_spdma_set_audio_sink(pc_interactive_audio_feed);
#endif

    if (pc_gfx_init() != 0) {
        fprintf(stderr, "[rs_boot] pc_gfx_init failed\n");
        return 1;
    }
#ifdef PC_PORT_INTERACTIVE
    {
        /* Restore saved host window size & position from rs_pc.cfg (guest VI untouched). */
        const pc_config_t *cfg2 = pc_config_get();
        int ww = cfg2->width, wh = cfg2->height;
        if ((ww <= 0 || wh <= 0) && cfg2->widescreen) {
            ww = 1280;
            wh = 720;
        }
        if (ww > 0 && wh > 0 && pc_gfx_set_window_size(ww, wh) != 0) {
            fprintf(stderr, "[rs_boot] config window size %dx%d not applied\n", ww, wh);
        }
        if (cfg2->has_pos == 3) {
            pc_gfx_set_window_pos(cfg2->pos_x, cfg2->pos_y);
        }
        pc_gfx_apply_widescreen_config(cfg2->widescreen);
    }
#endif

    if (pc_hle_token_set_poller_cb)
        pc_hle_token_set_poller_cb(rs_poller_step);

    pthread_t poller_thr;
    pthread_create(&poller_thr, NULL, poller_thread_fn, NULL);

    fprintf(stderr, "[rs_boot] Launching boot_config_zero_and_aux_pump_spawn()...\n");
    boot_config_zero_and_aux_pump_spawn();

    unsigned cap_seq = 0;
    uint32_t prev_sp_gfx = 0;
    uint32_t stagnant_secs = 0;
#ifdef PC_PORT_INTERACTIVE
    int elapsed_ms = 0;
    while (run_seconds <= 0 || elapsed_ms < run_seconds * 1000) {
        if (pc_interactive_poll(g_vi_ticks, g_sp_gfx))
            break;
        usleep(4000);
        elapsed_ms += 4;
        if ((elapsed_ms % 1000) == 0) {
            int s = elapsed_ms / 1000;
            if (s >= 3 && g_sp_gfx == prev_sp_gfx) stagnant_secs++;
            prev_sp_gfx = g_sp_gfx;
            fprintf(stderr,
                    "[rs_boot t=%ds] threads=%u/%u ovl=%d vi=%u(posts=%u) pi=%u si=%u sp_gfx=%u sp_aud=%u ai=%u\n",
                    s, pc_hle_threads_started(), pc_hle_threads_created(),
                    pc_loader_active_overlay(), g_vi_ticks, g_vi_posts,
                    g_pi_dmas, g_si_dmas, g_sp_gfx, g_sp_aud, g_ai_bufs);
            if (capture_prefix && g_sp_gfx > 0 && (s % capture_every) == 0) {
                pc_gfx_capture_png(capture_prefix, cap_seq++);
            }
        }
    }
#else
    {
        const char *em = getenv("RS_ORACLE_MAX_SECONDS");
        if (em && em[0]) g_oracle_max_sec = atof(em);
    }
    int elapsed_ms = 0;
    while (!g_oracle_stop && (g_oracle_max_sec > 0.0 || elapsed_ms < run_seconds * 1000)) {
        if (g_oracle_png_pending) {
            g_oracle_png_pending = 0;
            if (g_sp_gfx > 0)
                pc_gfx_capture_png(g_oracle_png_prefix, g_oracle_png_seq);
        }
        usleep(10000);
        elapsed_ms += 10;
        if ((elapsed_ms % 1000) == 0) {
            int s = elapsed_ms / 1000;
            if (s >= 3 && g_sp_gfx == prev_sp_gfx) stagnant_secs++;
            prev_sp_gfx = g_sp_gfx;
            fprintf(stderr,
                    "[rs_boot t=%ds] threads=%u/%u ovl=%d vi=%u(posts=%u) pi=%u si=%u sp_gfx=%u sp_aud=%u ai=%u\n",
                    s, pc_hle_threads_started(), pc_hle_threads_created(),
                    pc_loader_active_overlay(), g_vi_ticks, g_vi_posts,
                    g_pi_dmas, g_si_dmas, g_sp_gfx, g_sp_aud, g_ai_bufs);
            if (capture_prefix && g_sp_gfx > 0 && (s % capture_every) == 0) {
                pc_gfx_capture_png(capture_prefix, cap_seq++);
            }
        }
    }
#endif
    if (g_audit_level >= 0 || g_audit_cutscene_lvl >= 0 || g_audit_invariants || g_audit_4mb) {
        fprintf(stderr,
                "[rs_audit] SUMMARY level=%d craft=%d cutscene=%d,%d mem=%s ovl=%d vi=%u sp_gfx=%u sp_aud=%u sfx=%u(zero=%u) oob_obj=%u oob_mat=%u null_models=%u unhandled_assets=%u stagnant=%u\n",
                g_audit_level, g_audit_craft, g_audit_cutscene_lvl, g_audit_cutscene_type,
                g_audit_4mb ? "4MB" : "8MB",
                pc_loader_active_overlay(), g_vi_ticks, g_sp_gfx, g_sp_aud,
                g_audit_sfx_total, g_audit_sfx_zero,
                g_audit_oob_obj_get, g_pc_audit_oob_mat, g_audit_null_models,
                g_pc_audit_unhandled_assets, stagnant_secs);
    }

    g_stop_poller = 1;
    pthread_join(poller_thr, NULL);
#ifdef PC_PORT_INTERACTIVE
    pc_interactive_shutdown();
#endif
    pc_gfx_shutdown();
    free(g_rom_buf);
    fprintf(stderr, "[rs_boot] Clean exit.\n");
    return 0;
}
