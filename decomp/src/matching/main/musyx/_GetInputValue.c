#include "bfn_constants.h"
#include "musyx_types.h"
extern u16 inpGetMidiCtrl(u8 ctrl, u8 channel, u8 set);
/* --- member 4: _GetInputValue --- */


u16 _GetInputValue(SYNTH_VOICE *svoice, CTRL_DEST *inp) {
    u32 i;
    u32 value;
    s32 vtmp;
    u8 ctrl;
    s32 tmp;
    CTRL_SOURCE *src;

    i = 0;
    value = 0;
    for (; i < inp->numSource; ++i) {
        src = &inp->source[i];
            ctrl = src->midiCtrl;
            if (ctrl == 0x80 || ctrl == 1 || ctrl == 10 || ctrl == 0xA0 || ctrl == 0xA1 || ctrl == 0x83 || ctrl == 0x84) {
                switch (ctrl) {
                case MIDI_INT_CTRL_LFO1:
                    tmp = svoice->lfo[0].value << 1;
                    break;
                case MIDI_INT_CTRL_LFO2:
                    tmp = svoice->lfo[1].value << 1;
                    break;
                default:
                    tmp = inpGetMidiCtrl(ctrl, svoice->midi, svoice->midiSet) - 0x2000;
                    break;
                }
                tmp = (tmp * src->scale) >> 8;
                tmp = tmp < -0x2000 ? (tmp = -0x2000) : tmp > 0x1FFF ? 0x1FFF : tmp;
                switch (src->combine) {
                case CTRL_COMBINE_SET:
                    vtmp = tmp;
                    break;
                case CTRL_COMBINE_ADD:
                    {
                        s32 d = tmp - 0x2000;
                        vtmp = value + d;
                    }
                    vtmp = vtmp < -0x2000 ? -0x2000 : vtmp > 0x1FFF ? 0x1FFF : vtmp;
                    break;
                case CTRL_COMBINE_MUL:
                    vtmp = (s32)((value - 0x2000) * tmp) >> 13;
                    vtmp = vtmp < -0x2000 ? -0x2000 : vtmp > 0x1FFF ? 0x1FFF : vtmp;
                    break;
                }
                value = vtmp + 0x2000;
            } else {
                tmp = (inpGetMidiCtrl(ctrl, svoice->midi, svoice->midiSet) * src->scale) >> 8;
                if (tmp > 0x3FFF) {
                    tmp = 0x3FFF;
                }
                switch (src->combine) {
                case CTRL_COMBINE_SET:
                    value = tmp;
                    break;
                case CTRL_COMBINE_ADD:
                    value += tmp;
                    value = value > 0x3FFF ? 0x3FFF : value;
                    break;
                case CTRL_COMBINE_MUL:
                    value = (value * tmp) >> 14;
                    value = value > 0x3FFF ? 0x3FFF : value;
                    break;
                }
            }
    }
    return value;
}

