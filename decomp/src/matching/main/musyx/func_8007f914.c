#include "musyx_types.h"

typedef struct HW_VOICE_RS {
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
} HW_VOICE_RS;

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

extern u32 D_80135350;
extern u32 D_80135354;
extern u16 *D_801352c4;
extern u32 D_801352c0;
extern u32 func_80095030(u32, u32);
extern f64 hwTruncF64(f64);
extern void func_8007f380(void *, u8 *, u32, u8 *);
extern u32 hwAllocSampleBlock(u8 *);
extern void func_8007ec28(HW_VOICE_RS *, u16, u8 *);
extern void func_8007edb4(HW_VOICE_RS *, u16);

void func_8007f914(HW_VOICE_RS *hv, u16 offset, u8 ch) {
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
                func_8007f380(&sub->src1_addr, (u8 *)hv->addr + ((src[1] >> 6) * 0x28 + 0x100), ((((padLen[1] + (src2_lo & 0x1F) + 0x1F) >> 5) + (src2_lo >> 5) + 1) >> 1) * 0x28, (u8 *)hv->addr + 0x100);
                sub->src1_lo = src2_lo;
                src2_lo &= 0x1F;
                sub->src1_seg_cnt = (padLen[1] + src2_lo + 0x1F) >> 5;
            } else {
                sub->src1_addr = 0;
                sub->src1_seg_cnt = 0;
            }
            src1_lo = (u8)(src[0] & 0x3F);
            func_8007f380(&sub->src0_addr, (u8 *)hv->addr + ((src[0] >> 6) * 0x28 + 0x100), ((((padLen[0] + (src1_lo & 0x1F) + 0x1F) >> 5) + (src1_lo >> 5) + 1) >> 1) * 0x28, (u8 *)hv->addr + 0x100);
            sub->samp_u.samp_addr = hwAllocSampleBlock((u8 *)hv->addr);
            goto lbl_case3_tail;
        case SND_COMP_PCM16:
            if (len[1] != 0) {
                src2_lo = (u8)(src[1] & 3);
                func_8007f380(&sub->src1_addr, (u8 *)hv->addr + ((src[1] & 0xFFFC) << 1), ((src2_lo + padLen[1] + 3) & 0xFFFC) << 1, (u8 *)hv->addr);
                sub->samp_u.s.pad_len1 = padLen[1];
                sub->src1_lo = src2_lo;
            } else {
                sub->src1_addr = 0;
                sub->samp_u.s.pad_len1 = 0;
            }
            src1_lo = (u8)(src[0] & 3);
            func_8007f380(&sub->src0_addr, (u8 *)hv->addr + ((src[0] & 0xFFFC) << 1), ((src1_lo + padLen[0] + 3) & 0xFFFC) << 1, (u8 *)hv->addr);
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
    func_8007ec28(hv, 0xC0, &active);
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
    func_8007edb4(hv, 0xC0);
    hv->active = active;
}
