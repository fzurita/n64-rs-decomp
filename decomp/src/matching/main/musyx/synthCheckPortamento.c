#include "bfn_constants.h"
#include "musyx_types.h"

/* --- member 0 (head): attr_key_slot_match --- */
/* musyx: synth.c (do_voice_portamento, iso:do_voice_portamento, n64_ijim) */


extern u8 msx_synthInfo_voiceNum;
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)

extern SYNTH_VOICE synthVoice[32];

extern s32 hwIsActive();

extern void macHandleActive(void *s);

extern u32 inpGetPedal(void *s);

extern u32 inpGetPortamento(void *s);

extern u32 inpGetPitchBend(void *s);

extern u32 inpGetModulation(void *s);

extern u32 inpGetDoppler(void *s);

extern u32 inpGetVolume(void *s);

extern u32 inpGetPanning(void *s);

extern s32 inpGetSurPanning(void *s);

extern u32 inpGetPreAuxA(void *s);
#pragma pack(2)
#pragma pack()

extern void voiceSetLastStarted(SYNTH_VOICE* svoice);

extern void vidRemoveVoiceReferences(SYNTH_VOICE* svoice);

extern u32 vidMakeNew(SYNTH_VOICE* svoice);
#pragma pack(push, 1)
#pragma pack(pop)

extern void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);

extern void* dataGetLayer(u16 cid, u16* n);

extern u8 inpGetMidiPortState(u8, u8);

extern u32 macStart(u32, u16, u8, u8, u8, u8, u8, u16, u16, u8, u8, u8);

extern void* dataGetKeymap(u16 cid);

extern u32 cached_block_stride;

extern SYNTHMasterFader_n64 msx_synthMasterFader[32];

extern u8 synth_voices_block_table[38];

extern u8 msx_synthIdleWaitActive;

extern s16 sndSin(u16 x);

extern void inpSetMidiPortState(u8, u8, u8);

extern void hwStart(u32 i);

extern void hwKeyOff(u32 i);

extern u32 sndGetPitch(u8 note, u32 sInfo);

extern u32 hwScaleSemitone(u16 x);

extern void hwSetPitch(u32 i, u16 pitch);

extern void hwSetVolume(u32 i, s32 vol, s32 pan, s32 span, s32 auxa);

extern void seqStop(u32 seqId);

extern void seqPause(u32 seqId);

extern void seqMute(u32 seqId, u32 m0, u32 m1);

extern u32 vidGetInternalId(SND_VOICEID id);

extern void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, u8 value);

extern void sndConvertMs(u32* time);

extern s16 synthGlobalVariable[16];

extern void voiceInitLastStarted();

extern void synthInitAllocationAids();

extern void vidInit();

extern u32 msx_synthTrackTime[5];

extern s32 mix_tscale_den_w;

extern u8 cast_walk_enable_latch;

extern u8 sndActive;

extern FX_TAB* dataGetFX(u16 fid);

extern s32 inpFXCopyCtrl();

extern s32 mix_tscale_num_w;

/* --- member 1: StartLayer --- */
/* musyx: synth.c (StartLayer, iso:StartLayer, n64_ijim) */


static __inline__ u32 _check_port_n64(u8 key, u8 midi, u8 midiSet);

/* --- member 2: synthStartSound --- */
/* musyx: synth.c (synthStartSound, inl_prev:synthStartSound, n64_ijim) */


static __inline__ u32 _check_port_n64_g2(u8 key, u8 midi, u8 midiSet);
#define CLAMP_INV(value, min, max) ((value) < (min) ? (min) : (value) > (max) ? (max) : (value))

typedef struct SynthVoiceFaderView {
  u32 addr;
  u32 curAddr;
  u32 callStackDummy;
  u32 pad_0c;
  u32 trapEventAddr;
  u32 trapEventCurAddr;
  u32 cFlags;
  u32 child;
  u32 parent;
  u32 id;
  u32 vidList;
  u8 block;
  u8 vGroup;
  u8 studio;
  u8 midi;
  u8 midiSet;
  u8 fxFlag;
  u8 section;
  u8 prio;
  s32 age;
  u32 sAddr;
  u32 sInfo;
  u16 ageSpeed;
  u16 allocId;
  u16 macroId;
  u16 pad_46;
  u16 curNote;
  u16 orgNote;
  s8 curDetune;
  u8 lastNote;
  u16 pad_4e;
  s32 volume;
  s32 orgVolume;
  s32 envDelta;
  s32 envTarget;
  s32 envTime;
  s32 panning[2];
  s32 panDelta[2];
  u32 panTime[2];
  s32 panTarget[2];
  s32 sweepOff[2];
  s32 sweepAdd[2];
  u8 sweepNum[2];
  u8 sweepCnt[2];
  SYNTH_LFO lfo[2];
  u8 vibKeyRange;
  u8 vibCentRange;
  u8 lfoUsedByInput[2];
  u32 vibCurTime;
  u32 vibPeriod;
  s32 vibMod;
  s32 portTime;
  s32 portDuration;
  u32 portCurPitch;
  u8 portType;
  u8 pbLowerKeyRange;
  u8 pbUpperKeyRange;
  u8 pad_cf;
  u16 pbLast;
  u8 revVolScale;
  u8 revVolOffset;
  u16 loop;
  u8 timeUsedByInput;
  u8 track;
  u32 wait;
  u32 waitTime;
  u32 curTime;
  struct {
    u8 vol;
    u8 pan;
    u8 midi;
    u8 midiSet;
    u8 section;
    u8 vGroup;
    u8 studio;
    u8 itdMode;
  } setup;
  CTRL_DEST inpVolume;
  CTRL_DEST inpPanning;
  CTRL_DEST inpSurroundPanning;
  CTRL_DEST inpPitchBend;
  CTRL_DEST inpDoppler;
  CTRL_DEST inpModulation;
  CTRL_DEST inpPedal;
  CTRL_DEST inpPortamento;
  CTRL_DEST inpReverb;
  s16 local_vars[16];
  s16 curOutputVolume;
} SynthVoiceFaderView;

u32 do_voice_portamento(u8 key, u8 midi, u8 midiSet);

extern __inline__ u32 _check_port_n64(u8 key, u8 midi, u8 midiSet);

u32 StartLayer(u32 id_prio_max, u16 layerID, u8 key, u8 vol, u8 panning,
                   u8 midi, u8 midiSet, u16 step, u16 trackid, u8 vGroup, u8 studio);

extern __inline__ u32 _check_port_n64_g2(u8 key, u8 midi, u8 midiSet);

u32 synthStartSound(u32 id_prio_max, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
                             u16 step, u16 trackid, u8 vGroup, s16 prioOffset, u8 studio);

void HandleVoices(void);

s32 synthFXPanning(u32 vid, u8 pan);

s32 synthFXSurroundPanning(u32 vid, u8 span);

s32 synthFXDoppler(u32 vid, u16 doppler);

s32 synthFXPitchbend(u32 vid, u16 pb);

s32 synthFXVolume(u32 vid, u8 vol);

void synthVolume(u8 volume, u16 time, u8 vGroup, u8 seqMode, u32 seqId);

void synthPauseVolume(u8 volume, u16 time, u8 vGroup);

void synthInit(u32 mixFrq);

s32 synthSendKeyOff(u32 voiceid);

void synthSetBpm(u32 bpm, u8 set);

void synthSetMusicVolumeType(u8 vGroup, u8 type);

u32 synthIsFadeOutActive(u8 vGroup);

u32 synthFXStart(u16 fid, u8 vol, u8 pan, u8 studio);

void synthFXCloneMidiSetup(u32 destVoicePtrWord,u32 srcVoicePtrWord);

void synthHandle(void);

u32 synthGetTicksPerSec(SYNTH_VOICE *svoice);

void synthInitPortamento(SYNTH_VOICE *svoice);

u16 synthGetVolume(u32 vid);




/* --- member 22: synthCheckPortamento --- */
/* musyx: synth.c (synthCheckPortamento, iso:synthCheckPortamento, n64_ijim) */


s32 synthCheckPortamento(u8 key, u8 midi, u8 midiSet) {
  s32 v;
  if (midi != INVALID_IDX_U8 && inpGetMidiPortState(midi, midiSet) != 0) {
    if ((v = do_voice_portamento(key & 0x7f, midi, midiSet)) != -1) {
      return v;
    }
  }
  return -1;
}
