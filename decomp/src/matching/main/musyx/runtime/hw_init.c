/* Merged Pure-C TU: main/musyx/runtime/hw_init (50 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "musyx_types.h"

extern volatile s16 D_80135312;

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

extern u8 D_80135358;
extern u32 D_80135274;
extern u16 D_8013527a;
extern u32 D_80135378;
extern volatile u8 D_80135270;
extern u8 D_801351d0[];
extern u8 D_80135278;
extern u32 D_801352e0;
extern u16 D_80135284;
extern u32 D_80135280;
extern u8 D_80135286;
extern u16 D_801352be;
extern SAL_HOOKS_N64 msx_hw_hooks;
extern u32 D_801352c8[2];
extern u16 D_801352d0[2];
extern u32 D_801352d4;
extern u16 D_80135290;
extern u32 D_80135294;
extern u32 voice_rt_tbl_pp;
extern u8 D_801352a0[];
extern u8 D_801352b8[];
extern volatile u8 D_801352bc;
extern u16 D_80095020[];
extern u16 *D_801352c4;
extern OSTASK_N64 D_80134fd0;
extern u8 func_8007a010[];
extern u8 asys_Sample[];
extern u8 aspF5MusyxTextStart[];
extern u8 D_80095ea0[];
extern u8 D_801352bd;
extern u32 D_801352e8;
extern u32 D_801352ec;
extern u32 audio_node_list_head_pp;
extern u32 audio_node_alloc_cursor_pp;
extern u32 D_801352f0;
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
extern u32 D_80135350;
extern u32 D_80135354;
extern u32 D_80135348;
extern u32 D_80135344;
extern u8 D_80095660;
extern u16 D_80135310;
extern u32 D_80135288;
extern u32 D_8013528c;
extern u32 D_80135364;
extern u32 D_801352e4;
extern u32 D_80138f08;
extern SynthInfoRS D_801387b8;
extern u8 D_80135200;
extern u8 D_801351f0[];
extern u32 D_801351c0;
extern u8 D_80135010[];
extern s32 D_8009502c;
extern s32 D_80135320;
extern s32 D_80135338;
extern s32 D_8013537c;
extern u32 obj_rec_tbl_pp;
extern s32 hwIrqLevel;
extern s32 global_crit_section_mutex;
extern SYNTH_INFO_N64 synth_global_info_block;
extern u8 sndActive;
extern s32 msx_hw_hooks_transAddr;
extern s32 D_80135374;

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
extern u32 func_80095030(u32, u32);
extern s32 __osDisableInt(void);
extern void __osRestoreInt(s32);
extern void s3dHandle(void);
extern void seqHandle(void);
extern void synthHandle(void);
extern void hwStreamFlushVoices(void);
extern void func_80084d80(void);
extern u32 osAiSetFrequency(u32);
extern void hwResetVoice(u16 v, u32 z);
extern void hwAddVoiceToStudio(u8, u8);
void hwInitSyncQueue(void);
extern void hwInitMixerBufs(u32 frq);
extern void hwInitObjTables(u32 numVoices, u32 frq);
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
extern void hwAllocStudioBuf(u8, void *);
extern int hwFreeStudioBuf();
extern s32 msgq_sync_init_pair();
void hwDisableIrq(void);
void hwEnableIrq(void);
void hwIRQEnterCritical(void);
void hwIRQLeaveCritical(void);
extern __inline__ void hwInitBody(u32 *frq, u16 numVoices, u16 rate, s8 mode);
void hwInit(u32 *frq, u16 numVoices, u16 rate, u32 flags);
extern __inline__ void hwInitBody_g1(u32 *frq, u16 numVoices, u16 rate, s8 mode);
void hwInitEx(u32 *frq, u16 numVoices, u16 rate, u32 flags);
void hwExit(void);
void hwSetHooks(SAL_HOOKS_N64 *hooksTablePtr);
s32 hwIsActive(s32 voiceIndex);
u32 hwGlobalActivity(void);
void hwRelease(u32 v, u8 flag);
void hwSetADSR(u32 v, ADSR_N64 *_adsr);
void hwStart(u32 voiceIdx);
void hwKeyOff(int slot_idx);
void hwSetPitch(int slot, u16 val);
void hwSetVolume
               (int rec_table_index,u32 volFixed,u32 panFixed,
               u32 spanFixed,u32 fxFixed);
void hwChangeStudio(u32 voiceIdWord, u8 destStudioByte);
void hwDeactivateVoice(u32 voiceIdRaw);
void hwAddInput(u8 forwarded_studio_input_arg, void *in);
void hwRemoveInput(u8 forwarded_studio_input_arg);
u32 hwGetPos(int slot_idx);
s32 hwTransAddr(s32 sampleAddrWord);
void hwSetActive(void);
void func_8007ef84(s32 count);
void hwInitStreamCache(u16 count);
void func_80081380(void);
void func_800813c8(void);
void hwIRQEnterCritical(void);
void func_80081430(void);
void vi_mutex_static_init(void);

void hwDaemonThread(void *arg) {
    extern u32 D_80135210[24];
    extern s32 osRecvMesg(void *, void *, s32);

    u8 *msg;
    s32 i;
    u8 done;

    D_8013527a = (D_80135358 != 0) ? 24 : 16;
    if (D_80135274 < 0x5623) {
        D_8013527a >>= 1;
    }
    D_80135210[0] = (u32)((void *(*)(u32, u32))D_80135378)(D_8013527a * 0x300, 0x80);
    for (i = 1; i < D_8013527a; ++i) {
        D_80135210[i] = D_80135210[i - 1] + 0x300;
    }
    bzero((void *)D_80135210[0], D_8013527a * 0x300);
    osWritebackDCache((void *)D_80135210[0], D_8013527a * 0x300);
    D_80135270 = 0;
    osAiSetNextBuffer((void *)D_80135210[0], 0x300);
    done = 0;
    while (!done) {
        osRecvMesg(D_801351d0, &msg, 1);
        if (D_80135278 == 0) {
            switch (*msg) {
            case 1:
                D_80135270 = (D_80135270 + 1) % D_8013527a;
                osAiSetNextBuffer((void *)D_80135210[D_80135270], 0x300);
                break;
            case 0xFF:
                done = 1;
                break;
            }
        }
    }
}

void func_8007e494(STUDIO_IN_RS *in) {
    extern u32 D_801352dc;
    extern u32 D_801352d8;

    if (D_801352e0 != 0) {
        u32 n;
        STUDIO_OBJ_RS *obj;
        u32 i;
        n = (in->dur_ms * D_80135274) / 1000;
        n = (n / 192) * 192 + 192;
        obj = (STUDIO_OBJ_RS *)((void *(*)(u32, u32))D_80135378)(0x48, 0);
        obj->buf_base = D_801352e0;
        bzero((void *)obj->buf_base, n * 2);
        osWritebackDCache((void *)obj->buf_base, n * 2);
        obj->num_samples = n;
        if (((u32)in << 1) & 1U) { u32 t = n ^ (u32)in; D_801352dc = t; }
        obj->mix_level_q8 = in->mix_level << 8;
        obj->count = in->count;
        for (i = 0; i < in->count; ++i) {
            obj->delays[i] = (((D_80135274 * in->delay_ms[i]) / 1000) + 3) & 0xFFFC;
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
        func_80081380();
        D_801352dc = 0;
        D_801352d8 = (u32)obj;
        func_800813c8();
    }
}

void func_8007e670(u16 count, u32 freq) {
    extern u32 D_8013527c;

    u16 i;

    D_80135284 = count;
    D_8013527c = D_80135280 = (u32)((void *(*)(u32, u32))D_80135378)(D_80135284 * sizeof(HW_VOICE_RS), 0);
    D_80135286 = 0;
    for (i = 0; i < D_80135284; i++) {
        ((HW_VOICE_RS *)D_80135280)[i].active = 0;
        ((HW_VOICE_RS *)D_80135280)[i].breakFlag = 0;
        ((HW_VOICE_RS *)D_80135280)[i].channel = 0xFF;
    }
    if (D_80135358 == 0) {
        D_801352be = (u16)((((f32)freq / 50.0f) / 192.0f) * 1.2f) + 1;
    } else {
        D_801352be = (u16)((((f32)freq / 25.0f) / 192.0f) * 1.2f) + 1;
    }
    D_801352c8[0] = (u32)SAL_MALLOC(msx_hw_hooks, D_801352be * 0xA10, 0);
    D_801352c8[1] = (u32)SAL_MALLOC(msx_hw_hooks, D_801352be * 0xA10, 0);
    D_801352d0[1] = 0;
    D_801352d0[0] = 0;
    D_801352d4 = (u32)SAL_MALLOC(msx_hw_hooks, 0x298, 0);
    bzero((void *)D_801352d4, 0x298);
    osWritebackDCache((void *)D_801352d4, 0x298);
}

void hwInitCaches(u16 unit_scale, u32 norm_input, u8 table_idx) {
    extern void osCreateMesgQueue(void *, void *, s32);

    if (D_80135358 == 0) {
        D_80135290 = unit_scale * ((u16)(u32)((((f32)norm_input / 50.0f) * 1.2f) / 192.0f) + 1);
    } else {
        D_80135290 = unit_scale * ((u16)(u32)((((f32)norm_input / 25.0f) * 1.2f) / 192.0f) + 1);
    }
    D_80135294 = 0x310;
    D_80135294 = (u32)((f32)(D_80135290 * D_80135294) * 0.9f);
    D_80135294 = ((((D_80135294 + 0x3F) >> 6) * 40) + 0xF) & 0xFFF0;
    voice_rt_tbl_pp = (u32)((void *(*)(u32, u32))D_80135378)(D_80135290 * 0x18, 0);
    osCreateMesgQueue(D_801352a0, D_801352b8, 1);
    D_801352bc = 0;
    func_8007ef84(D_80135290);
    hwInitStreamCache(D_80095020[table_idx] * unit_scale);
}

void hwStartRSPTask(void) {
    extern void *D_801352c0;

    u16 cnt = *D_801352c4;
    void *tbl = D_801352c0;
    if (cnt != 0) {
        D_80134fd0.type = 2;
        D_80134fd0.flags = 0;
        D_80134fd0.ucode_boot = (u32)func_8007a010;
        D_80134fd0.ucode_boot_size = (u32)(asys_Sample - func_8007a010);
        D_80134fd0.ucode = (u32)aspF5MusyxTextStart;
        D_80134fd0.ucode_size = 0x1000;
        D_80134fd0.ucode_data = (u32)D_80095ea0;
        D_80134fd0.ucode_data_size = 0x800;
        D_80134fd0.data_ptr = (u32)tbl;
        D_80134fd0.data_size = cnt;
        osWritebackDCache(tbl, cnt * 2576);
        SAL_START_TASK(msx_hw_hooks, &D_80134fd0);
        D_801352bd = 1;
    }
}

void hwStepVoiceAdsr(HW_VOICE_RS_u5 *v, u16 samples, u8 *activeOut) {
    u32 step = (((u32)samples * 32000) / D_80135274) << 11;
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

void func_8007ef84(s32 count) {
    s32 i;
    D_801352e8 = (u32)SAL_MALLOC(msx_hw_hooks, count * sizeof(SAMPLE_BLK_N64), 0);
    D_801352ec = (u32)SAL_MALLOC(msx_hw_hooks, count * 0x100, 0);
    osInvalDCache((u8 *)D_801352ec, count * 0x100);
    audio_node_list_head_pp = 0;
    audio_node_alloc_cursor_pp = D_801352e8;
    ((SAMPLE_BLK_N64 *)D_801352e8)[0].buf = (F5Ptr32)D_801352ec;
    ((SAMPLE_BLK_N64 *)D_801352e8)[0].prev = (F5Ptr32)0;
    for (i = 1; i < count; ++i) {
        ((SAMPLE_BLK_N64 *)D_801352e8)[i].prev = (F5Ptr32)&((SAMPLE_BLK_N64 *)D_801352e8)[i - 1];
        ((SAMPLE_BLK_N64 *)D_801352e8)[i - 1].next = (F5Ptr32)&((SAMPLE_BLK_N64 *)D_801352e8)[i];
        ((SAMPLE_BLK_N64 *)D_801352e8)[i].buf = (F5Ptr32)((u8 *)D_801352ec + i * 0x100);
    }
    D_801352f0 = 0;
    ((SAMPLE_BLK_N64 *)D_801352e8)[i - 1].next = (F5Ptr32)0;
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
                audio_sample_cache_block_ptr = func_80095030(audio_sample_cache_block_ptr, voice_rt_walk_ptr_w);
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
                    *(F5Ptr32 *)&tail->next_u.next_h = (F5Ptr32)(u32)blk;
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
                audio_sample_cache_block_ptr = func_80095030(audio_sample_cache_block_ptr, voice_rt_walk_ptr_w);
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
                audio_sample_cache_block_ptr = func_80095030(audio_sample_cache_block_ptr, voice_rt_walk_ptr_w);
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
    extern u32 D_801352c0;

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

    sub = &((VOICE_REC_RS *)D_801352c0)[*D_801352c4].sub[((VOICE_REC_RS *)D_801352c0)[*D_801352c4].cnt];
    D_80135350 += 0x50;
    D_80135354 = func_80095030(D_80135354, D_80135350);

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
    ((VOICE_REC_RS *)D_801352c0)[*D_801352c4].cnt++;
    hwAdvanceVoicePos(hv, 0xC0);
    hv->active = active;
}

#define CUR (((VOICE_REC_RS_u13 *)D_801352c0)[*D_801352c4])
void func_80080280(u32 outBuf, u16 offset) {
    extern u32 D_8013527c;
    extern u32 D_801352c0;
    extern u32 D_801352d8;
    extern s32 D_801352dc;

    u16 i;
    u8 ch = 0;
    u32 mask = 0;

    for (i = 0; i < D_80135284; i++) {
        if (((HW_VOICE_RS *)D_8013527c)[i].breakFlag != 0) {
            ((HW_VOICE_RS *)D_8013527c)[i].breakFlag = 0;
            mask |= 1 << ((HW_VOICE_RS *)D_8013527c)[i].channel;
        }
        if (((HW_VOICE_RS *)D_8013527c)[i].active != 0) {
            hwBuildVoiceSubRec(&((HW_VOICE_RS *)D_8013527c)[i], offset, ch);
            ch++;
        }
    }

    if (CUR.cnt == 0) {
        CUR.sub[0].src0_len = 0;
        CUR.sub[0].out_buf = outBuf;
    } else {
        CUR.sub[CUR.cnt - 1].out_buf = outBuf;
    }
    CUR.mix_buf = D_801352d4;
    CUR.mask = mask;
    if ((CUR.studio_obj = D_801352d8) != 0) {
        CUR.seal_idx = D_801352dc / 0xC0;
        D_801352dc += 0xC0;
        if (D_801352dc == ((STUDIO_OBJ_RS_u13 *)D_801352d8)->num_samples) {
            D_801352dc = 0;
        }
    }
    (*D_801352c4)++;
    if (*D_801352c4 < D_801352be) {
        D_80135354 = (u32)&CUR.sub[0] & ~0xF;
        D_80135350 = (u32)&CUR.sub[0];
        CUR.cnt = 0;
    }
}

void func_8008057c(void) {
    extern HW_VOICE_RS_u14 *D_8013527c;

    s32 i;
    for (i = 0; i < D_80135284; i++) {
        if (D_8013527c[i].active) {
            D_8013527c[i].startOff = D_8013527c[i].curOff;
            D_8013527c[i].curOff = (u32)D_8013527c[i].pos;
        }
    }
}

#define STEP_ONE() \
    u16 idx = pos++; \
    if (D_80095660 != 0 && --D_80135288 == 0) { \
        D_80135288 = D_8013528c; \
        seqHandle(); \
        synthHandle(); \
    } \
    func_80080280(D_80135210[idx], off); \
    off += 0xC0; \
    cnt++;
static __inline__ void hwWaitRspDone_rs(void) {
    extern s32 osRecvMesg(void *, void *, s32);
    extern void osYieldThread(void);

    if (D_801352bc != 0) {
        osRecvMesg(D_801352a0, 0, 1);
        D_801352bc = 0;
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
    extern u32 D_801352c0;

    D_801352c4 = &D_801352d0[i];
    D_801352c0 = D_801352c8[i];
    D_80135354 = (D_801352c0 + 0x10) & ~0xF;
    D_80135350 = D_801352c0 + 0x10;
    *D_801352c4 = 0;
    *(u16 *)D_801352c0 = 0;
}

static __inline__ void hwStartSampleDma_rs(void) {
    if (voice_rec_count_h != 0) {
        D_801352bc = 1;
        SAL_DMA_CB(msx_hw_hooks.dmaCb, voice_rt_tbl_pp, voice_rec_count_h, D_801352a0);
    }
}

static __inline__ void hwSelectVoiceRecBuf_rs(u8 i) {
    extern u32 D_801352c0;

    D_801352c4 = &D_801352d0[i];
    D_801352c0 = D_801352c8[i];
}

static __inline__ void hwYieldWait_rs(void) {
    extern void osYieldThread(void);

    if (D_801352bd != 0) {
        ((void (*)(void))D_80135364)();
        osYieldThread();
        D_801352bd = 0;
    }
}

void func_80080604(void) {
    extern u32 D_80135210[24];

    s32 mask;
    u16 pos;
    u16 end_pos;
    u16 cnt;
    u16 off;

    if (D_80135348 != 0) {
        ((void (*)(void))D_80135348)();
    }
    hwIRQEnterCritical();
    mask = __osDisableInt();
    end_pos = ((D_80135270 == 0) ? D_8013527a : D_80135270) - 1;
    __osRestoreInt(mask);
    if (D_80095660 != 0) {
        s3dHandle();
    }
    if (D_80135310 != 0xFFFF) {
        hwWaitRspDone_rs();
        hwResetDmaQueue_rs();
        if (D_80135344 != 0) {
            ((void (*)(void))D_80135344)();
        }
        hwTickSampleCache_rs();
        hwSelectVoiceBuf_rs(D_80135286);
        if (D_80135310 != end_pos) {
            off = 0;
            cnt = 0;
            func_8008057c();
            if (D_80135310 < end_pos) {
                pos = D_80135310;
                while (pos < end_pos && cnt < D_801352be) {
                    STEP_ONE();
                }
            } else {
                pos = D_80135310;
                while (pos < D_8013527a && cnt < D_801352be) {
                    STEP_ONE();
                }
                pos = 0;
                while (pos < end_pos && cnt < D_801352be) {
                    STEP_ONE();
                }
            }
            hwStartSampleDma_rs();
            D_80135310 = pos;
            D_80135312 -= cnt;
        }
        hwStreamFlushVoices();
        hwSelectVoiceRecBuf_rs(D_80135286 ^ 1);
        hwYieldWait_rs();
        hwStartRSPTask();
        D_80135286 ^= 1;
        if (D_80095660 != 0) {
            func_80084d80();
        }
    } else {
        D_80135310 = end_pos;
    }
    func_80081430();
}

static __inline__ void hwInitStudio_rs(u32 mixFrq, u16 rate) {
    extern u32 D_801352d8;

    if (rate != 0) {
        u32 n = (mixFrq * rate) / 1000;
        D_801352d8 = 0;
        n = (n / 192) * 192 + 192;
        D_801352e4 = n;
        { void *p = SAL_MALLOC(msx_hw_hooks, n * 2, 0); D_801352e0 = (u32)p; }
    } else {
        D_801352e0 = 0;
    }
}

void func_80080ae4(u32 *frq, u16 numVoices, u16 rate, u8 mode) {
    u8 i;
    f32 t;
    if (numVoices > 0x20) {
        numVoices = 0x20;
    }
    D_801352bd = 0;
    func_8007e670(numVoices, *frq);
    hwInitCaches(numVoices, *frq, mode);
    hwInitStudio_rs(*frq, rate);
    D_80135310 = 0xFFFF;
    D_80135344 = 0;
    D_80135348 = 0;
    SAL_REGISTER_MIXER(msx_hw_hooks.pad_04[1], func_80080604);
    t = (f32)*frq / 60.0f;
    D_8013528c = (u32)(t / 192.0f + 0.5f);
    D_80135288 = D_8013528c;
    D_80138f08 = D_80135288 * 192;
    D_801387b8.mixFrq = *frq;
    D_801387b8.studioNum = 0x10;
    D_801387b8.initialized = 1;
    i = 0;
    {
        static const u8 s[] = "N64 RSP mixer V1.1";
        while (s[i] != 0) {
            D_801387b8.name[i] = s[i];
            i++;
        }
    }
    D_801387b8.name[i] = 0;
}

static __inline__ void hwSpawnDaemon_rs(u32 *frq) {
    extern void osCreateMesgQueue(void *, void *, s32);

    D_80135200 = 1;
    osCreateMesgQueue(D_801351d0, D_801351f0, 4);
    osSetEventMesg(6, D_801351d0, &D_80135200);
    *frq = D_80135274 = osAiSetFrequency(*frq);
    D_801351c0 = (u32)((void *(*)(u32, u32))D_80135378)(0x400, 0x80);
    osCreateThread(D_80135010, 0, hwDaemonThread, NULL, (u8 *)D_801351c0 + 0x400, 122);
    osStartThread(D_80135010);
}

s32 func_80080d38(u32 *frq, u16 voices, u16 flags, u32 mode) {
    u8 n;

    D_80135278 = 0;
    vi_mutex_static_init();
    D_80135358 = (mode >> 20) & 1;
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
    func_80080ae4(frq, voices, flags, n);
    return 0;
}

static __inline__ void hwFrameDone_rs(void) {

    D_80135312 = D_8013527a;
    while (D_80135312 > 0) {
    }
    SAL_FRAME_CB(msx_hw_hooks, func_80080604);
}

static __inline__ void hwYieldWait_rs_u18(void) {
    extern void osYieldThread(void);

    if (D_801352bd != 0) {
        ((void (*)(void))msx_hw_hooks.pad_04[0])();
        osYieldThread();
        D_801352bd = 0;
    }
}

void func_80080ea0(void) {
    extern u32 D_801352d8;
    extern void osSendMesg(void *, void *, s32);
    extern u32 D_80135210;

    u8 exitMsg;

    if (D_80095660 != 0) {
        hwFrameDone_rs();
        hwYieldWait_rs_u18();
        if (D_801352d8 != 0) {
            SAL_FREE(msx_hw_hooks, (void *)D_801352d8);
            D_801352d8 = 0;
        }
        if (D_801352e0 != 0) {
            SAL_FREE(msx_hw_hooks, (void *)D_801352e0);
        }
        while (D_801352bc != 0) {
        }
        SAL_FREE(msx_hw_hooks, (void *)voice_rt_tbl_pp);
        SAL_FREE(msx_hw_hooks, (void *)D_801352ec);
        SAL_FREE(msx_hw_hooks, (void *)D_801352e8);
        SAL_FREE(msx_hw_hooks, (void *)msx_strm_blk_tbl);
        SAL_FREE(msx_hw_hooks, (void *)msx_strm_blk_buf);
        SAL_FREE(msx_hw_hooks, (void *)D_801352c8[0]);
        SAL_FREE(msx_hw_hooks, (void *)D_801352c8[1]);
        SAL_FREE(msx_hw_hooks, (void *)D_80135280);
        SAL_FREE(msx_hw_hooks, (void *)D_801352d4);
        exitMsg = 0xFF;
        osSendMesg(D_801351d0, &exitMsg, 1);
        SAL_FREE(msx_hw_hooks, (void *)D_80135210);
        SAL_FREE(msx_hw_hooks, (void *)D_801351c0);
    }
}

static __inline__ void hwYieldWait_rs_u19(void) {
    extern void osYieldThread(void);

    if (D_801352bd != 0) {
        ((void (*)(void))msx_hw_hooks.pad_04[0])();
        osYieldThread();
        D_801352bd = 0;
    }
}

void func_8008106c(void) {
    extern u32 D_801352d8;

    if (D_80095660 != 0) {
        hwFrameDone_rs();
        hwYieldWait_rs_u19();
        if (D_801352d8 != 0) {
            SAL_FREE(msx_hw_hooks, (void *)D_801352d8);
            D_801352d8 = 0;
        }
        if (D_801352e0 != 0) {
            SAL_FREE(msx_hw_hooks, (void *)D_801352e0);
        }
        while (D_801352bc != 0) {
        }
        SAL_FREE(msx_hw_hooks, (void *)voice_rt_tbl_pp);
        SAL_FREE(msx_hw_hooks, (void *)D_801352ec);
        SAL_FREE(msx_hw_hooks, (void *)D_801352e8);
        SAL_FREE(msx_hw_hooks, (void *)msx_strm_blk_tbl);
        SAL_FREE(msx_hw_hooks, (void *)msx_strm_blk_buf);
        SAL_FREE(msx_hw_hooks, (void *)D_801352c8[0]);
        SAL_FREE(msx_hw_hooks, (void *)D_801352c8[1]);
        SAL_FREE(msx_hw_hooks, (void *)D_80135280);
        SAL_FREE(msx_hw_hooks, (void *)D_801352d4);
    }
}

static __inline__ void hwResetVoice_rs(u16 v, u16 flags) {
    extern u32 D_8013527c;

    HW_VOICE_RS_u20 *vp = &((HW_VOICE_RS_u20 *)D_8013527c)[v];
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
    extern u32 D_8013527c;

    HW_VOICE_RS_u20 *vp;
    u32 end;

    hwResetVoice_rs((u16)v, 0);
    if (set_defadsr != 0) {
        ((HW_VOICE_RS_u20 *)D_8013527c)[v].atime = 0;
        ((HW_VOICE_RS_u20 *)D_8013527c)[v].dtime = 0;
        ((HW_VOICE_RS_u20 *)D_8013527c)[v].slevel = 1.0f;
        ((HW_VOICE_RS_u20 *)D_8013527c)[v].rtime = 0x14;
    }
    vp = (HW_VOICE_RS_u20 *)(v * sizeof(HW_VOICE_RS_u20) + D_8013527c);
    vp->addr = smp->addr;
    vp->pos = (f64)smp->offset;
    vp->curOff = vp->startOff = smp->offset;
    vp->length = smp->length;
    vp->loopStart = smp->loop;
    vp->loopLength = smp->loopLength;
    vp->compType = smp->compType;

    vp = (HW_VOICE_RS_u20 *)(v * sizeof(HW_VOICE_RS_u20) + D_8013527c);
    if (vp->loopLength == 0 || (end = vp->length - (vp->loopStart + vp->loopLength), vp->loopMode = end, end < 10)) {
        vp->loopMode = 0;
    }

    if ((smp->addr & 0xF0000000) != 0x80000000) {
        ((HW_VOICE_RS_u20 *)D_8013527c)[v].flags |= 1;
    }
}

void func_80081380(void) {
    extern s32 osRecvMesg();

    if (D_8009502c == 0) {
        osRecvMesg(&D_80135320, 0, 1);
    }
    D_8009502c += 1;
}

void func_800813c8(void) {
    extern s32 osSendMesg();

    s32 temp_v0;

    if (D_8009502c > 0) {
        temp_v0 = D_8009502c - 1;
        D_8009502c = temp_v0;
        if (temp_v0 == 0) {
            osSendMesg(&D_80135320, 0, 0);
        }
    }
}

void hwIRQEnterCritical(void) {
    extern s32 osRecvMesg();

    osRecvMesg(&D_80135320, 0, 1);
}

void func_80081430(void) {
    extern s32 osSendMesg();

    osSendMesg(&D_80135320, 0, 0);
}

void vi_mutex_static_init(void) {
    extern s32 osCreateMesgQueue();
    extern s32 osSendMesg();

    osCreateMesgQueue(&D_80135320, &D_80135338, 1);
    osSendMesg(&D_80135320, 0, 0);
}

s32 func_800814a0(u32 *frq, u16 voices, u16 flags, u32 mode) {
    u8 n;

    vi_mutex_static_init();
    *frq = D_80135274 = osAiSetFrequency(*frq);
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
    func_80080ae4(frq, voices, flags, n);
    return 0;
}

s32 func_80081554(s32 arg0) {
    extern s32 D_8013527c;

    return (*(u8 *)(((arg0 * 0x68) + D_8013527c))) != 0;
}

s32 func_80081580(void) {
    return 0;
}

static __inline__ void hwStopVoice_rs(HW_VOICE_RS_u29 *v) {
    v->envState = 3;
    v->envTarget = 0.0f;
    v->envPos = 0;
    v->envStart = v->curLevel;
    v->envTime = v->rtime;
}

void func_80081588(u32 voice, u8 stopNow) {
    extern u32 D_8013527c;

    u32 base = D_8013527c;
    HW_VOICE_RS_u29 *v = (HW_VOICE_RS_u29 *)((u32)(voice * sizeof(HW_VOICE_RS_u29)) + base);
    v->rtime = 20;
    if (stopNow != 0) {
        hwStopVoice_rs(v);
    }
}

void func_800815e0(u32 voice, ADSR_N64 *adsr) {
    extern u32 D_8013527c;

    u32 base = D_8013527c;
    HW_VOICE_RS_u30 *v = (HW_VOICE_RS_u30 *)((u32)(voice * sizeof(HW_VOICE_RS_u30)) + base);
    v->atime = adsr->atime;
    v->dtime = adsr->dtime;
    v->slevel = (f32)((f64)(f32)adsr->slevel * (1.0 / 4096.0));
    v->rtime = adsr->rtime;
}

void func_80081640(u16 arg0) {
    extern s32 D_8013527c;

    void *temp_v1;

    temp_v1 = D_8013527c + (arg0 * 0x68);
    (*(s8 *)((s8 *)(temp_v1) + (0x5C))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x50))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x58))) = 0;
    (*(s32 *)((s8 *)(temp_v1) + (0x4C))) = 0;
    (*(f32 *)((s8 *)(temp_v1) + (0x54))) = 1.0f;
    (*(s8 *)(temp_v1)) = 1;
    (*(u16 *)((s8 *)(temp_v1) + (0x48))) = (u16) (*(u16 *)((s8 *)(temp_v1) + (0x20)));
}

void func_80081694(s32 arg0) {
    extern s32 D_8013527c;

    (*(s8 *)((s8 *)(((arg0 * 0x68) + D_8013527c)) + (1))) = 0;
}

void func_800816bc(void) {

}

void func_800816c4(s32 arg0, s16 arg1) {
    extern s32 D_8013527c;

    if ((u32) (arg1 & 0xFFFF) < 0x2001U) {
        (*(s16 *)((s8 *)(((arg0 * 0x68) + D_8013527c)) + (4))) = arg1;
        return;
    }
    (*(s16 *)((s8 *)(((arg0 * 0x68) + D_8013527c)) + (4))) = 0x2000;
}

void func_80081724(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern s32 D_8013527c;

    s32 temp_a1;

    temp_a1 = D_8013527c + (arg0 * 0x68);
    salCalcVolume(temp_a1 + 0x42, temp_a1 + 0x40, arg1, arg2, arg3, temp_a1 + 0x44, arg4, temp_a1 + 0x46);
}

void hwBreak(u32 voice) {
    extern HW_VOICE_RS_u36 *D_8013527c;

    if (D_8013527c[voice].active != 0) {
        D_8013527c[voice].active = 0;
        D_8013527c[voice].breakFlag = 1;
    }
}

void hwOff(u32 voice) {
    extern u32 D_8013527c;

    u32 base = D_8013527c;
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

void func_80081840(s32 arg0) {
    extern s32 D_8013527c;

    (*(s8 *)(((arg0 * 0x68) + D_8013527c))) = 0;
}

void func_80081868(STUDIO_IN_RS *in) {
    func_8007e494(in);
}

void func_80081884(void) {
    extern s32 D_801352d8;

    if (D_801352d8 != 0) {
        ((s32 (*)(s32)) D_8013537c)(D_801352d8);
        D_801352d8 = 0;
    }
}

s32 func_800818c0(s32 arg0) {
    extern s32 D_8013527c;

    return (*(s32 *)((s8 *)(((arg0 * 0x68) + D_8013527c)) + (0x14)));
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

s32 func_80081950(s32 arg0) {
    s32 temp_v1;
    s32 var_a0;

    var_a0 = arg0;
    temp_v1 = var_a0 & 0xFF000000;
    if ((temp_v1 != 0x80000000) && (temp_v1 != 0xB0000000)) {
        var_a0 = ((s32 (*)()) D_80135374)();
    }
    return var_a0;
}

void func_80081994(void) {

}

void func_8008199c(void) {

}

void func_800819a4(void) {

}

void func_800819ac(void) {

}

void func_800819b4(void) {
    D_80135278 = 1;
}
