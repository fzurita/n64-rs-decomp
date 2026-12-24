#include "musyx_types.h"
#include "types.h"
#include "bfn_constants.h"

extern SYNTH_VOICE synthVoice[32];

extern u8 synth_last_fxstarted[32];

extern u8 synth_last_started[3][16];

extern SAMPLE_INFO msx_newsmp;

extern u16 msx_kf[13];

extern s16 synthGlobalVariable[16];

extern u32 cached_block_stride;

extern u8 msx_synthInfo_voiceNum;

extern MSTEP staged_param_slot_a;

extern u8 DebugMacroSteps;

extern s32 hwIsActive(s32);

extern void inpInit(void *svoice);

extern void voiceFree(void *svoice);

extern MSTEP *dataGetMacro(u16 mid);

extern u32 inpGetModulation(void *svoice);

extern void *dataGetCurve(u16 cid);

extern void synthInitPortamento(void *svoice);

extern u32 sndRand();

extern void sndConvertMs();

extern void sndConvertTicks();

extern void synthFXCloneMidiSetup(SYNTH_VOICE* dest, SYNTH_VOICE* src);

extern void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);

extern s32 dataGetSample(u16 sid, SAMPLE_INFO* newsmp);

extern void hwInitSamplePlayback(u8, u8, SAMPLE_INFO *, u32);

extern u32 sndConvert2Ms(u32 time);

extern void inpSetExCtrl(void *, u8, s16);

extern u16 inpGetExCtrl(SYNTH_VOICE* svoice, u8 ctrl);

extern void hwBreak(u8 v);

extern u8 inpGetMidiLastNote(u8 midi, u8 midiSet);

extern void vidRemoveVoiceReferences();

extern void hwSetADSR(u8 v, ADSR_N64 *adsr);

extern void hwRelease(u8 v, u32 unk);

extern void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state);

extern s32 synthTicks2Samples(s32 val);

extern void voiceSetPriority(void *, u8);

extern u8 inpTranslateExCtrl(u8 ctrl);

extern u32 voiceAllocate(u8 priority, u8 maxVoices, u16 allocId, u8 fxFlag);

extern u32 vidMakeNew(SYNTH_VOICE* svoice);

extern void inpResetMidiCtrl(u8, u8);

u32 macStart(u32 id_prio_max, u16 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
                      u16 step, u16 trackid, u8 new_vid, u8 vGroup, u8 studio);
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

typedef struct SynthVoiceMacroView {
  u32 addr;
  u32 curAddr;
  u32 retAddr;
  u32 retCurAddr;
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
  u32 age;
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
  u32 volume;
  u32 orgVolume;
  s32 envDelta;
  u32 envTarget;
  u32 envTime;
  u32 panning[2];
  u32 panDelta[2];
  u32 panTime[2];
  u32 panTarget[2];
  s32 sweepOff[2];
  s32 sweepAdd[2];
  u8 sweepNum[2];
  u8 sweepCnt[2];
  SYNTH_LFO lfo[2];
  s8 vibKeyRange;
  s8 vibCentRange;
  u8 lfoUsedByInput[2];
  u32 vibCurTime;
  u32 vibPeriod;
  u32 pad_bc;
  u32 midiDirtyFlags;
  u32 portDuration;
  u32 portTime;
  u8 portType;
  u8 pbUpperKeyRange;
  u8 pbLowerKeyRange;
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
  CTRL_DEST inp47;
  CTRL_DEST inpPitchBend;
  CTRL_DEST inp48;
  CTRL_DEST inpModulation;
  CTRL_DEST inp44;
  CTRL_DEST inp45;
  CTRL_DEST inp46;
  s16 local_vars[16];
  u16 curOutputVolume;
} SynthVoiceMacroView;
#pragma pack(pop)
#define ADD_CTRL(svoice, field, flag_val) { \
  MSTEP *c = &staged_param_slot_a; \
  u32 cf = (svoice)->cFlags; \
  u32 flg = (flag_val); \
  u8 comb; \
  CTRL_DEST *dest = &(svoice)->field; \
  comb = (u8)c->para[1]; \
  if ((cf & flg) == 0 || comb == 0) { \
    (svoice)->cFlags = cf | flg; \
    dest->numSource = 0; \
  } \
  if (dest->numSource < 8) { \
    u8 idx = dest->numSource++; \
    dest->source[idx].midiCtrl = inpTranslateExCtrl((u8)(c->para[0] >> 8)); \
    dest->source[idx].combine = comb; \
    (svoice)->field.source[idx].scale = (((s16)(c->para[0] >> 16)) << 8) / 100; \
  } \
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

u32 mcmdWait(SYNTH_VOICE *svoice, MSTEP *cstep);

u32 mcmdLoop(SYNTH_VOICE *svoice, MSTEP *cstep);

u32 mcmdPlayMacro(SYNTH_VOICE *svoice, MSTEP *cstep);

extern __inline__ u8 _voiceIsLastStarted_n64(SYNTH_VOICE *svoice);

u32 mcmdAddKey(SYNTH_VOICE *svoice, MSTEP *cstep);

u32 mcmdStartSample(SYNTH_VOICE *svoice, MSTEP *cstep);

u32 mcmdVibrato(SYNTH_VOICE *svoice, MSTEP *cstep);

u32 mcmdSetPitch(SYNTH_VOICE *svoice, MSTEP *cstep);

extern __inline__ u32 _TranslateVolume_n64(u32 volume, u16 curve);

u32 DoEnvelopeCalculation(SYNTH_VOICE *svoice, MSTEP *cstep, s32 start_vol);

extern __inline__ u32 _mcmdSetKey_n64(SYNTH_VOICE *svoice, MSTEP *cstep);

u32 mcmdRandomKey(SYNTH_VOICE *svoice, MSTEP *cstep);

extern __inline__ s16 _varGet_n64(SYNTH_VOICE *svoice, u32 ctrl, u8 index);

extern __inline__ void _varSet_n64(SYNTH_VOICE *svoice, u32 ctrl, u8 index, s16 v);

u32 mcmdVarCalculation(SYNTH_VOICE *svoice, MSTEP *cstep, u8 op);

u32 mcmdIfVarCompare(SYNTH_VOICE *svoice, MSTEP *cstep, u8 cmp);

extern __inline__ void setLastStarted(SynthVoiceMacroView *svoice);

extern __inline__ u8 isLastStarted(SynthVoiceMacroView *svoice);

extern __inline__ u32 _TranslateMacroVolume_n64(u32 volume, u16 curve);

extern __inline__ u8 endOfMacro(SynthVoiceMacroView *svoice);

extern __inline__ u8 mcmdReturnInline(SynthVoiceMacroView *svoice, MSTEP *cstep);

extern __inline__ void mcmdIfKey(SynthVoiceMacroView *svoice, MSTEP *cstep);

extern __inline__ void mcmdIfVelocity(SynthVoiceMacroView *svoice, MSTEP *cstep);

extern __inline__ void mcmdIfModulation(SynthVoiceMacroView *svoice, MSTEP *cstep);

extern __inline__ void mcmdIfRandom(SynthVoiceMacroView *svoice, MSTEP *cstep);

extern __inline__ void mcmdScaleVolume(SynthVoiceMacroView *svoice, MSTEP *cstep);

extern __inline__ u8 mcmdEnvelopeInline(SynthVoiceMacroView *svoice, MSTEP *cstep);

extern __inline__ u8 mcmdFadeInInline(SynthVoiceMacroView *svoice, MSTEP *cstep);

extern __inline__ void DoPanningSetup(SynthVoiceMacroView *svoice, MSTEP *cstep, u8 pi);

extern __inline__ void mcmdSetupLFO(SynthVoiceMacroView *svoice, MSTEP *cstep);

extern __inline__ void mcmdPortamento(SynthVoiceMacroView *svoice, MSTEP *cstep);

extern __inline__ u8 mcmdGosubInline(SynthVoiceMacroView *svoice, MSTEP *cstep);

extern __inline__ u8 _mcmdSetKeyMacro_n64(SynthVoiceMacroView *svoice, MSTEP *cstep);

extern __inline__ u8 mcmdLastKeyInline(SynthVoiceMacroView *svoice, MSTEP *cstep);

extern __inline__ u8 waitMsInline(SynthVoiceMacroView *svoice, MSTEP *cstep);

extern __inline__ u8 pitchSweepInline(SynthVoiceMacroView *svoice, MSTEP *cstep, int num);

extern __inline__ void sendSingleKeyOff(u32 id);

extern __inline__ void mcmdSendKeyOff(SynthVoiceMacroView *svoice, MSTEP *cstep);

void macHandleActive(SynthVoiceMacroView *svoice);

u32 macStart(u32 id_prio_max, u16 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
                      u16 step, u16 trackid, u8 new_vid, u8 vGroup, u8 studio);

void voiceInitLastStarted();

void voiceSetLastStarted(SYNTH_VOICE *svoice);

u32 voiceIsLastStarted(SYNTH_VOICE *svoice);



void voiceResetLastStarted(struct SYNTH_VOICE *svoice) {
  u8 i;
  if ((svoice->id != INVALID_HANDLE_U32) && (svoice->midi != INVALID_IDX_U8)) {
    i = svoice->id & 0xff;
    if (svoice->midiSet == INVALID_IDX_U8) {
      if (synth_last_fxstarted[i] == i) {
        synth_last_fxstarted[i] = 0xff;
      }
    } else if (synth_last_started[svoice->midiSet][svoice->midi] == i) {
      synth_last_started[svoice->midiSet][svoice->midi] = 0xff;
    }
  }
}
