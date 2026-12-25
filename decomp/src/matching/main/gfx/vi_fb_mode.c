/* Merged Pure-C TU: main/gfx/vi_fb_mode (26 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_main_types.h"
#include "f5_main_ext_types.h"
#include "bfn_constants.h"
#include "n64_hw.h"

typedef struct FrameRecTbl_u0 {
    u32 addrs[3];
    u16 counters[3];
    u8 states[3];
    u8 count;
    u8 limit;
    u8 def_val;
    u32 swap_time;
    u32 frame_dt;
    u32 unk20;
    u32 unk24;
    u32 unk28[3];
    u32 unk34[3];
} FrameRecTbl_u0;
typedef struct ColdTblState_u0 {
    u8 pad00[0x64];
    volatile u8 rsp_task_active;
    volatile u8 f65;
    volatile u8 f66;
    volatile u8 rsp_task_state;
    volatile u8 rsp_task2_pending;
    u8 pad69[3];
    void (*cbs[4])(void);
} ColdTblState_u0;
typedef struct EngineMsg8_u0 {
    u8 kind;
    u8 pad[3];
    s32 payload;
} EngineMsg8_u0;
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
    u8 unk_0C[6];
    u8 states[3];
    u8 count;
    u8 unk_16;
    u8 def_val;
    u8 unk_18[4];
    s32 limit;
} ViFrameRecordTable;
typedef struct HalCtx {
    u8 pad0[0x2A];
    u8 f2a;
    u8 pad2b;
    u8 f2c;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    u8 f30;
} HalCtx;
typedef struct FbModeBlock {
    u32 words[0x14];
} FbModeBlock;
typedef struct {
    void *fb[3];
    u16 f0C[3];
    u8 state[3];
    u8 numBufs;
    u8 f16;
    u8 f17;
    u8 pad18[0x10];
    s32 f28[3];
    s32 f34[3];
} FbMgr;
typedef struct {
    u8 pad0[0x65];
    u8 f65;
    u8 f66;
    u8 pad67[0x29];
    volatile u8 f90;
} HalCtx_u5;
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
    void *ptr;
} EngineMsg8_u5;
typedef struct SlotState {
    u8 pad[0x12];
    u8 slots[3];
    u8 count;
} SlotState;
typedef struct HalCtx_u14 {
    u8 pad[0x90];
    s8 f90;
    s8 f91;
} HalCtx_u14;
typedef struct HalCtx_u15 {
    u8 pad[0x90];
    volatile u8 f90;
    u8 f91;
} HalCtx_u15;
typedef struct HalCtx_u16 {
    u8 pad[0x90];
    s8 f90;
    s8 f91;
} HalCtx_u16;
typedef struct SlotState_u18 {
    u8 pad[0x1C];
    s32 f1c;
    s32 f20;
    s32 f24;
} SlotState_u18;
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
} HalCtx_u19;
typedef struct {
    u8 pad0[0x2A];
    u8 fb_slot_sel;
    u8 pad2b;
    u8 dup_fb_flag;
    u8 mode_code_u8;
} HalCtx_u21;
typedef struct {
    u8 pad0[0x63];
    volatile u8 f63;
    u8 pad64;
    u8 f65;
} HalCtx_u23;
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
typedef struct ViLatchCfg_u24 {
    u32 type;
    u32 flags;
    u32 ucode_boot;
    u32 ucode_boot_size;
    u32 ucode;
    u32 ucode_size;
    u32 ucode_data;
    u32 pad_1c[5];
    u32 data_ptr;
} ViLatchCfg_u24;
typedef struct {
    u32 type;
    OSViCommonRegs comRegs;
    OSViFieldRegs fldRegs[2];
} OSViMode_u24;
typedef struct HalCtx_u25 {
    s32 w;
    s32 h;
    u8 pad[8];
    s16 depth;
} HalCtx_u25;

extern s32 D_80105f78;
extern s32 D_8010c0c0;
extern s32 D_8011a8f0;
extern s32 D_8011a908;
extern u8 D_8010c0bc;
extern volatile u8 D_8011a92c;
extern u32 D_8011aad8;
extern u32 D_8011aadc;
extern u32 D_8011aae0;
extern volatile u8 D_8002e798;
extern s32 ai_done_response_ring;
extern s32 D_8010c4c8;
extern u8 D_8011a870;
extern s32 D_8010c410;
extern s32 D_80105f74;
extern s32 D_8010c3f8;
extern s32 D_8011a860;
extern s32 D_8011a938;
extern s32 D_8011a93c;
extern s32 D_8011a940;
extern u8 D_8011a944;
extern u32 D_8011a878;
extern u32 D_8011aae8;
extern u32 D_8011a930;
extern u8 D_8002e79c[];
extern u8 D_8002e7a0[];
extern u8 D_8002e7a4[];
extern u8 D_8002e7a8[];
extern u8 D_8002e7ac[];
extern u8 D_8002e7b0[];
extern u8 D_8002e7b4[];
extern u8 D_8002e7b8[];
extern u8 D_8002e7bc[];
extern u8 D_8002e7c0[];
extern OSViMode D_800302e0[];
extern u8 D_8010e520[];
extern u8 D_8010e920[];
extern u8 D_8010e920_stack[];
extern u8 D_8010ead0[];
extern u8 D_8010f090[];
extern u8 D_8010f690[];
extern u8 D_8011a928[];
extern FbModeBlock D_8011a9f0;
extern FbModeBlock D_8011aa40;
extern volatile u32 D_8011aa90;
extern volatile u32 D_8011aa94;
extern u8 gspF5Rogue_ucode_start[];
extern u8 asys_Sample[];
extern u32 D_8010c0b0;
extern u32 D_8002e750;
extern u32 D_8002e754;
extern EngineMsg8_u5 D_8011a8e0;
extern ViMode D_8011a890;
extern s32 D_8010bff8;
extern s32 D_8010c428;
extern s32 D_8010c3e0;
extern s32 D_8010f85c;
extern u32 D_8011aae4;
extern volatile u32 mix_tweak_word_b_w;
extern volatile u32 mix_tweak_word_a_w;
extern ColdTblState coldtbl_ptr;
extern FbModeBlock g_vi_configured_modes[2];
extern FbModeBlock fb_mode_block;
extern FbModeBlock fb_mode_block_first;
extern u8 vi_mode_record_table[4];
extern u8 vi_mode_record_table_first[4];
extern u8 vi_mode_record_table_second[4];
extern u8 vi_mode_record_table_third[4];
extern u8 vi_mode_record_table_fourth[4];
extern u8 vi_mode_record_table_fifth[4];
extern s32 vi_mode_record_thread_stack;
extern s32 vi_fb_slot_thread;
extern s32 vi_mode_record_thread;
extern s32 g_dl_seg_buckets;
extern s32 ai_done_rsp_thread;
extern FrameRecTbl vi_frame_record_table;
extern EngineMsg8 g_vi_gfx_task_msg;
extern ViLatchCfg_u24 vi_latch_cfg_entries;
extern OSViMode_u24 vi_display_mode_tables[];
extern ViMode vi_mode_block;
extern volatile u8 g_vi_retrace_wait_pending;
extern s32 l7_service_gate;
extern volatile u8 g_vi_reset_halt_flag;
extern s32 vi_framebuffer_best_slot_msgq_buf;
extern volatile s32 l7_audio_cmd_worker_port;
extern s32 l7_audio_cmd_worker_buf;
extern s32 audio_cmd_ring_lock;
extern volatile u8 g_vi_current_field;
extern volatile s32 g_vi_retrace_timestamp;
extern u8 ai_done_rsp_msgq_first;
extern s32 ai_done_rsp_msgq_buf_second[];
extern u8 present_barrier_and_frame_record_drain_msgq[];
extern s32 ai_done_rsp_msgq_buf_first[];
extern u8 ai_done_rsp_msgq[];
extern s32 ai_done_rsp_msgq_buf[];
extern s32 ai_done_rsp_last_msg_payload;
extern u8 ai_done_rsp_flag;
extern s32 ai_done_rsp_pending_task_ptr;
extern u32 g_rsp_active_gfx_task_ptr;
extern u16 g_dl_fb_patch_cmd_count;
extern u32 g_dl_fb_patch_cmd_ptrs[];
extern u16 g_dl_segment_stack_count;
extern u32 dl_segment_addr_stack[];
extern u32 dl_cursor_snapshot_w;
extern u8 gspF5Indi_Naboo_ucode_start[];
extern u8 gspF5Indi_Naboo_ucode_data[];
extern EngineMsg8 vi_ring_type2_msg_msgq;
extern s32 audio_cmd_ring_lock_buf;
extern s32 rs3d_park_event_msgq;
extern s32 rs3d_overlay_park_msgq_buf;
extern s32 present_barrier_msgq;
extern s32 present_barrier_msgq_buf;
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
extern void osSpTaskLoad(s32);
extern void osSpTaskStartGo(s32);
extern u8 get_disk_complete_flag(void);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void coldtbl_f64_slots_zero_all(void);
extern void D_80014564(void *);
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
extern void osInvalDCache(void);
extern s32 __osSpDeviceBusy(void);
extern s32 __osSpRawStartDma(s32, s32, s32, s32);
extern void prof_start(u8 id);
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

void vi_framebuffer_best_slot_install_loop(void) {
    extern void osCreateMesgQueue(void *, void *, s32);
    extern void osViSetEvent(void *, void *, u32);
    extern s32 osRecvMesg(void *, void *, s32);
    extern s32 osSendMesg(void *, void *, s32);
    extern s32 D_8011a910;
    extern FrameRecTbl_u0 D_8011aa98;
    extern ColdTblState_u0 D_8010c430;

    s32 i;
    s32 j;
    s32 best;
    u64 t;

    osCreateMesgQueue(&D_80105f78, &D_8010c0c0, 1);
    osViSetEvent(&D_80105f78, 0, 1);
    osCreateMesgQueue(&D_8011a8f0, &D_8011a908, 1);

    for (;;) {
        osRecvMesg(&D_80105f78, 0, 1);
        if (D_8010c0bc != 0) {
            continue;
        }

        D_8011a92c = osViGetCurrentField();
        t = osGetTime();
        fb_mode_apply_tweak_words();
        osRecvMesg(&D_8011a910, 0, 1);
        D_8011aad8 = (u32)t;

        D_8011aa98.limit++;
        for (i = 0; i < D_8011aa98.count; i++) {
            if (D_8011aa98.states[i] == 4) {
                for (j = 0; j < D_8011aa98.count; j++) {
                    if (D_8011aa98.states[j] == 5) {
                        D_8011aa98.states[j] = 0;
                        D_8011aa98.frame_dt = (u32)osGetTime() - D_8011aa98.swap_time;
                        D_8011aa98.unk24 = D_8011aa98.unk28[i];
                        D_8011aa98.unk20 = D_8011aa98.unk34[i];
                        break;
                    }
                }
                D_8011aa98.states[i] = 5;
                D_8011aa98.limit = 0;
                D_8011aa98.swap_time = (u32)osGetTime();
            }
        }

        best = -1;
        for (i = 0; i < D_8011aa98.count; i++) {
            if (D_8011aa98.states[i] == 3) {
                D_8011aa98.counters[i]++;
                if (best == -1) {
                    best = i;
                } else if (D_8011aa98.counters[best] < D_8011aa98.counters[i]) {
                    best = i;
                }
            }
        }

        if (best != -1) {
            for (j = 0; j < D_8011aa98.count; j++) {
                if (D_8011aa98.states[j] == 5) {
                    if (D_8011aa98.limit < D_8011aa98.def_val - 1) {
                        goto skip_swap;
                    }
                    break;
                }
            }
            D_8011aa98.states[best] = 4;
            osViSwapBuffer((void *)D_8011aa98.addrs[best]);
        }
    skip_swap:
        vi_slot_claim_dispatch();
        osSendMesg(&D_8011a910, 0, 0);
        if (D_8002e798 != 0) {
            osSendMesg(&D_8011a8f0, 0, 1);
        }
        osYieldThread();
        D_8011aae0 = (u32)osGetTime();
        for (i = 0; i < 4; i++) {
            if (D_8010c430.cbs[i] != 0) {
                D_8010c430.cbs[i]();
            }
        }
        D_8011aadc = (u32)osGetTime() - D_8011aae0;
    }
}

void ai_done_rsp_task_launch_loop(void) {
    extern void osCreateMesgQueue(void *, void *, s32);
    extern s32 osRecvMesg(void *, void *, s32);
    extern s32 osSendMesg(void *, void *, s32);
    extern void osSetEventMesg(s32, void *, void *);
    extern u32 osSpTaskYielded(void *);
    extern ColdTblState_u0 D_8010c430;
    extern s32 D_8011a934;
    extern s32 D_8002e758;

    EngineMsg8_u0 *msg;

    D_8011a870 = 0x81;
    osCreateMesgQueue(&ai_done_response_ring, &D_8010c4c8, 8);
    osSetEventMesg(4, &ai_done_response_ring, &D_8011a870);
    osCreateMesgQueue(&D_8010c410, &D_80105f74, 1);
    osCreateMesgQueue(&D_8010c3f8, &D_8011a860, 1);
    D_8011a93c = 0;
    D_8011a944 = 0;
    D_8011a940 = 0;
    D_8010c430.rsp_task2_pending = 0;
    D_8011a934 = -1;

    while (1) {
        osRecvMesg(&ai_done_response_ring, &msg, 1);
        switch (msg->kind) {
        case 1:
            if (D_8010c430.rsp_task_active == 0 && D_8010c430.rsp_task2_pending == 0) {
                D_8011a938 = msg->payload;
                D_8011a944 = 1;
                D_8010c430.rsp_task_active = 1;
                osSpTaskLoad(D_8011a938);
                osSpTaskStartGo(D_8011a938);
                D_8011a930 = (u32)osGetTime();
            } else {
                D_8011a93c = msg->payload;
            }
            break;
        case 2:
            if (D_8010c430.rsp_task2_pending == 0) {
                D_8010c430.rsp_task2_pending = 1;
                if (D_8010c430.rsp_task_active != 0) {
                    osSpTaskYield();
                    D_8011a940 = msg->payload;
                } else {
                    D_8010c430.rsp_task_state = 2;
                    D_8010c430.rsp_task_active = 1;
                    D_8011a878 = prof_get_time();
                    osSpTaskLoad(msg->payload);
                    osSpTaskStartGo(msg->payload);
                }
            }
            break;
        case 0x81:
            if (D_8011a940 != 0) {
                u32 res;
                do {
                    res = osSpTaskYielded(&D_8002e758);
                } while (res >= 2U);
                D_8011a878 = prof_get_time();
                osSpTaskLoad(D_8011a940);
                osSpTaskStartGo(D_8011a940);
                D_8011a940 = 0;
                if (res == 0) {
                    D_8010c430.rsp_task_state = 0;
                } else {
                    D_8010c430.rsp_task_state = 1;
                }
            } else {
                if (D_8010c430.rsp_task_state == 1) {
                    D_8010c430.rsp_task2_pending = 0;
                    osSendMesg(&D_8010c3f8, 0, 1);
                    D_8011aae8 = prof_get_time() - D_8011a878;
                    osSpTaskLoad(D_8011a938);
                    osSpTaskStartGo(D_8011a938);
                    D_8010c430.rsp_task_state = 0;
                    continue;
                }
                if (D_8010c430.rsp_task_state == 0) {
                    if (D_8011a944 != 0) {
                        D_8011a944 = 0;
                        osSendMesg(&D_8010c410, 0, 0);
                    }
                    if (D_8010c430.rsp_task2_pending != 0) {
                        D_8010c430.rsp_task2_pending = 0;
                        osSendMesg(&D_8010c3f8, 0, 0);
                        D_8011aae8 = prof_get_time() - D_8011a878;
                    }
                } else {
                    D_8011aae8 = prof_get_time() - D_8011a878;
                    D_8010c430.rsp_task2_pending = 0;
                    osSendMesg(&D_8010c3f8, 0, 0);
                    D_8010c430.rsp_task_state = 0;
                }
                if (D_8011a93c != 0) {
                    D_8011a938 = D_8011a93c;
                    D_8011a93c = 0;
                    osSpTaskLoad(D_8011a938);
                    osSpTaskStartGo(D_8011a938);
                    D_8011a944 = 1;
                    D_8011a930 = (u32)osGetTime();
                } else {
                    D_8010c430.rsp_task_active = 0;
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
    extern void osCreateMesgQueue(void *, void *, s32);
    extern s32 osSendMesg(void *, void *, s32);
    extern void osViSetMode(OSViMode *);
    extern u8 D_8011a910[];
    extern OSViMode D_8011a950[4];
    extern ViFrameRecordTable D_8011aa98;

    OSViMode modes[4];
    void *fb0;
    s32 fbSize;
    s32 palOff;
    u16 bot;
    f32 scale;
    f32 invScale;
    u16 i;
    u16 *vs;

    D_8011aa98.states[0] = 0;
    D_8011aa98.states[1] = 0;
    D_8011aa98.states[2] = 0;
    D_8011aa98.addrs[0] = fbPtrs[0];
    if (dupFb != 0) {
        D_8011aa98.addrs[1] = fbPtrs[0];
    } else {
        D_8011aa98.addrs[1] = fbPtrs[1];
    }
    D_8011aa98.addrs[2] = fbPtrs[2];
    if (D_8011aa98.addrs[2] != 0) {
        D_8011aa98.count = 3;
    } else {
        D_8011aa98.count = 2;
    }
    D_8011aa98.def_val = defVal;
    D_8011aa98.limit = -1;

    osCreateMesgQueue(&D_8011a910, &D_8011a928, 1);
    osSendMesg(&D_8011a910, 0, 0);

    if (skipThreadSpawn == 0) {
        coldtbl_f64_slots_zero_all();
        osCreateThread(&D_8010e920, 0, vi_framebuffer_best_slot_install_loop, 0, &D_8010e520, 0x75);
        osStartThread(&D_8010e920);
        osCreateThread(&D_8010f690, 0, D_80014564, 0, &D_8010f090, 0x7A);
        osStartThread(&D_8010f690);
        osCreateThread(&D_8010ead0, 0, rs3d_overlay_park_dispatch_daemon, 0, &D_8010e920_stack, 0x7A);
        osStartThread(&D_8010ead0);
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

    if (is32bpp != 0) {
        if (interlace != 0) {
            modes[1] = D_800302e0[D_8002e7c0[get_disk_complete_flag()]];
            modes[3] = D_800302e0[D_8002e7bc[get_disk_complete_flag()]];
            modes[0] = modes[1];
            modes[2] = modes[3];

            for (i = 0; i < 4; i++) {
                vs = (u16 *)&modes[i].fldRegs[0].vStart;
                vs[0] += (u32)((f32)vTop * invScale);
                vs[1] -= (u32)((f32)bot * invScale);
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
                vs = (u16 *)&modes[i].fldRegs[1].vStart;
                vs[0] += (u32)((f32)vTop * invScale);
                vs[1] -= (u32)((f32)bot * invScale);
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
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
            modes[1] = D_800302e0[D_8002e7a8[get_disk_complete_flag()]];
            modes[3] = modes[1];
            modes[0] = D_800302e0[D_8002e7a4[get_disk_complete_flag()]];
            modes[2] = modes[0];

            for (i = 0; i < 4; i++) {
                vs = (u16 *)&modes[i].fldRegs[0].vStart;
                vs[0] += (u16)(u32)((f32)vTop * invScale) * 2;
                vs[1] -= (u16)(u32)((f32)bot * invScale) * 2;
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
                vs = (u16 *)&modes[i].fldRegs[1].vStart;
                vs[0] += (u16)(u32)((f32)vTop * invScale) * 2;
                vs[1] -= (u16)(u32)((f32)bot * invScale) * 2;
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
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
            modes[1] = D_800302e0[D_8002e7b8[get_disk_complete_flag()]];
            modes[0] = D_800302e0[D_8002e7b4[get_disk_complete_flag()]];
            modes[3] = D_800302e0[D_8002e7b0[get_disk_complete_flag()]];
            modes[2] = D_800302e0[D_8002e7ac[get_disk_complete_flag()]];

            for (i = 0; i < 4; i++) {
                vs = (u16 *)&modes[i].fldRegs[0].vStart;
                vs[0] += (u32)((f32)vTop * invScale);
                vs[1] -= (u32)((f32)bot * invScale);
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
                vs = (u16 *)&modes[i].fldRegs[1].vStart;
                vs[0] += (u32)((f32)vTop * invScale);
                vs[1] -= (u32)((f32)bot * invScale);
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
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
            modes[1] = D_800302e0[D_8002e7a0[get_disk_complete_flag()]];
            modes[3] = modes[1];
            modes[0] = D_800302e0[D_8002e79c[get_disk_complete_flag()]];
            modes[2] = modes[0];

            for (i = 0; i < 4; i++) {
                vs = (u16 *)&modes[i].fldRegs[0].vStart;
                vs[0] += (u16)(u32)((f32)vTop * invScale) * 2;
                vs[1] -= (u16)(u32)((f32)bot * invScale) * 2;
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
                vs = (u16 *)&modes[i].fldRegs[1].vStart;
                vs[0] += (u16)(u32)((f32)vTop * invScale) * 2;
                vs[1] -= (u16)(u32)((f32)bot * invScale) * 2;
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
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
        D_8011a950[i] = modes[i];
    }

    if ((fieldSel == 0) || (dupFb != 0)) {
        osViSetMode(fbSlotSel != 0 ? &D_8011a950[0] : &D_8011a950[1]);
    } else {
        osViSetMode(fbSlotSel != 0 ? &D_8011a950[2] : &D_8011a950[3]);
    }

    if (is32bpp == 0) {
        osViSetSpecialFeatures(dither != 0 ? 0x40 : 0x80);
    }
    osViSetSpecialFeatures(divot != 0 ? 0x10 : 0x20);
    osViSetSpecialFeatures(gamma != 0 ? 1 : 2);
}

void fb_mode_apply_tweak_words(void) {
    extern void osViSetMode(void *);
    extern HalCtx D_8010c430;
    extern FbModeBlock D_8011a950[2];

    if (D_8011aa94 & 1) {
        D_8010c430.f2a = 0;
    }
    if (D_8011aa94 & 8) {
        D_8010c430.f2d = 0;
    }
    if (D_8011aa90 & 1) {
        D_8010c430.f2a = 1;
    }
    if (D_8011aa90 & 8) {
        D_8010c430.f2d = 1;
    }
    if ((D_8011aa94 | D_8011aa90) & 9) {
        FbModeBlock *blk;
        if (D_8010c430.f2d == 0 || D_8010c430.f2c != 0) {
            blk = (D_8010c430.f2a != 0) ? &D_8011a950[0] : &D_8011a950[1];
        } else {
            blk = (D_8010c430.f2a != 0) ? &D_8011a9f0 : &D_8011aa40;
        }
        osViSetMode(blk);
        if (!((D_8011aa90 | D_8011aa94) & 2)) {
            osViSetSpecialFeatures((D_8010c430.f30 != 0) ? 1 : 2);
        }
        if (!((D_8011aa90 | D_8011aa94) & 4)) {
            osViSetSpecialFeatures((D_8010c430.f2e != 0) ? 0x40 : 0x80);
        }
        if (!((D_8011aa90 | D_8011aa94) & 0x10)) {
            osViSetSpecialFeatures((D_8010c430.f2f != 0) ? 0x10 : 0x20);
        }
    }
    if (D_8011aa94 & 2) {
        osViSetSpecialFeatures(2);
        D_8010c430.f30 = 0;
    }
    if (D_8011aa94 & 4) {
        osViSetSpecialFeatures(0x80);
        D_8010c430.f2e = 0;
    }
    if (D_8011aa94 & 0x10) {
        osViSetSpecialFeatures(0x20);
        D_8010c430.f2f = 0;
    }
    if (D_8011aa90 & 2) {
        osViSetSpecialFeatures(1);
        D_8010c430.f30 = 1;
    }
    if (D_8011aa90 & 4) {
        osViSetSpecialFeatures(0x40);
        D_8010c430.f2e = 1;
    }
    if (D_8011aa90 & 0x10) {
        osViSetSpecialFeatures(0x10);
        D_8010c430.f2f = 1;
    }
    D_8011aa94 = 0;
    D_8011aa90 = 0;
}

void frame_record_table_scan(void) {
    extern s32 osRecvMesg(void *, void *, s32);
    extern s32 osSendMesg(void *, void *, s32);
    extern s32 D_8011a910;
    extern s32 D_8011a934;
    extern FbMgr D_8011aa98;

    s32 i, j;
    osRecvMesg(&D_8011a910, NULL, 1);
    for (i = 0; i < D_8011aa98.numBufs; i++) {
        if (D_8011aa98.state[i] == 2) {
            s32 m1 = -1; s32 v = D_8011a934; if (v == m1) v = 0; D_8011aa98.f34[i] = v;
            for (j = 0; j < D_8011aa98.numBufs; j++) {
                if (D_8011aa98.state[j] == 4) {
                    D_8011aa98.state[i] = 3;
                    D_8011aa98.f0C[i] = 0;
                    goto done;
                }
            }
            for (j = 0; j < D_8011aa98.numBufs; j++) {
                if (D_8011aa98.state[j] == 5) {
                    if (D_8011aa98.f16 < D_8011aa98.f17 - 1) {
                        D_8011aa98.state[i] = 3;
                        D_8011aa98.f0C[i] = 0;
                        goto done;
                    }
                    break;
                }
            }
            osViSwapBuffer(D_8011aa98.fb[i]);
            D_8011aa98.state[i] = 4;
            break;
        }
    }
done:
    osSendMesg(&D_8011a910, NULL, 0);
}

void *vi_slot_claim_wait_value(u8 mode) {
    extern s32 osRecvMesg(void *, void *, s32);
    extern s32 D_8010c430[];
    extern FbMgr D_8011aa98;

    u8 first = 1;
    s32 i;

    do {
        for (i = 0; i < D_8011aa98.numBufs; i++) {
            if (D_8011aa98.state[i] == 0) {
                D_8011aa98.state[i] = 1;
                D_8011aa98.f28[i] = D_8010c430[0x58 / 4];
                heap_tertiary_region_ptr_zero();
                return D_8011aa98.fb[i];
            }
        }
        if (mode == 1) {
            break;
        }
        switch (mode) {
            case 0:
                D_8002e798 = 1;
                osRecvMesg(&D_8011a8f0, NULL, 1);
                D_8002e798 = 0;
                osYieldThread();
                break;
            case 2:
                if (!first) {
                    D_8002e798 = 0;
                    osYieldThread();
                }
                D_8002e798 = 1;
                osRecvMesg(&D_8011a8f0, NULL, 1);
                break;
        }
        first = 0;
    } while (1);
    return NULL;
}

void vi_slot_claim_dispatch(void) {
    extern s32 osSendMesg(void *, void *, s32);
    extern HalCtx_u5 D_8010c430;
    extern ViLatchCfg D_8002e758;

    if (D_8010c430.f90 != 0) {
        u32 slot = vi_slot_claim_wait_value(1);
        if (slot != 0) {
            D_8010c430.f90 = 0;
            dl_fb_and_scissor_patch(slot, D_8011a92c ^ 1);
            frame_time_delta_latch();
            osWritebackDCacheAll();
            D_8002e758.ucode_boot = (u32)gspF5Rogue_ucode_start;
            D_8002e758.ucode_boot_size = (u32)asys_Sample - (u32)gspF5Rogue_ucode_start;
            D_8002e758.data_size = 0;
            D_8002e758.data_ptr = D_8010c0b0 - 8;
            D_8002e758.ucode = D_8002e750;
            D_8002e758.ucode_data = D_8002e754;
            osDpSetStatus(0x1C0);
            D_8010c430.f66 = 1;
            D_8010c430.f65 = 1;
            D_8011a8e0.kind = 1;
            D_8011a8e0.ptr = &D_8002e758;
            osSendMesg(&ai_done_response_ring, &D_8011a8e0, 0);
        }
    }
}

s32 attract_state_word_set_a(s32 arg0) {
    D_8011aa90 = arg0;
    return 1;
}

s32 attract_state_word_set_b(s32 arg0) {
    D_8011aa94 = arg0;
    return 1;
}

void vi_rsp_wait_yield(void) {
    osYieldThread();
}

void vi_rdp_wait_yield(void) {
    osYieldThread();
}

void vi_mutex_acquire(void) {
    extern s32 osRecvMesg();
    extern s32 D_8011a910;

    osRecvMesg(&D_8011a910, 0, 1);
}

void sync_release_pair_post_b(void) {
    extern s32 osSendMesg();
    extern s32 D_8011a910;

    osSendMesg(&D_8011a910, 0, 0);
}

void dc0_lock_round(void) {
    extern s32 osRecvMesg();

    D_8002e798 = 1;
    osRecvMesg(&D_8011a8f0, 0, 1);
    D_8002e798 = 0;
    osYieldThread();
}

void present_head_barrier(void) {
    extern SlotState D_8011aa98;

    s32 i;
    for (i = 0; i < D_8011aa98.count; i++) {
        if (D_8011aa98.slots[i] == 1) {
            D_8011aa98.slots[i] = 2;
            return;
        }
    }
}

void vi_sealed_frame_arm(void) {
    extern HalCtx_u14 D_8010c430;

    HalCtx_u14 *c = &D_8010c430;
    c->f90 = 1;
    c->f91 = 1;
}

void vi_sealed_frame_wait(void) {
    extern s32 osRecvMesg();
    extern HalCtx_u15 D_8010c430;

    if (D_8010c430.f91 != 0) {
        while (D_8010c430.f90 != 0) {
            D_8002e798 = 1;
            osRecvMesg(&D_8011a8f0, 0, 1);
            D_8002e798 = 0;
            osYieldThread();
        }
        D_8010c430.f91 = 0;
    }
}

void vi_sealed_frame_clear(void) {
    extern HalCtx_u16 D_8010c430;

    HalCtx_u16 *c = &D_8010c430;
    c->f90 = 0;
    c->f91 = 0;
}

s32 vi_next_field_get(void) {
    return D_8011a92c ^ 1;
}

void vi_frame_timing_stats_get(s32 *arg0, s32 *arg1, s32 *arg2) {
    extern SlotState_u18 D_8011aa98;

    SlotState_u18 *s = &D_8011aa98;
    if (s->f1c == -1) {
        *arg0 = 0;
        *arg1 = 0;
        *arg2 = 0;
    } else {
        *arg1 = s->f1c;
        *arg2 = s->f20;
        *arg0 = s->f24;
    }
}

void fb_display_mode_reinit_cycle(void) {
    extern void osViSetMode(void *);
    extern HalCtx_u19 D_8010c430;
    extern ViMode D_8011a950[4];

    ViMode *dst = &D_8011a890;
    u8 *modes_base = (u8 *)D_8011a950;
    s32 mode_byte_off;
    u16 *vstart;

    if (D_8010c430.mode_code_u8 == 0 || D_8010c430.dup_fb_flag != 0) {
        mode_byte_off = (D_8010c430.fb_slot_sel == 0) ? (s32)sizeof(ViMode) : 0;
    } else {
        mode_byte_off = (D_8010c430.fb_slot_sel != 0) ? (s32)(2 * sizeof(ViMode)) : (s32)(3 * sizeof(ViMode));
    }
    *dst = *(ViMode *)(modes_base + mode_byte_off);
    vstart = &D_8011a890.fldRegs[0].vStartHi;
    vstart[1] = vstart[0];
    vstart += 10;
    vstart[1] = vstart[0];
    osViSetMode(&D_8011a890);
}

void mix_tweak_word_pair_zero(void) {
    D_8011aa90 = 0;
    D_8011aa94 = 0;
}

void vi_mode_blank_and_retrace_wait(void) {
    extern void osViSetMode(void *);
    extern HalCtx_u21 D_8010c430;
    extern ViMode D_8011a950[4];

    ViMode *dst = &D_8011a890;
    u8 *modes_base = (u8 *)D_8011a950;
    s32 mode_byte_off;
    u16 *vstart;

    if (D_8010c430.mode_code_u8 == 0 || D_8010c430.dup_fb_flag != 0) {
        mode_byte_off = (D_8010c430.fb_slot_sel == 0) ? (s32)sizeof(ViMode) : 0;
    } else {
        mode_byte_off = (D_8010c430.fb_slot_sel != 0) ? (s32)(2 * sizeof(ViMode)) : (s32)(3 * sizeof(ViMode));
    }
    *dst = *(ViMode *)(modes_base + mode_byte_off);
    vstart = &D_8011a890.fldRegs[0].vStartHi;
    vstart[1] = vstart[0];
    vstart += 10;
    vstart[1] = vstart[0];
    osViSetMode(&D_8011a890);
    dc0_lock_round();
}

void vi_thread_yield(void) {
    osYieldThread();
}

void rs3d_overlay_park_dispatch_daemon(void) {
    extern void osCreateMesgQueue(void *, void *, s32);
    extern void osSetEventMesg(s32, void *, s32);
    extern s32 osRecvMesg(void *, void *, s32);
    extern s32 osSendMesg(void *, void *, s32);
    extern u32 D_8011a934;
    extern HalCtx_u23 D_8010c430;

    osCreateMesgQueue(&D_8010bff8, &D_8010c428, 1);
    osSetEventMesg(9, &D_8010bff8, 0);
    osCreateMesgQueue(&D_8010c3e0, &D_8010f85c, 1);
    while (1) {
        osRecvMesg(&D_8010bff8, NULL, 1);
        D_8011a934 = (u32)osGetTime() - D_8011a930;
        D_8011aae4 = prof_end();
        if (D_8010c430.f65 != 0) {
            osSendMesg(&D_8010c3e0, NULL, 0);
        }
        D_8010c430.f63 = 0;
    }
}

#ifdef PC_PORT
#include "pc_gfx.h"
#endif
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
    extern s32 osSendMesg();

    vi_ring_type2_msg_msgq.kind = RSP_SCHED_MSG_AUDIO_TASK;
    vi_ring_type2_msg_msgq.msg_ptr_u.ptr_s = msgPayload;
    osSendMesg(&ai_done_response_ring, &vi_ring_type2_msg_msgq, 1);
}

s32 coldtbl_wh_frame_size_bytes(void) {
    extern HalCtx_u25 D_8010c430;

    HalCtx_u25 *c = &D_8010c430;
    if (c->depth >= 0x18) {
        return c->w * c->h * 4;
    }
    return c->w * c->h * 2;
}
