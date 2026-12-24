#include "musyx_types.h"
extern u8 midi_ctrl[8][16][134];
extern u8 fx_ctrl[64][134];
u16 inpGetMidiCtrl(u8 ctrl, u8 channel, u8 set) {
    if (set != 0xFF) {
        if (ctrl < 64) {
            return (midi_ctrl[set][channel][ctrl & 31] << 7) | midi_ctrl[set][channel][(ctrl & 31) + 32];
        }
        if (ctrl == 128 || ctrl == 129) {
            return (midi_ctrl[set][channel][ctrl & 254] << 7) | midi_ctrl[set][channel][(ctrl & 254) + 1];
        }
        if (ctrl < 70) {
            return midi_ctrl[set][channel][ctrl] > 63 ? 0x3FFF : 0;
        }
        if (ctrl >= 96 && ctrl <= 101) {
            return 0;
        }
        return midi_ctrl[set][channel][ctrl] << 7;
    }
    if (ctrl < 64) {
        return (fx_ctrl[channel][ctrl & 31] << 7) | fx_ctrl[channel][(ctrl & 31) + 32];
    }
    if (ctrl == 128 || ctrl == 129) {
        return (fx_ctrl[channel][ctrl & 254] << 7) | fx_ctrl[channel][(ctrl & 254) + 1];
    }
    if (ctrl < 70) {
        return fx_ctrl[channel][ctrl] > 63 ? 0x3FFF : 0;
    }
    if (ctrl >= 96 && ctrl <= 101) {
        return 0;
    }
    return fx_ctrl[channel][ctrl] << 7;
}
