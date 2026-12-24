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

/* --- member 1: inpResetMidiCtrl --- */
/* musyx: snd_midictrl.c (inpResetMidiCtrl, inl_prev:inpResetMidiCtrl, n64_ijim) */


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

void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);

u8 inpGetMidiLastNote(u8 midi, u8 midiSet);

void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state);

u8 inpGetMidiPortState(u8 midi, u8 midiSet);

void inpInit(SYNTH_VOICE *svoice);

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



/* --- member 5: inpSetMidiCtrl --- */
/* musyx: snd_midictrl.c (inpSetMidiCtrl, iso:inpSetMidiCtrl, n64_ijim) */


void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, u8 value) {
  if (set != 0xFF) {
    midi_ctrl[set][channel][ctrl] = value & 0x7F;
  } else {
    fx_ctrl[channel][ctrl] = value & 0x7F;
  }
}
