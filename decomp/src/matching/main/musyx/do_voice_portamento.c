#include "musyx_types.h"
#include "bfn_constants.h"

typedef struct SYNTH_VOICE_RS {
    /* 0x000 */ u32 addr;
    /* 0x004 */ u32 curAddr;
    /* 0x008 */ u32 retAddr;
    /* 0x00C */ u32 retCurAddr;
    /* 0x010 */ u32 child;
    /* 0x014 */ u32 parent;
    /* 0x018 */ u32 vidList;
    /* 0x01C */ u32 trapEventAddr;
    /* 0x020 */ u32 trapEventCurAddr;
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ u32 age;
    /* 0x02C */ u16 ageSpeed;
    /* 0x02E */ u8 prio;
    /* 0x02F */ u8 track;
    /* 0x030 */ u32 volume;
    /* 0x034 */ u32 orgVolume;
    /* 0x038 */ u32 panning;
    /* 0x03C */ u32 panDelta;
    /* 0x040 */ s32 sweepOff[2];
    /* 0x048 */ u8 sweepCnt[2];
    /* 0x04A */ u8 midi;
    /* 0x04B */ u8 midiSet;
    /* 0x04C */ u8 fxFlag;
    /* 0x04D */ u8 section;
    /* 0x04E */ u16 orgNote;
    /* 0x050 */ u16 curNote;
    /* 0x052 */ struct {
        u8 vol;
        u8 pan;
        u8 midi;
        u8 midiSet;
        u8 section;
        u8 vGroup;
        u8 pad_58[2];
    } setup;
    /* 0x05A */ u16 pad_5a;
    /* 0x05C */ u32 sAddr;
    /* 0x060 */ u32 id;
    /* 0x064 */ u32 sInfo;
    /* 0x068 */ u16 loop;
    /* 0x06A */ u16 macroId;
    /* 0x06C */ u8 pbUpperKeyRange;
    /* 0x06D */ u8 pbLowerKeyRange;
    /* 0x06E */ u16 pad_6e;
    /* 0x070 */ u32 vibCurTime;
    /* 0x074 */ u32 vibPeriod;
    /* 0x078 */ s32 vibMod;
    /* 0x07C */ s8 vibKeyRange;
    /* 0x07D */ s8 vibCentRange;
    /* 0x07E */ u8 lfoUsedByInput[2];
    /* 0x080 */ s32 sweepAdd[2];
    /* 0x088 */ s32 envDelta;
    /* 0x08C */ u32 portTime;
    /* 0x090 */ u32 portDuration;
    /* 0x094 */ u32 portCurPitch;
    /* 0x098 */ u8 portType;
    /* 0x099 */ u8 revVolScale;
    /* 0x09A */ u8 revVolOffset;
    /* 0x09B */ u8 pad_9b;
    /* 0x09C */ u32 pad_9c[8];
    /* 0x0BC */ u8 timeUsedByInput;
    /* 0x0BD */ u8 block;
    /* 0x0BE */ u8 vGroup;
    /* 0x0BF */ u8 pad_bf;
    /* 0x0C0 */ s8 curDetune;
    /* 0x0C1 */ u8 lastNote;
    /* 0x0C2 */ u16 curOutputVolume;
    /* 0x0C4 */ CTRL_DEST ctrl[9];
    /* 0x166 */ u16 pad_166;
    /* 0x168 */ SYNTH_LFO lfo[2];
    /* 0x180 */ s16 local_vars[16];
} SYNTH_VOICE_RS;

extern u8 msx_synthInfo_voiceNum;
extern SYNTH_VOICE_RS synthVoice[32];
extern u8 hwIsActive(u32 i);
extern void vidRemoveVoiceReferences(SYNTH_VOICE_RS *svoice);
extern u32 vidMakeNew(SYNTH_VOICE_RS *svoice);
extern void voiceSetLastStarted(SYNTH_VOICE_RS *svoice);
extern void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);

u32 do_voice_portamento(u8 key, u8 midi, u8 midiSet) {
    u32 i;
    u32 vid = INVALID_HANDLE_U32;
    u32 id;
    SYNTH_VOICE_RS *sv;
    SYNTH_VOICE_RS *last_sv;
    for (i = 0, sv = synthVoice; i < msx_synthInfo_voiceNum; ++i, sv++) {
        if (sv->midi == midi && sv->midiSet == midiSet) {
            if ((sv->cFlags & 0x10) != 0 && (sv->cFlags & 0x20000008) != 0x8 && hwIsActive(i)) {
                sv->portCurPitch = (sv->curNote << 16) + ((sv->curDetune << 16) / 100);
                sv->lastNote = sv->curNote;
                sv->curNote = key + ((sv->curNote & 0xff) - (u8)sv->orgNote);
                sv->orgNote = key;
                sv->curDetune = 0;
                sv->portTime = 0;
                sv->cFlags |= 0x40000;
                vidRemoveVoiceReferences(&synthVoice[i]);
                last_sv = sv;
                if (vid == INVALID_HANDLE_U32) {
                    sv->child = INVALID_HANDLE_U32;
                    sv->parent = INVALID_HANDLE_U32;
                    vid = vidMakeNew(&synthVoice[i]);
                    id = sv->id;
                } else {
                    synthVoice[id & 0xff].child = sv->id;
                    sv->parent = id;
                    id = sv->id;
                }
            }
        }
    }
    if (vid != INVALID_HANDLE_U32) {
        voiceSetLastStarted(last_sv);
        inpSetMidiLastNote(last_sv->midi, last_sv->midiSet, last_sv->curNote);
    }
    return vid;
}
