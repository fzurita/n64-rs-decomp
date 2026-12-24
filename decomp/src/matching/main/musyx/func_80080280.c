#include "musyx_types.h"

typedef struct HW_VOICE_RS {
    u8 active;
    u8 pad_01[0x5F];
    u8 channel;
    u8 breakFlag;
    u8 pad_62[6];
} HW_VOICE_RS;

typedef struct VOICE_SUB_RS {
    u8 pad_00[0x2C];
    u16 src0_len;
    u8 pad_2E[0x16];
    u32 out_buf;
    u8 pad_48[8];
} VOICE_SUB_RS;

typedef struct VOICE_REC_RS {
    u16 cnt;
    u16 seal_idx;
    u32 mask;
    u32 mix_buf;
    u32 studio_obj;
    VOICE_SUB_RS sub[32];
} VOICE_REC_RS;

typedef struct STUDIO_OBJ_RS {
    u32 buf_base;
    u32 num_samples;
} STUDIO_OBJ_RS;

extern u16 D_80135284;
extern u32 D_8013527c;
extern u16 *D_801352c4;
extern u32 D_801352c0;
extern u32 D_801352d4;
extern u32 D_801352d8;
extern s32 D_801352dc;
extern u16 D_801352be;
extern u32 D_80135354;
extern u32 D_80135350;
extern void func_8007f914(HW_VOICE_RS *, u16, u8);

#define CUR (((VOICE_REC_RS *)D_801352c0)[*D_801352c4])

void func_80080280(u32 outBuf, u16 offset) {
    u16 i;
    u8 ch = 0;
    u32 mask = 0;

    for (i = 0; i < D_80135284; i++) {
        if (((HW_VOICE_RS *)D_8013527c)[i].breakFlag != 0) {
            ((HW_VOICE_RS *)D_8013527c)[i].breakFlag = 0;
            mask |= 1 << ((HW_VOICE_RS *)D_8013527c)[i].channel;
        }
        if (((HW_VOICE_RS *)D_8013527c)[i].active != 0) {
            func_8007f914(&((HW_VOICE_RS *)D_8013527c)[i], offset, ch);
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
        if (D_801352dc == ((STUDIO_OBJ_RS *)D_801352d8)->num_samples) {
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
