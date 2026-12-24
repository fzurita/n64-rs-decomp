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
    /* 0x048 */ u8 sweepNum[2];
    /* 0x04A */ u8 midi;
    /* 0x04B */ u8 midiSet;
    /* 0x04C */ u8 fxFlag;
    /* 0x04D */ u8 section;
    /* 0x04E */ u16 orgNote;
    /* 0x050 */ u16 curNote;
    /* 0x052 */ u8 setup[8];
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

extern SYNTH_VOICE_RS synthVoice[32];
extern SYNTHMasterFader_n64 msx_synthMasterFader[32];
extern s32 mix_tscale_den_w;
extern u32 msx_synthTrackTime[9];
extern u32 D_801353a8;
extern u8 D_80138f11;
extern s16 synthGlobalVariable[16];
extern void vidInit(void);
extern void synthInitAllocationAids(void);
extern void voiceInitLastStarted(void);

void synthInit(u32 mixFrq) {
    s32 i;
    mix_tscale_den_w = mixFrq;
    D_801353a8 = 0x2800;
    msx_synthTrackTime[8] = 0x1800;
    D_80138f11 = 0;
    for (i = 0; i < 32; ++i) {
        synthVoice[i].id = INVALID_HANDLE_U32;
        synthVoice[i].addr = 0;
        synthVoice[i].cFlags = 0;
        synthVoice[i].age = 0;
        synthVoice[i].prio = 0;
        synthVoice[i].loop = 0;
        synthVoice[i].midi = INVALID_IDX_U8;
        synthVoice[i].volume = 0;
        synthVoice[i].revVolScale = 0x80;
        synthVoice[i].revVolOffset = 0;
        synthVoice[i].panning = 0x3f0000;
        synthVoice[i].sweepOff[0] = 0;
        synthVoice[i].sweepOff[1] = 0;
        synthVoice[i].sweepNum[0] = 0;
        synthVoice[i].sweepNum[1] = 0;
        synthVoice[i].block = 0;
        synthVoice[i].vGroup = 23;
        synthVoice[i].lfo[0].period = 0;
        synthVoice[i].lfo[0].value = 0;
        synthVoice[i].lfo[1].period = 0;
        synthVoice[i].lfo[1].value = 0;
        synthVoice[i].portTime = 500;
        synthVoice[i].portType = 0;
    }
    for (i = 0; i < 32; ++i) {
        msx_synthMasterFader[i].volume = 0;
        msx_synthMasterFader[i].target = 0;
        msx_synthMasterFader[i].time = 0;
        msx_synthMasterFader[i].type = 4;
        msx_synthMasterFader[i].pauseVol = 0x7f0000;
    }
    msx_synthMasterFader[31].type = 1;
    for (i = 0; i < 8; ++i) {
        msx_synthMasterFader[23 + i].type = 0;
    }
    msx_synthMasterFader[21].volume = 0x7f0000;
    msx_synthMasterFader[22].volume = 0x7f0000;
    vidInit();
    synthInitAllocationAids();
    for (i = 15; i >= 0; --i) {
        synthGlobalVariable[i] = 0;
    }
    voiceInitLastStarted();
}
