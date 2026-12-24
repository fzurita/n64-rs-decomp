#include "musyx_types.h"
#include "bfn_constants.h"

typedef struct SYNTH_VOICE_RS {
    /* 0x000 */ u32 pad_00[9];
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ u8 pad_28[0x4A - 0x28];
    /* 0x04A */ u8 midi;
    /* 0x04B */ u8 midiSet;
    /* 0x04C */ u8 pad_4c[0x8C - 0x4C];
    /* 0x08C */ u32 portTime;
    /* 0x090 */ u32 portDuration;
    /* 0x094 */ u32 portCurPitch;
    /* 0x098 */ u8 portType;
    /* 0x099 */ u8 pad_99[0xC1 - 0x99];
    /* 0x0C1 */ u8 lastNote;
    /* 0x0C2 */ u8 pad_c2[0x1A0 - 0xC2];
} SYNTH_VOICE_RS;

extern void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state);

void synthInitPortamento(SYNTH_VOICE_RS *svoice) {
    if (!(svoice->cFlags & 0x40000)) {
        if (svoice->portType == 1) {
            svoice->portTime = 0;
        } else {
            svoice->portTime = svoice->portDuration;
        }
        svoice->portCurPitch = (u32)svoice->lastNote << 16;
    }
    if (svoice->midi != INVALID_IDX_U8) {
        inpSetMidiPortState(svoice->midi, svoice->midiSet, 1);
    }
}
