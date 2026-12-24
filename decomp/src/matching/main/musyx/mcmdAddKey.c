#include "musyx_types.h"
#include "bfn_constants.h"

extern u8 synth_last_fxstarted[32];
extern u8 synth_last_started[8][16];
extern void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);
extern u8 mcmdWait(SYNTH_VOICE *svoice, MSTEP *cstep);

static __inline__ u8 _voiceIsLastStarted_n64(SYNTH_VOICE *svoice) {
    u8 i;
    if (svoice->id != INVALID_HANDLE_U32 && svoice->midi != INVALID_IDX_U8) {
        i = svoice->id & 0xFF;
        if (svoice->midiSet == INVALID_IDX_U8) {
            if (synth_last_fxstarted[i] == i) {
                return 1;
            }
        } else if (synth_last_started[svoice->midiSet][svoice->midi] == i) {
            return 1;
        }
    }
    return 0;
}

u8 mcmdAddKey(SYNTH_VOICE *svoice, MSTEP *cstep) {
    if ((u8)(cstep->para[0] >> 24) == 0) {
        svoice->curNote += (s8)(u8)(cstep->para[0] >> 8);
    } else {
        svoice->curNote = (u16)svoice->orgNote + (s16)(s8)(u8)(cstep->para[0] >> 8);
    }
    svoice->curNote = (s16)svoice->curNote < 0 ? 0 : svoice->curNote > 0x7f ? 0x7f : svoice->curNote;
    svoice->curDetune = (s8)(cstep->para[0] >> 16);
    if (_voiceIsLastStarted_n64(svoice) != 0) {
        inpSetMidiLastNote(svoice->midi, svoice->midiSet, svoice->curNote);
    }
    cstep->para[0] = 4;
    return mcmdWait(svoice, cstep);
}
