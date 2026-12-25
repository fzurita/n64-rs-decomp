/* Merged Pure-C TU: main/musyx/runtime/synthmacros (17 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "musyx_types.h"
#include "bfn_constants.h"
#include "types.h"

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
    /* 0x028 */ u8 pad_28[0x60 - 0x28];
    /* 0x060 */ u32 id;
    /* 0x064 */ u8 pad_64[0x9C - 0x64];
    /* 0x09C */ u32 wait;
    /* 0x0A0 */ u32 waitTime;
    /* 0x0A4 */ u32 curTime;
    /* 0x0A8 */ u8 pad_a8[0x1A0 - 0xA8];
} SYNTH_VOICE_RS;
typedef struct SYNTH_VOICE_RS_u1 {
    /* 0x000 */ u32 addr;
    /* 0x004 */ u32 curAddr;
    /* 0x008 */ u8 pad_08[0x24 - 0x08];
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ u8 pad_28[0x60 - 0x28];
    /* 0x060 */ u32 id;
    /* 0x064 */ u32 pad_64;
    /* 0x068 */ u16 loop;
    /* 0x06A */ u8 pad_6a[0x1A0 - 0x6A];
} SYNTH_VOICE_RS_u1;
typedef struct SYNTH_VOICE_RS_u2 {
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
} SYNTH_VOICE_RS_u2;
typedef struct SYNTH_VOICE_RS_u4 {
    /* 0x000 */ u8 pad_00[0x24];
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ u8 pad_28[0x30 - 0x28];
    /* 0x030 */ u32 volume;
    /* 0x034 */ u8 pad_34[0x58 - 0x34];
    /* 0x058 */ u32 sAddr;
    /* 0x05C */ u32 sInfo;
    /* 0x060 */ u32 id;
    /* 0x064 */ u8 pad_64[0x1A0 - 0x64];
} SYNTH_VOICE_RS_u4;
typedef struct SYNTH_VOICE_RS_u5 {
    /* 0x000 */ u8 pad_00[0x24];
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ u8 pad_28[0x6C - 0x28];
    /* 0x06C */ u32 vibCurTime;
    /* 0x070 */ u32 vibPeriod;
    /* 0x074 */ s32 vibMod;
    /* 0x078 */ s8 vibKeyRange;
    /* 0x079 */ s8 vibCentRange;
    /* 0x07A */ u8 pad_7a[0x1A0 - 0x7A];
} SYNTH_VOICE_RS_u5;
typedef struct SYNTH_VOICE_RS_u6 {
    /* 0x000 */ u8 pad_00[0x24];
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ u8 pad_28[0x50 - 0x28];
    /* 0x050 */ u16 curNote;
    /* 0x052 */ u8 pad_52[0x5C - 0x52];
    /* 0x05C */ u32 sInfo;
    /* 0x060 */ u8 pad_60[0xC0 - 0x60];
    /* 0x0C0 */ s8 curDetune;
    /* 0x0C1 */ u8 pad_c1[0x1A0 - 0xC1];
} SYNTH_VOICE_RS_u6;
typedef struct SYNTH_VOICE_RS_u7 {
    /* 0x000 */ u8 pad_00[0x24];
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ u8 pad_28[0x30 - 0x28];
    /* 0x030 */ u32 volume;
    /* 0x034 */ u8 pad_34[0x84 - 0x34];
    /* 0x084 */ s32 envDelta;
    /* 0x088 */ u32 envTarget;
    /* 0x08C */ u8 pad_8c[0xB4 - 0x8C];
    /* 0x0B4 */ u32 envTime;
    /* 0x0B8 */ u8 pad_b8[0x1A0 - 0xB8];
} SYNTH_VOICE_RS_u7;
typedef struct SYNTH_VOICE_RS_u11 {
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
    /* 0x066 */ u16 pad_66;
    /* 0x068 */ u16 loop;
    /* 0x06A */ u8 pbUpperKeyRange;
    /* 0x06B */ u8 pbLowerKeyRange;
    /* 0x06C */ u32 vibCurTime;
    /* 0x070 */ u32 vibPeriod;
    /* 0x074 */ s32 vibMod;
    /* 0x078 */ s8 vibKeyRange;
    /* 0x079 */ s8 vibCentRange;
    /* 0x07A */ u8 lfoUsedByInput[2];
    /* 0x07C */ s32 sweepAdd[2];
    /* 0x084 */ s32 envDelta;
    /* 0x088 */ u32 envTarget;
    /* 0x08C */ u32 portTime;
    /* 0x090 */ u32 portDuration;
    /* 0x094 */ u32 portCurPitch;
    /* 0x098 */ u8 portType;
    /* 0x099 */ u8 revVolScale;
    /* 0x09A */ u8 revVolOffset;
    /* 0x09B */ u8 pad_9b;
    /* 0x09C */ u32 wait;
    /* 0x0A0 */ u32 waitTime;
    /* 0x0A4 */ u32 curTime;
    /* 0x0A8 */ u32 panTime;
    /* 0x0AC */ u32 panTarget;
    /* 0x0B0 */ u8 sweepCnt[2];
    /* 0x0B2 */ u16 pad_b2;
    /* 0x0B4 */ u32 envTime;
    /* 0x0B8 */ u16 pbLast;
    /* 0x0BA */ u16 allocId;
    /* 0x0BC */ u8 timeUsedByInput;
    /* 0x0BD */ u8 block;
    /* 0x0BE */ u8 vGroup;
    /* 0x0BF */ u8 setupVGroup;
    /* 0x0C0 */ s8 curDetune;
    /* 0x0C1 */ u8 lastNote;
    /* 0x0C2 */ u16 curOutputVolume;
    /* 0x0C4 */ CTRL_DEST inpVolume;
    /* 0x0D6 */ CTRL_DEST inpPanning;
    /* 0x0E8 */ CTRL_DEST inp47;
    /* 0x0FA */ CTRL_DEST inpPitchBend;
    /* 0x10C */ CTRL_DEST inp48;
    /* 0x11E */ CTRL_DEST inpModulation;
    /* 0x130 */ CTRL_DEST inp44;
    /* 0x142 */ CTRL_DEST inp45;
    /* 0x154 */ CTRL_DEST inp46;
    /* 0x166 */ u16 pad_166;
    /* 0x168 */ SYNTH_LFO lfo[2];
    /* 0x180 */ s16 local_vars[16];
} SYNTH_VOICE_RS_u11;
typedef struct SYNTH_VOICE_RS_u12 {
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
} SYNTH_VOICE_RS_u12;

extern u8 synth_last_fxstarted[32];
extern SAMPLE_INFO msx_newsmp;
extern u16 msx_kf[13];
extern s16 synthGlobalVariable[16];
extern u32 cached_block_stride;
extern u8 msx_synthInfo_voiceNum;
extern MSTEP staged_param_slot_a;
extern u8 DebugMacroSteps;

extern void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);
extern u32 sndConvert2Ms(u32 time);
extern void *dataGetCurve(u16 cid);
extern void hwBreak(u8 v);
extern u8 inpGetMidiLastNote(u8 midi, u8 midiSet);
extern MSTEP *dataGetMacro(u16 mid);
extern void hwSetADSR(u8 v, ADSR_N64 *adsr);
extern void hwRelease(u8 v, u32 unk);
extern void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state);
extern s32 synthTicks2Samples(s32 val);
extern u8 inpTranslateExCtrl(u8 ctrl);
extern u32 voiceAllocate(u8 priority, u8 maxVoices, u16 allocId, u8 fxFlag);
extern void synthFXCloneMidiSetup(SYNTH_VOICE* dest, SYNTH_VOICE* src);
extern __inline__ u8 _voiceIsLastStarted_n64(SYNTH_VOICE *svoice);
extern __inline__ u32 _TranslateVolume_n64(u32 volume, u16 curve);
extern __inline__ u32 _mcmdSetKey_n64(SYNTH_VOICE *svoice, MSTEP *cstep);
extern __inline__ s16 _varGet_n64(SYNTH_VOICE *svoice, u32 ctrl, u8 index);
extern __inline__ void _varSet_n64(SYNTH_VOICE *svoice, u32 ctrl, u8 index, s16 v);
extern __inline__ u32 _TranslateMacroVolume_n64(u32 volume, u16 curve);
extern __inline__ void sendSingleKeyOff(u32 id);
u32 macStart(u32 id_prio_max, u16 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
             u16 step, u16 trackid, u8 new_vid, u8 vGroup);

u8 mcmdWait(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    extern u8 hwIsActive(u32 v);
    extern u16 sndRand(void);
    extern void sndConvertMs(u32 *time);
    extern void sndConvertTicks(u32 *time, SYNTH_VOICE_RS *svoice);

    u8 w;
    u32 ms;
    if ((ms = (u16)(cstep->para[1] >> 16))) {
        if ((u8)(cstep->para[0] >> 8) & 1) {
            if (svoice->cFlags & 8) {
                return 0;
            }
            svoice->cFlags |= 4;
        } else {
            svoice->cFlags &= ~4;
        }
        if ((u8)(cstep->para[0] >> 24) & 1) {
            if (!(svoice->cFlags & 0x20) && !hwIsActive(svoice->id & 0xFF)) {
                return 0;
            }
            svoice->cFlags |= 0x80000;
        } else {
            svoice->cFlags &= ~0x80000;
        }
        if ((u8)(cstep->para[0] >> 16) & 1) {
            ms = sndRand() % ms;
        }
        if (ms != INVALID_IDX_U16) {
            if ((w = ((u8)(cstep->para[1] >> 8) & 1) != 0)) {
                sndConvertMs(&ms);
            } else {
                sndConvertTicks(&ms, svoice);
            }
            if (w != 0) {
                svoice->wait = svoice->curTime + ms;
            } else {
                svoice->wait = svoice->waitTime + ms;
                if (!(svoice->wait > svoice->curTime)) {
                    svoice->waitTime = svoice->wait;
                    svoice->wait = 0;
                }
            }
        } else {
            svoice->wait = -1;
        }
        return svoice->wait != 0;
    }
    return 0;
}

u8 mcmdLoop(SYNTH_VOICE_RS_u1 *svoice, MSTEP *cstep) {
    extern u16 sndRand(void);
    extern u8 hwIsActive(u32 v);

    if (svoice->loop == 0) {
        if ((u16)(cstep->para[0] >> 16) & 1) {
            svoice->loop = sndRand() % (u16)(cstep->para[1] >> 16);
        } else {
            svoice->loop = (u16)(cstep->para[1] >> 16);
        }
        if (svoice->loop == INVALID_IDX_U16) {
            goto skip;
        }
        ++svoice->loop;
    } else if (svoice->loop == INVALID_IDX_U16) {
        goto skip;
    }
    if (--svoice->loop != 0) {
    skip:
        if (((u8)(cstep->para[0] >> 8) & 1) != 0 && (svoice->cFlags & 0x20000008) == 0x00000008) {
            svoice->loop = 0;
            return 0;
        }
        if (((u8)(cstep->para[0] >> 24) & 1) != 0 && !(svoice->cFlags & 0x20) && !hwIsActive(svoice->id & 0xFF)) {
            svoice->loop = 0;
            return 0;
        }
        svoice->curAddr = (u32)((MSTEP *)svoice->addr + (u16)cstep->para[1]);
    }
    return 0;
}

u8 mcmdPlayMacro(SYNTH_VOICE_RS_u2 *svoice, MSTEP *cstep) {
    extern SYNTH_VOICE_RS_u2 synthVoice[32];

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

static __inline__ u8 _voiceIsLastStarted_n64_u3(SYNTH_VOICE *svoice) {
    extern u8 synth_last_started[8][16];

    u8 i;
    if (svoice->id != INVALID_HANDLE_U32 && svoice->midi != INVALID_IDX_U8) {
        i = svoice->id & 0xFF;
        if (svoice->midiSet == INVALID_IDX_U8) {
            if (synth_last_fxstarted[i] == i) {
                return 1;
            }
        } else if (synth_last_started[svoice->midiSet][svoice->midi] == i) {
            return 1;
        }
    }
    return 0;
}

u8 mcmdAddKey(SYNTH_VOICE *svoice, MSTEP *cstep) {
    if ((u8)(cstep->para[0] >> 24) == 0) {
        svoice->curNote += (s8)(u8)(cstep->para[0] >> 8);
    } else {
        svoice->curNote = (u16)svoice->orgNote + (s16)(s8)(u8)(cstep->para[0] >> 8);
    }
    svoice->curNote = (s16)svoice->curNote < 0 ? 0 : svoice->curNote > 0x7f ? 0x7f : svoice->curNote;
    svoice->curDetune = (s8)(cstep->para[0] >> 16);
    if (_voiceIsLastStarted_n64_u3(svoice) != 0) {
        inpSetMidiLastNote(svoice->midi, svoice->midiSet, svoice->curNote);
    }
    cstep->para[0] = 4;
    return mcmdWait(svoice, cstep);
}

u8 mcmdStartSample(SYNTH_VOICE_RS_u4 *svoice, MSTEP *cstep) {
    extern s32 dataGetSample(u16 sid, SAMPLE_INFO *newsmp);
    extern void hwInitSamplePlayback(u32 v, SAMPLE_INFO *smp, u32 defAdsr);

    if (dataGetSample((u16)(cstep->para[0] >> 8), &msx_newsmp) == 0) {
        switch ((u8)(cstep->para[0] >> 24)) {
        case MAC_SMP_OFF_FIXED:
            msx_newsmp.offset = cstep->para[1];
            break;
        case MAC_SMP_OFF_INV_VEL:
            msx_newsmp.offset = ((0x7f - (u16)(svoice->volume >> 16)) * cstep->para[1]) / 0x7f;
            break;
        case MAC_SMP_OFF_VEL:
            msx_newsmp.offset = ((u16)(svoice->volume >> 16) * cstep->para[1]) / 0x7f;
            break;
        default:
            msx_newsmp.offset = 0;
            break;
        }
        if (msx_newsmp.offset >= msx_newsmp.length) {
            msx_newsmp.offset = msx_newsmp.length - 1;
        }
        {
            u32 v = svoice->id & 0xFF;
            if ((svoice->cFlags & 0x200) == 0) {
                hwInitSamplePlayback(v, &msx_newsmp, 1);
            } else {
                hwInitSamplePlayback(v, &msx_newsmp, 0);
            }
        }
        svoice->sInfo = msx_newsmp.info;
        svoice->sAddr = msx_newsmp.addr;
        svoice->cFlags |= 0x20;
    }
    return 0;
}

u8 mcmdVibrato(SYNTH_VOICE_RS_u5 *svoice, MSTEP *cstep) {
    extern void sndConvertMs(u32 *time);
    extern void sndConvertTicks(u32 *time, SYNTH_VOICE_RS_u5 *svoice);

    u32 time;
    s8 kr;
    s8 cr;
    if ((u8)(cstep->para[0] >> 0x18) & 3) {
        svoice->cFlags |= 0x4000;
    } else {
        svoice->cFlags &= ~0x4000;
    }
    time = (u16)(cstep->para[1] >> 0x10);
    if ((u8)(cstep->para[1] >> 8) & 1) {
        sndConvertMs(&time);
    } else {
        sndConvertTicks(&time, svoice);
    }
    if (time) {
        svoice->cFlags |= 0x2000;
        svoice->vibPeriod = time;
        kr = (s8)(cstep->para[0] >> 8);
        cr = (s8)(cstep->para[0] >> 16);
        if (kr < 0) {
            if (cr < 0) {
                svoice->vibCentRange = -cr;
            } else {
                svoice->vibCentRange = cr;
            }
            svoice->vibKeyRange = -kr;
            svoice->vibCurTime = svoice->vibPeriod / 2;
        } else {
            if (cr < 0) {
                if (kr == 0) {
                    svoice->vibCentRange = -cr;
                    svoice->vibCurTime = svoice->vibPeriod / 2;
                } else {
                    --kr;
                    svoice->vibCentRange = 100 - cr;
                    svoice->vibCurTime = 0;
                }
            } else {
                svoice->vibCentRange = cr;
                svoice->vibCurTime = 0;
            }
            svoice->vibKeyRange = kr;
        }
    } else {
        svoice->cFlags &= ~0x2000;
    }
    return 0;
}

u8 mcmdSetPitch(SYNTH_VOICE_RS_u6 *svoice, MSTEP *cstep) {
    u32 f, of, frq, ofrq, no;
    u32 i;
    frq = (u16)(cstep->para[0] >> 8);
    ofrq = svoice->sInfo & 0xFFFFFF;
    if (ofrq == frq) {
        svoice->curNote = (u8)(svoice->sInfo >> 24);
        svoice->curDetune = 0;
    } else if (ofrq < frq) {
        f = (frq << 12) / ofrq;
        of = f >> 12;
        for (no = 0; no < 11; no++) {
            if (of < (1 << (no + 1))) {
                break;
            }
        }
        f /= (1 << no);
        for (i = 11; i >= 0; i--) {
            if (f > msx_kf[i]) {
                break;
            }
        }
        svoice->curNote = (svoice->sInfo >> 24) + (no * 12) + i;
        svoice->curDetune = ((f - msx_kf[i]) * 100) / (msx_kf[i + 1] - msx_kf[i]);
    } else {
        f = (ofrq << 12) / frq;
        of = f >> 12;
        for (no = 0; no < 11; no++) {
            if (of < (1 << (no + 1))) {
                break;
            }
        }
        f /= (1 << no);
        for (i = 11; i >= 0; i--) {
            if (f > msx_kf[i]) {
                break;
            }
        }
        svoice->curNote = (svoice->sInfo >> 24) - (no * 12) - i;
        svoice->curDetune = -(((f - msx_kf[i]) * 100) / (msx_kf[i + 1] - msx_kf[i]));
    }
    svoice->cFlags |= 0x100;
    return 0;
}

static __inline__ u32 _TranslateVolume_n64_u7(u32 volume, u16 curve) {
    u8 *ptr;
    u32 vlow;
    u32 vhigh;
    s32 d;
    if (curve != 0) {
        if ((ptr = (u8 *)dataGetCurve(curve))) {
            vhigh = (volume >> 16) & 0xFFFF;
            vlow = volume & 0xFFFF;
            if (vhigh < 0x7f) {
                d = (ptr[vhigh + 1] - ptr[vhigh]) * vlow;
                volume = ((u32)ptr[vhigh] << 16) + d;
            } else {
                volume = ptr[vhigh] << 16;
            }
        }
    }
    return volume;
}

u8 DoEnvelopeCalculation(SYNTH_VOICE_RS_u7 *svoice, MSTEP *cstep, s32 start_vol) {
    extern void sndConvertMs(u32 *time);
    extern void sndConvertTicks(u32 *time, SYNTH_VOICE_RS_u7 *svoice);

    u32 tvol;
    s32 mstime;
    u16 curve;
    svoice->envTime = (u16)(cstep->para[1] >> 16);
    if ((u8)(cstep->para[1] >> 8) & 1) {
        sndConvertMs(&svoice->envTime);
    } else {
        sndConvertTicks(&svoice->envTime, svoice);
    }
    mstime = sndConvert2Ms(svoice->envTime);
    if (mstime == 0) {
        mstime = 1;
    }
    tvol = (svoice->volume * (u8)(cstep->para[0] >> 8)) >> 7;
    tvol += (u8)(cstep->para[0] >> 16) << 16;
    if (tvol > 0x7f0000) {
        tvol = 0x7f0000;
    }
    curve = (u8)cstep->para[1];
    curve |= (u8)(cstep->para[0] >> 24) << 8;
    tvol = _TranslateVolume_n64_u7(tvol, curve);
    svoice->envTarget = tvol;
    svoice->envDelta = (s32)(tvol - start_vol) / mstime;
    svoice->volume = start_vol;
    svoice->cFlags |= 0x10000;
    return 0;
}

static __inline__ u8 _voiceIsLastStarted_n64_u8(SYNTH_VOICE *svoice) {
    extern u8 synth_last_started[8][16];

    u8 i;
    if (svoice->id != INVALID_HANDLE_U32 && svoice->midi != INVALID_IDX_U8) {
        i = svoice->id & 0xFF;
        if (svoice->midiSet == INVALID_IDX_U8) {
            if (synth_last_fxstarted[i] == i) {
                return 1;
            }
        } else if (synth_last_started[svoice->midiSet][svoice->midi] == i) {
            return 1;
        }
    }
    return 0;
}

static __inline__ u8 _mcmdSetKey_n64_u8(SYNTH_VOICE *svoice, MSTEP *cstep) {
    svoice->curNote = (u8)(cstep->para[0] >> 8) & 0x7f;
    svoice->curDetune = (s8)(cstep->para[0] >> 16);
    if (_voiceIsLastStarted_n64_u8(svoice) != 0) {
        inpSetMidiLastNote(svoice->midi, svoice->midiSet, svoice->curNote & 0xff);
    }
    cstep->para[0] = 4;
    return mcmdWait(svoice, cstep);
}

u8 mcmdRandomKey(SYNTH_VOICE *svoice, MSTEP *cstep) {
    extern u16 sndRand(void);

    u8 k1, k2, t;
    s16 i1, i2;
    u8 detune;
    if (!(u8)(cstep->para[1] >> 8)) {
        k1 = (cstep->para[0] >> 8);
        k2 = (cstep->para[0] >> 24);
        if (k1 > k2) {
            t = k1;
            k1 = k2;
            k2 = t;
        }
    } else {
        i1 = svoice->curNote - (u8)(cstep->para[0] >> 8);
        i2 = svoice->curNote + (u8)(cstep->para[0] >> 24);
        k1 = i1 < 0 ? 0 : i1 > 127 ? 127 : i1;
        k2 = i2 < 0 ? 0 : i2 > 127 ? 127 : i2;
    }
    if ((u8)cstep->para[1]) {
        detune = (sndRand() % 201) - 100;
    } else {
        detune = (u8)(cstep->para[0] >> 16);
    }
    cstep->para[0] = ((u8)detune << 16) | 0x19 | ((k1 + ((s32)sndRand() % ((k2 - k1) + 1))) * 0x100);
    cstep->para[1] = 0;
    _mcmdSetKey_n64_u8(svoice, cstep);
    return 0;
}

static __inline__ s16 _varGet_n64_u9(SYNTH_VOICE *svoice, u8 ctrl, u8 index) {
    extern s16 inpGetExCtrl(SYNTH_VOICE *svoice, u8 ctrl);

    if (ctrl != 0) {
        return inpGetExCtrl(svoice, index);
    }
    index &= 0x1F;
    return index < 16 ? svoice->local_vars[index] : synthGlobalVariable[index - 16];
}

static __inline__ void _varSet_n64_u9(SYNTH_VOICE *svoice, u8 ctrl, u8 index, s16 v) {
    extern void inpSetExCtrl(SYNTH_VOICE *svoice, u8 ctrl, s16 val);

    if (ctrl != 0) {
        inpSetExCtrl(svoice, index, v);
        return;
    }
    index &= 0x1F;
    if (index < 16) {
        svoice->local_vars[index] = v;
        return;
    }
    synthGlobalVariable[index - 16] = v;
}

u8 mcmdVarCalculation(SYNTH_VOICE *svoice, MSTEP *cstep, u8 op) {
    s16 s1;
    s16 s2;
    s32 t;
    s1 = _varGet_n64_u9(svoice, cstep->para[0] >> 24, cstep->para[1]);
    if (op == 4) {
        s2 = cstep->para[1] >> 8;
    } else {
        s2 = _varGet_n64_u9(svoice, cstep->para[1] >> 8, cstep->para[1] >> 16);
    }
    switch (op) {
    case MAC_VAR_OP_ADD_IMM:
    case MAC_VAR_OP_ADD:
        t = (s1 + s2);
        break;
    case MAC_VAR_OP_SUB:
        t = (s1 - s2);
        break;
    case MAC_VAR_OP_MUL:
        t = (s1 * s2);
        break;
    case MAC_VAR_OP_DIV:
        t = s2 != 0 ? (s1 / s2) : 0;
        break;
    }
    _varSet_n64_u9(svoice, cstep->para[0] >> 8, cstep->para[0] >> 16,
                (t < -0x8000 ? -0x8000 : t > 0x7FFF ? 0x7FFF : t));
    return 0;
}

static __inline__ s16 _varGet_n64_u10(SYNTH_VOICE *svoice, u8 ctrl, u8 index) {
    extern s16 inpGetExCtrl(SYNTH_VOICE *svoice, u8 ctrl);

    if (ctrl != 0) {
        return inpGetExCtrl(svoice, index);
    }
    index &= 0x1F;
    return index < 16 ? svoice->local_vars[index] : synthGlobalVariable[index - 16];
}

u8 mcmdIfVarCompare(SYNTH_VOICE *svoice, MSTEP *cstep, u8 cmp) {
    s16 a;
    s16 b;
    u8 result;
    a = _varGet_n64_u10(svoice, cstep->para[0] >> 8, cstep->para[0] >> 16);
    b = _varGet_n64_u10(svoice, cstep->para[0] >> 24, cstep->para[1]);
    switch (cmp) {
    case MAC_VAR_CMP_EQ:
        result = (a == b);
        break;
    case MAC_VAR_CMP_LT:
        result = (a < b);
        break;
    }
    if ((u8)(cstep->para[1] >> 8) != 0) {
        result = !result;
    }
    if ((u8)result != 0) {
        svoice->curAddr = (u32)((MSTEP *)svoice->addr + (u16)(cstep->para[1] >> 0x10));
    }
    return 0;
}

static __inline__ void setLastStarted_u11(SYNTH_VOICE_RS_u11 *svoice) {
    extern u8 synth_last_started[8][16];

    u8 v;
    if (svoice->id != INVALID_HANDLE_U32 && svoice->midi != INVALID_IDX_U8) {
        v = (u8)svoice->id;
        if (svoice->midiSet == INVALID_IDX_U8) {
            synth_last_fxstarted[v] = v;
        } else {
            synth_last_started[svoice->midiSet][svoice->midi] = v;
        }
    }
}

static __inline__ u8 isLastStarted_u11(SYNTH_VOICE_RS_u11 *svoice) {
    extern u8 synth_last_started[8][16];

    u8 v;
    if (svoice->id != INVALID_HANDLE_U32 && svoice->midi != INVALID_IDX_U8) {
        v = (u8)svoice->id;
        if (svoice->midiSet == INVALID_IDX_U8) {
            if (synth_last_fxstarted[v] == v) {
                return 1;
            }
        } else {
            if (synth_last_started[svoice->midiSet][svoice->midi] == v) {
                return 1;
            }
        }
    }
    return 0;
}

static __inline__ u32 _TranslateMacroVolume_n64_u11(u32 volume, u16 curve) {
    u8 *ptr;
    u32 vlow;
    u32 vhigh;
    s32 d;
    if (curve != 0) {
        if ((ptr = (u8 *)dataGetCurve(curve))) {
            vhigh = (volume >> 16) & 0xFFFF;
            vlow = volume & 0xFFFF;
            if (vhigh < 0x7f) {
                d = (ptr[vhigh + 1] - ptr[vhigh]) * vlow;
                volume = ((u32)ptr[vhigh] << 16) + d;
            } else {
                volume = ptr[vhigh] << 16;
            }
        }
    }
    return volume;
}

static __inline__ u8 endOfMacro_u11(SYNTH_VOICE_RS_u11 *svoice) {
    extern void voiceFree(SYNTH_VOICE_RS_u11 *svoice);
    extern void vidRemoveVoiceReferences(SYNTH_VOICE_RS_u11 *svoice);

    vidRemoveVoiceReferences(svoice);
    voiceFree(svoice);
    return 1;
}

static __inline__ u8 mcmdReturnInline_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    if ((u8)(cstep->para[0] >> 8) == 0 || svoice->retAddr == 0) {
        return endOfMacro_u11(svoice);
    }
    svoice->addr = (u32)svoice->retAddr;
    svoice->curAddr = (u32)svoice->retCurAddr;
    return 0;
}

static __inline__ u8 mcmdIfKey_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    MSTEP *addr;
    if (svoice->curNote >= ((u8)(cstep->para[0] >> 8))) {
        if ((addr = dataGetMacro((cstep->para[0] >> 0x10))) != 0) {
            svoice->addr = (u32)addr;
            svoice->curAddr = (u32)(addr + (u16)cstep->para[1]);
        }
    }
    return 0;
}

static __inline__ u8 mcmdIfVelocity_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    MSTEP *addr;
    if (((u16)(svoice->volume >> 0x10)) >= (u8)(cstep->para[0] >> 8)) {
        if ((addr = dataGetMacro((cstep->para[0] >> 0x10))) != 0) {
            svoice->addr = (u32)addr;
            svoice->curAddr = (u32)(addr + (u16)cstep->para[1]);
        }
    }
    return 0;
}

static __inline__ u8 mcmdIfModulation_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    extern u16 inpGetModulation(SYNTH_VOICE_RS_u11 *svoice);

    MSTEP *addr;
    u8 mod;
    if (svoice->midi != INVALID_IDX_U8) {
        mod = inpGetModulation(svoice) >> 7;
        if (mod >= (u8)(cstep->para[0] >> 8)) {
            if ((addr = dataGetMacro(cstep->para[0] >> 0x10)) != 0) {
                svoice->addr = (u32)addr;
                svoice->curAddr = (u32)(addr + (u16)(cstep->para[1]));
            }
        }
    }
    return 0;
}

static __inline__ u8 mcmdIfRandom_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    extern u16 sndRand(void);

    MSTEP *addr;
    if ((u8)sndRand() >= (u8)(cstep->para[0] >> 8)) {
        if ((addr = dataGetMacro(cstep->para[0] >> 0x10)) != 0) {
            svoice->addr = (u32)addr;
            svoice->curAddr = (u32)(addr + (u16)cstep->para[1]);
        }
    }
    return 0;
}

static __inline__ u8 mcmdScaleVolume_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    u16 curve;
    if ((u8)(cstep->para[1] >> 8) == 0) {
        svoice->volume = (svoice->volume * (u8)(cstep->para[0] >> 8)) >> 7;
    } else {
        svoice->volume = (svoice->orgVolume * (u8)(cstep->para[0] >> 8)) >> 7;
    }
    svoice->volume += (u8)(cstep->para[0] >> 16) << 16;
    if (svoice->volume > 0x7F0000) {
        svoice->volume = 0x7F0000;
    }
    curve = (u8)cstep->para[1];
    curve |= (u8)(cstep->para[0] >> 24) << 8;
    svoice->volume = _TranslateMacroVolume_n64_u11(svoice->volume, curve);
    return 0;
}

static __inline__ u8 mcmdEnvelopeInline_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    return DoEnvelopeCalculation(svoice, cstep, svoice->volume);
}

static __inline__ u8 mcmdFadeInInline_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    return DoEnvelopeCalculation(svoice, cstep, 0);
}

static __inline__ u8 DoPanningSetup_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    extern void sndConvertMs(u32 *time);

    u16 w;
    s32 d;
    svoice->cFlags |= 0x8000;
    w = (u16)(cstep->para[0] >> 16);
    svoice->panTime = w;
    sndConvertMs(&svoice->panTime);
    d = (s8)cstep->para[1] << 16;
    svoice->panning = ((u8)(cstep->para[0] >> 8)) << 16;
    svoice->panTarget = d + svoice->panning;
    if (svoice->panTime != 0) {
        svoice->panDelta = (u32)d / w;
    } else {
        svoice->panDelta = d;
    }
    return 0;
}

static __inline__ u8 mcmdSetupLFO_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    extern void sndConvertMs(u32 *time);

    u32 time;
    u8 n;
    n = (u8)(cstep->para[0] >> 8);
    time = (u16)(cstep->para[0] >> 16);
    sndConvertMs(&time);
    if (svoice->lfo[n].period != 0) {
        svoice->lfo[n].time = 0;
    }
    svoice->lfo[n].period = time;
    return 0;
}

static __inline__ u8 mcmdPortamento_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    extern void sndConvertMs(u32 *time);
    extern void sndConvertTicks(u32 *time, SYNTH_VOICE_RS_u11 *svoice);
    extern void synthInitPortamento(SYNTH_VOICE_RS_u11 *svoice);

    u32 time;
    svoice->portType = cstep->para[0] >> 16;
    time = (u16)(cstep->para[1] >> 16);
    if ((u8)(cstep->para[1] >> 8) & 1) {
        sndConvertMs(&time);
    } else {
        sndConvertTicks(&time, svoice);
    }
    svoice->portDuration = time;
    switch ((u8)(cstep->para[0] >> 8)) {
    case MAC_PORTAMENTO_OFF:
        svoice->cFlags = (svoice->cFlags & ~0x800) | 0x1000;
        if (svoice->midi != INVALID_IDX_U8) {
            inpSetMidiPortState(svoice->midi, svoice->midiSet, 0);
        }
        break;
    case MAC_PORTAMENTO_ON:
        if (!(svoice->cFlags & 0x800)) {
            synthInitPortamento(svoice);
        }
        svoice->cFlags |= 0x1800;
        break;
    }
    return 0;
}

static __inline__ u8 mcmdGosubInline_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    MSTEP *a = dataGetMacro((u16)(cstep->para[0] >> 16));
    if (a != 0) {
        svoice->retAddr = (u32)svoice->addr;
        svoice->retCurAddr = (u32)svoice->curAddr;
        svoice->addr = (u32)a;
        svoice->curAddr = (u32)(a + (u16)cstep->para[1]);
        return 0;
    }
    return endOfMacro_u11(svoice);
}

static __inline__ u8 _mcmdSetKeyMacro_n64_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    svoice->curNote = (u8)(cstep->para[0] >> 8) & 0x7f;
    svoice->curDetune = (s8)(cstep->para[0] >> 16);
    if (isLastStarted_u11(svoice) != 0) {
        inpSetMidiLastNote(svoice->midi, svoice->midiSet, (u8)svoice->curNote);
    }
    cstep->para[0] = 4;
    return mcmdWait(svoice, cstep);
}

static __inline__ u8 mcmdLastKeyInline_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    svoice->curNote = svoice->lastNote + (s8)(u8)(cstep->para[0] >> 8);
    svoice->curNote = (s16)svoice->curNote < 0 ? 0 : svoice->curNote > 0x7f ? 0x7f : svoice->curNote;
    svoice->curDetune = (s8)(cstep->para[0] >> 16);
    if (svoice->midi != INVALID_IDX_U8) {
        inpSetMidiLastNote(svoice->midi, svoice->midiSet, (u8)svoice->curNote);
    }
    cstep->para[0] = 4;
    return mcmdWait(svoice, cstep);
}

static __inline__ u8 waitMsInline_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    F5_U32_B2(&cstep->para[1]) = 1;
    return mcmdWait(svoice, cstep);
}

static __inline__ u8 pitchSweepInline_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep, int num) {
    s32 d;
    svoice->sweepOff[num] = 0;
    svoice->sweepNum[num] = (u8)(cstep->para[0] >> 8);
    svoice->sweepCnt[num] = svoice->sweepNum[num];
    d = (s16)(cstep->para[0] >> 16);
    if (d >= 0) {
        d = synthTicks2Samples(d);
    } else {
        d = -synthTicks2Samples(-d);
    }
    svoice->sweepAdd[num] = d << 16;
    cstep->para[0] = 0;
    return mcmdWait(svoice, cstep);
}

static __inline__ void sendSingleKeyOff_u11(u32 id) {
    extern SYNTH_VOICE_RS_u11 synthVoice[32];

    if (id != INVALID_HANDLE_U32) {
        u32 idx = id & 0xFF;
        if (synthVoice[idx].id == id) {
            synthVoice[idx].cFlags |= 8;
        }
    }
}

static __inline__ u8 mcmdSendKeyOff_u11(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    extern SYNTH_VOICE_RS_u11 synthVoice[32];

    u32 voiceid;
    u32 i;
    voiceid = (svoice->orgNote + (cstep->para[0] & 0xFF00)) | (((u16)(cstep->para[0] >> 16)) << 16);
    for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
        if (synthVoice[i].id == (voiceid | i)) {
            sendSingleKeyOff_u11(voiceid | i);
        }
    }
    return 0;
}

static __inline__ void _varSet_n64_u11(SYNTH_VOICE_RS_u11 *svoice, u8 ctrl, u8 index, s16 v) {
    extern void inpSetExCtrl(SYNTH_VOICE_RS_u11 *svoice, u8 ctrl, s16 val);

    if (ctrl != 0) {
        inpSetExCtrl(svoice, index, v);
        return;
    }
    index &= 0x1F;
    if (index < 16) {
        svoice->local_vars[index] = v;
        return;
    }
    synthGlobalVariable[index - 16] = v;
}

static __inline__ u8 mcmdSetVar(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    _varSet_n64_u11(svoice, cstep->para[0] >> 8, cstep->para[0] >> 16, (s16)cstep->para[1]);
    return 0;
}

static __inline__ u8 mcmdKeyPanning(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    s32 delta = (svoice->curNote << 16) - (((u8)(cstep->para[0] >> 16)) << 16);
    s32 scale = (s8)(cstep->para[0] >> 8);
    delta = (delta * scale) >> 7;
    delta += ((u8)(cstep->para[0] >> 24)) << 16;
    delta = delta < 0 ? 0 : delta > 0x7F0000 ? 0x7F0000 : delta;
    svoice->panning = delta;
    return 0;
}

static __inline__ u8 mcmdSetADSR(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    u16 *p = (u16 *)dataGetCurve((u16)(cstep->para[0] >> 8));
    if (p != 0) {
        ADSR_N64 adsr;
        adsr.atime = (p[0] >> 8) | (p[0] << 8);
        adsr.dtime = (p[1] >> 8) | (p[1] << 8);
        adsr.slevel = (p[2] >> 8) | (p[2] << 8);
        adsr.rtime = (p[3] >> 8) | (p[3] << 8);
        hwSetADSR((u8)svoice->id, &adsr);
        svoice->cFlags |= 0x200;
    }
    return 0;
}

static __inline__ u8 mcmdTrapEvent(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    MSTEP *a = dataGetMacro((u16)(cstep->para[0] >> 16));
    if (a != 0) {
        svoice->trapEventAddr = (u32)a;
        svoice->trapEventCurAddr = (u32)(a + (u16)cstep->para[1]);
    }
    return 0;
}

static __inline__ u8 mcmdAddAgeCount(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    s32 age = (svoice->age >> 15) + (s16)(cstep->para[0] >> 16);
    if (age < 0) {
        svoice->age = 0;
    } else if (age > 0xFFFF) {
        svoice->age = 0x7FFF8000;
    } else {
        svoice->age = age << 15;
    }
    return 0;
}

static __inline__ u8 mcmdSetPriority(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    extern void voiceSetPriority(SYNTH_VOICE_RS_u11 *svoice, u8 prio);

    voiceSetPriority(svoice, (u8)(cstep->para[0] >> 8));
    return 0;
}

static __inline__ u8 mcmdAddPriority(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    extern void voiceSetPriority(SYNTH_VOICE_RS_u11 *svoice, u8 prio);

    s16 d = (s16)(cstep->para[0] >> 16);
    s16 p = svoice->prio + d;
    p = p < 0 ? 0 : p > 0xFF ? 0xFF : p;
    voiceSetPriority(svoice, (u8)p);
    return 0;
}

static __inline__ u8 mcmdAgeCountSpeed(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    if (cstep->para[1] != 0) {
        svoice->ageSpeed = (svoice->age >> 8) / cstep->para[1];
    } else {
        svoice->ageSpeed = 0;
    }
    return 0;
}

static __inline__ u8 mcmdAgeCountVel(SYNTH_VOICE_RS_u11 *svoice, MSTEP *cstep) {
    u32 age = (u16)(cstep->para[0] >> 16) + (((u32)(u16)(svoice->volume >> 16) * (u16)cstep->para[1]) >> 7);
    svoice->age = age > 60000 ? 0x75300000 : (age << 15);
    return 0;
}

static __inline__ u8 mcmdAddCtrl(SYNTH_VOICE_RS_u11 *svoice, MSTEP *c, CTRL_DEST *dest, u32 flg) {
    u8 comb = (u8)c->para[1];
    if ((svoice->cFlags & flg) == 0 || comb == 0) {
        svoice->cFlags |= flg;
        dest->numSource = 0;
    }
    if (dest->numSource < 4) {
        u8 idx = dest->numSource++;
        dest->source[idx].midiCtrl = inpTranslateExCtrl((u8)(c->para[0] >> 8));
        dest->source[idx].combine = comb;
        dest->source[idx].scale = (((s16)(c->para[0] >> 16)) << 8) / 100;
    }
    return 0;
}

#define ADD_CTRL(svoice, field, flag_val) ex = mcmdAddCtrl(svoice, &staged_param_slot_a, &(svoice)->field, flag_val)
void macHandleActive(SYNTH_VOICE_RS_u11 *svoice) {
    extern u8 hwIsActive(u32 v);
    extern void inpInit(SYNTH_VOICE_RS_u11 *svoice);
    extern void voiceFree(SYNTH_VOICE_RS_u11 *svoice);

    u8 ex;
    if (svoice->cFlags & 3) {
        if (svoice->cFlags & 1) {
            svoice->cFlags &= ~1;
            hwBreak((u8)svoice->id);
        }
        if ((svoice->cFlags & 0x40) == 0) {
            inpInit(svoice);
            svoice->panning = (u32)svoice->setup.pan << 16;
            svoice->volume = (u32)svoice->setup.vol << 16;
            svoice->orgVolume = svoice->volume;
            svoice->midi = svoice->setup.midi;
            svoice->midiSet = svoice->setup.midiSet;
            svoice->section = svoice->setup.section;
            {
                u8 ln = inpGetMidiLastNote(svoice->midi, svoice->midiSet);
                if (ln != 0xFF) {
                    svoice->lastNote = ln;
                } else {
                    svoice->lastNote = (u8)svoice->orgNote;
                }
            }
            inpSetMidiLastNote(svoice->midi, svoice->midiSet, (u8)svoice->orgNote);
            setLastStarted_u11(svoice);
            {
                u8 i;
                svoice->portTime = 0;
                svoice->portDuration = 500;
                svoice->portType = 0;
                svoice->pbUpperKeyRange = 2;
                svoice->pbLowerKeyRange = 2;
                svoice->revVolScale = 0x80;
                svoice->revVolOffset = 0;
                svoice->loop = 0;
                svoice->sweepNum[0] = 0;
                svoice->sweepNum[1] = 0;
                svoice->sweepOff[0] = 0;
                svoice->sweepOff[1] = 0;
                svoice->lfo[0].period = 0;
                svoice->lfo[0].value = 0;
                svoice->lfo[1].period = 0;
                svoice->lfo[1].value = 0;
                svoice->trapEventAddr = 0;
                svoice->trapEventCurAddr = 0;
                svoice->sInfo = 0x4000AC44;
                svoice->pbLast = 0x2000;
                svoice->curOutputVolume = 0;
                svoice->vGroup = svoice->setupVGroup;
                svoice->cFlags &= 8;
                for (i = 0; i < 16; ++i) {
                    svoice->local_vars[i] = 0;
                }
                svoice->waitTime = 0;
                svoice->curTime = 0;
            }
        } else {
            svoice->cFlags = 0;
            voiceFree(svoice);
            return;
        }
    }
    if (svoice->trapEventCurAddr != 0) {
        if (!(svoice->cFlags & 0x20000000)) {
            if (svoice->cFlags & 8) {
                MSTEP *t = (MSTEP *)svoice->trapEventAddr;
                svoice->curAddr = svoice->trapEventCurAddr;
                svoice->wait = 0;
                svoice->trapEventCurAddr = 0;
                svoice->trapEventAddr = 0;
                svoice->addr = (u32)t;
            }
        }
    }
    if (svoice->wait == 0) {
        DebugMacroSteps = 0;
        do {
            if (++DebugMacroSteps > 0x20) {
                break;
            }
            staged_param_slot_a.para[0] = ((MSTEP *)svoice->curAddr)->para[0];
            staged_param_slot_a.para[1] = ((MSTEP *)svoice->curAddr)->para[1];
            svoice->curAddr = svoice->curAddr + sizeof(MSTEP);
            switch (staged_param_slot_a.para[0] & 0x7F) {
            case MAC_CMD_END:
                ex = endOfMacro_u11(svoice);
                break;
            case MAC_CMD_STOP:
                ex = mcmdReturnInline_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SPLIT_KEY:
                ex = mcmdIfKey_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SPLIT_VEL:
                ex = mcmdIfVelocity_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_WAIT_TICKS:
                ex = mcmdWait(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_LOOP:
                ex = mcmdLoop(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_GOSUB:
                ex = mcmdGosubInline_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_WAIT_MS:
                ex = waitMsInline_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_PLAY_MACRO:
                ex = mcmdPlayMacro(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SEND_KEYOFF:
                ex = mcmdSendKeyOff_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SPLIT_MOD:
                ex = mcmdIfModulation_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_KEY_PANNING:
                ex = mcmdKeyPanning(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SET_ADSR:
                ex = mcmdSetADSR(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SCALE_VOLUME:
                ex = mcmdScaleVolume_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_PANNING:
                ex = DoPanningSetup_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_ENVELOPE:
                ex = mcmdEnvelopeInline_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_START_SAMPLE:
                ex = mcmdStartSample(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_STOP_SAMPLE:
                hwRelease((u8)svoice->id, 1);
                ex = 0;
                break;
            case MAC_CMD_KEYOFF:
                svoice->cFlags |= 0x80;
                ex = 0;
                break;
            case MAC_CMD_SPLIT_RND:
                ex = mcmdIfRandom_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_FADE_IN:
                ex = mcmdFadeInInline_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_RANDOM_KEY:
                ex = mcmdRandomKey(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_ADD_KEY:
                ex = mcmdAddKey(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SET_KEY:
                ex = _mcmdSetKeyMacro_n64_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_LAST_KEY:
                ex = mcmdLastKeyInline_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_PORTAMENTO:
                ex = mcmdPortamento_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_VIBRATO:
                ex = mcmdVibrato(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_PITCH_SWEEP1:
                ex = pitchSweepInline_u11(svoice, &staged_param_slot_a, 0);
                break;
            case MAC_CMD_PITCH_SWEEP2:
                ex = pitchSweepInline_u11(svoice, &staged_param_slot_a, 1);
                break;
            case MAC_CMD_SET_PITCH:
                ex = mcmdSetPitch(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_TRAP_EVENT:
                ex = mcmdTrapEvent(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_UNTRAP_EVENT:
                svoice->trapEventCurAddr = 0;
                svoice->trapEventAddr = 0;
                ex = 0;
                break;
            case MAC_CMD_ADD_AGE_COUNT:
                ex = mcmdAddAgeCount(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SET_AGE_COUNT:
                svoice->age = ((u16)(staged_param_slot_a.para[0] >> 16)) << 15;
                ex = 0;
                break;
            case MAC_CMD_SEND_FLAG:
                synthGlobalVariable[(u8)(staged_param_slot_a.para[0] >> 8)] = (u8)(staged_param_slot_a.para[0] >> 16);
                ex = 0;
                break;
            case MAC_CMD_PITCH_WHEEL_RANGE:
                svoice->pbUpperKeyRange = (u16)(staged_param_slot_a.para[0] >> 16);
                svoice->pbLowerKeyRange = (u8)(staged_param_slot_a.para[0] >> 8);
                ex = 0;
                break;
            case MAC_CMD_SCALE_REVERB:
                svoice->revVolScale = (u8)(staged_param_slot_a.para[0] >> 8);
                svoice->revVolOffset = (u16)(staged_param_slot_a.para[0] >> 16);
                ex = 0;
                break;
            case MAC_CMD_PITCH_WHEEL_SELECT:
                svoice->cFlags |= 0x20000;
                ex = 0;
                break;
            case MAC_CMD_SET_PRIORITY:
                ex = mcmdSetPriority(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_ADD_PRIORITY:
                ex = mcmdAddPriority(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_AGE_COUNT_SPEED:
                ex = mcmdAgeCountSpeed(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_AGE_COUNT_VEL:
                ex = mcmdAgeCountVel(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_ADD_CTRL_VOLUME:
                ADD_CTRL(svoice, inpVolume, 0x100000);
                break;
            case MAC_CMD_ADD_CTRL_PANNING:
                ADD_CTRL(svoice, inpPanning, 0x200000);
                break;
            case MAC_CMD_ADD_CTRL_PITCHBEND:
                ADD_CTRL(svoice, inpPitchBend, 0x400000);
                break;
            case MAC_CMD_ADD_CTRL_MODULATION:
                ADD_CTRL(svoice, inpModulation, 0x800000);
                break;
            case MAC_CMD_ADD_CTRL_PEDAL:
                ADD_CTRL(svoice, inp44, 0x4000000);
                break;
            case MAC_CMD_ADD_CTRL_PORTAMENTO:
                ADD_CTRL(svoice, inp45, 0x2000000);
                break;
            case MAC_CMD_ADD_CTRL_REVERB:
                ADD_CTRL(svoice, inp46, 0x1000000);
                break;
            case MAC_CMD_ADD_CTRL_SPANNING:
                ADD_CTRL(svoice, inp47, 0x8000000);
                break;
            case MAC_CMD_ADD_CTRL_DOPPLER:
                ADD_CTRL(svoice, inp48, 0x10000000);
                break;
            case MAC_CMD_SETUP_LFO:
                ex = mcmdSetupLFO_u11(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_ADD_VARS:
                ex = mcmdVarCalculation(svoice, &staged_param_slot_a, 0);
                break;
            case MAC_CMD_SUB_VARS:
                ex = mcmdVarCalculation(svoice, &staged_param_slot_a, 1);
                break;
            case MAC_CMD_MUL_VARS:
                ex = mcmdVarCalculation(svoice, &staged_param_slot_a, 2);
                break;
            case MAC_CMD_DIV_VARS:
                ex = mcmdVarCalculation(svoice, &staged_param_slot_a, 3);
                break;
            case MAC_CMD_ADD_VAR_IMM:
                ex = mcmdVarCalculation(svoice, &staged_param_slot_a, 4);
                break;
            case MAC_CMD_SET_VAR:
                ex = mcmdSetVar(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_IF_VAR_EQ:
                ex = mcmdIfVarCompare(svoice, &staged_param_slot_a, 0);
                break;
            case MAC_CMD_IF_VAR_LT:
                ex = mcmdIfVarCompare(svoice, &staged_param_slot_a, 1);
                break;
            default:
                ex = 0;
                break;
            }
        } while (!ex);
        svoice->curTime += cached_block_stride;
    } else {
        svoice->curTime += cached_block_stride;
        if (svoice->cFlags & 4) {
            if (!(svoice->cFlags & 0x20000000)) {
                if (svoice->cFlags & 8) {
                    svoice->cFlags &= ~4;
                    svoice->waitTime = svoice->curTime;
                    svoice->wait = 0;
                }
            }
        }
        if (svoice->cFlags & 0x80000) {
            if (!hwIsActive((u8)svoice->id)) {
                svoice->wait = 0;
                svoice->cFlags &= ~0x80000;
                svoice->waitTime = svoice->curTime;
            }
        }
        if (svoice->wait != INVALID_HANDLE_U32 && svoice->curTime >= svoice->wait) {
            svoice->waitTime = svoice->wait;
            svoice->wait = 0;
        }
    }
}

u32 macStart(u32 id_prio_max, u16 allocId, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
             u16 step, u16 trackid, u8 new_vid, u8 vGroup) {
    extern SYNTH_VOICE_RS_u12 synthVoice[32];
    extern void vidRemoveVoiceReferences(SYNTH_VOICE_RS_u12 *svoice);
    extern u8 hwIsActive(u32 v);
    extern void inpResetMidiCtrl(u8 ch, u8 set);
    extern void voiceSetPriority(SYNTH_VOICE_RS_u12 *svoice, u8 prio);
    extern u32 vidMakeNew(SYNTH_VOICE_RS_u12 *svoice);

    u32 voice;
    MSTEP *addr;
    SYNTH_VOICE_RS_u12 *svoice;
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
#undef ADD_CTRL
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
extern __inline__ void setLastStarted(SynthVoiceMacroView *svoice);
extern __inline__ u8 isLastStarted(SynthVoiceMacroView *svoice);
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
extern __inline__ void mcmdSendKeyOff(SynthVoiceMacroView *svoice, MSTEP *cstep);
void voiceInitLastStarted() {
    extern u8 synth_last_started[3][16];

  u32 i;
  u32 j;
  for (i = 0; i < 8; ++i) {
    for (j = 0; j < 16; ++j) {
      synth_last_started[i][j] = 0xFF;
    }
  }
  for (j = 0; j < 32; ++j) {
    synth_last_fxstarted[j] = 0xFF;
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
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
void voiceResetLastStarted(struct SYNTH_VOICE *svoice) {
    extern u8 synth_last_started[3][16];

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
#pragma pack(pop)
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
void voiceSetLastStarted(SYNTH_VOICE *svoice)
{
    extern u8 synth_last_started[3][16];

  unsigned char i;
  if ((svoice->id != INVALID_HANDLE_U32) && (svoice->midi != INVALID_IDX_U8))
  {
    i = svoice->id & 0xFF;
    if (svoice->midiSet == INVALID_IDX_U8)
    {
      synth_last_fxstarted[i] = i;
    }
    else
    {
      synth_last_started[svoice->midiSet][svoice->midi] = i;
    }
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
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
u32 voiceIsLastStarted(SYNTH_VOICE *svoice) {
    extern u8 synth_last_started[3][16];

  u8 i;
  if (svoice->id != INVALID_HANDLE_U32 && svoice->midi != INVALID_IDX_U8) {
    i = svoice->id & 0xFF;
    if (svoice->midiSet == INVALID_IDX_U8) {
      if (synth_last_fxstarted[i] == i) {
        return 1;
      }
    } else if (synth_last_started[svoice->midiSet][svoice->midi] == i) {
      return 1;
    }
  }
  return 0;
}
