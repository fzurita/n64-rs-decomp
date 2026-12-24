#include "bfn_constants.h"
#include "musyx_types.h"
extern u16 inpGetMidiCtrl(u8 ctrl, u8 channel, u8 set);
/* --- member 21: inpGetExCtrl --- */
/* musyx: snd_midictrl.c (inpGetExCtrl, inl_prev:inpGetExCtrl, n64_ijim) */


#pragma pack(2)

#pragma pack()
#pragma pack(push, 4)


#pragma pack(pop)


#pragma pack(2)

#pragma pack()


#pragma pack(push, 1)

#pragma pack(pop)
static __inline__ u8 _inpTranslateExCtrl_inl(u8 ctrl);
static __inline__ u8 _inpTranslateExCtrl_inl(u8 ctrl) {
  switch (ctrl) {
  case MIDI_EX_CTRL_PITCHBEND:
    ctrl = 0x80;
    break;
  case MIDI_EX_CTRL_AFTERTOUCH:
    ctrl = 0x82;
    break;
  case MIDI_EX_CTRL_LFO1:
    ctrl = 0xa0;
    break;
  case MIDI_EX_CTRL_LFO2:
    ctrl = 0xa1;
    break;
  case MIDI_EX_CTRL_SURROUND_PAN:
    ctrl = 0x83;
    break;
  case MIDI_EX_CTRL_DOPPLER:
    ctrl = 0x84;
    break;
  }
  return ctrl;
}
u16 inpGetExCtrl(SYNTH_VOICE *svoice, u8 ctrl) {
  u16 v;
  switch (_inpTranslateExCtrl_inl(ctrl)) {
  case MIDI_INT_CTRL_LFO1:
    v = (svoice->lfo[0].value << 1) + 0x2000;
    break;
  case MIDI_INT_CTRL_LFO2:
    v = (svoice->lfo[1].value << 1) + 0x2000;
    break;
  default:
    v = svoice->midi != INVALID_IDX_U8 ? inpGetMidiCtrl(ctrl, svoice->midi, svoice->midiSet) : 0;
    break;
  }
  return v;
}


