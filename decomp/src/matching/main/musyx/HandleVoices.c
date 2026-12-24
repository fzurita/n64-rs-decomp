#include "musyx_types.h"
#include "bfn_constants.h"

#define CLAMP_INV(value, min, max) ((value) < (min) ? (min) : (value) > (max) ? (max) : (value))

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
    /* 0x028 */ s32 age;
    /* 0x02C */ u16 ageSpeed;
    /* 0x02E */ u8 prio;
    /* 0x02F */ u8 section;
    /* 0x030 */ s32 volume;
    /* 0x034 */ s32 orgVolume;
    /* 0x038 */ s32 panning;
    /* 0x03C */ s32 panDelta;
    /* 0x040 */ s32 sweepOff[2];
    /* 0x048 */ u8 sweepNum[2];
    /* 0x04A */ u8 midi;
    /* 0x04B */ u8 midiSet;
    /* 0x04C */ u8 fxFlag;
    /* 0x04D */ u8 pad_4d;
    /* 0x04E */ u16 orgNote;
    /* 0x050 */ u16 curNote;
    /* 0x052 */ u8 setup[8];
    /* 0x05A */ u16 pad_5a;
    /* 0x05C */ u32 sInfo;
    /* 0x060 */ u32 id;
    /* 0x064 */ u32 sAddr;
    /* 0x068 */ u16 loop;
    /* 0x06A */ u8 pbLowerKeyRange;
    /* 0x06B */ u8 pbUpperKeyRange;
    /* 0x06C */ u32 vibCurTime;
    /* 0x070 */ u32 vibPeriod;
    /* 0x074 */ s32 vibMod;
    /* 0x078 */ u8 vibKeyRange;
    /* 0x079 */ u8 vibCentRange;
    /* 0x07A */ u8 lfoUsedByInput[2];
    /* 0x07C */ s32 sweepAdd[2];
    /* 0x084 */ s32 envDelta;
    /* 0x088 */ s32 envTarget;
    /* 0x08C */ u32 portTime;
    /* 0x090 */ u32 portDuration;
    /* 0x094 */ u32 portCurPitch;
    /* 0x098 */ u8 portType;
    /* 0x099 */ u8 revVolScale;
    /* 0x09A */ u8 revVolOffset;
    /* 0x09B */ u8 pad_9b;
    /* 0x09C */ u32 pad_9c[3];
    /* 0x0A8 */ u32 panTime;
    /* 0x0AC */ s32 panTarget;
    /* 0x0B0 */ u8 sweepCnt[2];
    /* 0x0B2 */ u16 pad_b2;
    /* 0x0B4 */ s32 envTime;
    /* 0x0B8 */ u16 pbLast;
    /* 0x0BA */ u16 allocId;
    /* 0x0BC */ u8 timeUsedByInput;
    /* 0x0BD */ u8 block;
    /* 0x0BE */ u8 vGroup;
    /* 0x0BF */ u8 pad_bf;
    /* 0x0C0 */ s8 curDetune;
    /* 0x0C1 */ u8 lastNote;
    /* 0x0C2 */ s16 curOutputVolume;
    /* 0x0C4 */ CTRL_DEST ctrl[9];
    /* 0x166 */ u16 pad_166;
    /* 0x168 */ SYNTH_LFO lfo[2];
    /* 0x180 */ s16 local_vars[16];
} SYNTH_VOICE_RS;

extern u8 msx_synthInfo_voiceNum;
extern SYNTH_VOICE_RS synthVoice[32];
extern u32 cached_block_stride;
extern SYNTHMasterFader_n64 msx_synthMasterFader[32];
extern u8 synth_voices_block_table[38];
extern u8 D_80138f11;

extern void macHandleActive(SYNTH_VOICE_RS *s);
extern u8 hwIsActive(s32 i);
extern s16 sndSin(u16 x);
extern u16 inpGetPedal(SYNTH_VOICE_RS *s);
extern u16 inpGetPortamento(SYNTH_VOICE_RS *s);
extern void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state);
extern void hwStart(s32 i);
extern void hwKeyOff(s32 i);
extern u16 inpGetPitchBend(SYNTH_VOICE_RS *s);
extern u16 inpGetModulation(SYNTH_VOICE_RS *s);
extern u32 sndGetPitch(u8 note, u32 sInfo);
extern u16 hwScaleSemitone(u16 x);
extern u16 inpGetDoppler(SYNTH_VOICE_RS *s);
extern void hwSetPitch(s32 i, u16 pitch);
extern u16 inpGetVolume(SYNTH_VOICE_RS *s);
extern u16 inpGetPanning(SYNTH_VOICE_RS *s);
extern u16 inpGetSurPanning(SYNTH_VOICE_RS *s);
extern u16 inpGetReverb(SYNTH_VOICE_RS *s);
extern void hwSetVolume(s32 i, s32 vol, s32 pan, s32 span, s32 auxa);
extern void seqStop(u32 seqId);
extern void seqPause(u32 seqId);
extern void seqMute(u32 seqId, u32 m0, u32 m1);
extern void hwFinishUpdate(void);

void HandleVoices(void) {
    s32 i;
    SYNTH_VOICE_RS *s;

    s = synthVoice;
    for (i = 0; i < msx_synthInfo_voiceNum; ++i, ++s) {
        if (s->addr != 0) {
            macHandleActive(s);
        } else if (!hwIsActive(i)) {
            continue;
        }

        if (s->block == 0) {
            s32 j;
            u32 pitch;
            u32 pitch2;
            u32 pb;
            u32 f;
            u32 p;
            s32 vol;
            s32 pan;
            s32 span;
            s32 auxa;
            u8 midi;

            for (j = 0; j < 2; ++j) {
                if (s->lfo[j].period != 0) {
                    s->lfo[j].time += cached_block_stride;
                    s->lfo[j].value = sndSin(((s->lfo[j].time % s->lfo[j].period) * 16) / (s->lfo[j].period >> 8));
                }
            }

            if (s->cFlags & 0x2000) {
                s->vibCurTime += cached_block_stride;
                s->vibMod = sndSin(((s->vibCurTime % s->vibPeriod) * 16) / (s->vibPeriod >> 8));
            }

            for (j = 0; j < 2; ++j) {
                if (s->sweepNum[j] != 0) {
                    if (--s->sweepCnt[j] == 0) {
                        s->sweepCnt[j] = s->sweepNum[j];
                        s->sweepOff[j] = 0;
                    } else {
                        s->sweepOff[j] += s->sweepAdd[j];
                    }
                }
            }

            if (s->midi != INVALID_IDX_U8 && inpGetPedal(s) >= 0x1F81) {
                s->cFlags |= 0x20000000;
            } else {
                s->cFlags &= ~0x20000000;
            }

            if ((s->cFlags & 0x1000) == 0) {
                if (s->midi != INVALID_IDX_U8) {
                    if (inpGetPortamento(s) < 0x1F81) {
                        s->cFlags &= ~0x800;
                        inpSetMidiPortState(s->midi, s->midiSet, 0);
                    } else {
                        if ((s->cFlags & 0x800) == 0) {
                            if ((s->cFlags & 0x40000) == 0) {
                                if (s->portType == 1) {
                                    s->portTime = 0;
                                } else {
                                    s->portTime = s->portDuration;
                                }
                                s->portCurPitch = (u32)s->lastNote << 16;
                            }
                            if (s->midi != INVALID_IDX_U8) {
                                inpSetMidiPortState(s->midi, s->midiSet, 1);
                            }
                        }
                        s->cFlags |= 0x800;
                    }
                }
            }

            if (s->cFlags & 0x20) {
                s->cFlags = (s->cFlags & ~0x20) | 0x10;
                hwStart(i);
            }

            if (s->cFlags & 0x80) {
                if ((s->cFlags & 0x20000000) == 0) {
                    s->cFlags &= ~0x90;
                    hwKeyOff(i);
                }
            }

            if (s->age != 0) {
                s->age -= s->ageSpeed * cached_block_stride;
                if (s->age < 0) {
                    s->age = 0;
                }
            }

            if (s->cFlags & 0x8000) {
                s->panning = s->panTarget - ((s->panTime >> 8) * s->panDelta);
                s->panning = CLAMP_INV(s->panning, 0, 0x7F0000u);
                s->panTime -= cached_block_stride;
                if (s->panTime == 0) {
                    s->cFlags &= ~0x8000;
                    s->panning = s->panTarget;
                }
            }

            pitch = ((u32)s->curNote << 16) + ((s32)s->curDetune << 16) / 100;
            if (s->cFlags & 0x20010) {
                if (s->midi != INVALID_IDX_U8) {
                    pb = inpGetPitchBend(s);
                    s->pbLast = pb;
                    goto do_pb;
                }
            } else {
                pb = s->pbLast;
            do_pb:
                if (pb != 0x2000) {
                    s32 dp = pb - 0x2000;
                    pitch += (dp < 0 ? s->pbLowerKeyRange : s->pbUpperKeyRange) * dp * 8;
                }
            }

            if (s->cFlags & 0x2000) {
                s32 range = (s->vibKeyRange << 8) + ((s->vibCentRange << 8) / 100);
                s32 mod;
                if ((s->cFlags & 0x4000) && s->midi != INVALID_IDX_U8) {
                    mod = (s32)(s->vibMod * (inpGetModulation(s) >> 7)) >> 7;
                } else {
                    mod = s->vibMod;
                }
                pitch += (range * mod) >> 4;
            }

            pitch2 = pitch;
            if (s->cFlags & 0x800) {
                if ((s->portTime >> 8) < (s->portDuration >> 8)) {
                    s->portCurPitch += (s32)(cached_block_stride * ((s32)(pitch - s->portCurPitch) >> 8)) / (s32)((s->portDuration - s->portTime) >> 8);
                    s->portTime += cached_block_stride;
                    pitch2 = s->portCurPitch;
                }
            }
            pitch = pitch2;

            p = sndGetPitch((pitch >> 16) & 0xFF, s->sInfo) << 16;
            f = pitch & 0xFFFF;
            if (f != 0) {
                u32 p0 = p >> 16;
                p += (hwScaleSemitone((u16)p0) - p0) * f;
            }
            pitch = p + (s->sweepOff[0] + s->sweepOff[1]);
            if (s->midi != INVALID_IDX_U8) {
                pitch = ((pitch >> 16) * inpGetDoppler(s)) >> 13;
            } else {
                pitch >>= 16;
            }
            hwSetPitch(i, pitch & 0xFFFF);

            if (s->cFlags & 0x10000) {
                s->volume = s->envTarget - (((u32)s->envTime >> 8) * s->envDelta);
                s->volume = CLAMP_INV(s->volume, 0, 0x7F0000u);
                s->envTime -= cached_block_stride;
                if (s->envTime <= 0) {
                    s->cFlags &= ~0x10000;
                    s->volume = s->envTarget;
                }
            }

            vol = s->volume;
            vol = (vol >> 7) * (s16)(msx_synthMasterFader[s->vGroup].pauseVol >> 16);
            vol = (vol >> 7) * (s16)(msx_synthMasterFader[s->vGroup].volume >> 16);
            pan = s->panning;
            midi = s->midi;
            vol = (vol >> 7) * (s16)(msx_synthMasterFader[s->fxFlag != 0 ? 22 : 21].volume >> 16);
            if (s->section != 0xFF) {
                vol = (vol >> 7) * synth_voices_block_table[s->section];
            }
            if (D_80138f11 == 0) {
                if (midi != INVALID_IDX_U8) {
                    vol = (vol >> 7) * (inpGetVolume(s) >> 7);
                    if (pan != 0x800000) {
                        pan += (((inpGetPanning(s) >> 7) - 0x40) << 16);
                        pan = CLAMP_INV(pan, 0, 0x7F0000);
                    }
                    span = inpGetSurPanning(s) << 9;
                    if (span > 0x7F0000) {
                        span = 0x7F0000;
                    }
                } else {
                    span = 0;
                }
            } else {
                if (midi != INVALID_IDX_U8) {
                    vol = (vol >> 7) * (inpGetVolume(s) >> 7);
                }
                pan = 0x400000;
                span = 0;
            }
            if (midi != INVALID_IDX_U8) {
                auxa = ((s32)((inpGetReverb(s) >> 7) * vol)) >> 7;
                if (auxa > 0x7F0000) {
                    auxa = 0x7F0000;
                }
                auxa = (auxa >> 7) * s->revVolScale;
                if (auxa > 0x7F0000) {
                    auxa = 0x7F0000;
                }
                auxa += s->revVolOffset << 16;
                if (auxa > 0x7F0000) {
                    auxa = 0x7F0000;
                }
            } else {
                auxa = 0;
            }
            s->curOutputVolume = vol >> 8;
            hwSetVolume(i, vol, pan, span, auxa);
        }
    }

    for (i = 0; i < 32; ++i) {
        if (msx_synthMasterFader[i].time != 0) {
            msx_synthMasterFader[i].volume = msx_synthMasterFader[i].target - ((s32)msx_synthMasterFader[i].time >> 8) * msx_synthMasterFader[i].delta;
            if ((s32)msx_synthMasterFader[i].volume < 0) {
                msx_synthMasterFader[i].volume = 0;
            }
            msx_synthMasterFader[i].time -= cached_block_stride;
            if ((s32)msx_synthMasterFader[i].time <= 0) {
                msx_synthMasterFader[i].volume = msx_synthMasterFader[i].target;
                msx_synthMasterFader[i].time = 0;
                switch (msx_synthMasterFader[i].seqMode) {
                case SEQ_VOL_MODE_STOP:
                    seqStop(msx_synthMasterFader[i].seqId);
                    break;
                case SEQ_VOL_MODE_PAUSE:
                    seqPause(msx_synthMasterFader[i].seqId);
                    break;
                case SEQ_VOL_MODE_MUTE:
                    seqMute(msx_synthMasterFader[i].seqId, 0, 0);
                    break;
                }
            }
        }
        if (msx_synthMasterFader[i].pauseTime != 0) {
            msx_synthMasterFader[i].pauseVol = msx_synthMasterFader[i].pauseTarget - ((s32)msx_synthMasterFader[i].pauseTime >> 8) * msx_synthMasterFader[i].pauseDelta;
            if ((s32)msx_synthMasterFader[i].pauseVol < 0) {
                msx_synthMasterFader[i].pauseVol = 0;
            }
            msx_synthMasterFader[i].pauseTime -= cached_block_stride;
            if ((s32)msx_synthMasterFader[i].pauseTime <= 0) {
                msx_synthMasterFader[i].pauseVol = msx_synthMasterFader[i].pauseTarget;
                msx_synthMasterFader[i].pauseTime = 0;
            }
        }
    }
    hwFinishUpdate();
}
