#include "musyx_types.h"

extern u8 audio_voice_count_is_24_flag;

extern u32 msx_daem_frq;

extern u16 audio_voice_count_h;

extern u32 global_alloc_fptr_w;

extern u32 audio_voice_dma_buffer_ptrs[24];

extern void mem_zero_dcache(void *, s32);

extern void os_writeback_dcache(void *, s32);

extern volatile u8 msx_hw_ai_buf_idx;

extern void osAiSetNextBuffer(void *, s32);

extern u8 msx_daem_mq[];

extern s32 osRecvMesg(void *, void *, s32);

extern u8 msx_hw_ai_paused;

extern SAL_HOOKS_N64 msx_hw_hooks;

extern u8 msx_daem_msg;

extern u8 msx_daem_mq_buf[0x10];

extern u32 audiod_tcb_spbase_w;

extern u8 msx_daem_tcb[0x1C0];

extern void osCreateMesgQueue(void *, void *, s32);

extern void osSetEventMesg(u32, void *, void *);

extern s32 osAiSetFrequency();

extern void osCreateThread(void *, s32, DAEMON_FN_N64, void *, void *, s32);

extern void osStartThread(void *);

extern u16 msx_hw_sample_cache_num;

extern u32 voice_rt_tbl_pp;

extern u8 msx_hw_rsp_done_msgq[];

extern u8 msx_hw_rsp_done_msgq_buf[];

extern volatile u8 msx_hw_rsp_busy;

extern void hwInitSampleCache();

extern void hwInitStreamCache(u16 count);

extern u16 hw_caches_table[];

extern void os_inval_dcache(void *, s32);

extern u32 audio_blk_tbl_pp;

extern u32 audio_blk_buf_pp;

extern u32 audio_node_list_head_pp;

extern u32 audio_node_alloc_cursor_pp;

extern u32 msx_smp_latch;

extern u32 audio_sample_cache_block_ptr;

extern u32 voice_rt_walk_ptr_w;

extern u32 dcache_create_dirty_range(u32, u32);

extern u16 voice_rec_count_h;

extern u32 msx_strm_blk_buf;

extern u32 msx_strm_blk_tbl;

extern u32 ctrl_blk_free_head_pp;

extern u32 ctrl_blk_free_tail_pp;

extern u32 ctrl_blk_alloc_cursor_pp;

extern s32 osYieldThread();

extern s32 msx_hw_hooks_dmaCb;

extern u32 msx_hw_studio_bases[4];

extern f32 hwPitchLookup(s32);

extern u32 msx_hw_studio_sample_pos[4];

extern u32 msx_hw_studio_bufs[4];

extern u32 voice_rate_factor_h;

extern u32 msx_hw_studio_lens[4];

extern void hwYieldWait(void);

typedef struct VoiceRtSampleEntry {
    u32 flags;
    u32 sample_key;
    u32 buf_addr;
} VoiceRtSampleEntry;

typedef struct HwStreamBlkNode {
    F5Ptr32 next;
    F5Ptr32 prev;
} HwStreamBlkNode;

void hwDaemonThread(void);

void hwSpawnDaemon(u32 *frq);

void hwSetAiFrequency(u32 *value_ptr);

void hwInitCaches(u16 unit_scale, u32 norm_input, u8 table_idx);

void hwInitSampleCache(s32 count);

void hwInitStreamCache(u16 count);

HwStreamBlkNode *hwAllocStreamBlock(void);

void hwFetchStreamSegments(STREAM_SPLIT_OUT *out, u32 req_start, u32 req_len, u32 seg_tag);

void hwFreeSampleCache(void);

void hwTickSampleCache(void);

void hwFreeStreamCache(void);

void hwFreeVoiceTable(void);

void hwWaitRspDone(void);

void hwStartSampleDma(void);

void hwResetDmaQueue(void);




void *hwAllocSampleBlock(u32 key) {
    SAMPLE_BLK_N64 *blk;
    SAMPLE_BLK_N64 *head;
    for (blk = (SAMPLE_BLK_N64 *)audio_node_list_head_pp; blk != 0; blk = F5_PTR(struct SAMPLE_BLK_N64, blk->next)) {
        if (blk->key == key) {
            blk->alloc_state = 2;
            return F5_PTR(void, blk->buf);
        }
    }
    if (audio_node_alloc_cursor_pp != 0) {
        blk = (SAMPLE_BLK_N64 *)audio_node_alloc_cursor_pp;
        audio_node_alloc_cursor_pp = blk->next;
        if (audio_node_alloc_cursor_pp != 0) {
            ((SAMPLE_BLK_N64 *)audio_node_alloc_cursor_pp)->prev = 0;
        }
        if (audio_node_list_head_pp != 0) {
            ((SAMPLE_BLK_N64 *)audio_node_list_head_pp)->prev = (u32)blk;
        }
        head = (SAMPLE_BLK_N64 *)audio_node_list_head_pp;
        audio_node_list_head_pp = (u32)blk;
        blk->next = (u32)head;
    } else {
        for (blk = (SAMPLE_BLK_N64 *)audio_node_list_head_pp; blk != 0 && blk->alloc_state != 0; blk = F5_PTR(struct SAMPLE_BLK_N64, blk->next))
            ;
    }
    blk->alloc_state = 2;
    blk->key = key;
    voice_rt_walk_ptr_w += 0xc;
    audio_sample_cache_block_ptr = dcache_create_dirty_range(audio_sample_cache_block_ptr, voice_rt_walk_ptr_w);
    ((VoiceRtSampleEntry *)voice_rt_tbl_pp)[voice_rec_count_h].sample_key = key;
    ((VoiceRtSampleEntry *)voice_rt_tbl_pp)[voice_rec_count_h].flags = 0x100;
    ((VoiceRtSampleEntry *)voice_rt_tbl_pp)[voice_rec_count_h++].buf_addr = (u32)blk->buf;
    return F5_PTR(void, blk->buf);
}
