#include "f5_main_types.h"
#include "f5_main_ext_types.h"
#include "types.h"
#ifdef PC_PORT
#include "pc_gfx.h"
#endif
#include "bfn_constants.h"
#include "n64_hw.h"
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

typedef struct FbModeBlock {
    u32 words[0x14];
} FbModeBlock;

typedef struct ViLatchCfg {
    u32 type;
    u32 flags;
    u32 ucode_boot;
    u32 ucode_boot_size;
    u32 ucode;
    u32 ucode_size;
    u32 ucode_data;
    u32 pad_1c[5];
    u32 data_ptr;
} ViLatchCfg;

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
    u32 type;
    OSViCommonRegs comRegs;
    OSViFieldRegs fldRegs[2];
} OSViMode;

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

extern ViLatchCfg vi_latch_cfg_entries;

extern OSViMode vi_display_mode_tables[];

extern ViMode vi_mode_block;

extern s32 ai_done_response_ring;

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

extern u8 get_disk_complete_flag(void);

extern void coldtbl_f64_slots_zero_all(void);

extern void mem_zero_dcache(void *, s32);

extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);

extern void osStartThread(void *);

extern void os_writeback_dcache(void *, s32);

extern void heap_tertiary_region_ptr_zero(void);

extern void frame_time_delta_latch(void);

extern void osViSetEvent(void *mq, s32 m, u32 retraceCount);

extern u32 osViGetCurrentField(void);

extern u64 osGetTime(void);

extern void osSpTaskYield(void);

extern void osSpTaskLoad(void *);

extern s32 osSpTaskYielded(void *);

extern void osInvalDCache(void);

extern s32 __osSpDeviceBusy(void);

extern s32 __osSpRawStartDma(s32, s32, s32, s32);

extern void osDpSetStatus(u32);

extern void prof_start(u8 id);

extern u32 prof_end(u8 id);

extern void sp_status_set(u32);

void frame_record_table_scan(u8 swap_delay);

void vi_framebuffer_best_slot_install_loop(void);

void ai_done_rsp_task_launch_loop(void);

void vring_slot_broadcast_and_vi_latch_arm(u32 fb_addr);

void dc0_lock_round(void);

void vi_mutex_acquire(void);

void sync_release_pair_post_b(void);

u32 vi_slot_claim_wait_value(u8 nonblock);

void present_head_barrier(void);

void vi_mutex_static_init(void);

void msg_delivery_launch_poll_cycle(void);

void rs3d_overlay_park_dispatch_daemon(void);

void dp_event_daemon(void);

extern void osCreateMesgQueue(void *, s32, s32);

extern s32 osRecvMesg(void *, void *, s32);

extern void osSetEventMesg(s32, void *, s32);

void fb_mode_apply_tweak_words(void);

void vi_mode_record_setup(
    s16 width, s16 height, u16 vTop, u16 vBot,
    u8 fbSlotSelFlag, u8 statusMaskSelB, u8 statusMaskSelC, u8 statusMaskSelD,
    u8 interlaceFlag, u8 dupFbFlag, u8 fieldSelFlag, F5_PTR_CELL(void) *fbPtrs,
    u8 fieldOffsetWord, u8 skipThreadSpawnFlag
);

void frame_record_table_scan(u8 swap_delay);

void vi_slot_claim_dispatch(void);

void vi_framebuffer_best_slot_install_loop(void);

void ai_done_rsp_task_launch_loop(void);

void vring_slot_broadcast_and_vi_latch_arm(u32 fb_addr);

void attract_state_word_set_a(s32 stored_word);

void attract_state_word_set_b(s32 stored_word);

void fb_display_mode_reinit_cycle(void);

void dc0_lock_round(void);

s32 vi_ready_slot_fetch(s32 *out_slot, u16 *out_w, u16 *out_h);

s32 coldtbl_wh_frame_size_bytes(void);

void vi_mutex_acquire(void);

void sync_release_pair_post_b(void);

u32 vi_slot_claim_wait_value(u8 nonblock);

void present_head_barrier(void);

void mix_tweak_word_pair_zero(void);

void fb_reinit_then_dc0_lock_sequence(void);

s32 vi_free_slot_wait_value(void);

void vi_mutex_static_init(void);

void msg_delivery_launch_poll_cycle(void);

void rs3d_overlay_park_dispatch_daemon(void);

void dp_event_daemon(void);



void post_vi_ring_type2_msg(s32 msgPayload) {
    extern s32 osSendMesg();

    vi_ring_type2_msg_msgq.kind = RSP_SCHED_MSG_AUDIO_TASK;
    vi_ring_type2_msg_msgq.msg_ptr_u.ptr_s = msgPayload;
    osSendMesg(&ai_done_response_ring, &vi_ring_type2_msg_msgq, 1);
}
