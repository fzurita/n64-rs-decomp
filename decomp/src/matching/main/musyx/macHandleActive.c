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
} SYNTH_VOICE_RS;

extern SYNTH_VOICE_RS synthVoice[32];
extern u8 synth_last_fxstarted[32];
extern u8 synth_last_started[8][16];
extern s16 synthGlobalVariable[16];
extern u32 cached_block_stride;
extern u8 msx_synthInfo_voiceNum;
extern MSTEP staged_param_slot_a;
extern u8 DebugMacroSteps;

extern u8 hwIsActive(u32 v);
extern void hwBreak(u8 v);
extern void inpInit(SYNTH_VOICE_RS *svoice);
extern void voiceFree(SYNTH_VOICE_RS *svoice);
extern u8 inpGetMidiLastNote(u8 midi, u8 midiSet);
extern void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);
extern void vidRemoveVoiceReferences(SYNTH_VOICE_RS *svoice);
extern MSTEP *dataGetMacro(u16 mid);
extern u8 mcmdWait(SYNTH_VOICE_RS *svoice, MSTEP *cstep);
extern u8 mcmdLoop(SYNTH_VOICE_RS *svoice, MSTEP *cstep);
extern u8 mcmdPlayMacro(SYNTH_VOICE_RS *svoice, MSTEP *cstep);
extern u16 inpGetModulation(SYNTH_VOICE_RS *svoice);
extern void *dataGetCurve(u16 cid);
extern void hwSetADSR(u8 v, ADSR_N64 *adsr);
extern void sndConvertMs(u32 *time);
extern void sndConvertTicks(u32 *time, SYNTH_VOICE_RS *svoice);
extern u8 DoEnvelopeCalculation(SYNTH_VOICE_RS *svoice, MSTEP *cstep, s32 start_vol);
extern u8 mcmdStartSample(SYNTH_VOICE_RS *svoice, MSTEP *cstep);
extern void hwRelease(u8 v, u32 unk);
extern u16 sndRand(void);
extern u8 mcmdRandomKey(SYNTH_VOICE_RS *svoice, MSTEP *cstep);
extern u8 mcmdAddKey(SYNTH_VOICE_RS *svoice, MSTEP *cstep);
extern void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state);
extern void synthInitPortamento(SYNTH_VOICE_RS *svoice);
extern u8 mcmdVibrato(SYNTH_VOICE_RS *svoice, MSTEP *cstep);
extern s32 synthTicks2Samples(s32 val);
extern u8 mcmdSetPitch(SYNTH_VOICE_RS *svoice, MSTEP *cstep);
extern void voiceSetPriority(SYNTH_VOICE_RS *svoice, u8 prio);
extern u8 inpTranslateExCtrl(u8 ctrl);
extern u8 mcmdVarCalculation(SYNTH_VOICE_RS *svoice, MSTEP *cstep, u8 op);
extern void inpSetExCtrl(SYNTH_VOICE_RS *svoice, u8 ctrl, s16 val);
extern u8 mcmdIfVarCompare(SYNTH_VOICE_RS *svoice, MSTEP *cstep, u8 cmp);

static __inline__ void setLastStarted(SYNTH_VOICE_RS *svoice) {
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

static __inline__ u8 isLastStarted(SYNTH_VOICE_RS *svoice) {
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

static __inline__ u32 _TranslateMacroVolume_n64(u32 volume, u16 curve) {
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

static __inline__ u8 endOfMacro(SYNTH_VOICE_RS *svoice) {
    vidRemoveVoiceReferences(svoice);
    voiceFree(svoice);
    return 1;
}

static __inline__ u8 mcmdReturnInline(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    if ((u8)(cstep->para[0] >> 8) == 0 || svoice->retAddr == 0) {
        return endOfMacro(svoice);
    }
    svoice->addr = (u32)svoice->retAddr;
    svoice->curAddr = (u32)svoice->retCurAddr;
    return 0;
}

static __inline__ u8 mcmdIfKey(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    MSTEP *addr;
    if (svoice->curNote >= ((u8)(cstep->para[0] >> 8))) {
        if ((addr = dataGetMacro((cstep->para[0] >> 0x10))) != 0) {
            svoice->addr = (u32)addr;
            svoice->curAddr = (u32)(addr + (u16)cstep->para[1]);
        }
    }
    return 0;
}

static __inline__ u8 mcmdIfVelocity(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    MSTEP *addr;
    if (((u16)(svoice->volume >> 0x10)) >= (u8)(cstep->para[0] >> 8)) {
        if ((addr = dataGetMacro((cstep->para[0] >> 0x10))) != 0) {
            svoice->addr = (u32)addr;
            svoice->curAddr = (u32)(addr + (u16)cstep->para[1]);
        }
    }
    return 0;
}

static __inline__ u8 mcmdIfModulation(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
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

static __inline__ u8 mcmdIfRandom(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    MSTEP *addr;
    if ((u8)sndRand() >= (u8)(cstep->para[0] >> 8)) {
        if ((addr = dataGetMacro(cstep->para[0] >> 0x10)) != 0) {
            svoice->addr = (u32)addr;
            svoice->curAddr = (u32)(addr + (u16)cstep->para[1]);
        }
    }
    return 0;
}

static __inline__ u8 mcmdScaleVolume(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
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
    svoice->volume = _TranslateMacroVolume_n64(svoice->volume, curve);
    return 0;
}

static __inline__ u8 mcmdEnvelopeInline(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    return DoEnvelopeCalculation(svoice, cstep, svoice->volume);
}

static __inline__ u8 mcmdFadeInInline(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    return DoEnvelopeCalculation(svoice, cstep, 0);
}

static __inline__ u8 DoPanningSetup(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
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

static __inline__ u8 mcmdSetupLFO(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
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

static __inline__ u8 mcmdPortamento(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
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

static __inline__ u8 mcmdGosubInline(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    MSTEP *a = dataGetMacro((u16)(cstep->para[0] >> 16));
    if (a != 0) {
        svoice->retAddr = (u32)svoice->addr;
        svoice->retCurAddr = (u32)svoice->curAddr;
        svoice->addr = (u32)a;
        svoice->curAddr = (u32)(a + (u16)cstep->para[1]);
        return 0;
    }
    return endOfMacro(svoice);
}

static __inline__ u8 _mcmdSetKeyMacro_n64(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    svoice->curNote = (u8)(cstep->para[0] >> 8) & 0x7f;
    svoice->curDetune = (s8)(cstep->para[0] >> 16);
    if (isLastStarted(svoice) != 0) {
        inpSetMidiLastNote(svoice->midi, svoice->midiSet, (u8)svoice->curNote);
    }
    cstep->para[0] = 4;
    return mcmdWait(svoice, cstep);
}

static __inline__ u8 mcmdLastKeyInline(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    svoice->curNote = svoice->lastNote + (s8)(u8)(cstep->para[0] >> 8);
    svoice->curNote = (s16)svoice->curNote < 0 ? 0 : svoice->curNote > 0x7f ? 0x7f : svoice->curNote;
    svoice->curDetune = (s8)(cstep->para[0] >> 16);
    if (svoice->midi != INVALID_IDX_U8) {
        inpSetMidiLastNote(svoice->midi, svoice->midiSet, (u8)svoice->curNote);
    }
    cstep->para[0] = 4;
    return mcmdWait(svoice, cstep);
}

static __inline__ u8 waitMsInline(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    F5_U32_B2(&cstep->para[1]) = 1;
    return mcmdWait(svoice, cstep);
}

static __inline__ u8 pitchSweepInline(SYNTH_VOICE_RS *svoice, MSTEP *cstep, int num) {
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

static __inline__ void sendSingleKeyOff(u32 id) {
    if (id != INVALID_HANDLE_U32) {
        u32 idx = id & 0xFF;
        if (synthVoice[idx].id == id) {
            synthVoice[idx].cFlags |= 8;
        }
    }
}

static __inline__ u8 mcmdSendKeyOff(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    u32 voiceid;
    u32 i;
    voiceid = (svoice->orgNote + (cstep->para[0] & 0xFF00)) | (((u16)(cstep->para[0] >> 16)) << 16);
    for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
        if (synthVoice[i].id == (voiceid | i)) {
            sendSingleKeyOff(voiceid | i);
        }
    }
    return 0;
}

static __inline__ void _varSet_n64(SYNTH_VOICE_RS *svoice, u8 ctrl, u8 index, s16 v) {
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


static __inline__ u8 mcmdSetVar(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    _varSet_n64(svoice, cstep->para[0] >> 8, cstep->para[0] >> 16, (s16)cstep->para[1]);
    return 0;
}

static __inline__ u8 mcmdKeyPanning(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    s32 delta = (svoice->curNote << 16) - (((u8)(cstep->para[0] >> 16)) << 16);
    s32 scale = (s8)(cstep->para[0] >> 8);
    delta = (delta * scale) >> 7;
    delta += ((u8)(cstep->para[0] >> 24)) << 16;
    delta = delta < 0 ? 0 : delta > 0x7F0000 ? 0x7F0000 : delta;
    svoice->panning = delta;
    return 0;
}

static __inline__ u8 mcmdSetADSR(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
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

static __inline__ u8 mcmdTrapEvent(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    MSTEP *a = dataGetMacro((u16)(cstep->para[0] >> 16));
    if (a != 0) {
        svoice->trapEventAddr = (u32)a;
        svoice->trapEventCurAddr = (u32)(a + (u16)cstep->para[1]);
    }
    return 0;
}

static __inline__ u8 mcmdAddAgeCount(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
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

static __inline__ u8 mcmdSetPriority(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    voiceSetPriority(svoice, (u8)(cstep->para[0] >> 8));
    return 0;
}

static __inline__ u8 mcmdAddPriority(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    s16 d = (s16)(cstep->para[0] >> 16);
    s16 p = svoice->prio + d;
    p = p < 0 ? 0 : p > 0xFF ? 0xFF : p;
    voiceSetPriority(svoice, (u8)p);
    return 0;
}

static __inline__ u8 mcmdAgeCountSpeed(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    if (cstep->para[1] != 0) {
        svoice->ageSpeed = (svoice->age >> 8) / cstep->para[1];
    } else {
        svoice->ageSpeed = 0;
    }
    return 0;
}

static __inline__ u8 mcmdAgeCountVel(SYNTH_VOICE_RS *svoice, MSTEP *cstep) {
    u32 age = (u16)(cstep->para[0] >> 16) + (((u32)(u16)(svoice->volume >> 16) * (u16)cstep->para[1]) >> 7);
    svoice->age = age > 60000 ? 0x75300000 : (age << 15);
    return 0;
}

static __inline__ u8 mcmdAddCtrl(SYNTH_VOICE_RS *svoice, MSTEP *c, CTRL_DEST *dest, u32 flg) {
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

void macHandleActive(SYNTH_VOICE_RS *svoice) {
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
            setLastStarted(svoice);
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
                ex = endOfMacro(svoice);
                break;
            case MAC_CMD_STOP:
                ex = mcmdReturnInline(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SPLIT_KEY:
                ex = mcmdIfKey(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SPLIT_VEL:
                ex = mcmdIfVelocity(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_WAIT_TICKS:
                ex = mcmdWait(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_LOOP:
                ex = mcmdLoop(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_GOSUB:
                ex = mcmdGosubInline(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_WAIT_MS:
                ex = waitMsInline(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_PLAY_MACRO:
                ex = mcmdPlayMacro(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SEND_KEYOFF:
                ex = mcmdSendKeyOff(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SPLIT_MOD:
                ex = mcmdIfModulation(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_KEY_PANNING:
                ex = mcmdKeyPanning(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SET_ADSR:
                ex = mcmdSetADSR(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SCALE_VOLUME:
                ex = mcmdScaleVolume(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_PANNING:
                ex = DoPanningSetup(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_ENVELOPE:
                ex = mcmdEnvelopeInline(svoice, &staged_param_slot_a);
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
                ex = mcmdIfRandom(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_FADE_IN:
                ex = mcmdFadeInInline(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_RANDOM_KEY:
                ex = mcmdRandomKey(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_ADD_KEY:
                ex = mcmdAddKey(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_SET_KEY:
                ex = _mcmdSetKeyMacro_n64(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_LAST_KEY:
                ex = mcmdLastKeyInline(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_PORTAMENTO:
                ex = mcmdPortamento(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_VIBRATO:
                ex = mcmdVibrato(svoice, &staged_param_slot_a);
                break;
            case MAC_CMD_PITCH_SWEEP1:
                ex = pitchSweepInline(svoice, &staged_param_slot_a, 0);
                break;
            case MAC_CMD_PITCH_SWEEP2:
                ex = pitchSweepInline(svoice, &staged_param_slot_a, 1);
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
                ex = mcmdSetupLFO(svoice, &staged_param_slot_a);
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
