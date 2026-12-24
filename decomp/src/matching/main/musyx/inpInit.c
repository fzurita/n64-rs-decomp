#include "bfn_constants.h"
#include "musyx_types.h"
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)

extern u8 midi_ctrl[3][16][134];

extern u8 fx_ctrl[32][134];

extern void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);

extern void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state);

extern u8 midi_lastNote[8][16];

extern u8 fx_lastNote[64];

extern u8 midi_portstate[8][16];

extern u8 fx_portstate[64];

static __inline__ void _set_ctrl_raw_n64(u8 ctrl, u8 channel, u8 set, u8 value);

static __inline__ void _set_ctrl_raw_n64_g1(u8 ctrl, u8 channel, u8 set, u8 value);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)

static __inline__ u8 _inpTranslateExCtrl_inl(u8 ctrl);
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)

extern __inline__ void _set_ctrl_raw_n64(u8 ctrl, u8 channel, u8 set, u8 value);

void inpSetMidiCtrl14(u8 ctrl, u8 channel, u8 set, u16 value);

extern __inline__ void _set_ctrl_raw_n64_g1(u8 ctrl, u8 channel, u8 set, u8 value);

void inpResetMidiCtrl(u8 ch, u8 set);

u16 inpGetMidiCtrl(u8 ctrl, u8 channel, u8 set);

void inpFXCopyCtrl(u8 ctrl, SYNTH_VOICE *dvoice, SYNTH_VOICE *svoice);

u16 _GetInputValue(SYNTH_VOICE *svoice, CTRL_DEST *inp);

void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, u8 value);

void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);

u8 inpGetMidiLastNote(u8 midi, u8 midiSet);

void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state);

u8 inpGetMidiPortState(u8 midi, u8 midiSet);

void inpGetVolume(int record_base);

void inpGetPanning(int record_base);

void inpGetSurPanning(int record_base);

void inpGetPitchBend(int record_base);

void inpGetDoppler(int record_base);

void inpGetModulation(int record_base);

void inpGetPedal(int record_base);

void inpGetPortamento(int record_base);

void inpGetPreAuxA(int record_base);

s32 inpTranslateExCtrl(s32 midiCtrlByteValue);

extern __inline__ u8 _inpTranslateExCtrl_inl(u8 ctrl);

u16 inpGetExCtrl(SYNTH_VOICE *svoice, u8 ctrl);

void inpSetExCtrl(SYNTH_VOICE *svoice, u8 ctrl, s16 v);

void inpInit(SYNTH_VOICE *svoice) {
  svoice->inpVolume.source[0].midiCtrl = 7;
  svoice->inpVolume.source[0].combine = 0;
  svoice->inpVolume.source[0].scale = 0x100;
  svoice->inpVolume.numSource = 1;
  svoice->inpPanning.source[0].midiCtrl = 10;
  svoice->inpPanning.source[0].combine = 0;
  svoice->inpPanning.source[0].scale = 0x100;
  svoice->inpPanning.numSource = 1;
  svoice->inpSurroundPanning.source[0].midiCtrl = 0x83;
  svoice->inpSurroundPanning.source[0].combine = 0;
  svoice->inpSurroundPanning.source[0].scale = 0x100;
  svoice->inpSurroundPanning.numSource = 1;
  svoice->inpPitchBend.source[0].midiCtrl = 0x80;
  svoice->inpPitchBend.source[0].combine = 0;
  svoice->inpPitchBend.source[0].scale = 0x100;
  svoice->inpPitchBend.numSource = 1;
  svoice->inpModulation.source[0].midiCtrl = 1;
  svoice->inpModulation.source[0].combine = 0;
  svoice->inpModulation.source[0].scale = 0x100;
  svoice->inpModulation.numSource = 1;
  svoice->inpPedal.source[0].midiCtrl = 0x40;
  svoice->inpPedal.source[0].combine = 0;
  svoice->inpPedal.source[0].scale = 0x100;
  svoice->inpPedal.numSource = 1;
  svoice->inpPortamento.source[0].midiCtrl = 0x41;
  svoice->inpPortamento.source[0].combine = 0;
  svoice->inpPortamento.source[0].scale = 0x100;
  svoice->inpPortamento.numSource = 1;
  svoice->inpReverb.source[0].midiCtrl = 0x5B;
  svoice->inpReverb.source[0].combine = 0;
  svoice->inpReverb.source[0].scale = 0x100;
  svoice->inpReverb.numSource = 1;
  svoice->inpDoppler.source[0].midiCtrl = 0x84;
  svoice->inpDoppler.source[0].combine = 0;
  svoice->inpDoppler.source[0].scale = 0x100;
  svoice->inpDoppler.numSource = 1;
}
