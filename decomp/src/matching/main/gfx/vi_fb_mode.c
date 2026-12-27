/* Merged Pure-C TU: main/gfx/vi_fb_mode (26 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_main_types.h"
#include "f5_main_ext_types.h"
#include "bfn_constants.h"
#include "n64_hw.h"

typedef struct ViFrameRecTbl {
    u32 addrs[3];
    u16 counters[3];
    u8 states[3];
    u8 count;
    u8 limit;
    u8 def_val;
    u32 swap_time;
    u32 frame_dt;
    u32 rdp_time;
    u32 cpu_time;
    u32 slot_cpu_times[3];
    u32 slot_rdp_times[3];
} ViFrameRecTbl;
typedef void (*ViCbFn)(void);
typedef struct ViColdTblState {
    s32 w;
    s32 h;
    u8 pad08[8];
    s16 depth;
    u8 pad12[0x18];
    u8 fb_slot_sel;
    u8 pad2b;
    u8 dup_fb_flag;
    u8 mode_code;
    u8 dither_filter;
    u8 divot_enable;
    u8 gamma_enable;
    u8 pad31[0x27];
    s32 cpu_frame_ticks;
    u8 pad5c[7];
    volatile u8 rdp_busy;
    volatile u8 rsp_task_active;
    volatile u8 gfx_task_active;
    volatile u8 gfx_task_pending;
    volatile u8 rsp_task_state;
    volatile u8 rsp_task2_pending;
    u8 pad69[3];
    F5_FPTR_CELL(ViCbFn) cbs[4];
    u8 pad7c[0x14];
    volatile u8 sealed_frame_ready;
    u8 sealed_frame_armed;
} ViColdTblState;
typedef struct ViTaskMsg {
    u8 kind;
    u8 pad[3];
    s32 payload;
} ViTaskMsg;
typedef struct {
    u32 ctrl;
    u32 width;
    u32 burst;
    u32 vSync;
    u32 hSync;
    u32 leap;
    u32 hStart;
    u32 xScale;
    u32 vCurrent;
} OSViCommonRegs;
typedef struct {
    u32 origin;
    u32 yScale;
    u32 vStart;
    u32 vBurst;
    u32 vIntr;
} OSViFieldRegs;
typedef struct {
    u8 type;
    OSViCommonRegs comRegs;
    OSViFieldRegs fldRegs[2];
} OSViMode;
typedef struct {
    u32 addrs[3];
    u8 pad_0C[6];
    u8 states[3];
    u8 count;
    u8 pad_16;
    u8 def_val;
    u8 pad_18[4];
    s32 limit;
} ViFrameRecordTable;
typedef struct HalCtx {
    u8 pad0[0x2A];
    u8 fb_slot_sel;
    u8 pad2b;
    u8 dup_fb_flag;
    u8 mode_code;
    u8 dither_filter;
    u8 divot_enable;
    u8 gamma_enable;
} HalCtx;
typedef struct FbModeBlock {
    u32 words[0x14];
} FbModeBlock;
typedef struct {
    F5_PTR_CELL(void) fb[3];
    u16 counters[3];
    u8 state[3];
    u8 numBufs;
    u8 limit;
    u8 def_val;
    u8 pad18[0x10];
    s32 slot_cpu_times[3];
    s32 slot_rdp_times[3];
} FbMgr;
typedef struct {
    u8 pad0[0x65];
    u8 gfx_task_active;
    u8 gfx_task_pending;
    u8 pad67[0x29];
    volatile u8 sealed_frame_ready;
} ViTaskHalCtx;
typedef struct {
    u32 type;
    u32 flags;
    u32 ucode_boot;
    u32 ucode_boot_size;
    u32 ucode;
    u32 ucode_size;
    u32 ucode_data;
    u32 pad1c[5];
    u32 data_ptr;
    u32 data_size;
} ViLatchCfg;
typedef struct {
    u8 kind;
    u8 pad[3];
    F5_PTR_CELL(void) ptr;
} ViTaskPtrMsg;
typedef struct SlotState {
    u8 pad[0x12];
    u8 slots[3];
    u8 count;
} SlotState;
typedef struct ViSealedHalCtx {
    u8 pad[0x90];
    s8 sealed_frame_ready;
    s8 sealed_frame_armed;
} ViSealedHalCtx;
typedef struct ViSealedWaitHalCtx {
    u8 pad[0x90];
    volatile u8 sealed_frame_ready;
    u8 sealed_frame_armed;
} ViSealedWaitHalCtx;
typedef struct ViTimingStats {
    u8 pad[0x1C];
    s32 frame_dt;
    s32 rdp_time;
    s32 cpu_time;
} ViTimingStats;
typedef struct {
    u32 origin;
    u32 yScale;
    u16 vStartHi;
    u16 vStartLo;
    u32 vBurst;
    u32 vIntr;
} ViFieldRegs;
typedef struct {
    u32 type;
    u32 comRegs[9];
    ViFieldRegs fldRegs[2];
} ViMode;
typedef struct {
    u8 pad0[0x2A];
    u8 fb_slot_sel;
    u8 pad2b;
    u8 dup_fb_flag;
    u8 mode_code_u8;
} ViModeHalCtx;
typedef struct {
    u8 pad0[0x63];
    volatile u8 rdp_busy;
    u8 pad64;
    u8 gfx_task_active;
} ViParkHalCtx;
typedef enum ViSlotClaimMode {
    VI_CLAIM_WAIT_BLOCK = 0,
    VI_CLAIM_TRY        = 1,
    VI_CLAIM_WAIT_RETRY = 2
} ViSlotClaimMode;

typedef enum ViFbSlotState {
    VI_SLOT_FREE      = 0,
    VI_SLOT_DRAWING   = 1,
    VI_SLOT_DRAWN     = 2,
    VI_SLOT_QUEUED    = 3,
    VI_SLOT_SWAPPING  = 4,
    VI_SLOT_DISPLAYED = 5
} ViFbSlotState;
typedef struct SlotRec {
    u32 dl_word0;
    u32 dl_word1;
} SlotRec;
typedef struct ViDimHalCtx {
    s32 w;
    s32 h;
    u8 pad[8];
    s16 depth;
} ViDimHalCtx;

extern s32 l7_service_gate;
extern s32 vi_framebuffer_best_slot_msgq_buf;
extern s32 l7_audio_cmd_worker_port;
extern s32 l7_audio_cmd_worker_buf;
extern u8 g_vi_reset_halt_flag_b2;
extern volatile u8 g_vi_current_field;
extern u32 g_vi_retrace_timestamp;
extern u32 g_vi_callback_elapsed_ticks;
extern u32 g_vi_callback_start_time;
extern volatile u8 g_vi_reset_halt_flag;
extern s32 ai_done_response_ring;
extern s32 ai_done_rsp_msgq_buf_second;
extern u8 ai_done_rsp_msgq_first;
extern s32 present_barrier_and_frame_record_drain_msgq;
extern s32 ai_done_rsp_msgq_buf_first;
extern s32 ai_done_rsp_msgq_b2;
extern s32 ai_done_rsp_msgq_buf_b2;
extern s32 g_rsp_active_gfx_task_ptr;
extern s32 ai_done_rsp_last_msg_payload;
extern s32 ai_done_rsp_pending_task_ptr;
extern u8 ai_done_rsp_flag;
extern u32 g_vi_rsp_audio_start_time;
extern u32 g_vi_rsp_audio_elapsed_ticks;
extern u32 g_vi_gfx_task_start_time;
extern u8 vi_mode_record_table[];
extern u8 vi_mode_record_table_first[];
extern u8 vi_mode_table_32bpp_noninterlace_a[];
extern u8 vi_mode_table_32bpp_noninterlace_b[];
extern u8 vi_mode_record_table_second[];
extern u8 vi_mode_record_table_third[];
extern u8 vi_mode_record_table_fourth[];
extern u8 vi_mode_record_table_fifth[];
extern u8 vi_mode_table_32bpp_interlace_b[];
extern u8 vi_mode_table_32bpp_interlace_a[];
extern OSViMode vi_display_mode_tables[];
extern u8 vi_mode_record_thread_stack[];
extern u8 vi_fb_slot_thread[];
extern u8 D_8010e920_stack[];
extern u8 vi_mode_record_thread[];
extern u8 g_dl_seg_buckets[];
extern u8 ai_done_rsp_thread[];
extern u8 audio_cmd_ring_lock_buf[];
extern FbModeBlock fb_mode_block;
extern FbModeBlock fb_mode_block_first;
extern volatile u32 mix_tweak_word_a_w;
extern volatile u32 mix_tweak_word_b_w;
extern u8 gspF5Rogue_ucode_start[];
extern u8 asys_Sample[];
extern u32 dl_cursor_snapshot_w;
extern u32 g_vi_rsp_ucode_ptr;
extern u32 g_vi_rsp_ucode_data_ptr;
extern ViTaskPtrMsg g_vi_gfx_task_msg;
extern ViMode vi_mode_block;
extern s32 rs3d_park_event_msgq;
extern s32 rs3d_overlay_park_msgq_buf;
extern s32 present_barrier_msgq;
extern s32 present_barrier_msgq_buf;
extern u32 g_vi_rdp_elapsed_ticks;
extern volatile u8 g_vi_retrace_wait_pending;
extern u8 ai_done_rsp_msgq[];
extern s32 ai_done_rsp_msgq_buf[];
extern u16 g_dl_fb_patch_cmd_count;
extern u32 g_dl_fb_patch_cmd_ptrs[];
extern u16 g_dl_segment_stack_count;
extern u32 dl_segment_addr_stack[];
extern EngineMsg8 vi_ring_type2_msg_msgq;
extern u32 scene_bundle_arm_p;
extern s32 vi_mode_record_thread_stack_b;
extern s32 g_dp_event_thread;
extern s32 g_dp_event_thread_stack;
extern s32 g_dp_event_msgq;
extern s32 g_dp_event_msgq_buf;

extern u32 osViGetCurrentField(void);
extern u64 osGetTime(void);
extern void osViSwapBuffer(void *);
extern void osYieldThread(void);
extern void osSpTaskYield(void);
extern u32 prof_get_time(void);
extern void osSpTaskLoad(void *);
extern void osSpTaskStartGo(void *);
extern u8 get_disk_complete_flag(void);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void coldtbl_f64_slots_zero_all(void);
extern void ai_done_rsp_task_launch_loop_entry(void *);
extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
extern void osStartThread(void *);
extern void osViSetSpecialFeatures(u32);
extern void osWritebackDCache(void *, s32);
extern void heap_tertiary_region_ptr_zero(void);
extern void dl_fb_and_scissor_patch(u32, u8);
extern void frame_time_delta_latch(void);
extern void osWritebackDCacheAll(void);
extern void osDpSetStatus(u32);
extern u32 prof_end(void);
extern void mem_zero_dcache(void *, s32);
extern void os_writeback_dcache(void *, s32);
extern void osInvalDCache(void *, s32);
extern s32 __osSpDeviceBusy(void);
extern s32 __osSpRawStartDma(s32, u32, void *, u32);
extern void prof_start(void);
extern void sp_status_set(u32);
void vi_framebuffer_best_slot_install_loop(void);
void ai_done_rsp_task_launch_loop(void);
void vring_slot_broadcast_and_vi_latch_arm(u32 fb_addr);
void dc0_lock_round(void);
void vi_mutex_acquire(void);
void sync_release_pair_post_b(void);
void present_head_barrier(void);
void vi_mutex_static_init(void);
void msg_delivery_launch_poll_cycle(void);
void rs3d_overlay_park_dispatch_daemon(void);
void dp_event_daemon(void);
void fb_mode_apply_tweak_words(void);
void vi_slot_claim_dispatch(void);
s32 attract_state_word_set_a(s32 stored_word);
s32 attract_state_word_set_b(s32 stored_word);
void fb_display_mode_reinit_cycle(void);
s32 vi_ready_slot_fetch(s32 *out_slot, u16 *out_w, u16 *out_h);
s32 coldtbl_wh_frame_size_bytes(void);
void mix_tweak_word_pair_zero(void);
void fb_reinit_then_dc0_lock_sequence(void);
s32 vi_free_slot_wait_value(void);
void fb_mode_apply_tweak_words(void);
void frame_record_table_scan(void);
void *vi_slot_claim_wait_value(u8 mode);
void vi_slot_claim_dispatch(void);
void dc0_lock_round(void);
void present_head_barrier(void);
void rs3d_overlay_park_dispatch_daemon(void);

extern void osCreateMesgQueue(void *, void *, s32);
extern void osViSetEvent(void *, s32, u32);
extern u32 osSpTaskYielded(void *);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern void osSetEventMesg(s32, void *, void *);
extern void osViSetMode(void *);

extern s32 audio_cmd_ring_lock;
extern s32 g_vi_gfx_task_elapsed_ticks;
extern ViLatchCfg vi_latch_cfg_entries;
extern OSViMode g_vi_configured_modes[4];
extern ViFrameRecTbl vi_frame_record_table;
extern ViColdTblState coldtbl_ptr;

void vi_framebuffer_best_slot_install_loop(void) {
    s32 i;
    s32 j;
    s32 best;
    u64 t;

    osCreateMesgQueue(&l7_service_gate, &vi_framebuffer_best_slot_msgq_buf, 1);
    osViSetEvent(&l7_service_gate, 0, 1);
    osCreateMesgQueue(&l7_audio_cmd_worker_port, &l7_audio_cmd_worker_buf, 1);

    for (;;) {
        osRecvMesg(&l7_service_gate, 0, 1);
        if (g_vi_reset_halt_flag_b2 != 0) {
            continue;
        }

        g_vi_current_field = osViGetCurrentField();
        t = osGetTime();
        fb_mode_apply_tweak_words();
        osRecvMesg(&audio_cmd_ring_lock, 0, 1);
        g_vi_retrace_timestamp = (u32)t;

        vi_frame_record_table.limit++;
        for (i = 0; i < vi_frame_record_table.count; i++) {
            if (vi_frame_record_table.states[i] == 4) {
                for (j = 0; j < vi_frame_record_table.count; j++) {
                    if (vi_frame_record_table.states[j] == 5) {
                        vi_frame_record_table.states[j] = 0;
                        vi_frame_record_table.frame_dt = (u32)osGetTime() - vi_frame_record_table.swap_time;
                        vi_frame_record_table.cpu_time = vi_frame_record_table.slot_cpu_times[i];
                        vi_frame_record_table.rdp_time = vi_frame_record_table.slot_rdp_times[i];
                        break;
                    }
                }
                vi_frame_record_table.states[i] = 5;
                vi_frame_record_table.limit = 0;
                vi_frame_record_table.swap_time = (u32)osGetTime();
            }
        }

        best = -1;
        for (i = 0; i < vi_frame_record_table.count; i++) {
            if (vi_frame_record_table.states[i] == 3) {
                vi_frame_record_table.counters[i]++;
                if (best == -1) {
                    best = i;
                } else if (vi_frame_record_table.counters[best] < vi_frame_record_table.counters[i]) {
                    best = i;
                }
            }
        }

        if (best != -1) {
            for (j = 0; j < vi_frame_record_table.count; j++) {
                if (vi_frame_record_table.states[j] == 5) {
                    if (vi_frame_record_table.limit < vi_frame_record_table.def_val - 1) {
                        goto skip_swap;
                    }
                    break;
                }
            }
            vi_frame_record_table.states[best] = 4;
            osViSwapBuffer(F5_PTR(void, vi_frame_record_table.addrs[best]));
        }
    skip_swap:
        vi_slot_claim_dispatch();
        osSendMesg(&audio_cmd_ring_lock, 0, 0);
        if (g_vi_reset_halt_flag != 0) {
            osSendMesg(&l7_audio_cmd_worker_port, 0, 1);
        }
        osYieldThread();
        g_vi_callback_start_time = (u32)osGetTime();
        for (i = 0; i < 4; i++) {
            if (F5_FPTR_GET(coldtbl_ptr.cbs[i], ViCbFn) != NULL) {
                F5_FPTR_GET(coldtbl_ptr.cbs[i], ViCbFn)();
            }
        }
        g_vi_callback_elapsed_ticks = (u32)osGetTime() - g_vi_callback_start_time;
    }
}

void ai_done_rsp_task_launch_loop(void) {
    ViTaskMsg *msg;

    ai_done_rsp_msgq_first = 0x81;
    osCreateMesgQueue(&ai_done_response_ring, &ai_done_rsp_msgq_buf_second, 8);
    osSetEventMesg(4, &ai_done_response_ring, &ai_done_rsp_msgq_first);
    osCreateMesgQueue(&present_barrier_and_frame_record_drain_msgq, &ai_done_rsp_msgq_buf_first, 1);
    osCreateMesgQueue(&ai_done_rsp_msgq_b2, &ai_done_rsp_msgq_buf_b2, 1);
    ai_done_rsp_last_msg_payload = 0;
    ai_done_rsp_flag = 0;
    ai_done_rsp_pending_task_ptr = 0;
    coldtbl_ptr.rsp_task2_pending = 0;
    g_vi_gfx_task_elapsed_ticks = -1;

    while (1) {
        osRecvMesg(&ai_done_response_ring, &msg, 1);
        switch (msg->kind) {
        case RSP_SCHED_MSG_GFX_TASK:
            if (coldtbl_ptr.rsp_task_active == 0 && coldtbl_ptr.rsp_task2_pending == 0) {
                g_rsp_active_gfx_task_ptr = msg->payload;
                ai_done_rsp_flag = 1;
                coldtbl_ptr.rsp_task_active = 1;
                osSpTaskLoad(F5_PTR(void, g_rsp_active_gfx_task_ptr));
                osSpTaskStartGo(F5_PTR(void, g_rsp_active_gfx_task_ptr));
                g_vi_gfx_task_start_time = (u32)osGetTime();
            } else {
                ai_done_rsp_last_msg_payload = msg->payload;
            }
            break;
        case RSP_SCHED_MSG_AUDIO_TASK:
            if (coldtbl_ptr.rsp_task2_pending == 0) {
                coldtbl_ptr.rsp_task2_pending = 1;
                if (coldtbl_ptr.rsp_task_active != 0) {
                    osSpTaskYield();
                    ai_done_rsp_pending_task_ptr = msg->payload;
                } else {
                    coldtbl_ptr.rsp_task_state = 2;
                    coldtbl_ptr.rsp_task_active = 1;
                    g_vi_rsp_audio_start_time = prof_get_time();
                    osSpTaskLoad(F5_PTR(void, msg->payload));
                    osSpTaskStartGo(F5_PTR(void, msg->payload));
                }
            }
            break;
        case RSP_SCHED_MSG_SP_DONE:
            if (ai_done_rsp_pending_task_ptr != 0) {
                u32 res;
                do {
                    res = osSpTaskYielded(&vi_latch_cfg_entries);
                } while (res >= 2U);
                g_vi_rsp_audio_start_time = prof_get_time();
                osSpTaskLoad(F5_PTR(void, ai_done_rsp_pending_task_ptr));
                osSpTaskStartGo(F5_PTR(void, ai_done_rsp_pending_task_ptr));
                ai_done_rsp_pending_task_ptr = 0;
                if (res == 0) {
                    coldtbl_ptr.rsp_task_state = 0;
                } else {
                    coldtbl_ptr.rsp_task_state = 1;
                }
            } else {
                if (coldtbl_ptr.rsp_task_state == 1) {
                    coldtbl_ptr.rsp_task2_pending = 0;
                    osSendMesg(&ai_done_rsp_msgq_b2, 0, 1);
                    g_vi_rsp_audio_elapsed_ticks = prof_get_time() - g_vi_rsp_audio_start_time;
                    osSpTaskLoad(F5_PTR(void, g_rsp_active_gfx_task_ptr));
                    osSpTaskStartGo(F5_PTR(void, g_rsp_active_gfx_task_ptr));
                    coldtbl_ptr.rsp_task_state = 0;
                    continue;
                }
                if (coldtbl_ptr.rsp_task_state == 0) {
                    if (ai_done_rsp_flag != 0) {
                        ai_done_rsp_flag = 0;
                        osSendMesg(&present_barrier_and_frame_record_drain_msgq, 0, 0);
                    }
                    if (coldtbl_ptr.rsp_task2_pending != 0) {
                        coldtbl_ptr.rsp_task2_pending = 0;
                        osSendMesg(&ai_done_rsp_msgq_b2, 0, 0);
                        g_vi_rsp_audio_elapsed_ticks = prof_get_time() - g_vi_rsp_audio_start_time;
                    }
                } else {
                    g_vi_rsp_audio_elapsed_ticks = prof_get_time() - g_vi_rsp_audio_start_time;
                    coldtbl_ptr.rsp_task2_pending = 0;
                    osSendMesg(&ai_done_rsp_msgq_b2, 0, 0);
                    coldtbl_ptr.rsp_task_state = 0;
                }
                if (ai_done_rsp_last_msg_payload != 0) {
                    g_rsp_active_gfx_task_ptr = ai_done_rsp_last_msg_payload;
                    ai_done_rsp_last_msg_payload = 0;
                    osSpTaskLoad(F5_PTR(void, g_rsp_active_gfx_task_ptr));
                    osSpTaskStartGo(F5_PTR(void, g_rsp_active_gfx_task_ptr));
                    ai_done_rsp_flag = 1;
                    g_vi_gfx_task_start_time = (u32)osGetTime();
                } else {
                    coldtbl_ptr.rsp_task_active = 0;
                }
            }
            break;
        }
    }
}

void vi_mode_record_setup(
    s16 width, s16 height, u16 vTop, u16 vBot, s16 bpp,
    u8 fbSlotSel, u8 dither, u8 divot, u8 gamma,
    u8 interlace, u8 dupFb, u8 fieldSel, u8 is32bpp,
    u32 *fbPtrs, u8 defVal, u8 skipThreadSpawn
) {
    OSViMode modes[4];
    void *fb0;
    s32 fbSize;
    s32 palOff;
    u16 bot;
    f32 scale;
    f32 invScale;
    u16 i;
    u16 *vs;

    vi_frame_record_table.states[0] = 0;
    vi_frame_record_table.states[1] = 0;
    vi_frame_record_table.states[2] = 0;
    vi_frame_record_table.addrs[0] = fbPtrs[0];
    if (dupFb != 0) {
        vi_frame_record_table.addrs[1] = fbPtrs[0];
    } else {
        vi_frame_record_table.addrs[1] = fbPtrs[1];
    }
    vi_frame_record_table.addrs[2] = fbPtrs[2];
    if (vi_frame_record_table.addrs[2] != 0) {
        vi_frame_record_table.count = 3;
    } else {
        vi_frame_record_table.count = 2;
    }
    vi_frame_record_table.def_val = defVal;
    vi_frame_record_table.frame_dt = (u32)-1;

    osCreateMesgQueue(&audio_cmd_ring_lock, &audio_cmd_ring_lock_buf, 1);
    osSendMesg(&audio_cmd_ring_lock, 0, 0);

    if (skipThreadSpawn == 0) {
        coldtbl_f64_slots_zero_all();
        osCreateThread(&vi_fb_slot_thread, 0, vi_framebuffer_best_slot_install_loop, 0, &vi_mode_record_thread_stack, 0x75);
        osStartThread(&vi_fb_slot_thread);
        osCreateThread(&ai_done_rsp_thread, 0, ai_done_rsp_task_launch_loop_entry, 0, &g_dl_seg_buckets, 0x7A);
        osStartThread(&ai_done_rsp_thread);
        osCreateThread(&vi_mode_record_thread, 0, rs3d_overlay_park_dispatch_daemon, 0, &D_8010e920_stack, 0x7A);
        osStartThread(&vi_mode_record_thread);
    }

    fb0 = vi_slot_claim_wait_value(0);
    if (bpp < 24) {
        fbSize = width * height * 2;
        mem_fill_byte_fast(fb0, 0, fbSize);
    } else {
        fbSize = width * height * 4;
        mem_fill_byte_fast(fb0, 0, fbSize);
    }
    osWritebackDCache(fb0, fbSize);
    present_head_barrier();
    frame_record_table_scan();

    if (get_disk_complete_flag() == 1) {
        palOff = 0x17;
        scale = 0.84f;
        invScale = 1.1904762f;
        bot = (vBot != 0) ? (vBot + 2) : vBot;
    } else {
        palOff = 0;
        scale = 1.0f;
        invScale = 1.0f;
        bot = vBot;
    }

#ifdef PC_PORT
/* N64 is big-endian so (u16 *)&vStart indexes start=[0], end=[1];
 * on little-endian PC_PORT swap indices so start=[1], end=[0]. */
#define VI_VS_HI 1
#define VI_VS_LO 0
#else
#define VI_VS_HI 0
#define VI_VS_LO 1
#endif

    if (is32bpp != 0) {
        if (interlace != 0) {
            modes[1] = vi_display_mode_tables[vi_mode_table_32bpp_interlace_a[get_disk_complete_flag()]];
            modes[3] = vi_display_mode_tables[vi_mode_table_32bpp_interlace_b[get_disk_complete_flag()]];
            modes[0] = modes[1];
            modes[2] = modes[3];

            for (i = 0; i < 4; i++) {
                vs = (u16 *)&modes[i].fldRegs[0].vStart;
                vs[VI_VS_HI] += (u32)((f32)vTop * invScale);
                vs[VI_VS_LO] -= (u32)((f32)bot * invScale);
                vs[VI_VS_HI] -= palOff * 2;
                vs[VI_VS_LO] += palOff * 2;
                vs = (u16 *)&modes[i].fldRegs[1].vStart;
                vs[VI_VS_HI] += (u32)((f32)vTop * invScale);
                vs[VI_VS_LO] -= (u32)((f32)bot * invScale);
                vs[VI_VS_HI] -= palOff * 2;
                vs[VI_VS_LO] += palOff * 2;
                modes[i].fldRegs[0].origin = width * 4;
                modes[i].fldRegs[1].origin = width * 8;
                modes[i].comRegs.xScale = (width << 10) / 640;
                modes[i].fldRegs[0].yScale &= 0xFFFF0000;
                modes[i].fldRegs[1].yScale &= 0xFFFF0000;
                if (dupFb != 0) {
                    modes[i].comRegs.width = width * 2;
                    modes[i].fldRegs[0].yScale |= (u16)(u32)(scale * (f32)((height << 9) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                    modes[i].fldRegs[1].yScale |= (u16)(u32)(scale * (f32)((height << 9) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                } else {
                    modes[i].comRegs.width = width;
                    modes[i].fldRegs[0].yScale |= (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                    modes[i].fldRegs[1].yScale |= (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                }
            }
        } else {
            modes[1] = vi_display_mode_tables[vi_mode_table_32bpp_noninterlace_b[get_disk_complete_flag()]];
            modes[3] = modes[1];
            modes[0] = vi_display_mode_tables[vi_mode_table_32bpp_noninterlace_a[get_disk_complete_flag()]];
            modes[2] = modes[0];

            for (i = 0; i < 4; i++) {
                vs = (u16 *)&modes[i].fldRegs[0].vStart;
                vs[VI_VS_HI] += (u16)(u32)((f32)vTop * invScale) * 2;
                vs[VI_VS_LO] -= (u16)(u32)((f32)bot * invScale) * 2;
                vs[VI_VS_HI] -= palOff * 2;
                vs[VI_VS_LO] += palOff * 2;
                vs = (u16 *)&modes[i].fldRegs[1].vStart;
                vs[VI_VS_HI] += (u16)(u32)((f32)vTop * invScale) * 2;
                vs[VI_VS_LO] -= (u16)(u32)((f32)bot * invScale) * 2;
                vs[VI_VS_HI] -= palOff * 2;
                vs[VI_VS_LO] += palOff * 2;
                modes[i].fldRegs[1].origin = modes[i].fldRegs[0].origin = (vTop != 0) ? (width * 4) : 0;
                modes[i].comRegs.width = width;
                modes[i].comRegs.xScale = (width << 10) / 640;
                modes[i].fldRegs[1].yScale = modes[i].fldRegs[0].yScale = (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - (vTop + vBot))));
            }
            if (width > 320) {
                modes[0].comRegs.ctrl &= ~0x100;
                modes[2].comRegs.ctrl &= ~0x100;
            }
        }
    } else {
        if (interlace != 0) {
            modes[1] = vi_display_mode_tables[vi_mode_record_table_fifth[get_disk_complete_flag()]];
            modes[0] = vi_display_mode_tables[vi_mode_record_table_fourth[get_disk_complete_flag()]];
            modes[3] = vi_display_mode_tables[vi_mode_record_table_third[get_disk_complete_flag()]];
            modes[2] = vi_display_mode_tables[vi_mode_record_table_second[get_disk_complete_flag()]];

            for (i = 0; i < 4; i++) {
                vs = (u16 *)&modes[i].fldRegs[0].vStart;
                vs[VI_VS_HI] += (u32)((f32)vTop * invScale);
                vs[VI_VS_LO] -= (u32)((f32)bot * invScale);
                vs[VI_VS_HI] -= palOff * 2;
                vs[VI_VS_LO] += palOff * 2;
                vs = (u16 *)&modes[i].fldRegs[1].vStart;
                vs[VI_VS_HI] += (u32)((f32)vTop * invScale);
                vs[VI_VS_LO] -= (u32)((f32)bot * invScale);
                vs[VI_VS_HI] -= palOff * 2;
                vs[VI_VS_LO] += palOff * 2;
                modes[i].fldRegs[1].origin = width * 4;
                modes[i].fldRegs[0].origin = width * 2;
                modes[i].comRegs.xScale = (width << 10) / 640;
                modes[i].fldRegs[0].yScale &= 0xFFFF0000;
                modes[i].fldRegs[1].yScale &= 0xFFFF0000;
                if (dupFb != 0) {
                    modes[i].comRegs.width = width * 2;
                    modes[i].fldRegs[0].yScale |= (u16)(u32)(scale * (f32)((height << 9) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                    modes[i].fldRegs[1].yScale |= (u16)(u32)(scale * (f32)((height << 9) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                } else {
                    modes[i].comRegs.width = width;
                    modes[i].fldRegs[0].yScale |= (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                    modes[i].fldRegs[1].yScale |= (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                }
            }
        } else {
            modes[1] = vi_display_mode_tables[vi_mode_record_table_first[get_disk_complete_flag()]];
            modes[3] = modes[1];
            modes[0] = vi_display_mode_tables[vi_mode_record_table[get_disk_complete_flag()]];
            modes[2] = modes[0];

            for (i = 0; i < 4; i++) {
                vs = (u16 *)&modes[i].fldRegs[0].vStart;
                vs[VI_VS_HI] += (u16)(u32)((f32)vTop * invScale) * 2;
                vs[VI_VS_LO] -= (u16)(u32)((f32)bot * invScale) * 2;
                vs[VI_VS_HI] -= palOff * 2;
                vs[VI_VS_LO] += palOff * 2;
                vs = (u16 *)&modes[i].fldRegs[1].vStart;
                vs[VI_VS_HI] += (u16)(u32)((f32)vTop * invScale) * 2;
                vs[VI_VS_LO] -= (u16)(u32)((f32)bot * invScale) * 2;
                vs[VI_VS_HI] -= palOff * 2;
                vs[VI_VS_LO] += palOff * 2;
                modes[i].fldRegs[1].origin = modes[i].fldRegs[0].origin = (vTop != 0) ? (width * 2) : 0;
                modes[i].comRegs.width = width;
                modes[i].comRegs.xScale = (width << 10) / 640;
                modes[i].fldRegs[1].yScale = modes[i].fldRegs[0].yScale = (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - (vTop + vBot))));
            }
            if (width > 320) {
                modes[0].comRegs.ctrl &= ~0x100;
                modes[2].comRegs.ctrl &= ~0x100;
            }
        }
    }

    dc0_lock_round();
    for (i = 0; i < 4; i++) {
        g_vi_configured_modes[i] = modes[i];
    }

    if ((fieldSel == 0) || (dupFb != 0)) {
        osViSetMode(fbSlotSel != 0 ? &g_vi_configured_modes[0] : &g_vi_configured_modes[1]);
    } else {
        osViSetMode(fbSlotSel != 0 ? &g_vi_configured_modes[2] : &g_vi_configured_modes[3]);
    }

    if (is32bpp == 0) {
        osViSetSpecialFeatures(dither != 0 ? 0x40 : 0x80);
    }
    osViSetSpecialFeatures(divot != 0 ? 0x10 : 0x20);
    osViSetSpecialFeatures(gamma != 0 ? 1 : 2);
}

void fb_mode_apply_tweak_words(void) {
    if (mix_tweak_word_b_w & 1) {
        coldtbl_ptr.fb_slot_sel = 0;
    }
    if (mix_tweak_word_b_w & 8) {
        coldtbl_ptr.mode_code = 0;
    }
    if (mix_tweak_word_a_w & 1) {
        coldtbl_ptr.fb_slot_sel = 1;
    }
    if (mix_tweak_word_a_w & 8) {
        coldtbl_ptr.mode_code = 1;
    }
    if ((mix_tweak_word_b_w | mix_tweak_word_a_w) & 9) {
        void *blk;
        if (coldtbl_ptr.mode_code == 0 || coldtbl_ptr.dup_fb_flag != 0) {
            blk = (coldtbl_ptr.fb_slot_sel != 0) ? (void *)&g_vi_configured_modes[0] : (void *)&g_vi_configured_modes[1];
        } else {
            blk = (coldtbl_ptr.fb_slot_sel != 0) ? (void *)&fb_mode_block : (void *)&fb_mode_block_first;
        }
        osViSetMode(blk);
        if (!((mix_tweak_word_a_w | mix_tweak_word_b_w) & 2)) {
            osViSetSpecialFeatures((coldtbl_ptr.gamma_enable != 0) ? 1 : 2);
        }
        if (!((mix_tweak_word_a_w | mix_tweak_word_b_w) & 4)) {
            osViSetSpecialFeatures((coldtbl_ptr.dither_filter != 0) ? 0x40 : 0x80);
        }
        if (!((mix_tweak_word_a_w | mix_tweak_word_b_w) & 0x10)) {
            osViSetSpecialFeatures((coldtbl_ptr.divot_enable != 0) ? 0x10 : 0x20);
        }
    }
    if (mix_tweak_word_b_w & 2) {
        osViSetSpecialFeatures(2);
        coldtbl_ptr.gamma_enable = 0;
    }
    if (mix_tweak_word_b_w & 4) {
        osViSetSpecialFeatures(0x80);
        coldtbl_ptr.dither_filter = 0;
    }
    if (mix_tweak_word_b_w & 0x10) {
        osViSetSpecialFeatures(0x20);
        coldtbl_ptr.divot_enable = 0;
    }
    if (mix_tweak_word_a_w & 2) {
        osViSetSpecialFeatures(1);
        coldtbl_ptr.gamma_enable = 1;
    }
    if (mix_tweak_word_a_w & 4) {
        osViSetSpecialFeatures(0x40);
        coldtbl_ptr.dither_filter = 1;
    }
    if (mix_tweak_word_a_w & 0x10) {
        osViSetSpecialFeatures(0x10);
        coldtbl_ptr.divot_enable = 1;
    }
    mix_tweak_word_b_w = 0;
    mix_tweak_word_a_w = 0;
}

void frame_record_table_scan(void) {
    s32 i, j;
    osRecvMesg(&audio_cmd_ring_lock, NULL, 1);
    for (i = 0; i < vi_frame_record_table.count; i++) {
        if (vi_frame_record_table.states[i] == 2) {
            s32 m1 = -1; s32 v = g_vi_gfx_task_elapsed_ticks; if (v == m1) v = 0; vi_frame_record_table.slot_rdp_times[i] = v;
            for (j = 0; j < vi_frame_record_table.count; j++) {
                if (vi_frame_record_table.states[j] == 4) {
                    vi_frame_record_table.states[i] = 3;
                    vi_frame_record_table.counters[i] = 0;
                    goto done;
                }
            }
            for (j = 0; j < vi_frame_record_table.count; j++) {
                if (vi_frame_record_table.states[j] == 5) {
                    if (vi_frame_record_table.limit < vi_frame_record_table.def_val - 1) {
                        vi_frame_record_table.states[i] = 3;
                        vi_frame_record_table.counters[i] = 0;
                        goto done;
                    }
                    break;
                }
            }
            osViSwapBuffer(F5_PTR(void, vi_frame_record_table.addrs[i]));
            vi_frame_record_table.states[i] = 4;
            break;
        }
    }
done:
    osSendMesg(&audio_cmd_ring_lock, NULL, 0);
}

void *vi_slot_claim_wait_value(u8 mode) {
    u8 first = 1;
    s32 i;

    do {
        for (i = 0; i < vi_frame_record_table.count; i++) {
            if (vi_frame_record_table.states[i] == 0) {
                vi_frame_record_table.states[i] = 1;
                vi_frame_record_table.slot_cpu_times[i] = coldtbl_ptr.cpu_frame_ticks;
                heap_tertiary_region_ptr_zero();
                return F5_PTR(void, vi_frame_record_table.addrs[i]);
            }
        }
        if (mode == 1) {
            break;
        }
        switch (mode) {
            case VI_CLAIM_WAIT_BLOCK:
                g_vi_reset_halt_flag = 1;
                osRecvMesg(&l7_audio_cmd_worker_port, NULL, 1);
                g_vi_reset_halt_flag = 0;
                osYieldThread();
                break;
            case VI_CLAIM_WAIT_RETRY:
                if (!first) {
                    g_vi_reset_halt_flag = 0;
                    osYieldThread();
                }
                g_vi_reset_halt_flag = 1;
                osRecvMesg(&l7_audio_cmd_worker_port, NULL, 1);
                break;
        }
        first = 0;
    } while (1);
    return NULL;
}

void vi_slot_claim_dispatch(void) {
    if (coldtbl_ptr.sealed_frame_ready != 0) {
        u32 slot = (u32)vi_slot_claim_wait_value(1);
        if (slot != 0) {
            coldtbl_ptr.sealed_frame_ready = 0;
            dl_fb_and_scissor_patch(slot, g_vi_current_field ^ 1);
            frame_time_delta_latch();
            osWritebackDCacheAll();
            vi_latch_cfg_entries.ucode_boot = (u32)gspF5Rogue_ucode_start;
            vi_latch_cfg_entries.ucode_boot_size = (u32)asys_Sample - (u32)gspF5Rogue_ucode_start;
            vi_latch_cfg_entries.data_size = 0;
            vi_latch_cfg_entries.data_ptr = dl_cursor_snapshot_w - 8;
            vi_latch_cfg_entries.ucode = g_vi_rsp_ucode_ptr;
            vi_latch_cfg_entries.ucode_data = g_vi_rsp_ucode_data_ptr;
            osDpSetStatus(0x1C0);
            coldtbl_ptr.gfx_task_pending = 1;
            coldtbl_ptr.gfx_task_active = 1;
            g_vi_gfx_task_msg.kind = 1;
            F5_PTR_SET(g_vi_gfx_task_msg.ptr, void, &vi_latch_cfg_entries);
            osSendMesg(&ai_done_response_ring, &g_vi_gfx_task_msg, 0);
        }
    }
}

s32 attract_state_word_set_a(s32 val) {
    mix_tweak_word_a_w = val;
    return 1;
}

s32 attract_state_word_set_b(s32 val) {
    mix_tweak_word_b_w = val;
    return 1;
}

void vi_rsp_wait_yield(void) {
    osYieldThread();
}

void vi_rdp_wait_yield(void) {
    osYieldThread();
}

void vi_mutex_acquire(void) {
    osRecvMesg(&audio_cmd_ring_lock, 0, 1);
}

void sync_release_pair_post_b(void) {
    osSendMesg(&audio_cmd_ring_lock, 0, 0);
}

void dc0_lock_round(void) {
    g_vi_reset_halt_flag = 1;
    osRecvMesg(&l7_audio_cmd_worker_port, 0, 1);
    g_vi_reset_halt_flag = 0;
    osYieldThread();
}

void present_head_barrier(void) {
    s32 i;
    for (i = 0; i < vi_frame_record_table.count; i++) {
        if (vi_frame_record_table.states[i] == 1) {
            vi_frame_record_table.states[i] = 2;
            return;
        }
    }
}

void vi_sealed_frame_arm(void) {
    ViSealedHalCtx *c = (ViSealedHalCtx *)&coldtbl_ptr;
    c->sealed_frame_ready = 1;
    c->sealed_frame_armed = 1;
}

void vi_sealed_frame_wait(void) {
    if (coldtbl_ptr.sealed_frame_armed != 0) {
        while (coldtbl_ptr.sealed_frame_ready != 0) {
            g_vi_reset_halt_flag = 1;
            osRecvMesg(&l7_audio_cmd_worker_port, 0, 1);
            g_vi_reset_halt_flag = 0;
            osYieldThread();
        }
        coldtbl_ptr.sealed_frame_armed = 0;
    }
}

void vi_sealed_frame_clear(void) {
    ViSealedHalCtx *c = (ViSealedHalCtx *)&coldtbl_ptr;
    c->sealed_frame_ready = 0;
    c->sealed_frame_armed = 0;
}

s32 vi_next_field_get(void) {
    return g_vi_current_field ^ 1;
}

void vi_frame_timing_stats_get(s32 *outFrameTime, s32 *outStatA, s32 *outStatB) {
    ViTimingStats *s = (ViTimingStats *)&vi_frame_record_table;
    if (s->frame_dt == -1) {
        *outFrameTime = 0;
        *outStatA = 0;
        *outStatB = 0;
    } else {
        *outStatA = s->frame_dt;
        *outStatB = s->rdp_time;
        *outFrameTime = s->cpu_time;
    }
}

void fb_display_mode_reinit_cycle(void) {
    ViMode *dst = &vi_mode_block;
    u8 *modes_base = (u8 *)g_vi_configured_modes;
    s32 mode_byte_off;
    u16 *vstart;

    if (coldtbl_ptr.mode_code == 0 || coldtbl_ptr.dup_fb_flag != 0) {
        mode_byte_off = (coldtbl_ptr.fb_slot_sel == 0) ? (s32)sizeof(ViMode) : 0;
    } else {
        mode_byte_off = (coldtbl_ptr.fb_slot_sel != 0) ? (s32)(2 * sizeof(ViMode)) : (s32)(3 * sizeof(ViMode));
    }
    *dst = *(ViMode *)(modes_base + mode_byte_off);
    vstart = &vi_mode_block.fldRegs[0].vStartHi;
    vstart[1] = vstart[0];
    vstart += 10;
    vstart[1] = vstart[0];
    osViSetMode(&vi_mode_block);
}

void mix_tweak_word_pair_zero(void) {
    mix_tweak_word_a_w = 0;
    mix_tweak_word_b_w = 0;
}

void vi_mode_blank_and_retrace_wait(void) {
    ViMode *dst = &vi_mode_block;
    u8 *modes_base = (u8 *)g_vi_configured_modes;
    s32 mode_byte_off;
    u16 *vstart;

    if (coldtbl_ptr.mode_code == 0 || coldtbl_ptr.dup_fb_flag != 0) {
        mode_byte_off = (coldtbl_ptr.fb_slot_sel == 0) ? (s32)sizeof(ViMode) : 0;
    } else {
        mode_byte_off = (coldtbl_ptr.fb_slot_sel != 0) ? (s32)(2 * sizeof(ViMode)) : (s32)(3 * sizeof(ViMode));
    }
    *dst = *(ViMode *)(modes_base + mode_byte_off);
    vstart = &vi_mode_block.fldRegs[0].vStartHi;
    vstart[1] = vstart[0];
    vstart += 10;
    vstart[1] = vstart[0];
    osViSetMode(&vi_mode_block);
    dc0_lock_round();
}

void vi_thread_yield(void) {
    osYieldThread();
}

void rs3d_overlay_park_dispatch_daemon(void) {
    osCreateMesgQueue(&rs3d_park_event_msgq, &rs3d_overlay_park_msgq_buf, 1);
    osSetEventMesg(9, &rs3d_park_event_msgq, 0);
    osCreateMesgQueue(&present_barrier_msgq, &present_barrier_msgq_buf, 1);
    while (1) {
        osRecvMesg(&rs3d_park_event_msgq, NULL, 1);
        g_vi_gfx_task_elapsed_ticks = (u32)osGetTime() - g_vi_gfx_task_start_time;
        g_vi_rdp_elapsed_ticks = prof_end();
        if (coldtbl_ptr.gfx_task_active != 0) {
            osSendMesg(&present_barrier_msgq, NULL, 0);
        }
        coldtbl_ptr.rdp_busy = 0;
    }
}

#define VI_TWEAK_FB_SLOT_SEL      0x01
#define VI_TWEAK_GAMMA            0x02
#define VI_TWEAK_DITHER_FILTER    0x04
#define VI_TWEAK_MODE_CODE        0x08
#define VI_TWEAK_DIVOT            0x10
#define VI_TWEAK_MODE_RELOAD_MASK (VI_TWEAK_FB_SLOT_SEL | VI_TWEAK_MODE_CODE)
#define OS_VI_GAMMA_ON            0x01
#define OS_VI_GAMMA_OFF           0x02
#define OS_VI_DIVOT_ON            0x10
#define OS_VI_DIVOT_OFF           0x20
#define OS_VI_DITHER_FILTER_ON    0x40
#define OS_VI_DITHER_FILTER_OFF   0x80
#define VI_YSCALE_OFFSET_MASK     0xFFFF0000
#define VI_CTRL_AA_MODE_LO_BIT    0x100
#define VI_SCISSOR_FIELD_EVEN     0x02000000U
#define VI_SCISSOR_FIELD_ODD      0x03000000U
#define VI_SCISSOR_FIELD_MASK     0x03000000U
#define DPC_CLR_PERF_COUNTERS     0x1C0
#define SP_CLR_INTR_SSTEP         0x28
#define OS_EVENT_SP_ID            4
#define OS_EVENT_DP_ID            9
#define OS_EVENT_SP_BREAK_ID      11
void post_vi_ring_type2_msg(s32 msgPayload) {
    vi_ring_type2_msg_msgq.kind = RSP_SCHED_MSG_AUDIO_TASK;
    vi_ring_type2_msg_msgq.msg_ptr_u.ptr_s = msgPayload;
    osSendMesg(&ai_done_response_ring, &vi_ring_type2_msg_msgq, 1);
}

s32 coldtbl_wh_frame_size_bytes(void) {
    ViDimHalCtx *c = (ViDimHalCtx *)&coldtbl_ptr;
    if (c->depth >= 0x18) {
        return c->w * c->h * 4;
    }
    return c->w * c->h * 2;
}
