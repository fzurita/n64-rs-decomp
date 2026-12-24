#include "musyx_types.h"

extern u32 D_80135348;
extern u32 D_80135344;
extern volatile u8 D_80135270;
extern u16 D_8013527a;
extern u8 D_80095660;
extern u16 D_80135310;
extern volatile u8 D_801352bc;
extern u8 D_801352a0[];
extern u16 voice_rec_count_h;
extern u32 voice_rt_tbl_pp;
extern u32 audio_sample_cache_block_ptr;
extern u32 voice_rt_walk_ptr_w;
extern u32 audio_node_list_head_pp;
extern u8 D_80135286;
extern u16 *D_801352c4;
extern u16 D_801352d0[2];
extern u32 D_801352c8[2];
extern u32 D_801352c0;
extern u32 D_80135354;
extern u32 D_80135350;
extern u16 D_801352be;
extern u32 D_80135288;
extern u32 D_8013528c;
extern u32 D_80135210[24];
extern SAL_HOOKS_N64 msx_hw_hooks;
extern u16 D_80135312;
extern u8 D_801352bd;
extern u32 D_80135364;

extern void func_80081408(void);
extern void func_80081430(void);
extern s32 __osDisableInt(void);
extern void __osRestoreInt(s32);
extern void func_80085d48(void);
extern s32 osRecvMesg(void *, void *, s32);
extern void osYieldThread(void);
extern void func_8008057c(void);
extern void func_8007d914(void);
extern void func_80084078(void);
extern void func_80080280(u32, u16);
extern void hwStreamFlushVoices(void);
extern void func_8007eb60(void);
extern void func_80084d80(void);

#define STEP_ONE() \
    u16 idx = pos++; \
    if (D_80095660 != 0 && --D_80135288 == 0) { \
        D_80135288 = D_8013528c; \
        func_8007d914(); \
        func_80084078(); \
    } \
    func_80080280(D_80135210[idx], off); \
    off += 0xC0; \
    cnt++;

static __inline__ void hwWaitRspDone_rs(void) {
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
    D_801352c4 = &D_801352d0[i];
    D_801352c0 = D_801352c8[i];
}

static __inline__ void hwYieldWait_rs(void) {
    if (D_801352bd != 0) {
        ((void (*)(void))D_80135364)();
        osYieldThread();
        D_801352bd = 0;
    }
}

void func_80080604(void) {
    s32 mask;
    u16 pos;
    u16 end_pos;
    u16 cnt;
    u16 off;

    if (D_80135348 != 0) {
        ((void (*)(void))D_80135348)();
    }
    func_80081408();
    mask = __osDisableInt();
    end_pos = ((D_80135270 == 0) ? D_8013527a : D_80135270) - 1;
    __osRestoreInt(mask);
    if (D_80095660 != 0) {
        func_80085d48();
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
        func_8007eb60();
        D_80135286 ^= 1;
        if (D_80095660 != 0) {
            func_80084d80();
        }
    } else {
        D_80135310 = end_pos;
    }
    func_80081430();
}
