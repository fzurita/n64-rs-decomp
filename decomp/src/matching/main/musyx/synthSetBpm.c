#include "musyx_types.h"
extern u32 synthMidiTime[9];
void synthSetBpm(u32 bpm, u8 set) {
    if (set == 0xFF) {
        set = 8;
    }
    synthMidiTime[set] = ((bpm << 3) * 1536) / 240;
}
