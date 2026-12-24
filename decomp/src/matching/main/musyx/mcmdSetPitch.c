#include "musyx_types.h"
#include "bfn_constants.h"

typedef struct SYNTH_VOICE_RS {
    /* 0x000 */ u8 pad_00[0x24];
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ u8 pad_28[0x50 - 0x28];
    /* 0x050 */ u16 curNote;
    /* 0x052 */ u8 pad_52[0x5C - 0x52];
    /* 0x05C */ u32 sInfo;
    /* 0x060 */ u8 pad_60[0xC0 - 0x60];
    /* 0x0C0 */ s8 curDetune;
    /* 0x0C1 */ u8 pad_c1[0x1A0 - 0xC1];
} SYNTH_VOICE_RS;

extern u16 msx_kf[13];

u8 mcmdSetPitch(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    u32 f, of, frq, ofrq, no;
    u32 i;
    frq = (u16)(cstep->para[0] >> 8);
    ofrq = svoice->sInfo & 0xFFFFFF;
    if (ofrq == frq) {
        svoice->curNote = (u8)(svoice->sInfo >> 24);
        svoice->curDetune = 0;
    } else if (ofrq < frq) {
        f = (frq << 12) / ofrq;
        of = f >> 12;
        for (no = 0; no < 11; no++) {
            if (of < (1 << (no + 1))) {
                break;
            }
        }
        f /= (1 << no);
        for (i = 11; i >= 0; i--) {
            if (f > msx_kf[i]) {
                break;
            }
        }
        svoice->curNote = (svoice->sInfo >> 24) + (no * 12) + i;
        svoice->curDetune = ((f - msx_kf[i]) * 100) / (msx_kf[i + 1] - msx_kf[i]);
    } else {
        f = (ofrq << 12) / frq;
        of = f >> 12;
        for (no = 0; no < 11; no++) {
            if (of < (1 << (no + 1))) {
                break;
            }
        }
        f /= (1 << no);
        for (i = 11; i >= 0; i--) {
            if (f > msx_kf[i]) {
                break;
            }
        }
        svoice->curNote = (svoice->sInfo >> 24) - (no * 12) - i;
        svoice->curDetune = -(((f - msx_kf[i]) * 100) / (msx_kf[i + 1] - msx_kf[i]));
    }
    svoice->cFlags |= 0x100;
    return 0;
}
