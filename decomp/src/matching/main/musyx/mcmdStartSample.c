#include "musyx_types.h"
#include "bfn_constants.h"

typedef struct SYNTH_VOICE_RS {
    /* 0x000 */ u8 pad_00[0x24];
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ u8 pad_28[0x30 - 0x28];
    /* 0x030 */ u32 volume;
    /* 0x034 */ u8 pad_34[0x58 - 0x34];
    /* 0x058 */ u32 sAddr;
    /* 0x05C */ u32 sInfo;
    /* 0x060 */ u32 id;
    /* 0x064 */ u8 pad_64[0x1A0 - 0x64];
} SYNTH_VOICE_RS;

extern SAMPLE_INFO msx_newsmp;
extern s32 dataGetSample(u16 sid, SAMPLE_INFO *newsmp);
extern void hwInitSamplePlayback(u32 v, SAMPLE_INFO *smp, u32 defAdsr);

u8 mcmdStartSample(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    if (dataGetSample((u16)(cstep->para[0] >> 8), &msx_newsmp) == 0) {
        switch ((u8)(cstep->para[0] >> 24)) {
        case MAC_SMP_OFF_FIXED:
            msx_newsmp.offset = cstep->para[1];
            break;
        case MAC_SMP_OFF_INV_VEL:
            msx_newsmp.offset = ((0x7f - (u16)(svoice->volume >> 16)) * cstep->para[1]) / 0x7f;
            break;
        case MAC_SMP_OFF_VEL:
            msx_newsmp.offset = ((u16)(svoice->volume >> 16) * cstep->para[1]) / 0x7f;
            break;
        default:
            msx_newsmp.offset = 0;
            break;
        }
        if (msx_newsmp.offset >= msx_newsmp.length) {
            msx_newsmp.offset = msx_newsmp.length - 1;
        }
        {
            u32 v = svoice->id & 0xFF;
            if ((svoice->cFlags & 0x200) == 0) {
                hwInitSamplePlayback(v, &msx_newsmp, 1);
            } else {
                hwInitSamplePlayback(v, &msx_newsmp, 0);
            }
        }
        svoice->sInfo = msx_newsmp.info;
        svoice->sAddr = msx_newsmp.addr;
        svoice->cFlags |= 0x20;
    }
    return 0;
}
