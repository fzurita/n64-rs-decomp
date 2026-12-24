#include "musyx_types.h"

extern u8 midi_ctrl[3][16][134];
extern u8 fx_ctrl[32][134];

static __inline__ void _set_ctrl_raw_n64(u8 ctrl, u8 channel, u8 set, u8 value) {
    if (set != 0xFF) {
        midi_ctrl[set][channel][ctrl] = value & 0x7F;
    } else {
        fx_ctrl[channel][ctrl] = value & 0x7F;
    }
}

void inpSetMidiCtrl14(u8 ctrl, u8 channel, u8 set, u16 value) {
    if (ctrl < 64) {
        _set_ctrl_raw_n64(ctrl & 31, channel, set, value >> 7);
        _set_ctrl_raw_n64((ctrl & 31) + 32, channel, set, value & 0x7F);
    } else if (ctrl == 128 || ctrl == 129) {
        _set_ctrl_raw_n64(ctrl & 254, channel, set, value >> 7);
        _set_ctrl_raw_n64((ctrl & 254) + 1, channel, set, value & 0x7F);
    } else {
        _set_ctrl_raw_n64(ctrl, channel, set, value >> 7);
    }
}
