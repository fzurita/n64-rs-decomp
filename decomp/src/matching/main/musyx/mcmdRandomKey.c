#include "musyx_types.h"
#include "bfn_constants.h"

extern u8 synth_last_fxstarted[32];
extern u8 synth_last_started[8][16];
extern u16 sndRand(void);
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

static __inline__ u8 _mcmdSetKey_n64(SYNTH_VOICE *svoice, MSTEP *cstep) {
    svoice->curNote = (u8)(cstep->para[0] >> 8) & 0x7f;
    svoice->curDetune = (s8)(cstep->para[0] >> 16);
    if (_voiceIsLastStarted_n64(svoice) != 0) {
        inpSetMidiLastNote(svoice->midi, svoice->midiSet, svoice->curNote & 0xff);
    }
    cstep->para[0] = 4;
    return mcmdWait(svoice, cstep);
}

u8 mcmdRandomKey(SYNTH_VOICE *svoice, MSTEP *cstep) {
    u8 k1, k2, t;
    s16 i1, i2;
    u8 detune;
    if (!(u8)(cstep->para[1] >> 8)) {
        k1 = (cstep->para[0] >> 8);
        k2 = (cstep->para[0] >> 24);
        if (k1 > k2) {
            t = k1;
            k1 = k2;
            k2 = t;
        }
    } else {
        i1 = svoice->curNote - (u8)(cstep->para[0] >> 8);
        i2 = svoice->curNote + (u8)(cstep->para[0] >> 24);
        k1 = i1 < 0 ? 0 : i1 > 127 ? 127 : i1;
        k2 = i2 < 0 ? 0 : i2 > 127 ? 127 : i2;
    }
    if ((u8)cstep->para[1]) {
        detune = (sndRand() % 201) - 100;
    } else {
        detune = (u8)(cstep->para[0] >> 16);
    }
    cstep->para[0] = ((u8)detune << 16) | 0x19 | ((k1 + ((s32)sndRand() % ((k2 - k1) + 1))) * 0x100);
    cstep->para[1] = 0;
    _mcmdSetKey_n64(svoice, cstep);
    return 0;
}
