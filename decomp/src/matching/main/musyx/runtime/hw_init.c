/* Merged Pure-C TU: main/musyx/runtime/hw_init (50 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "musyx_types.h"

extern volatile s16 voice_slots_left_h;

typedef struct STUDIO_IN_RS {
    u16 dur_ms;
    u16 delay_ms[8];
    u8 level[8];
    u8 count;
    u8 mix_level;
    u8 coeffs_on;
    u8 pad_1d;
    u16 coeff[4];
} STUDIO_IN_RS;
typedef struct STUDIO_OBJ_RS {
    u32 buf_base;
    u32 num_samples;
    u16 count;
    u16 mix_level_q8;
    u32 delays[8];
    u16 level_q8[8];
    u32 pad_3c;
    u16 coeff[4];
} STUDIO_OBJ_RS;
typedef struct HW_VOICE_RS {
    u8 active;
    u8 pad_01[0x5F];
    u8 channel;
    u8 breakFlag;
    u8 pad_62[6];
} HW_VOICE_RS;
typedef struct HW_VOICE_RS_u5 {
    u8 active;
    u8 keyOn;
    u16 flags;
    u16 pitch;
    u16 pad_06;
    f64 pos;
    u32 curOff;
    u32 startOff;
    s16 old[4];
    u16 atime;
    u16 dtime;
    f32 slevel;
    u16 rtime;
    u16 pad_2A;
    u32 addr;
    u32 length;
    u32 loopStart;
    u32 loopLength;
    u32 loopMode;
    s16 new[4];
    u16 envTime;
    u16 pad_4A;
    f32 curLevel;
    u32 envPos;
    f32 envTarget;
    f32 envStart;
    u8 envState;
    u8 compType;
    u8 pad_5E[10];
} HW_VOICE_RS_u5;
typedef struct HW_VOICE_RS_u6 {
    u8 active;
    u8 keyOn;
    u16 flags;
    u16 pitch;
    u16 pad_06;
    f64 pos;
    u32 curOff;
    u32 startOff;
    s16 old[4];
    u16 atime;
    u16 dtime;
    f32 slevel;
    u16 rtime;
    u16 pad_2A;
    u32 addr;
    u32 length;
    u32 loopStart;
    u32 loopLength;
    u32 loopMode;
    u8 pad_40[0x28];
} HW_VOICE_RS_u6;
typedef struct VoiceRtSampleEntry {
    u32 flags;
    u32 sample_key;
    u32 buf_addr;
} VoiceRtSampleEntry;
typedef struct HwStreamBlkNode {
    F5Ptr32 next;
    F5Ptr32 prev;
} HwStreamBlkNode;
typedef struct VOICE_RT_RS {
    u32 len;
    u32 src;
    u32 dst;
} VOICE_RT_RS;
typedef struct HW_VOICE_RS_u12 {
    u8 active;
    u8 keyOn;
    u16 flags;
    u16 pitch;
    u16 pad_06;
    f64 pos;
    u32 curOff;
    u32 startOff;
    s16 old[4];
    u16 atime;
    u16 dtime;
    f32 slevel;
    u16 rtime;
    u16 pad_2A;
    u32 addr;
    u32 length;
    u32 loopStart;
    u32 loopLength;
    u32 loopMode;
    s16 new[4];
    u16 envTime;
    u16 pad_4A;
    f32 curLevel;
    u32 envPos;
    f32 envTarget;
    f32 envStart;
    u8 envState;
    u8 compType;
    u8 pad_5E[2];
    u8 channel;
    u8 breakFlag;
    u8 pad_62[6];
} HW_VOICE_RS_u12;
typedef struct VOICE_SUB_RS {
    s32 vol[4];
    s32 delta[4];
    u16 pos_frac;
    u16 pitch;
    u32 src0_addr;
    u32 src0_seg2_addr;
    u16 src0_len;
    u16 src0_seg2_len;
    u32 src1_addr;
    u32 src1_seg2_addr;
    u16 src1_len;
    u16 src1_seg2_len;
    u8 src0_seg_cnt;
    u8 src1_seg_cnt;
    u8 src0_lo;
    u8 src1_lo;
    union {
        u32 samp_addr;
        struct {
            u16 pad_len0;
            u16 pad_len1;
        } s;
    } samp_u;
    u32 studio_buf;
    u16 seg_end0;
    u16 seg_end1;
    u16 phase_step;
    u16 loop_off;
} VOICE_SUB_RS;
typedef struct VOICE_REC_RS {
    u16 cnt;
    u16 seal_idx;
    u32 mask;
    u32 mix_buf;
    u32 studio_obj;
    VOICE_SUB_RS sub[32];
} VOICE_REC_RS;
typedef struct VOICE_SUB_RS_u13 {
    u8 pad_00[0x2C];
    u16 src0_len;
    u8 pad_2E[0x16];
    u32 out_buf;
    u8 pad_48[8];
} VOICE_SUB_RS_u13;
typedef struct VOICE_REC_RS_u13 {
    u16 cnt;
    u16 seal_idx;
    u32 mask;
    u32 mix_buf;
    u32 studio_obj;
    VOICE_SUB_RS_u13 sub[32];
} VOICE_REC_RS_u13;
typedef struct STUDIO_OBJ_RS_u13 {
    u32 buf_base;
    u32 num_samples;
} STUDIO_OBJ_RS_u13;
typedef struct HW_VOICE_RS_u14 {
    u8 active;
    u8 keyOn;
    u16 flags;
    u16 pitch;
    u16 pad_06;
    f64 pos;
    u32 curOff;
    u32 startOff;
    u8 pad_18[0x50];
} HW_VOICE_RS_u14;
typedef struct SynthInfoRS {
    u32 mixFrq; u8 initialized; u8 studioNum; u8 pad_06[0x100]; u8 name[32];
} SynthInfoRS;
typedef struct HW_VOICE_RS_u20 {
    u8 active;
    u8 keyOn;
    u16 flags;
    u16 pitch;
    u16 pad_06;
    f64 pos;
    u32 curOff;
    u32 startOff;
    s16 old[4];
    u16 atime;
    u16 dtime;
    f32 slevel;
    u16 rtime;
    u16 pad_2A;
    u32 addr;
    u32 length;
    u32 loopStart;
    u32 loopLength;
    u32 loopMode;
    s16 new[4];
    u16 envTime;
    u16 pad_4A;
    f32 curLevel;
    u32 envPos;
    f32 envTarget;
    f32 envStart;
    u8 envState;
    u8 compType;
    u8 pad_5E[10];
} HW_VOICE_RS_u20;
typedef struct SAMPLE_INFO_RS {
    u32 info;
    u32 addr;
    u32 offset;
    u32 length;
    u32 loop;
    u32 loopLength;
    u8 compType;
    u8 pad[7];
} SAMPLE_INFO_RS;
typedef struct HW_VOICE_RS_u29 {
    u8 active;
    u8 keyOn;
    u8 pad_02[0x1E];
    u16 atime;
    u16 dtime;
    f32 slevel;
    u16 rtime;
    u8 pad_2A[0x1E];
    u16 envTime;
    u16 pad_4A;
    f32 curLevel;
    u32 envPos;
    f32 envTarget;
    f32 envStart;
    u8 envState;
    u8 pad_5D[4];
    u8 breakFlag;
    u8 pad_62[6];
} HW_VOICE_RS_u29;
typedef struct HW_VOICE_RS_u30 {
    u8 active;
    u8 keyOn;
    u8 pad_02[0x1E];
    u16 atime;
    u16 dtime;
    f32 slevel;
    u16 rtime;
    u8 pad_2A[0x3E];
} HW_VOICE_RS_u30;
typedef struct HW_VOICE_RS_u36 {
    u8 active;
    u8 keyOn;
    u8 pad_02[0x5F];
    u8 breakFlag;
    u8 pad_62[6];
} HW_VOICE_RS_u36;
typedef struct HW_VOICE_RS_u37 {
    u8 active;
    u8 keyOn;
    u8 pad_02[0x1E];
    u16 atime;
    u16 dtime;
    f32 slevel;
    u16 rtime;
    u8 pad_2A[0x1E];
    u16 envTime;
    u16 pad_4A;
    f32 curLevel;
    u32 envPos;
    f32 envTarget;
    f32 envStart;
    u8 envState;
    u8 pad_5D[4];
    u8 breakFlag;
    u8 pad_62[6];
} HW_VOICE_RS_u37;

typedef struct SAL_HOOKS_RS {
    F5Ptr32 startTask;
    F5Ptr32 waitTask;
    F5Ptr32 registerMixer;
    F5Ptr32 frameCb;
    u32 dmaCb;
    F5Ptr32 transAddr;
    F5Ptr32 mallocFn;
    F5Ptr32 freeFn;
} SAL_HOOKS_RS;

extern u8 audio_voice_count_is_24_flag;
extern u32 msx_daem_frq;
extern u16 audio_voice_count_h;
extern u32 global_alloc_fptr_w;
extern volatile u8 msx_hw_ai_buf_idx;
extern u8 msx_daem_mq[];
extern u8 msx_hw_ai_paused;
extern u32 msx_hw_studio_base;
extern u16 voice_obj_count_h;
extern u32 msx_hw_obj_tbl;
extern u8 salFrame;
extern u16 per_tick_audio_budget_h;
extern SAL_HOOKS_RS msx_hw_hooks;
extern u32 voice_rec_src_tbl_pp[2];
extern u16 msx_hw_cnt_tab[2];
extern u32 mixer_scratch_pp;
extern u16 msx_hw_sample_cache_num;
extern u32 msx_hw_sample_cache_bytes;
extern u32 voice_rt_tbl_pp;
extern u8 msx_hw_rsp_done_msgq[];
extern u8 msx_hw_rsp_done_msgq_buf[];
extern volatile u8 msx_hw_rsp_busy;
extern u16 hw_caches_table[];
extern u16 *active_ctr_ptr_pp;
extern OSTASK_N64 msx_hw_ostask;
extern u8 gspF5Rogue_ucode_start[];
extern u8 asys_Sample[];
extern u8 aspF5MusyxTextStart[];
extern u8 msx_hw_ucode_data[];
extern u8 msx_hw_task_started;
extern u32 audio_blk_tbl_pp;
extern u32 audio_blk_buf_pp;
extern u32 audio_node_list_head_pp;
extern u32 audio_node_alloc_cursor_pp;
extern u32 msx_smp_latch;
extern u8 audio_voice_count_is_24_flag;
extern u32 msx_daem_frq;
extern u16 audio_voice_count_h;
extern u32 global_alloc_fptr_w;
extern u32 audio_voice_dma_buffer_ptrs[24];
extern volatile u8 msx_hw_ai_buf_idx;
extern u8 msx_daem_mq[];
extern u8 msx_hw_ai_paused;
extern u8 msx_daem_msg;
extern u8 msx_daem_mq_buf[0x10];
extern u32 audiod_tcb_spbase_w;
extern u8 msx_daem_tcb[0x1C0];
extern u16 msx_hw_sample_cache_num;
extern u8 msx_hw_rsp_done_msgq[];
extern u8 msx_hw_rsp_done_msgq_buf[];
extern volatile u8 msx_hw_rsp_busy;
extern u16 hw_caches_table[];
extern u32 audio_blk_tbl_pp;
extern u32 audio_blk_buf_pp;
extern u32 msx_smp_latch;
extern u32 audio_sample_cache_block_ptr;
extern u32 voice_rt_walk_ptr_w;
extern u16 voice_rec_count_h;
extern u32 msx_strm_blk_buf;
extern u32 msx_strm_blk_tbl;
extern u32 ctrl_blk_free_head_pp;
extern u32 ctrl_blk_free_tail_pp;
extern u32 ctrl_blk_alloc_cursor_pp;
extern s32 msx_hw_hooks_dmaCb;
extern u32 msx_hw_studio_bases[4];
extern u32 msx_hw_studio_sample_pos[4];
extern u32 msx_hw_studio_bufs[4];
extern u32 voice_rate_factor_h;
extern u32 msx_hw_studio_lens[4];
extern u32 msx_hw_cur_buf_ptr;
extern u32 msx_hw_cur_buf_aligned;
extern u32 mixer_pre_update_cb_pp;
extern u32 mixer_post_update_cb_pp;
extern u8 g_musyx_snd_active;
extern u16 mix_stopped_sentinel_h;
extern u32 voice_disp_countdown_w;
extern u32 voice_cycle_count_w;
extern u32 hw_yield_ptr_value;
extern u32 msx_hw_studio_len;
extern u32 mix_tscale_num_raw;
extern SynthInfoRS msx_synth_info_block;
extern u8 msx_daem_msg;
extern u8 msx_daem_mq_buf[];
extern u32 audiod_tcb_spbase_w;
extern u8 msx_daem_tcb[];
extern s32 hwIrqLevel;
extern s32 global_crit_section_mutex;
extern s32 global_crit_section_mutex_buf;
extern s32 msx_hw_hooks_freeFn;
extern u32 obj_rec_tbl_pp;
extern s32 hwIrqLevel;
extern s32 global_crit_section_mutex;
extern SYNTH_INFO_N64 synth_global_info_block;
extern u8 sndActive;
extern s32 msx_hw_hooks_transAddr;
extern s32 msx_hw_hooks_transAddr;

extern void bzero(void *, s32);
extern void osWritebackDCache(void *, s32);
extern void osAiSetNextBuffer(void *, s32);
extern f64 hwTruncF64(f64);
extern void osInvalDCache(void *, s32);
extern void mem_zero_dcache(void *, s32);
extern void osSetEventMesg(u32, void *, void *);
extern void osCreateThread(void *, s32, DAEMON_FN_N64, void *, void *, s32);
extern void osStartThread(void *);
extern void os_inval_dcache(void *, s32);
extern u32 dcache_create_dirty_range(u32, u32);
extern f32 hwPitchLookup(s32);
void hwDaemonThread(void *arg);
void hwSpawnDaemon(u32 *frq);
void hwFetchStreamSegments(STREAM_SPLIT_OUT *out, u32 req_start, u32 req_len, u32 seg_tag);
void hwTickSampleCache(void);
void hwWaitRspDone(void);
void hwStartSampleDma(void);
void hwResetDmaQueue(void);
extern u32 msx_hw_ucode(u32, u32);
extern s32 __osDisableInt(void);
extern void __osRestoreInt(s32);
extern void s3dHandle(void);
extern void seqHandle(void);
extern void synthHandle(void);
extern void hwStreamFlushVoices(void);
extern void hwStreamUpdate(void);
extern u32 osAiSetFrequency(u32);
extern void hwResetVoice(u16 v, u32 z);
extern void hwAddVoiceToStudio(u8, u8);
void hwInitSyncQueue(void);
extern void hwInitMixerBufs(u32 frq);
extern void hwInitStudioRates(u32 frq, u16 *rates);
extern void hwRegisterMixerUpdate(void);
extern s32 hwFreeAllStudios();
extern s32 hwFreeMixerBufs();
extern s32 hwFreeObjTables();
extern s32 hwFrameDone();
extern void hwStopVoice(HW_VOICE_N64 *);
extern int hwActivateVoice();
extern void salCalcVolume(s16 *outL, s16 *outR, u32 vol, u32 pan, u32 span, s16 *outS, u32 auxVol, s16 *outAux);
extern s32 hwRemoveVoiceFromStudio(u8);
extern int hwFreeStudioBuf();
extern s32 msgq_sync_init_pair();
void hwDisableIrq(void);
void hwEnableIrq(void);
void hwIRQEnterCritical(void);
void hwIRQLeaveCritical(void);
void hwExit(void);
void hwSetHooks(SAL_HOOKS_N64 *hooksTablePtr);
s32 hwIsActive(s32 voiceIndex);
void hwRelease(u32 v, u8 flag);
void hwSetADSR(u32 v, ADSR_N64 *_adsr);
void hwKeyOff(int slot_idx);
void hwChangeStudio(u32 voiceIdWord, u8 destStudioByte);
s32 hwTransAddr(s32 sampleAddrWord);
void hwSetActive(void);
void hwInitSampleCache(s32 count);
void hwInitStreamCache(u16 count);
void vi_mutex_static_init(void);

void hwDaemonThread(void *arg) {
    extern u32 msx_hw_ai_dma_buf_ptrs[24];
    extern s32 osRecvMesg(void *, void *, s32);

    u8 *msg;
    s32 i;
    u8 done;

    audio_voice_count_h = (audio_voice_count_is_24_flag != 0) ? 24 : 16;
    if (msx_daem_frq < 0x5623) {
        audio_voice_count_h >>= 1;
    }
    msx_hw_ai_dma_buf_ptrs[0] = (u32)((void *(*)(u32, u32))global_alloc_fptr_w)(audio_voice_count_h * 0x300, 0x80);
    for (i = 1; i < audio_voice_count_h; ++i) {
        msx_hw_ai_dma_buf_ptrs[i] = msx_hw_ai_dma_buf_ptrs[i - 1] + 0x300;
    }
    bzero((void *)msx_hw_ai_dma_buf_ptrs[0], audio_voice_count_h * 0x300);
    osWritebackDCache((void *)msx_hw_ai_dma_buf_ptrs[0], audio_voice_count_h * 0x300);
    msx_hw_ai_buf_idx = 0;
    osAiSetNextBuffer((void *)msx_hw_ai_dma_buf_ptrs[0], 0x300);
    done = 0;
    while (!done) {
        osRecvMesg(msx_daem_mq, &msg, 1);
        if (msx_hw_ai_paused == 0) {
            switch (*msg) {
            case 1:
                msx_hw_ai_buf_idx = (msx_hw_ai_buf_idx + 1) % audio_voice_count_h;
                osAiSetNextBuffer((void *)msx_hw_ai_dma_buf_ptrs[msx_hw_ai_buf_idx], 0x300);
                break;
            case 0xFF:
                done = 1;
                break;
            }
        }
    }
}

void hwAllocStudioBuf(STUDIO_IN_RS *in) {
    extern u32 msx_hw_studio_pos;
    extern u32 msx_hw_studio_buf;

    if (msx_hw_studio_base != 0) {
        u32 n;
        STUDIO_OBJ_RS *obj;
        u32 i;
        n = (in->dur_ms * msx_daem_frq) / 1000;
        n = (n / 192) * 192 + 192;
        obj = (STUDIO_OBJ_RS *)((void *(*)(u32, u32))global_alloc_fptr_w)(0x48, 0);
        obj->buf_base = msx_hw_studio_base;
        bzero((void *)obj->buf_base, n * 2);
        osWritebackDCache((void *)obj->buf_base, n * 2);
        obj->num_samples = n;
        if (((u32)in << 1) & 1U) { u32 t = n ^ (u32)in; msx_hw_studio_pos = t; }
        obj->mix_level_q8 = in->mix_level << 8;
        obj->count = in->count;
        for (i = 0; i < in->count; ++i) {
            obj->delays[i] = (((msx_daem_frq * in->delay_ms[i]) / 1000) + 3) & 0xFFFC;
            obj->level_q8[i] = in->level[i] << 8;
        }
        if (in->coeffs_on == 1) {
            for (i = 0; i < 4; ++i) {
                obj->coeff[i] = in->coeff[i];
            }
        } else {
            obj->coeff[0] = 0;
            obj->coeff[1] = 0;
            obj->coeff[2] = 0;
            obj->coeff[3] = 0x7FFF;
        }
        osWritebackDCache(obj, 0x48);
        hwDisableIrq();
        msx_hw_studio_pos = 0;
        msx_hw_studio_buf = (u32)obj;
        hwEnableIrq();
    }
}

void hwInitObjTables(u16 count, u32 freq) {
    extern u32 msx_hw_voice_tbl_pp;

    u16 i;

    voice_obj_count_h = count;
    msx_hw_voice_tbl_pp = msx_hw_obj_tbl = (u32)((void *(*)(u32, u32))global_alloc_fptr_w)(voice_obj_count_h * sizeof(HW_VOICE_RS), 0);
    salFrame = 0;
    for (i = 0; i < voice_obj_count_h; i++) {
        ((HW_VOICE_RS *)msx_hw_obj_tbl)[i].active = 0;
        ((HW_VOICE_RS *)msx_hw_obj_tbl)[i].breakFlag = 0;
        ((HW_VOICE_RS *)msx_hw_obj_tbl)[i].channel = 0xFF;
    }
    if (audio_voice_count_is_24_flag == 0) {
        per_tick_audio_budget_h = (u16)((((f32)freq / 50.0f) / 192.0f) * 1.2f) + 1;
    } else {
        per_tick_audio_budget_h = (u16)((((f32)freq / 25.0f) / 192.0f) * 1.2f) + 1;
    }
    voice_rec_src_tbl_pp[0] = (u32)SAL_MALLOC(msx_hw_hooks, per_tick_audio_budget_h * 0xA10, 0);
    voice_rec_src_tbl_pp[1] = (u32)SAL_MALLOC(msx_hw_hooks, per_tick_audio_budget_h * 0xA10, 0);
    msx_hw_cnt_tab[1] = 0;
    msx_hw_cnt_tab[0] = 0;
    mixer_scratch_pp = (u32)SAL_MALLOC(msx_hw_hooks, 0x298, 0);
    bzero((void *)mixer_scratch_pp, 0x298);
    osWritebackDCache((void *)mixer_scratch_pp, 0x298);
}

void hwInitCaches(u16 unit_scale, u32 norm_input, u8 table_idx) {
    extern void osCreateMesgQueue(void *, void *, s32);

    if (audio_voice_count_is_24_flag == 0) {
        msx_hw_sample_cache_num = unit_scale * ((u16)(u32)((((f32)norm_input / 50.0f) * 1.2f) / 192.0f) + 1);
    } else {
        msx_hw_sample_cache_num = unit_scale * ((u16)(u32)((((f32)norm_input / 25.0f) * 1.2f) / 192.0f) + 1);
    }
    msx_hw_sample_cache_bytes = 0x310;
    msx_hw_sample_cache_bytes = (u32)((f32)(msx_hw_sample_cache_num * msx_hw_sample_cache_bytes) * 0.9f);
    msx_hw_sample_cache_bytes = ((((msx_hw_sample_cache_bytes + 0x3F) >> 6) * 40) + 0xF) & 0xFFF0;
    voice_rt_tbl_pp = (u32)((void *(*)(u32, u32))global_alloc_fptr_w)(msx_hw_sample_cache_num * 0x18, 0);
    osCreateMesgQueue(msx_hw_rsp_done_msgq, msx_hw_rsp_done_msgq_buf, 1);
    msx_hw_rsp_busy = 0;
    hwInitSampleCache(msx_hw_sample_cache_num);
    hwInitStreamCache(hw_caches_table[table_idx] * unit_scale);
}

void hwStartRSPTask(void) {
    extern void *voice_rec_tbl_pp;

    u16 cnt = *active_ctr_ptr_pp;
    void *tbl = voice_rec_tbl_pp;
    if (cnt != 0) {
        msx_hw_ostask.type = 2;
        msx_hw_ostask.flags = 0;
        msx_hw_ostask.ucode_boot = (u32)gspF5Rogue_ucode_start;
        msx_hw_ostask.ucode_boot_size = (u32)(asys_Sample - gspF5Rogue_ucode_start);
        msx_hw_ostask.ucode = (u32)aspF5MusyxTextStart;
        msx_hw_ostask.ucode_size = 0x1000;
        msx_hw_ostask.ucode_data = (u32)msx_hw_ucode_data;
        msx_hw_ostask.ucode_data_size = 0x800;
        msx_hw_ostask.data_ptr = (u32)tbl;
        msx_hw_ostask.data_size = cnt;
        osWritebackDCache(tbl, cnt * 2576);
        SAL_START_TASK(msx_hw_hooks, &msx_hw_ostask);
        msx_hw_task_started = 1;
    }
}

void hwStepVoiceAdsr(HW_VOICE_RS_u5 *v, u16 samples, u8 *activeOut) {
    u32 step = (((u32)samples * 32000) / msx_daem_frq) << 11;
    f32 t;

    if (v->keyOn == 0 && v->envState != 3) {
        v->envState = 3;
        v->envTarget = 0.0f;
        v->envPos = 0;
        v->envStart = v->curLevel;
        v->envTime = v->rtime;
    } else if ((u16)(v->envPos >> 16) >= v->envTime) {
        switch (v->envState) {
        case HW_ADSR_ATTACK:
            v->envState = 1;
            v->envPos = 0;
            v->envStart = 1.0f;
            v->envTarget = v->slevel;
            v->envTime = v->dtime;
            break;
        case HW_ADSR_DECAY:
            v->envState = 2;
            v->envStart = v->slevel;
            v->envTarget = v->slevel;
            v->curLevel = v->slevel;
            return;
        case HW_ADSR_RELEASE:
            *activeOut = 0;
            v->curLevel = 0.0f;
            return;
        }
    }
    if (v->envTime != 0) {
        t = (f32)v->envPos / ((f32)v->envTime * 65536.0f);
    } else {
        t = 1.0f;
    }
    v->curLevel = (v->envTarget - v->envStart) * t + v->envStart;
    v->envPos += step;
}

void hwAdvanceVoicePos(HW_VOICE_RS_u6 *v, u16 step) {
    f64 adv = (f64)(v->pitch * step) * 0.000244140625;

    if (v->loopLength != 0 && (v->keyOn != 0 || v->loopMode == 0)) {
        if ((f64)(v->loopStart + v->loopLength) >= hwTruncF64(v->pos)) {
            f64 end = (f64)(v->loopStart + v->loopLength);
            f64 pos = v->pos;
            if (pos + adv < end) {
                v->pos = pos + adv;
                return;
            }
            adv -= end - pos;
            adv -= hwTruncF64(adv / (f64)v->loopLength) * (f64)v->loopLength;
            v->pos = (f64)v->loopStart + adv;
            return;
        }
    }
    if (v->pos + adv >= (f64)v->length) {
        v->pos = (f64)(v->length - 1);
    } else {
        v->pos += adv;
    }
}

void hwInitSampleCache(s32 count) {
    s32 i;
    audio_blk_tbl_pp = (u32)SAL_MALLOC(msx_hw_hooks, count * sizeof(SAMPLE_BLK_N64), 0);
    audio_blk_buf_pp = (u32)SAL_MALLOC(msx_hw_hooks, count * 0x100, 0);
    osInvalDCache((u8 *)audio_blk_buf_pp, count * 0x100);
    audio_node_list_head_pp = 0;
    audio_node_alloc_cursor_pp = audio_blk_tbl_pp;
    ((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[0].buf = (F5Ptr32)audio_blk_buf_pp;
    ((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[0].prev = (F5Ptr32)0;
    for (i = 1; i < count; ++i) {
        ((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[i].prev = (F5Ptr32)&((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[i - 1];
        ((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[i - 1].next = (F5Ptr32)&((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[i];
        ((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[i].buf = (F5Ptr32)((u8 *)audio_blk_buf_pp + i * 0x100);
    }
    msx_smp_latch = 0;
    ((SAMPLE_BLK_N64 *)audio_blk_tbl_pp)[i - 1].next = (F5Ptr32)0;
}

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

void hwInitStreamCache(u16 count) {
  s32 i;
  msx_strm_blk_buf = (u32)SAL_MALLOC(msx_hw_hooks, count * 0x600, 0);
  os_inval_dcache((u8 *)msx_strm_blk_buf, count * 0x600);
  msx_strm_blk_tbl = (u32)SAL_MALLOC(msx_hw_hooks, count * sizeof(STREAM_BLK_N64), 0);
  ctrl_blk_free_head_pp = 0;
  ctrl_blk_free_tail_pp = 0;
  ctrl_blk_alloc_cursor_pp = (u32)(msx_strm_blk_tbl);
  ((STREAM_BLK_N64 *)msx_strm_blk_tbl)[0].prev_u.prev_h = (u32)NULL;
  ((STREAM_BLK_N64 *)msx_strm_blk_tbl)[0].buf = (F5Ptr32)msx_strm_blk_buf;
  for (i = 1; i < count; ++i) {
    ((STREAM_BLK_N64 *)msx_strm_blk_tbl)[i - 1].next_u.next_h = (u32)(&((STREAM_BLK_N64 *)msx_strm_blk_tbl)[i]);
    ((STREAM_BLK_N64 *)msx_strm_blk_tbl)[i].prev_u.prev_h = (u32)(&((STREAM_BLK_N64 *)msx_strm_blk_tbl)[i - 1]);
    ((STREAM_BLK_N64 *)msx_strm_blk_tbl)[i].buf = (F5Ptr32)(msx_strm_blk_buf + i * 0x600);
  }
  ((STREAM_BLK_N64 *)msx_strm_blk_tbl)[i - 1].next_u.next_h = (u32)NULL;
}

HwStreamBlkNode *hwAllocStreamBlock(u32 arg0) {
    HwStreamBlkNode *blk;
    if (ctrl_blk_alloc_cursor_pp != 0) {
        blk = (HwStreamBlkNode *)ctrl_blk_alloc_cursor_pp;
        ctrl_blk_alloc_cursor_pp = (u32)blk->next;
        if (ctrl_blk_alloc_cursor_pp != 0) {
            ((HwStreamBlkNode *)ctrl_blk_alloc_cursor_pp)->prev = (F5Ptr32)0;
        }
        if (ctrl_blk_free_tail_pp == 0) {
            blk->next = (F5Ptr32)ctrl_blk_free_head_pp;
            if (ctrl_blk_free_head_pp != 0) {
                ((HwStreamBlkNode *)ctrl_blk_free_head_pp)->prev = (F5Ptr32)(u32)blk;
            }
            ctrl_blk_free_head_pp = (u32)blk;
            ctrl_blk_free_tail_pp = (u32)blk;
        } else {
            blk->next = (F5Ptr32)0;
            blk->prev = (F5Ptr32)ctrl_blk_free_tail_pp;
            ((HwStreamBlkNode *)ctrl_blk_free_tail_pp)->next = (F5Ptr32)(u32)blk;
            ctrl_blk_free_tail_pp = (u32)blk;
        }
        return blk;
    } else {
        HwStreamBlkNode *next;
        HwStreamBlkNode *tail;
        blk = (HwStreamBlkNode *)ctrl_blk_free_head_pp;
        F5_PTR(HwStreamBlkNode, blk->next)->prev = (F5Ptr32)0;
        next = F5_PTR(HwStreamBlkNode, blk->next);
        tail = (HwStreamBlkNode *)ctrl_blk_free_tail_pp;
        ctrl_blk_free_tail_pp = (u32)blk;
        tail->next = (F5Ptr32)(u32)blk;
        blk->prev = (F5Ptr32)(u32)tail;
        blk->next = (F5Ptr32)0;
        ctrl_blk_free_head_pp = (u32)next;
        return blk;
    }
}

void hwFetchStreamSegments(STREAM_SPLIT_OUT *out, u32 req_start, u32 req_len, u32 seg_tag) {
    u32 ptrs[2];
    u32 lens[2];
    u32 starts[2];
    u16 cnt;
    STREAM_BLK_N64 *blk;
    STREAM_BLK_N64 *prev_blk;
    u32 req_end;
    u32 min_start;
    u32 page_off;

    cnt = 0;
    req_end = req_start + req_len;
    min_start = req_start - 0x600;
    blk = (STREAM_BLK_N64 *)ctrl_blk_free_tail_pp;
    while (blk != 0) {
        prev_blk = F5_PTR(struct STREAM_BLK_N64, blk->prev_u.prev_h);
        if (blk->tag == seg_tag && blk->start < req_end && blk->start > min_start) {
            if (blk->len != 0x600 && blk->start + blk->len < req_start + req_len) {
                u32 add_len = req_start + req_len;
                if (add_len >= blk->start + 0x600) {
                    add_len = 0x600 - blk->len;
                } else {
                    add_len = ((add_len - (blk->start + blk->len)) + 0xFF) & ~0xFF;
                }
                voice_rt_walk_ptr_w += 0xC;
                audio_sample_cache_block_ptr = msx_hw_ucode(audio_sample_cache_block_ptr, voice_rt_walk_ptr_w);
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h].src = blk->start + blk->len;
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h].len = add_len;
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h++].dst = (u32)blk->buf + blk->len;
                blk->len += add_len;
            }
            if ((void *)blk != (void *)ctrl_blk_free_tail_pp) {
                if (F5_PTR(struct STREAM_BLK_N64, blk->next_u.next_h) != 0) {
                    F5_PTR(struct STREAM_BLK_N64, blk->next_u.next_h)->prev_u.prev_h = blk->prev_u.prev_h;
                }
                if (F5_PTR(struct STREAM_BLK_N64, blk->prev_u.prev_h) != 0) {
                    F5_PTR(struct STREAM_BLK_N64, blk->prev_u.prev_h)->next_u.next_h = (F5Ptr32)blk->next_u.next_h;
                } else {
                    ctrl_blk_free_head_pp = blk->next_u.next_h;
                }
                {
                    STREAM_BLK_N64 *tail = (STREAM_BLK_N64 *)ctrl_blk_free_tail_pp;
                    ctrl_blk_free_tail_pp = (u32)blk;
                    tail->next_u.next = (F5Ptr32)(u32)blk;
                    blk->prev_u.prev_h = (u32)tail;
                    blk->next_u.next_h = (F5Ptr32)0;
                }
            }
            if (req_start < blk->start) {
                u32 got;
                ptrs[cnt] = (u32)blk->buf;
                starts[cnt] = blk->start;
                got = req_len - (blk->start - req_start);
                req_len -= got;
                lens[cnt] = got;
                cnt++;
            } else if (req_start + req_len <= blk->start + blk->len) {
                ptrs[cnt] = (u32)blk->buf + (req_start - blk->start);
                starts[cnt] = req_start;
                lens[cnt] = req_len;
                cnt++;
                req_len = 0;
                break;
            } else {
                ptrs[cnt] = (u32)blk->buf + (req_start - blk->start);
                starts[cnt] = req_start;
                lens[cnt] = (blk->start + blk->len) - req_start;
                req_len -= lens[cnt];
                req_start = blk->start + blk->len;
                cnt++;
            }
        }
        blk = prev_blk;
    }
    if (req_len != 0) {
        page_off = (req_start - seg_tag) % 0x600;
        do {
            blk = hwAllocStreamBlock(seg_tag);
            blk->tag = seg_tag;
            blk->start = req_start - page_off;
            if (req_len + page_off >= 0x601) {
                blk->len = 0x600;
                voice_rt_walk_ptr_w += 0xC;
                audio_sample_cache_block_ptr = msx_hw_ucode(audio_sample_cache_block_ptr, voice_rt_walk_ptr_w);
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h].src = blk->start;
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h].len = 0x600;
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h++].dst = (u32)blk->buf;
                ptrs[cnt] = (u32)blk->buf + page_off;
                starts[cnt] = blk->start + page_off;
                lens[cnt] = 0x600 - page_off;
                cnt++;
                {
                    u32 d = page_off - 0x600;
                    req_len = req_len - (0x600 - page_off);
                    req_start -= d;
                }
            } else {
                blk->len = (req_len + page_off + 0xFF) & ~0xFF;
                voice_rt_walk_ptr_w += 0xC;
                audio_sample_cache_block_ptr = msx_hw_ucode(audio_sample_cache_block_ptr, voice_rt_walk_ptr_w);
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h].src = blk->start;
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h].len = blk->len;
                ((VOICE_RT_RS *)voice_rt_tbl_pp)[voice_rec_count_h++].dst = (u32)blk->buf;
                ptrs[cnt] = (u32)blk->buf + page_off;
                starts[cnt] = blk->start + page_off;
                lens[cnt] = req_len;
                cnt++;
                req_len = 0;
            }
            page_off = 0;
        } while (req_len != 0);
    }
    if (cnt == 1) {
        out->ptrs[0] = ptrs[0];
        out->lens[0] = lens[0];
        out->lens[1] = 0;
    } else {
        if (starts[0] < starts[1]) {
            out->ptrs[0] = ptrs[0];
            out->ptrs[1] = ptrs[1];
            out->lens[0] = lens[0];
            out->lens[1] = lens[1];
        } else {
            out->ptrs[0] = ptrs[1];
            out->ptrs[1] = ptrs[0];
            out->lens[0] = lens[1];
            out->lens[1] = lens[0];
        }
    }
}

void hwBuildVoiceSubRec(HW_VOICE_RS_u12 *hv, u16 offset, u8 ch) {
    extern u32 voice_rec_tbl_pp;

    u32 src[2];
    u32 len[2];
    u32 padLen[2];
    u8 active;
    u32 posInt;
    u32 smpCount;
    u32 loopEnd;
    s32 s18;
    u32 s19;
    u16 src1_lo;
    u16 src2_lo;
    VOICE_SUB_RS *sub;

    sub = &((VOICE_REC_RS *)voice_rec_tbl_pp)[*active_ctr_ptr_pp].sub[((VOICE_REC_RS *)voice_rec_tbl_pp)[*active_ctr_ptr_pp].cnt];
    msx_hw_cur_buf_ptr += 0x50;
    msx_hw_cur_buf_aligned = msx_hw_ucode(msx_hw_cur_buf_aligned, msx_hw_cur_buf_ptr);

    smpCount = ((u32)hv->pitch * 0xC0U + 0xFFFU) >> 12;
    smpCount += 6;
    posInt = (u32)hwTruncF64(hv->pos);
    loopEnd = hv->loopStart + hv->loopLength;
    active = 2;
    if (hv->loopLength != 0 && (hv->keyOn != 0 || hv->loopMode == 0) && posInt <= loopEnd) {
        if (posInt + smpCount > loopEnd) {
            if (posInt <= hv->loopStart) {
                src[0] = posInt;
                len[0] = (hv->loopStart - posInt) + hv->loopLength;
                len[1] = 0;
                s19 = 0;
                s18 = hv->loopStart - posInt;
            } else {
                u32 rem = loopEnd - posInt;
                u32 need = smpCount - rem;
                u32 ls = hv->loopStart;
                if (hv->loopLength < need || need >= posInt - ls) {
                    s19 = posInt - ls;
                    src[0] = ls;
                    len[0] = hv->loopLength;
                    len[1] = 0;
                    s18 = 0;
                } else {
                    src[0] = posInt;
                    len[0] = rem;
                    src[1] = hv->loopStart;
                    len[1] = need - 6;
                    s19 = 0;
                    s18 = 0;
                }
            }
        } else {
            s19 = 0;
            s18 = -1;
            src[0] = posInt;
            len[0] = smpCount - 6;
            len[1] = 0;
        }
    } else if (posInt + smpCount >= hv->length) {
        src[0] = posInt;
        len[0] = (hv->length - posInt) + 0x20;
        len[1] = 0;
        s19 = 0;
        s18 = -2;
        active = 0;
    } else {
        s19 = 0;
        s18 = -1;
        src[0] = posInt;
        len[0] = smpCount - 6;
        len[1] = 0;
    }
    padLen[0] = len[0] + 6;
    if (len[1] != 0) {
        padLen[1] = len[1] + 6;
    }
    if (hv->flags & 1) {
        switch (hv->compType) {
        case SND_COMP_ADPCM:
            if (len[1] != 0) {
                src2_lo = (u8)(src[1] & 0x3F);
                hwFetchStreamSegments(&sub->src1_addr, (u8 *)hv->addr + ((src[1] >> 6) * 0x28 + 0x100), ((((padLen[1] + (src2_lo & 0x1F) + 0x1F) >> 5) + (src2_lo >> 5) + 1) >> 1) * 0x28, (u8 *)hv->addr + 0x100);
                sub->src1_lo = src2_lo;
                src2_lo &= 0x1F;
                sub->src1_seg_cnt = (padLen[1] + src2_lo + 0x1F) >> 5;
            } else {
                sub->src1_addr = 0;
                sub->src1_seg_cnt = 0;
            }
            src1_lo = (u8)(src[0] & 0x3F);
            hwFetchStreamSegments(&sub->src0_addr, (u8 *)hv->addr + ((src[0] >> 6) * 0x28 + 0x100), ((((padLen[0] + (src1_lo & 0x1F) + 0x1F) >> 5) + (src1_lo >> 5) + 1) >> 1) * 0x28, (u8 *)hv->addr + 0x100);
            sub->samp_u.samp_addr = hwAllocSampleBlock((u8 *)hv->addr);
            goto lbl_case3_tail;
        case SND_COMP_PCM16:
            if (len[1] != 0) {
                src2_lo = (u8)(src[1] & 3);
                hwFetchStreamSegments(&sub->src1_addr, (u8 *)hv->addr + ((src[1] & 0xFFFC) << 1), ((src2_lo + padLen[1] + 3) & 0xFFFC) << 1, (u8 *)hv->addr);
                sub->samp_u.s.pad_len1 = padLen[1];
                sub->src1_lo = src2_lo;
            } else {
                sub->src1_addr = 0;
                sub->samp_u.s.pad_len1 = 0;
            }
            src1_lo = (u8)(src[0] & 3);
            hwFetchStreamSegments(&sub->src0_addr, (u8 *)hv->addr + ((src[0] & 0xFFFC) << 1), ((src1_lo + padLen[0] + 3) & 0xFFFC) << 1, (u8 *)hv->addr);
            goto lbl_case0_tail;
        }
    } else {
        switch (hv->compType) {
        case SND_COMP_ADPCM:
            if (len[1] != 0) {
                u32 sz;
                src2_lo = (u8)(src[1] & 0x3F);
                sub->src1_addr = (u32)((u8 *)hv->addr + ((src[1] >> 6) * 0x28 + 0x100));
                sz = ((((padLen[1] + (src2_lo & 0x1F) + 0x1F) >> 5) + (src2_lo >> 5) + 1) >> 1) * 0x28;
                sub->src1_seg2_len = 0;
                sub->src1_lo = src2_lo;
                sub->src1_len = sz;
                src2_lo &= 0x1F;
                sub->src1_seg_cnt = (padLen[1] + src2_lo + 0x1F) >> 5;
            } else {
                sub->src1_addr = 0;
                sub->src1_seg_cnt = 0;
            }
            {
                u32 sz;
                src1_lo = (u8)(src[0] & 0x3F);
                sub->src0_addr = (u32)((u8 *)hv->addr + ((src[0] >> 6) * 0x28 + 0x100));
                sz = ((((padLen[0] + (src1_lo & 0x1F) + 0x1F) >> 5) + (src1_lo >> 5) + 1) >> 1) * 0x28;
                sub->src0_seg2_len = 0;
                sub->src0_len = sz;
                sub->samp_u.samp_addr = hv->addr;
            }
        lbl_case3_tail:
            sub->src0_lo = src1_lo;
            src1_lo &= 0x1F;
            sub->src0_seg_cnt = (padLen[0] + src1_lo + 0x1F) >> 5;
            break;
        case SND_COMP_PCM16:
            if (len[1] != 0) {
                u32 sz;
                src2_lo = (u8)(src[1] & 3);
                sub->src1_addr = (u32)((u8 *)hv->addr + ((src[1] & 0xFFFC) << 1));
                sz = ((src2_lo + padLen[1] + 3) & 0xFFFC) << 1;
                sub->src1_seg2_len = 0;
                sub->src1_len = sz;
                sub->samp_u.s.pad_len1 = padLen[1];
                sub->src1_lo = src2_lo;
            } else {
                sub->src1_addr = 0;
                sub->samp_u.s.pad_len1 = 0;
            }
            {
                u32 sz;
                src1_lo = (u8)(src[0] & 3);
                sub->src0_addr = (u32)((u8 *)hv->addr + ((src[0] & 0xFFFC) << 1));
                sz = ((src1_lo + padLen[0] + 3) & 0xFFFC) << 1;
                sub->src0_seg2_len = 0;
                sub->src0_len = sz;
            }
        lbl_case0_tail:
            {
                u16 h40 = padLen[0];
                sub->src0_seg_cnt = 0;
                sub->src0_lo = src1_lo;
                sub->samp_u.s.pad_len0 = h40;
            }
            break;
        }
    }
    sub->loop_off = s19;
    if (s18 == -1) {
        sub->seg_end0 = 0x4000;
    } else if (s18 == -2) {
        sub->seg_end0 = src1_lo + (u16)len[0];
        sub->seg_end1 = src1_lo + (u16)len[0] - 0x20;
    } else {
        sub->seg_end0 = src1_lo + (u16)len[0];
        if (sub->src1_addr != 0) {
            sub->seg_end1 = (src2_lo + (u16)s18) | 0x8000;
        } else {
            sub->seg_end1 = src1_lo + (u16)s18;
        }
    }
    hv->channel = ch;
    hwStepVoiceAdsr(hv, 0xC0, &active);
    if (hv->active == 1) {
        hv->old[0] = (s16)(hv->new[0] * hv->curLevel);
        sub->vol[0] = hv->old[0] << 16;
        hv->old[1] = (s16)(hv->new[1] * hv->curLevel);
        sub->vol[1] = hv->old[1] << 16;
        hv->old[2] = (s16)(hv->new[2] * hv->curLevel);
        sub->vol[2] = hv->old[2] << 16;
        hv->old[3] = (s16)(hv->new[3] * hv->curLevel);
        sub->vol[3] = hv->old[3] << 16;
        sub->delta[3] = 0;
        sub->delta[2] = 0;
        sub->delta[1] = 0;
        sub->delta[0] = 0;
    } else {
        sub->vol[0] = hv->old[0] << 16;
        sub->vol[1] = hv->old[1] << 16;
        sub->vol[2] = hv->old[2] << 16;
        sub->vol[3] = hv->old[3] << 16;
        hv->old[0] = (s16)(hv->new[0] * hv->curLevel);
        sub->delta[0] = ((hv->old[0] << 16) - sub->vol[0]) / 0xC0;
        hv->old[1] = (s16)(hv->new[1] * hv->curLevel);
        sub->delta[1] = ((hv->old[1] << 16) - sub->vol[1]) / 0xC0;
        hv->old[2] = (s16)(hv->new[2] * hv->curLevel);
        sub->delta[2] = ((hv->old[2] << 16) - sub->vol[2]) / 0xC0;
        hv->old[3] = (s16)(hv->new[3] * hv->curLevel);
        sub->delta[3] = ((hv->old[3] << 16) - sub->vol[3]) / 0xC0;
    }
    sub->pitch = hv->pitch;
    sub->pos_frac = (u16)(u32)((hv->pos - hwTruncF64(hv->pos)) * 65536.0);
    sub->phase_step = (hv->pitch << 4) * padLen[0] + sub->pos_frac;
    sub->studio_buf = 0;
    ((VOICE_REC_RS *)voice_rec_tbl_pp)[*active_ctr_ptr_pp].cnt++;
    hwAdvanceVoicePos(hv, 0xC0);
    hv->active = active;
}

#define CUR (((VOICE_REC_RS_u13 *)voice_rec_tbl_pp)[*active_ctr_ptr_pp])
void hwBuildMixerRecords(u32 outBuf, u16 offset) {
    extern u32 msx_hw_voice_tbl_pp;
    extern u32 voice_rec_tbl_pp;
    extern u32 msx_hw_studio_buf;
    extern s32 msx_hw_studio_pos;

    u16 i;
    u8 ch = 0;
    u32 mask = 0;

    for (i = 0; i < voice_obj_count_h; i++) {
        if (((HW_VOICE_RS *)msx_hw_voice_tbl_pp)[i].breakFlag != 0) {
            ((HW_VOICE_RS *)msx_hw_voice_tbl_pp)[i].breakFlag = 0;
            mask |= 1 << ((HW_VOICE_RS *)msx_hw_voice_tbl_pp)[i].channel;
        }
        if (((HW_VOICE_RS *)msx_hw_voice_tbl_pp)[i].active != 0) {
            hwBuildVoiceSubRec(&((HW_VOICE_RS *)msx_hw_voice_tbl_pp)[i], offset, ch);
            ch++;
        }
    }

    if (CUR.cnt == 0) {
        CUR.sub[0].src0_len = 0;
        CUR.sub[0].out_buf = outBuf;
    } else {
        CUR.sub[CUR.cnt - 1].out_buf = outBuf;
    }
    CUR.mix_buf = mixer_scratch_pp;
    CUR.mask = mask;
    if ((CUR.studio_obj = msx_hw_studio_buf) != 0) {
        CUR.seal_idx = msx_hw_studio_pos / 0xC0;
        msx_hw_studio_pos += 0xC0;
        if (msx_hw_studio_pos == ((STUDIO_OBJ_RS_u13 *)msx_hw_studio_buf)->num_samples) {
            msx_hw_studio_pos = 0;
        }
    }
    (*active_ctr_ptr_pp)++;
    if (*active_ctr_ptr_pp < per_tick_audio_budget_h) {
        msx_hw_cur_buf_aligned = (u32)&CUR.sub[0] & ~0xF;
        msx_hw_cur_buf_ptr = (u32)&CUR.sub[0];
        CUR.cnt = 0;
    }
}

void hwSyncVoicePos(void) {
    extern HW_VOICE_RS_u14 *msx_hw_voice_tbl_pp;

    s32 i;
    for (i = 0; i < voice_obj_count_h; i++) {
        if (msx_hw_voice_tbl_pp[i].active) {
            msx_hw_voice_tbl_pp[i].startOff = msx_hw_voice_tbl_pp[i].curOff;
            msx_hw_voice_tbl_pp[i].curOff = (u32)msx_hw_voice_tbl_pp[i].pos;
        }
    }
}

#define STEP_ONE() \
    u16 idx = pos++; \
    if (g_musyx_snd_active != 0 && --voice_disp_countdown_w == 0) { \
        voice_disp_countdown_w = voice_cycle_count_w; \
        seqHandle(); \
        synthHandle(); \
    } \
    hwBuildMixerRecords(msx_hw_ai_dma_buf_ptrs[idx], off); \
    off += 0xC0; \
    cnt++;
static __inline__ void hwWaitRspDone_rs(void) {
    extern s32 osRecvMesg(void *, void *, s32);
    extern void osYieldThread(void);

    if (msx_hw_rsp_busy != 0) {
        osRecvMesg(msx_hw_rsp_done_msgq, 0, 1);
        msx_hw_rsp_busy = 0;
        osYieldThread();
    }
}

static __inline__ void hwResetDmaQueue_rs(void) {
    voice_rec_count_h = 0;
    audio_sample_cache_block_ptr = voice_rt_tbl_pp & ~0xF;
    voice_rt_walk_ptr_w = voice_rt_tbl_pp;
}

static __inline__ void hwTickSampleCache_rs(void) {
    SAMPLE_BLK_N64 *blk = (SAMPLE_BLK_N64 *)audio_node_list_head_pp;
    while (blk != NULL) {
        if (blk->alloc_state != 0) {
            blk->alloc_state--;
        }
        blk = F5_PTR(SAMPLE_BLK_N64, blk->next);
    }
}

static __inline__ void hwSelectVoiceBuf_rs(u8 i) {
    extern u32 voice_rec_tbl_pp;

    active_ctr_ptr_pp = &msx_hw_cnt_tab[i];
    voice_rec_tbl_pp = voice_rec_src_tbl_pp[i];
    msx_hw_cur_buf_aligned = (voice_rec_tbl_pp + 0x10) & ~0xF;
    msx_hw_cur_buf_ptr = voice_rec_tbl_pp + 0x10;
    *active_ctr_ptr_pp = 0;
    *(u16 *)voice_rec_tbl_pp = 0;
}

static __inline__ void hwStartSampleDma_rs(void) {
    if (voice_rec_count_h != 0) {
        msx_hw_rsp_busy = 1;
        SAL_DMA_CB(msx_hw_hooks.dmaCb, voice_rt_tbl_pp, voice_rec_count_h, msx_hw_rsp_done_msgq);
    }
}

static __inline__ void hwSelectVoiceRecBuf_rs(u8 i) {
    extern u32 voice_rec_tbl_pp;

    active_ctr_ptr_pp = &msx_hw_cnt_tab[i];
    voice_rec_tbl_pp = voice_rec_src_tbl_pp[i];
}

static __inline__ void hwYieldWait_rs(void) {
    extern void osYieldThread(void);

    if (msx_hw_task_started != 0) {
        ((void (*)(void))hw_yield_ptr_value)();
        osYieldThread();
        msx_hw_task_started = 0;
    }
}

void hwMixerUpdate(void) {
    extern u32 msx_hw_ai_dma_buf_ptrs[24];

    s32 mask;
    u16 pos;
    u16 end_pos;
    u16 cnt;
    u16 off;

    if (mixer_pre_update_cb_pp != 0) {
        ((void (*)(void))mixer_pre_update_cb_pp)();
    }
    hwIRQEnterCritical();
    mask = __osDisableInt();
    end_pos = ((msx_hw_ai_buf_idx == 0) ? audio_voice_count_h : msx_hw_ai_buf_idx) - 1;
    __osRestoreInt(mask);
    if (g_musyx_snd_active != 0) {
        s3dHandle();
    }
    if (mix_stopped_sentinel_h != 0xFFFF) {
        hwWaitRspDone_rs();
        hwResetDmaQueue_rs();
        if (mixer_post_update_cb_pp != 0) {
            ((void (*)(void))mixer_post_update_cb_pp)();
        }
        hwTickSampleCache_rs();
        hwSelectVoiceBuf_rs(salFrame);
        if (mix_stopped_sentinel_h != end_pos) {
            off = 0;
            cnt = 0;
            hwSyncVoicePos();
            if (mix_stopped_sentinel_h < end_pos) {
                pos = mix_stopped_sentinel_h;
                while (pos < end_pos && cnt < per_tick_audio_budget_h) {
                    STEP_ONE();
                }
            } else {
                pos = mix_stopped_sentinel_h;
                while (pos < audio_voice_count_h && cnt < per_tick_audio_budget_h) {
                    STEP_ONE();
                }
                pos = 0;
                while (pos < end_pos && cnt < per_tick_audio_budget_h) {
                    STEP_ONE();
                }
            }
            hwStartSampleDma_rs();
            mix_stopped_sentinel_h = pos;
            voice_slots_left_h -= cnt;
        }
        hwStreamFlushVoices();
        hwSelectVoiceRecBuf_rs(salFrame ^ 1);
        hwYieldWait_rs();
        hwStartRSPTask();
        salFrame ^= 1;
        if (g_musyx_snd_active != 0) {
            hwStreamUpdate();
        }
    } else {
        mix_stopped_sentinel_h = end_pos;
    }
    hwIRQLeaveCritical();
}

static __inline__ void hwInitStudio_rs(u32 mixFrq, u16 rate) {
    extern u32 msx_hw_studio_buf;

    if (rate != 0) {
        u32 n = (mixFrq * rate) / 1000;
        msx_hw_studio_buf = 0;
        n = (n / 192) * 192 + 192;
        msx_hw_studio_len = n;
        { void *p = SAL_MALLOC(msx_hw_hooks, n * 2, 0); msx_hw_studio_base = (u32)p; }
    } else {
        msx_hw_studio_base = 0;
    }
}

void hwInitBody(u32 *frq, u16 numVoices, u16 rate, u8 mode) {
    u8 i;
    f32 t;
    if (numVoices > 0x20) {
        numVoices = 0x20;
    }
    msx_hw_task_started = 0;
    hwInitObjTables(numVoices, *frq);
    hwInitCaches(numVoices, *frq, mode);
    hwInitStudio_rs(*frq, rate);
    mix_stopped_sentinel_h = 0xFFFF;
    mixer_post_update_cb_pp = 0;
    mixer_pre_update_cb_pp = 0;
    SAL_REGISTER_MIXER(msx_hw_hooks.registerMixer, hwMixerUpdate);
    t = (f32)*frq / 60.0f;
    voice_cycle_count_w = (u32)(t / 192.0f + 0.5f);
    voice_disp_countdown_w = voice_cycle_count_w;
    mix_tscale_num_raw = voice_disp_countdown_w * 192;
    msx_synth_info_block.mixFrq = *frq;
    msx_synth_info_block.studioNum = 0x10;
    msx_synth_info_block.initialized = 1;
    i = 0;
    {
        static const u8 s[] = "N64 RSP mixer V1.1";
        while (s[i] != 0) {
            msx_synth_info_block.name[i] = s[i];
            i++;
        }
    }
    msx_synth_info_block.name[i] = 0;
}

static __inline__ void hwSpawnDaemon_rs(u32 *frq) {
    extern void osCreateMesgQueue(void *, void *, s32);

    msx_daem_msg = 1;
    osCreateMesgQueue(msx_daem_mq, msx_daem_mq_buf, 4);
    osSetEventMesg(6, msx_daem_mq, &msx_daem_msg);
    *frq = msx_daem_frq = osAiSetFrequency(*frq);
    audiod_tcb_spbase_w = (u32)((void *(*)(u32, u32))global_alloc_fptr_w)(0x400, 0x80);
    osCreateThread(msx_daem_tcb, 0, hwDaemonThread, NULL, (u8 *)audiod_tcb_spbase_w + 0x400, 122);
    osStartThread(msx_daem_tcb);
}

s32 hwInit(u32 *frq, u16 voices, u16 flags, u32 mode) {
    u8 n;

    msx_hw_ai_paused = 0;
    vi_mutex_static_init();
    audio_voice_count_is_24_flag = (mode >> 20) & 1;
    hwSpawnDaemon_rs(frq);
    if (mode & 0x10000) {
        n = 2;
    } else if (mode & 0x20000) {
        n = 3;
    } else if (mode & 0x40000) {
        n = 4;
    } else if (mode & 0x80000) {
        n = 0;
    } else {
        n = 1;
    }
    hwInitBody(frq, voices, flags, n);
    return 0;
}

static __inline__ void hwFrameDone_rs(void) {

    voice_slots_left_h = audio_voice_count_h;
    while (voice_slots_left_h > 0) {
    }
    SAL_FRAME_CB(msx_hw_hooks, hwMixerUpdate);
}

static __inline__ void hwYieldWait_rs_u18(void) {
    extern void osYieldThread(void);

    if (msx_hw_task_started != 0) {
        ((void (*)(void))msx_hw_hooks.waitTask)();
        osYieldThread();
        msx_hw_task_started = 0;
    }
}

void hwExit(void) {
    extern u32 msx_hw_studio_buf;
    extern void osSendMesg(void *, void *, s32);
    extern u32 msx_hw_ai_dma_buf_ptrs;

    u8 exitMsg;

    if (g_musyx_snd_active != 0) {
        hwFrameDone_rs();
        hwYieldWait_rs_u18();
        if (msx_hw_studio_buf != 0) {
            SAL_FREE(msx_hw_hooks, (void *)msx_hw_studio_buf);
            msx_hw_studio_buf = 0;
        }
        if (msx_hw_studio_base != 0) {
            SAL_FREE(msx_hw_hooks, (void *)msx_hw_studio_base);
        }
        while (msx_hw_rsp_busy != 0) {
        }
        SAL_FREE(msx_hw_hooks, (void *)voice_rt_tbl_pp);
        SAL_FREE(msx_hw_hooks, (void *)audio_blk_buf_pp);
        SAL_FREE(msx_hw_hooks, (void *)audio_blk_tbl_pp);
        SAL_FREE(msx_hw_hooks, (void *)msx_strm_blk_tbl);
        SAL_FREE(msx_hw_hooks, (void *)msx_strm_blk_buf);
        SAL_FREE(msx_hw_hooks, (void *)voice_rec_src_tbl_pp[0]);
        SAL_FREE(msx_hw_hooks, (void *)voice_rec_src_tbl_pp[1]);
        SAL_FREE(msx_hw_hooks, (void *)msx_hw_obj_tbl);
        SAL_FREE(msx_hw_hooks, (void *)mixer_scratch_pp);
        exitMsg = 0xFF;
        osSendMesg(msx_daem_mq, &exitMsg, 1);
        SAL_FREE(msx_hw_hooks, (void *)msx_hw_ai_dma_buf_ptrs);
        SAL_FREE(msx_hw_hooks, (void *)audiod_tcb_spbase_w);
    }
}

static __inline__ void hwYieldWait_rs_u19(void) {
    extern void osYieldThread(void);

    if (msx_hw_task_started != 0) {
        ((void (*)(void))msx_hw_hooks.waitTask)();
        osYieldThread();
        msx_hw_task_started = 0;
    }
}

void hwSuspend(void) {
    extern u32 msx_hw_studio_buf;

    if (g_musyx_snd_active != 0) {
        hwFrameDone_rs();
        hwYieldWait_rs_u19();
        if (msx_hw_studio_buf != 0) {
            SAL_FREE(msx_hw_hooks, (void *)msx_hw_studio_buf);
            msx_hw_studio_buf = 0;
        }
        if (msx_hw_studio_base != 0) {
            SAL_FREE(msx_hw_hooks, (void *)msx_hw_studio_base);
        }
        while (msx_hw_rsp_busy != 0) {
        }
        SAL_FREE(msx_hw_hooks, (void *)voice_rt_tbl_pp);
        SAL_FREE(msx_hw_hooks, (void *)audio_blk_buf_pp);
        SAL_FREE(msx_hw_hooks, (void *)audio_blk_tbl_pp);
        SAL_FREE(msx_hw_hooks, (void *)msx_strm_blk_tbl);
        SAL_FREE(msx_hw_hooks, (void *)msx_strm_blk_buf);
        SAL_FREE(msx_hw_hooks, (void *)voice_rec_src_tbl_pp[0]);
        SAL_FREE(msx_hw_hooks, (void *)voice_rec_src_tbl_pp[1]);
        SAL_FREE(msx_hw_hooks, (void *)msx_hw_obj_tbl);
        SAL_FREE(msx_hw_hooks, (void *)mixer_scratch_pp);
    }
}

static __inline__ void hwResetVoice_rs(u16 v, u16 flags) {
    extern u32 msx_hw_voice_tbl_pp;

    HW_VOICE_RS_u20 *vp = &((HW_VOICE_RS_u20 *)msx_hw_voice_tbl_pp)[v];
    vp->active = 0;
    vp->flags = flags;
    vp->pitch = 0x1000;
    vp->keyOn = 1;
    vp->old[0] = 0;
    vp->old[1] = 0;
    vp->old[2] = 0;
    vp->old[3] = 0;
    vp->new[0] = 0;
    vp->new[1] = 0;
    vp->new[2] = 0;
    vp->new[3] = 0;
}

void hwInitSamplePlayback(u32 v, SAMPLE_INFO_RS *smp, u8 set_defadsr) {
    extern u32 msx_hw_voice_tbl_pp;

    HW_VOICE_RS_u20 *vp;
    u32 end;

    hwResetVoice_rs((u16)v, 0);
    if (set_defadsr != 0) {
        ((HW_VOICE_RS_u20 *)msx_hw_voice_tbl_pp)[v].atime = 0;
        ((HW_VOICE_RS_u20 *)msx_hw_voice_tbl_pp)[v].dtime = 0;
        ((HW_VOICE_RS_u20 *)msx_hw_voice_tbl_pp)[v].slevel = 1.0f;
        ((HW_VOICE_RS_u20 *)msx_hw_voice_tbl_pp)[v].rtime = 0x14;
    }
    vp = (HW_VOICE_RS_u20 *)(v * sizeof(HW_VOICE_RS_u20) + msx_hw_voice_tbl_pp);
    vp->addr = smp->addr;
    vp->pos = (f64)smp->offset;
    vp->curOff = vp->startOff = smp->offset;
    vp->length = smp->length;
    vp->loopStart = smp->loop;
    vp->loopLength = smp->loopLength;
    vp->compType = smp->compType;

    vp = (HW_VOICE_RS_u20 *)(v * sizeof(HW_VOICE_RS_u20) + msx_hw_voice_tbl_pp);
    if (vp->loopLength == 0 || (end = vp->length - (vp->loopStart + vp->loopLength), vp->loopMode = end, end < 10)) {
        vp->loopMode = 0;
    }

    if ((smp->addr & 0xF0000000) != 0x80000000) {
        ((HW_VOICE_RS_u20 *)msx_hw_voice_tbl_pp)[v].flags |= 1;
    }
}

void hwDisableIrq(void) {
    extern s32 osRecvMesg();

    if (hwIrqLevel == 0) {
        osRecvMesg(&global_crit_section_mutex, 0, 1);
    }
    hwIrqLevel += 1;
}

void hwEnableIrq(void) {
    extern s32 osSendMesg();

    s32 temp_v0;

    if (hwIrqLevel > 0) {
        temp_v0 = hwIrqLevel - 1;
        hwIrqLevel = temp_v0;
        if (temp_v0 == 0) {
            osSendMesg(&global_crit_section_mutex, 0, 0);
        }
    }
}

void hwIRQEnterCritical(void) {
    extern s32 osRecvMesg();

    osRecvMesg(&global_crit_section_mutex, 0, 1);
}

void hwIRQLeaveCritical(void) {
    extern s32 osSendMesg();

    osSendMesg(&global_crit_section_mutex, 0, 0);
}

void vi_mutex_static_init(void) {
    extern s32 osCreateMesgQueue();
    extern s32 osSendMesg();

    osCreateMesgQueue(&global_crit_section_mutex, &global_crit_section_mutex_buf, 1);
    osSendMesg(&global_crit_section_mutex, 0, 0);
}

s32 hwInitEx(u32 *frq, u16 voices, u16 flags, u32 mode) {
    u8 n;

    vi_mutex_static_init();
    *frq = msx_daem_frq = osAiSetFrequency(*frq);
    if (mode & 0x10000) {
        n = 2;
    } else if (mode & 0x20000) {
        n = 3;
    } else if (mode & 0x40000) {
        n = 4;
    } else if (mode & 0x80000) {
        n = 0;
    } else {
        n = 1;
    }
    hwInitBody(frq, voices, flags, n);
    return 0;
}

s32 hwIsActive(s32 arg0) {
    extern s32 msx_hw_voice_tbl_pp;

    return (*(u8 *)(((arg0 * 0x68) + msx_hw_voice_tbl_pp))) != 0;
}

s32 hwGlobalActivity(void) {
    return 0;
}

static __inline__ void hwStopVoice_rs(HW_VOICE_RS_u29 *v) {
    v->envState = 3;
    v->envTarget = 0.0f;
    v->envPos = 0;
    v->envStart = v->curLevel;
    v->envTime = v->rtime;
}

void hwRelease(u32 voice, u8 stopNow) {
    extern u32 msx_hw_voice_tbl_pp;

    u32 base = msx_hw_voice_tbl_pp;
    HW_VOICE_RS_u29 *v = (HW_VOICE_RS_u29 *)((u32)(voice * sizeof(HW_VOICE_RS_u29)) + base);
    v->rtime = 20;
    if (stopNow != 0) {
        hwStopVoice_rs(v);
    }
}

void hwSetADSR(u32 voice, ADSR_N64 *adsr) {
    extern u32 msx_hw_voice_tbl_pp;

    u32 base = msx_hw_voice_tbl_pp;
    HW_VOICE_RS_u30 *v = (HW_VOICE_RS_u30 *)((u32)(voice * sizeof(HW_VOICE_RS_u30)) + base);
    v->atime = adsr->atime;
    v->dtime = adsr->dtime;
    v->slevel = (f32)((f64)(f32)adsr->slevel * (1.0 / 4096.0));
    v->rtime = adsr->rtime;
}

void hwStart(u16 arg0) {
    extern s32 msx_hw_voice_tbl_pp;

    void *temp_v1;

    temp_v1 = msx_hw_voice_tbl_pp + (arg0 * 0x68);
    (*(s8 *)((s8 *)(temp_v1) + (0x5C))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x50))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x58))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x4C))) = 0;
    (*(f32 *)((s8 *)(temp_v1) + (0x54))) = 1.0f;
    (*(s8 *)(temp_v1)) = 1;
    (*(u16 *)((s8 *)(temp_v1) + (0x48))) = (u16) (*(u16 *)((s8 *)(temp_v1) + (0x20)));
}

void hwKeyOff(s32 arg0) {
    extern s32 msx_hw_voice_tbl_pp;

    (*(s8 *)((s8 *)(((arg0 * 0x68) + msx_hw_voice_tbl_pp)) + (1))) = 0;
}

void hwSetPriority(void) {

}

void hwSetPitch(s32 arg0, s16 arg1) {
    extern s32 msx_hw_voice_tbl_pp;

    if ((u32) (arg1 & 0xFFFF) < 0x2001U) {
        (*(s16 *)((s8 *)(((arg0 * 0x68) + msx_hw_voice_tbl_pp)) + (4))) = arg1;
        return;
    }
    (*(s16 *)((s8 *)(((arg0 * 0x68) + msx_hw_voice_tbl_pp)) + (4))) = 0x2000;
}

void hwSetVolume(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern s32 msx_hw_voice_tbl_pp;

    s32 temp_a1;

    temp_a1 = msx_hw_voice_tbl_pp + (arg0 * 0x68);
    salCalcVolume(temp_a1 + 0x42, temp_a1 + 0x40, arg1, arg2, arg3, temp_a1 + 0x44, arg4, temp_a1 + 0x46);
}

void hwBreak(u32 voice) {
    extern HW_VOICE_RS_u36 *msx_hw_voice_tbl_pp;

    if (msx_hw_voice_tbl_pp[voice].active != 0) {
        msx_hw_voice_tbl_pp[voice].active = 0;
        msx_hw_voice_tbl_pp[voice].breakFlag = 1;
    }
}

void hwOff(u32 voice) {
    extern u32 msx_hw_voice_tbl_pp;

    u32 base = msx_hw_voice_tbl_pp;
    HW_VOICE_RS_u37 *v = (HW_VOICE_RS_u37 *)((u32)(voice * sizeof(HW_VOICE_RS_u37)) + base);
    if (v->active != 0) {
        v->rtime = 20;
        if (v->keyOn != 0) {
            v->keyOn = 0;
        } else {
            v->envState = 3;
            v->envTarget = 0.0f;
            v->envPos = 0;
            v->envStart = v->curLevel;
            v->envTime = v->rtime;
        }
    }
}

void hwDeactivateVoice(s32 arg0) {
    extern s32 msx_hw_voice_tbl_pp;

    (*(s8 *)(((arg0 * 0x68) + msx_hw_voice_tbl_pp))) = 0;
}

void hwAddInput(STUDIO_IN_RS *in) {
    hwAllocStudioBuf(in);
}

void hwRemoveInput(void) {
    extern s32 msx_hw_studio_buf;

    if (msx_hw_studio_buf != 0) {
        ((s32 (*)(s32)) msx_hw_hooks_freeFn)(msx_hw_studio_buf);
        msx_hw_studio_buf = 0;
    }
}

s32 hwGetPos(s32 arg0) {
    extern s32 msx_hw_voice_tbl_pp;

    return (*(s32 *)((s8 *)(((arg0 * 0x68) + msx_hw_voice_tbl_pp)) + (0x14)));
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
void hwFlushStream(u32 flushBufPtr,int word_count)

{
    extern int os_writeback_dcache();

  os_writeback_dcache(flushBufPtr,word_count << 1);
  return;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
void hwCopyStreamVoiceState(u16 *src_ptr, int dstByteOffset)
{
    extern int os_writeback_dcache();

  u16 *srcPtr;
  u16 *dstPtr;
  char copyIdx2;
  char copyIdx2Store;
  dstPtr = src_ptr - (-dstByteOffset);
  srcPtr = &(*src_ptr);
  *dstPtr = *srcPtr;
  copyIdx2 = 2;
  dstPtr[1] = src_ptr[1];
  dstPtr[copyIdx2Store = copyIdx2] = src_ptr[copyIdx2];
  dstPtr[3] = src_ptr[3];
  os_writeback_dcache(dstPtr, 8);
  return;
}

s32 hwTransAddr(s32 arg0) {
    s32 temp_v1;
    s32 var_a0;

    var_a0 = arg0;
    temp_v1 = var_a0 & 0xFF000000;
    if ((temp_v1 != 0x80000000) && (temp_v1 != 0xB0000000)) {
        var_a0 = ((s32 (*)()) msx_hw_hooks_transAddr)();
    }
    return var_a0;
}

void hwInitSampleMem(void) {

}

void hwPrepareSample(void) {

}

void hwRemoveSample(void) {

}

void hwFinishUpdate(void) {

}

void hwSetActive(void) {
    msx_hw_ai_paused = 1;
}
