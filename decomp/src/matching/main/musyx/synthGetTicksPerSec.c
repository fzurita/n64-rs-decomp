#include "musyx_types.h"
extern u32 synthMidiTime[9];
u32 synthGetTicksPerSec(SYNTH_VOICE *svoice) {
    return synthMidiTime[svoice->midiSet == 0xFF ? 8 : svoice->midiSet];
}
