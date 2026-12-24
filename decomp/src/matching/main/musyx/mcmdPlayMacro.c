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
    /* 0x052 */ u8 setup[10];
    /* 0x05C */ u32 sInfo;
    /* 0x060 */ u32 id;
    /* 0x064 */ u8 pad_64[0xBA - 0x64];
    /* 0x0BA */ u16 allocId;
    /* 0x0BC */ u8 timeUsedByInput;
    /* 0x0BD */ u8 block;
    /* 0x0BE */ u8 vGroup;
    /* 0x0BF */ u8 pad_bf[0x1A0 - 0xBF];
} SYNTH_VOICE_RS;

extern SYNTH_VOICE_RS synthVoice[32];
extern u32 macStart(u32 id_prio_max, u16 allocId, u8 key, u8 vol, u8 panning,
                    u8 midi, u8 midiSet, u16 step, u16 trackid, u8 new_vid, u8 vGroup);

u8 mcmdPlayMacro(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    s32 key;
    u32 old_child;
    u32 macid;
    key = (u32)svoice->orgNote + (s8)(u8)(cstep->para[0] >> 8);
    macid = ((cstep->para[0] >> 16) << 16) | (((u8)(cstep->para[1] >> 16)) << 8) | ((u8)(cstep->para[1] >> 24));
    key = (key < 0) ? 0 : key > 0x7f ? 0x7f : key;
    if (svoice->fxFlag != 0) {
        key |= 0x80;
    }
    old_child = svoice->child;
    svoice->block = 1;
    svoice->child = macStart(
        macid, svoice->allocId, key, (u8)(svoice->volume >> 16), (u8)(svoice->panning >> 16),
        svoice->midi, svoice->midiSet, (u16)cstep->para[1], svoice->section, 0, svoice->vGroup);
    svoice->block = 0;
    if (svoice->child != INVALID_HANDLE_U32) {
        synthVoice[svoice->child & 0xFF].parent = svoice->id;
        if (old_child != INVALID_HANDLE_U32) {
            synthVoice[(u8)svoice->child].child = old_child;
            synthVoice[old_child & 0xFF].parent = svoice->child;
        }
    } else {
        svoice->child = old_child;
    }
    return 0;
}
