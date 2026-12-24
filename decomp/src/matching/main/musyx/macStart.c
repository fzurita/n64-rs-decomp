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
    /* 0x02F */ u8 section;
    /* 0x030 */ u32 volume;
    /* 0x034 */ u32 orgVolume;
    /* 0x038 */ u32 panning;
    /* 0x03C */ u32 panDelta;
    /* 0x040 */ s32 sweepOff[2];
    /* 0x048 */ u8 sweepNum[2];
    /* 0x04A */ u8 midi;
    /* 0x04B */ u8 midiSet;
    /* 0x04C */ u8 fxFlag;
    /* 0x04D */ u8 pad_4d;
    /* 0x04E */ u16 orgNote;
    /* 0x050 */ u16 curNote;
    /* 0x052 */ struct {
        u8 vol;
        u8 pan;
        u8 midi;
        u8 midiSet;
        u8 section;
        u8 pad_57;
    } setup;
    /* 0x058 */ u32 sAddr;
    /* 0x05C */ u32 sInfo;
    /* 0x060 */ u32 id;
    /* 0x064 */ u16 macroId;
    /* 0x066 */ u8 pad_66[0x9C - 0x66];
    /* 0x09C */ u32 wait;
    /* 0x0A0 */ u8 pad_a0[0xBA - 0xA0];
    /* 0x0BA */ u16 allocId;
    /* 0x0BC */ u8 timeUsedByInput;
    /* 0x0BD */ u8 block;
    /* 0x0BE */ u8 vGroup;
    /* 0x0BF */ u8 setupVGroup;
    /* 0x0C0 */ s8 curDetune;
    /* 0x0C1 */ u8 pad_c1[0x1A0 - 0xC1];
} SYNTH_VOICE_RS;

extern SYNTH_VOICE_RS synthVoice[32];
extern MSTEP *dataGetMacro(u16 mid);
extern u32 voiceAllocate(u8 priority, u8 maxVoices, u16 allocId, u8 fxFlag);
extern void vidRemoveVoiceReferences(SYNTH_VOICE_RS *svoice);
extern u8 hwIsActive(u32 v);
extern void inpResetMidiCtrl(u8 ch, u8 set);
extern void voiceSetPriority(SYNTH_VOICE_RS *svoice, u8 prio);
extern u32 vidMakeNew(SYNTH_VOICE_RS *svoice);

u32 macStart(u32 id_prio_max, u16 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
             u16 step, u16 trackid, u8 new_vid, u8 vGroup) {
    u32 voice;
    MSTEP *addr;
    SYNTH_VOICE_RS *svoice;
    u8 priority = (u8)(id_prio_max >> 8);
    u16 macid = id_prio_max >> 16;
    u8 maxVoices = (u8)id_prio_max;
    if ((addr = (MSTEP *)dataGetMacro(macid)) != NULL) {
        if ((voice = voiceAllocate(priority, maxVoices, allocId, key >> 7)) != INVALID_HANDLE_U32) {
            svoice = &synthVoice[voice];
            vidRemoveVoiceReferences(svoice);
            svoice->cFlags = (svoice->cFlags & 0x10) | 2;
            if (hwIsActive(voice)) {
                svoice->cFlags |= 1;
            }
            svoice->wait = 0;
            if (key & 0x80) {
                svoice->fxFlag = 1;
                key &= 0x7f;
                inpResetMidiCtrl((u8)voice, 0xFF);
                svoice->setup.midi = voice;
                svoice->setup.midiSet = INVALID_IDX_U8;
            } else {
                svoice->fxFlag = 0;
                svoice->setup.midi = midi;
                svoice->setup.midiSet = midiSet;
            }
            svoice->macroId = macid;
            svoice->allocId = allocId;
            svoice->age = 0x75300000;
            svoice->ageSpeed = 8;
            svoice->addr = (u32)addr;
            svoice->curAddr = (u32)(addr + step);
            svoice->orgNote = key;
            svoice->curNote = key;
            svoice->curDetune = 0;
            svoice->setup.vol = vol;
            svoice->setup.pan = panning;
            svoice->setup.section = trackid;
            svoice->retAddr = 0;
            svoice->child = -1;
            svoice->parent = -1;
            svoice->setupVGroup = vGroup;
            svoice->id = ((macid << 16) | (key << 8)) | voice;
            voiceSetPriority(svoice, priority);
            if (new_vid != 0) {
                return vidMakeNew(svoice);
            }
            return svoice->id;
        }
    }
    return -1;
}
