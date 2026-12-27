/* Merged Pure-C TU: main/musyx/runtime/snd_midictrl (29 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "musyx_types.h"
#include "bfn_constants.h"

extern u8 g_musyx_snd_active;
extern u8 msx_synthInfo_voiceNum;
extern u8 msx_synthInfo_maxMusic;
extern u8 msx_synthInfo_maxSFX;
extern u8 synthIdleWaitActive;
extern u8 msx_synth_info_block[];
extern u8 midi_lastNote[8][16];
extern u8 fx_lastNote[64];
extern u8 midi_portstate[8][16];
extern u8 fx_portstate[64];
extern u8 midi_ctrl[8][16][134];
extern u8 fx_ctrl[64][134];

extern s32 hwInit(s32 *, u8, u16, s32);
extern void dataInitStack(void);
extern void dataInit(void);
extern void seqInit(void);
extern void synthInit(s32);
extern void hwStreamClearVoices(void);
extern void s3dInit(void);
extern void hwExit(void);
extern void s3dExit(void);
extern s32 hwInitEx(s32 *, u8, u16, s32);
extern void hwSuspend(void);
void inpFXCopyCtrl(u8 ctrl, SYNTH_VOICE *dvoice, SYNTH_VOICE *svoice);
void inpGetPreAuxA(int record_base);
s32 inpTranslateExCtrl(u8 midiCtrlByteValue);
void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);
void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state);

s32 sndInit(s32 frq, u8 voiceNum, u8 maxMusic, u8 maxSFX, u16 flags, s32 hwArg) {
    s32 ret;
    s32 sampleRate;

    g_musyx_snd_active = 0;
    if (voiceNum < 0x21U) {
        msx_synthInfo_voiceNum = voiceNum;
    } else {
        msx_synthInfo_voiceNum = 0x20;
    }
    msx_synthInfo_maxMusic = maxMusic;
    msx_synthInfo_maxSFX = maxSFX;
    ret = hwInit(&frq, msx_synthInfo_voiceNum, flags, hwArg);
    if (ret == 0) {
        sampleRate = frq;
        dataInitStack();
        dataInit();
        seqInit();
        synthIdleWaitActive = 0;
        synthInit(sampleRate);
        hwStreamClearVoices();
        s3dInit();
        g_musyx_snd_active = 1;
    }
    return ret;
}

void snd_exit_if_active(void) {
    if (g_musyx_snd_active != 0) {
        hwExit();
        s3dExit();
        g_musyx_snd_active = 0;
    }
}

s32 snd_init_ai_freq_variant(s32 frq, u8 voiceNum, u8 maxMusic, u8 maxSFX, u16 flags, s32 hwArg) {
    s32 ret;
    s32 sampleRate;

    g_musyx_snd_active = 0;
    if (voiceNum < 0x21U) {
        msx_synthInfo_voiceNum = voiceNum;
    } else {
        msx_synthInfo_voiceNum = 0x20;
    }
    msx_synthInfo_maxMusic = maxMusic;
    msx_synthInfo_maxSFX = maxSFX;
    ret = hwInitEx(&frq, msx_synthInfo_voiceNum, flags, hwArg);
    if (ret == 0) {
        sampleRate = frq;
        dataInitStack();
        dataInit();
        seqInit();
        synthIdleWaitActive = 0;
        synthInit(sampleRate);
        hwStreamClearVoices();
        s3dInit();
        g_musyx_snd_active = 1;
    }
    return ret;
}

void sndQuitEx(void) {
    if (g_musyx_snd_active != 0) {
        hwSuspend();
        s3dExit();
        g_musyx_snd_active = 0;
    }
}

u8 sndIsInstalled(void) {
    return g_musyx_snd_active;
}

void *sndGetHwInfo(void) {
    if (g_musyx_snd_active != 0) {
        return msx_synth_info_block;
    }
    return 0;
}

void sndHandle(void) {

}

static __inline__ void _set_ctrl_raw_n64_u7(u8 ctrl, u8 channel, u8 set, u8 value) {
    if (set != 0xFF) {
        midi_ctrl[set][channel][ctrl] = value & 0x7F;
    } else {
        fx_ctrl[channel][ctrl] = value & 0x7F;
    }
}

void inpSetMidiCtrl14(u8 ctrl, u8 channel, u8 set, u16 value) {
    if (ctrl < 64) {
        _set_ctrl_raw_n64_u7(ctrl & 31, channel, set, value >> 7);
        _set_ctrl_raw_n64_u7((ctrl & 31) + 32, channel, set, value & 0x7F);
    } else if (ctrl == 128 || ctrl == 129) {
        _set_ctrl_raw_n64_u7(ctrl & 254, channel, set, value >> 7);
        _set_ctrl_raw_n64_u7((ctrl & 254) + 1, channel, set, value & 0x7F);
    } else {
        _set_ctrl_raw_n64_u7(ctrl, channel, set, value >> 7);
    }
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ void _set_ctrl_raw_n64_u8(u8 ctrl, u8 channel, u8 set, u8 value) {
  if (set != 0xFF) {
    midi_ctrl[set][channel][ctrl] = value & 0x7F;
  } else {
    fx_ctrl[channel][ctrl] = value & 0x7F;
  }
}

static __inline__ void _set_ctrl_raw_n64_g1_u8(u8 ctrl, u8 channel, u8 set, u8 value) {
  if (set != 0xFF) {
    midi_ctrl[set][channel][ctrl] = value & 0x7F;
  } else {
    fx_ctrl[channel][ctrl] = value & 0x7F;
  }
}

static __inline__ u8 _inpTranslateExCtrl_inl_u8(u8 ctrl) {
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

void inpResetMidiCtrl(u8 ch, u8 set) {
  u32 i;
  if (set != 0xFF) {
    for (i = 0; i < 134; ++i) {
      midi_ctrl[set][ch][i] = 0;
    }
  } else {
    for (i = 0; i < 134; ++i) {
      fx_ctrl[ch][i] = 0;
    }
  }
  _set_ctrl_raw_n64_g1_u8(7, ch, set, 0x7F);
  _set_ctrl_raw_n64_g1_u8(10, ch, set, 0x40);
  _set_ctrl_raw_n64_g1_u8(0x80, ch, set, 0x40);
  _set_ctrl_raw_n64_g1_u8(0x81, ch, set, 0);
  _set_ctrl_raw_n64_g1_u8(0x40, ch, set, 0);
  _set_ctrl_raw_n64_g1_u8(0x41, ch, set, 0);
  _set_ctrl_raw_n64_g1_u8(0x5B, ch, set, 0);
  _set_ctrl_raw_n64_g1_u8(0x83, ch, set, 0);
  _set_ctrl_raw_n64_g1_u8(0x84, ch, set, 0x40);
  _set_ctrl_raw_n64_g1_u8(0x85, ch, set, 0);
  inpSetMidiLastNote(ch, set, 0xFF);
  inpSetMidiPortState(ch, set, 0);
}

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

u16 _GetInputValue(SYNTH_VOICE *svoice, CTRL_DEST *inp) {
    u32 i;
    u32 value;
    s32 combined;
    u8 ctrl;
    s32 srcVal;
    CTRL_SOURCE *src;

    i = 0;
    value = 0;
    for (; i < inp->numSource; ++i) {
        src = &inp->source[i];
            ctrl = src->midiCtrl;
            if (ctrl == 0x80 || ctrl == 1 || ctrl == 10 || ctrl == 0xA0 || ctrl == 0xA1 || ctrl == 0x83 || ctrl == 0x84) {
                switch (ctrl) {
                case MIDI_INT_CTRL_LFO1:
                    srcVal = svoice->lfo[0].value << 1;
                    break;
                case MIDI_INT_CTRL_LFO2:
                    srcVal = svoice->lfo[1].value << 1;
                    break;
                default:
                    srcVal = inpGetMidiCtrl(ctrl, svoice->midi, svoice->midiSet) - 0x2000;
                    break;
                }
                srcVal = (srcVal * src->scale) >> 8;
                srcVal = srcVal < -0x2000 ? (srcVal = -0x2000) : srcVal > 0x1FFF ? 0x1FFF : srcVal;
                switch (src->combine) {
                case CTRL_COMBINE_SET:
                    combined = srcVal;
                    break;
                case CTRL_COMBINE_ADD:
                    {
                        s32 d = srcVal - 0x2000;
                        combined = value + d;
                    }
                    combined = combined < -0x2000 ? -0x2000 : combined > 0x1FFF ? 0x1FFF : combined;
                    break;
                case CTRL_COMBINE_MUL:
                    combined = (s32)((value - 0x2000) * srcVal) >> 13;
                    combined = combined < -0x2000 ? -0x2000 : combined > 0x1FFF ? 0x1FFF : combined;
                    break;
                }
                value = combined + 0x2000;
            } else {
                srcVal = (inpGetMidiCtrl(ctrl, svoice->midi, svoice->midiSet) * src->scale) >> 8;
                if (srcVal > 0x3FFF) {
                    srcVal = 0x3FFF;
                }
                switch (src->combine) {
                case CTRL_COMBINE_SET:
                    value = srcVal;
                    break;
                case CTRL_COMBINE_ADD:
                    value += srcVal;
                    value = value > 0x3FFF ? 0x3FFF : value;
                    break;
                case CTRL_COMBINE_MUL:
                    value = (value * srcVal) >> 14;
                    value = value > 0x3FFF ? 0x3FFF : value;
                    break;
                }
            }
    }
    return value;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, u8 value) {
  if (set != 0xFF) {
    midi_ctrl[set][channel][ctrl] = value & 0x7F;
  } else {
    fx_ctrl[channel][ctrl] = value & 0x7F;
  }
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key) {
  if (midiSet != INVALID_IDX_U8) {
    midi_lastNote[midiSet][midi] = key;
  } else {
    fx_lastNote[midi] = key;
  }
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
u8 inpGetMidiLastNote(u8 midi, u8 midiSet) {
  if (midiSet != INVALID_IDX_U8) {
    return midi_lastNote[midiSet][midi];
  }
  return fx_lastNote[midi];
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state) {
  if (midiSet != INVALID_IDX_U8) {
    midi_portstate[midiSet][midi] = state;
  } else {
    fx_portstate[midi] = state;
  }
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
u8 inpGetMidiPortState(u8 midi, u8 midiSet) {
  if (midiSet != INVALID_IDX_U8) {
    return midi_portstate[midiSet][midi];
  }
  return fx_portstate[midi];
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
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

u16 inpGetVolume(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inpVolume);
}

u16 inpGetPanning(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inpPanning);
}

u16 inpGetSurPanning(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inpSurroundPanning);
}

u16 inpGetPitchBend(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inpPitchBend);
}

u16 inpGetDoppler(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inpDoppler);
}

u16 inpGetModulation(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inpModulation);
}

u16 inpGetPedal(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inpPedal);
}

u16 inpGetPortamento(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inpPortamento);
}

u16 inpGetReverb(SYNTH_VOICE *svoice) {
    return _GetInputValue(svoice, &svoice->inpReverb);
}

s32 inpTranslateExCtrl(u8 ctrl) {
    s32 ctrlVal;
    u8 mappedCtrl;

    mappedCtrl = ctrl;
    ctrlVal = mappedCtrl;
    switch (ctrlVal) {
    case MIDI_EX_CTRL_PITCHBEND:
        mappedCtrl = 0x80;
        break;
    case MIDI_EX_CTRL_AFTERTOUCH:
        mappedCtrl = 0x82;
        break;
    case MIDI_EX_CTRL_LFO1:
        mappedCtrl = 0xA0;
        break;
    case MIDI_EX_CTRL_LFO2:
        mappedCtrl = 0xA1;
        break;
    case MIDI_EX_CTRL_SURROUND_PAN:
        mappedCtrl = 0x83;
        break;
    case MIDI_EX_CTRL_DOPPLER:
        mappedCtrl = 0x84;
        break;
    }
    return mappedCtrl;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ u8 _inpTranslateExCtrl_inl_u27(u8 ctrl) {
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
  switch (_inpTranslateExCtrl_inl_u27(ctrl)) {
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

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ void _set_ctrl_raw_n64_u28(u8 ctrl, u8 channel, u8 set, u8 value) {
  if (set != 0xFF) {
    midi_ctrl[set][channel][ctrl] = value & 0x7F;
  } else {
    fx_ctrl[channel][ctrl] = value & 0x7F;
  }
}

static __inline__ void _set_ctrl_raw_n64_g1_u28(u8 ctrl, u8 channel, u8 set, u8 value) {
  if (set != 0xFF) {
    midi_ctrl[set][channel][ctrl] = value & 0x7F;
  } else {
    fx_ctrl[channel][ctrl] = value & 0x7F;
  }
}

static __inline__ u8 _inpTranslateExCtrl_inl_u28(u8 ctrl) {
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

void inpSetExCtrl(SYNTH_VOICE *svoice, u8 ctrl, s16 v) {
  v = v < 0 ? 0 : v > 0x3fff ? 0x3fff : v;
  switch (_inpTranslateExCtrl_inl_u28(ctrl)) {
  case MIDI_INT_CTRL_LFO2:
  case MIDI_INT_CTRL_LFO1:
    break;
  default:
    if (svoice->midi != INVALID_IDX_U8) {
      inpSetMidiCtrl14(ctrl, svoice->midi, svoice->midiSet, v);
    }
    break;
  }
}
