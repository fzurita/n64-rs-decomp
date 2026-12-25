/* Merged Pure-C TU: main/musyx/runtime/synth (22 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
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
typedef struct SYNTH_VOICE_RS_u3 {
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
} SYNTH_VOICE_RS_u3;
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
} SYNTH_VOICE_RS_u11;
typedef struct SYNTH_VOICE_RS_u19 {
    /* 0x000 */ u32 pad_00[9];
    /* 0x024 */ u32 cFlags;
    /* 0x028 */ u8 pad_28[0x4A - 0x28];
    /* 0x04A */ u8 midi;
    /* 0x04B */ u8 midiSet;
    /* 0x04C */ u8 pad_4c[0x8C - 0x4C];
    /* 0x08C */ u32 portTime;
    /* 0x090 */ u32 portDuration;
    /* 0x094 */ u32 portCurPitch;
    /* 0x098 */ u8 portType;
    /* 0x099 */ u8 pad_99[0xC1 - 0x99];
    /* 0x0C1 */ u8 lastNote;
    /* 0x0C2 */ u8 pad_c2[0x1A0 - 0xC2];
} SYNTH_VOICE_RS_u19;

extern u8 msx_synthInfo_voiceNum;
extern u32 cached_block_stride;
extern SYNTHMasterFader_n64 msx_synthMasterFader[32];
extern u8 synth_voices_block_table[38];
extern u8 D_80138f11;
extern u8 msx_synthIdleWaitActive;
extern s16 synthGlobalVariable[16];
extern s32 mix_tscale_den_w;
extern u8 cast_walk_enable_latch;
extern u8 sndActive;
extern s32 mix_tscale_num_w;
extern u32 D_801353a8;
extern u32 synthMidiTime[9];

extern void inpSetMidiLastNote(u8 midi, u8 midiSet, u8 key);
extern s16 sndSin(u16 x);
extern u32 sndGetPitch(u8 note, u32 sInfo);
extern u16 inpGetReverb(SYNTH_VOICE_RS_u3 *s);
extern void seqStop(u32 seqId);
extern void seqPause(u32 seqId);
extern void seqMute(u32 seqId, u32 m0, u32 m1);
extern void hwFinishUpdate(void);
extern u32 inpGetPreAuxA(void *s);
extern u32 vidGetInternalId(SND_VOICEID id);
extern void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, u8 value);
extern void voiceInitLastStarted(void);
extern void synthInitAllocationAids(void);
extern void vidInit(void);
extern FX_TAB* dataGetFX(u16 fid);
extern s32 inpFXCopyCtrl();
u32 synthFXStart(u16 fid, u8 vol, u8 pan, u8 studio);
void synthFXCloneMidiSetup(u32 destVoicePtrWord,u32 srcVoicePtrWord);
extern s32 func_800824c4();
extern s32 func_80089970();

u32 do_voice_portamento(u8 key, u8 midi, u8 midiSet) {
    extern SYNTH_VOICE_RS synthVoice[32];
    extern u8 hwIsActive(u32 i);
    extern void vidRemoveVoiceReferences(SYNTH_VOICE_RS *svoice);
    extern u32 vidMakeNew(SYNTH_VOICE_RS *svoice);
    extern void voiceSetLastStarted(SYNTH_VOICE_RS *svoice);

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

static __inline__ u32 _check_port_n64_u1(u8 key, u8 midi, u8 midiSet) {
    extern u8 inpGetMidiPortState(u8 midi, u8 midiSet);

    u32 vid;
    if (midi != INVALID_IDX_U8 && inpGetMidiPortState(midi, midiSet) != 0) {
        if ((vid = do_voice_portamento(key & 0x7f, midi, midiSet)) != INVALID_HANDLE_U32) {
            return vid;
        }
    }
    return INVALID_HANDLE_U32;
}

u32 StartLayer(u32 id_prio_max, u16 layerID, u8 key, u8 vol, u8 panning,
               u8 midi, u8 midiSet, u16 step, u16 trackid, u8 vGroup) {
    extern SYNTH_VOICE synthVoice[32];
    extern void *dataGetLayer(u16 cid, u16 *n);
    extern u32 macStart(u32 id_prio_max, u16 allocId, u8 key, u8 vol, u8 panning,
                    u8 midi, u8 midiSet, u16 step, u16 trackid, u8 new_vid, u8 vGroup);
    extern u32 vidMakeNew(SYNTH_VOICE *svoice);

    u16 n;
    u32 vid;
    u32 new_id;
    u32 tmp_vid;
    u32 id;
    LAYER *l;
    LAYER *l0;
    s32 p;
    s32 k;
    u8 v;
    s32 pr;
    s32 i;

    vid = INVALID_HANDLE_U32;
    if ((l0 = (LAYER *)dataGetLayer(id_prio_max >> 16, &n)) == NULL) {
        goto end;
    }

    for (i = 0; i < n; ++i) {
        l = &l0[i];
        if (l->id == INVALID_IDX_U16 || l->keyLow > (key & 0x7f) || l->keyHigh < (key & 0x7f)) {
            continue;
        }

        k = (key & 0x7f) + l->transpose;
        k = k > 127 ? 127 : k < 0 ? 0 : k;

        if ((tmp_vid = _check_port_n64_u1(k, midi, midiSet)) != INVALID_HANDLE_U32) {
            return tmp_vid;
        }

        if ((l->panning & 0x80) == 0) {
            p = l->panning - 0x40;
            p += panning;
            p = p < 0 ? 0 : (p > 0x7f ? 0x7f : p);
        } else {
            p = 0x80;
        }

        v = (vol * l->volume) / 0x7f;
        pr = ((id_prio_max >> 8) & 0xFF);
        pr += l->prioOffset;
        pr = pr > 0xFF ? 0xFF : pr < 0 ? 0 : pr;
        {
            u32 da = (u32)vol ^ (u32)l;
            u32 db = da ^ (u32)i;
            da ^= db;
        }
        {
            u32 mac_id_pm = (id_prio_max & 0xFF) | ((u32)pr << 8) | ((u32)l->id << 16);
            if ((l->id & 0xC000) == 0) {
                if (vid == INVALID_HANDLE_U32) {
                    id = macStart(mac_id_pm, layerID, k | (key & 0x80), v, p,
                                  midi, midiSet, step, trackid, 0, vGroup);
                    if (id != INVALID_HANDLE_U32) {
                        vid = vidMakeNew(&synthVoice[id & 0xff]);
                    }
                } else if ((new_id = macStart(mac_id_pm, layerID, k | (key & 0x80), v, p,
                                              midi, midiSet, step, trackid, 0, vGroup)) != INVALID_HANDLE_U32) {
                    synthVoice[id & 0xff].child = new_id;
                    synthVoice[new_id & 0xff].parent = id;
                    id = new_id;
                }
            }
        }
    }

end:
    return vid;
}

static __inline__ u32 _check_port_n64_u2(u8 key, u8 midi, u8 midiSet) {
    extern u8 inpGetMidiPortState(u8 midi, u8 midiSet);

    u32 vid;
    if (midi != INVALID_IDX_U8 && inpGetMidiPortState(midi, midiSet) != 0) {
        if ((vid = do_voice_portamento(key & 0x7f, midi, midiSet)) != INVALID_HANDLE_U32) {
            return vid;
        }
    }
    return INVALID_HANDLE_U32;
}

u32 synthStartSound(u32 id_prio_max, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet,
                    u16 step, u16 trackid, u8 vGroup, s16 prioOffset) {
    extern void *dataGetKeymap(u16 cid);
    extern u32 macStart(u32 id_prio_max, u16 allocId, u8 key, u8 vol, u8 panning,
                    u8 midi, u8 midiSet, u16 step, u16 trackid, u8 new_vid, u8 vGroup);

    u16 id = id_prio_max >> 16;
    s32 pr;
    u32 tmp_vid;
    KEYMAP *km;
    s32 k;
    s32 p;
    u8 o;
    pr = ((id_prio_max >> 8) & 0xFF) + prioOffset;
    pr = pr < 0 ? 0 : pr > 0xFF ? 0xFF : pr;
    id_prio_max = (id_prio_max & 0xFFFF00FF) | ((u32)pr << 8);
    switch (id & 0xC000) {
    case SND_ID_MACRO:
        if ((tmp_vid = _check_port_n64_u2(key, midi, midiSet)) != INVALID_HANDLE_U32) {
            return tmp_vid;
        }
        return macStart(id_prio_max, id_prio_max >> 16, key, vol, panning, midi, midiSet,
                        step, trackid, 1, vGroup);
    case SND_ID_KEYMAP:
        if ((km = (KEYMAP *)dataGetKeymap(id)) != NULL) {
            o = key & 0x7f;
            if (km[o].id != INVALID_IDX_U16) {
                if ((km[o].panning & 0x80) == 0) {
                    p = km[key].panning - 0x40;
                    p += panning;
                    if (p < 0) {
                        panning = 0;
                    } else if (p > 0x7f) {
                        panning = 0x7f;
                    } else {
                        panning = p;
                    }
                } else {
                    panning = 0x80;
                }
                k = (key & 0x7f) + km[o].transpose;
                k = k > 127 ? 127 : k < 0 ? 0 : k;
                pr = pr + km[o].prioOffset;
                pr = pr > 0xFF ? 0xFF : pr < 0 ? 0 : pr;
                id_prio_max &= 0xFF;
                id_prio_max |= ((u32)pr << 8);
                id_prio_max |= ((u32)km[o].id << 16);
                if ((km[o].id & 0xC000) == 0) {
                    if ((tmp_vid = _check_port_n64_u2(k, midi, midiSet)) != INVALID_HANDLE_U32) {
                        return tmp_vid;
                    }
                    return macStart(id_prio_max, id, k | (key & 0x80), vol, panning, midi, midiSet,
                                    step, trackid, 1, vGroup);
                } else {
                    return StartLayer(id_prio_max, id, k | (key & 0x80), vol, panning, midi, midiSet,
                                      step, trackid, vGroup);
                }
            }
        }
        return INVALID_HANDLE_U32;
    case SND_ID_LAYER:
        return StartLayer(id_prio_max, id_prio_max >> 16, key, vol, panning, midi, midiSet,
                          step, trackid, vGroup);
    }
    return INVALID_HANDLE_U32;
}

#define CLAMP_INV(value, min, max) ((value) < (min) ? (min) : (value) > (max) ? (max) : (value))
void HandleVoices(void) {
    extern SYNTH_VOICE_RS_u3 synthVoice[32];
    extern void macHandleActive(SYNTH_VOICE_RS_u3 *s);
    extern u8 hwIsActive(s32 i);
    extern u16 inpGetPedal(SYNTH_VOICE_RS_u3 *s);
    extern u16 inpGetPortamento(SYNTH_VOICE_RS_u3 *s);
    extern void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state);
    extern void hwStart(s32 i);
    extern void hwKeyOff(s32 i);
    extern u16 inpGetPitchBend(SYNTH_VOICE_RS_u3 *s);
    extern u16 inpGetModulation(SYNTH_VOICE_RS_u3 *s);
    extern u16 hwScaleSemitone(u16 x);
    extern u16 inpGetDoppler(SYNTH_VOICE_RS_u3 *s);
    extern void hwSetPitch(s32 i, u16 pitch);
    extern u16 inpGetVolume(SYNTH_VOICE_RS_u3 *s);
    extern u16 inpGetPanning(SYNTH_VOICE_RS_u3 *s);
    extern u16 inpGetSurPanning(SYNTH_VOICE_RS_u3 *s);
    extern void hwSetVolume(s32 i, s32 vol, s32 pan, s32 span, s32 auxa);

    s32 i;
    SYNTH_VOICE_RS_u3 *s;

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

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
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

s32 synthFXPanning(u32 vid, u8 pan) {
    extern SYNTH_VOICE synthVoice[32];

  u32 i;
  s32 ret;
  ret = -1;
  vid = vidGetInternalId(vid);
  while (vid != INVALID_HANDLE_U32) {
    i = vid & 0xFF;
    if (synthVoice[i].id == vid) {
      if ((synthVoice[i].cFlags & 0x2) != 0) {
        inpSetMidiCtrl(0x0A, i, synthVoice[i].setup.midiSet, pan);
      } else {
        inpSetMidiCtrl(0x0A, i, synthVoice[i].midiSet, pan);
      }
      vid = synthVoice[i].child;
      ret = 0;
    } else {
      return ret;
    }
  }
  return ret;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
s32 synthFXSurroundPanning(u32 vid, u8 span) {
    extern SYNTH_VOICE synthVoice[32];

  u32 i;
  s32 ret;
  ret = -1;
  vid = vidGetInternalId(vid);
  while (vid != INVALID_HANDLE_U32) {
    i = vid & 0xFF;
    if (synthVoice[i].id == vid) {
      if ((synthVoice[i].cFlags & 0x2) != 0) {
        inpSetMidiCtrl(0x83, i, synthVoice[i].setup.midiSet, span);
      } else {
        inpSetMidiCtrl(0x83, i, synthVoice[i].midiSet, span);
      }
      vid = synthVoice[i].child;
      ret = 0;
    } else {
      return ret;
    }
  }
  return ret;
}

s32 synthFXDoppler(u32 vid, u16 doppler) {
    extern SYNTH_VOICE synthVoice[32];

    u32 i;
    s32 ret;
    ret = -1;
    vid = vidGetInternalId(vid);
    while (vid != INVALID_HANDLE_U32) {
        i = vid & 0xFF;
        if (synthVoice[i].id == vid) {
            if ((synthVoice[i].cFlags & 0x2) != 0) {
                inpSetMidiCtrl(0x84, i, synthVoice[i].setup.midiSet, (u8)(doppler >> 7));
                inpSetMidiCtrl(0x85, i, synthVoice[i].setup.midiSet, (u8)(doppler & 0x7F));
            } else {
                inpSetMidiCtrl(0x84, i, synthVoice[i].midiSet, (u8)(doppler >> 7));
                inpSetMidiCtrl(0x85, i, synthVoice[i].midiSet, (u8)(doppler & 0x7F));
            }
            vid = synthVoice[i].child;
            ret = 0;
        } else {
            return ret;
        }
    }
    return ret;
}

s32 synthFXPitchbend(u32 vid, u16 pb) {
    extern SYNTH_VOICE synthVoice[32];

    u32 i;
    s32 ret;
    ret = -1;
    vid = vidGetInternalId(vid);
    while (vid != INVALID_HANDLE_U32) {
        i = vid & 0xFF;
        if (synthVoice[i].id == vid) {
            if ((synthVoice[i].cFlags & 0x2) != 0) {
                inpSetMidiCtrl(0x80, i, synthVoice[i].setup.midiSet, (u8)(pb >> 7));
                inpSetMidiCtrl(0x81, i, synthVoice[i].setup.midiSet, (u8)(pb & 0x7F));
            } else {
                inpSetMidiCtrl(0x80, i, synthVoice[i].midiSet, (u8)(pb >> 7));
                inpSetMidiCtrl(0x81, i, synthVoice[i].midiSet, (u8)(pb & 0x7F));
            }
            vid = synthVoice[i].child;
            ret = 0;
        } else {
            return ret;
        }
    }
    return ret;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
s32 synthFXVolume(u32 vid, u8 vol) {
    extern SYNTH_VOICE synthVoice[32];

  u32 i;
  s32 ret;
  ret = -1;
  vid = vidGetInternalId(vid);
  while (vid != INVALID_HANDLE_U32) {
    i = vid & 0xFF;
    if (synthVoice[i].id == vid) {
      if ((synthVoice[i].cFlags & 0x2) != 0) {
        inpSetMidiCtrl(0x07, i, synthVoice[i].setup.midiSet, vol);
      } else {
        inpSetMidiCtrl(0x07, i, synthVoice[i].midiSet, vol);
      }
      vid = synthVoice[i].child;
      ret = 0;
    } else {
      return ret;
    }
  }
  return ret;
}

void synthVolume(u8 volume, u16 time, u8 vGroup, u8 seqMode, u32 seqId) {
    extern void sndConvertMs(u32 *time);

    u32 i;
    u32 ltime;
    u8 type;
    if (time == 0) {
        ++time;
    }
    ltime = time;
    sndConvertMs(&ltime);
    switch (vGroup) {
    case SND_VOLGROUP_ALL_DEFAULT:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == 0 || msx_synthMasterFader[i].type == 1) {
                msx_synthMasterFader[i].target = (u32)volume << 16;
                msx_synthMasterFader[i].time = ltime;
                msx_synthMasterFader[i].delta = (s32)(msx_synthMasterFader[i].target - msx_synthMasterFader[i].volume) / (s32)time;
                msx_synthMasterFader[i].seqId = INVALID_HANDLE_U32;
            }
        }
        return;
    case SND_VOLGROUP_ALL_USER:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == 2 || msx_synthMasterFader[i].type == 3) {
                msx_synthMasterFader[i].target = (u32)volume << 16;
                msx_synthMasterFader[i].time = ltime;
                msx_synthMasterFader[i].delta = (s32)(msx_synthMasterFader[i].target - msx_synthMasterFader[i].volume) / (s32)time;
                msx_synthMasterFader[i].seqId = INVALID_HANDLE_U32;
            }
        }
        return;
    case SND_VOLGROUP_USER_MUSIC:
        type = 2;
        goto setup_type;
    case SND_VOLGROUP_USER_FX:
        type = 3;
        goto setup_type;
    case SND_VOLGROUP_DEFAULT_MUSIC:
        type = 0;
        goto setup_type;
    case SND_VOLGROUP_DEFAULT_FX:
        type = 1;
        goto setup_type;
    setup_type:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == type) {
                msx_synthMasterFader[i].target = (u32)volume << 16;
                msx_synthMasterFader[i].time = ltime;
                msx_synthMasterFader[i].delta = (s32)(msx_synthMasterFader[i].target - msx_synthMasterFader[i].volume) / (s32)time;
                msx_synthMasterFader[i].seqId = INVALID_HANDLE_U32;
            }
        }
        return;
    default:
        msx_synthMasterFader[vGroup].target = (u32)volume << 16;
        msx_synthMasterFader[vGroup].time = ltime;
        msx_synthMasterFader[vGroup].delta = (s32)(msx_synthMasterFader[vGroup].target - msx_synthMasterFader[vGroup].volume) / (s32)time;
        msx_synthMasterFader[vGroup].seqMode = seqMode;
        msx_synthMasterFader[vGroup].seqId = seqId;
        return;
    }
}

void synthPauseVolume(u8 volume, u16 time, u8 vGroup) {
    extern void sndConvertMs(u32 *time);

    u32 i;
    u32 ltime;
    u8 type;
    if (time == 0) {
        ++time;
    }
    ltime = time;
    sndConvertMs(&ltime);
    switch (vGroup) {
    case SND_VOLGROUP_ALL_DEFAULT:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == 0 || msx_synthMasterFader[i].type == 1) {
                msx_synthMasterFader[i].pauseTarget = (u32)volume << 16;
                msx_synthMasterFader[i].pauseTime = ltime;
                msx_synthMasterFader[i].pauseDelta = (s32)(msx_synthMasterFader[i].pauseTarget - msx_synthMasterFader[i].pauseVol) / (s32)time;
            }
        }
        return;
    case SND_VOLGROUP_ALL_USER:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == 2 || msx_synthMasterFader[i].type == 3) {
                msx_synthMasterFader[i].pauseTarget = (u32)volume << 16;
                msx_synthMasterFader[i].pauseTime = ltime;
                msx_synthMasterFader[i].pauseDelta = (s32)(msx_synthMasterFader[i].pauseTarget - msx_synthMasterFader[i].pauseVol) / (s32)time;
            }
        }
        return;
    case SND_VOLGROUP_USER_MUSIC:
        type = 2;
        goto setup_type;
    case SND_VOLGROUP_USER_FX:
        type = 3;
        goto setup_type;
    case SND_VOLGROUP_DEFAULT_MUSIC:
        type = 0;
        goto setup_type;
    case SND_VOLGROUP_DEFAULT_FX:
        type = 1;
        goto setup_type;
    setup_type:
        for (i = 0; i < 32; ++i) {
            if (msx_synthMasterFader[i].type == type) {
                msx_synthMasterFader[i].pauseTarget = (u32)volume << 16;
                msx_synthMasterFader[i].pauseTime = ltime;
                msx_synthMasterFader[i].pauseDelta = (s32)(msx_synthMasterFader[i].pauseTarget - msx_synthMasterFader[i].pauseVol) / (s32)time;
            }
        }
        return;
    default:
        msx_synthMasterFader[vGroup].pauseTarget = (u32)volume << 16;
        msx_synthMasterFader[vGroup].pauseTime = ltime;
        msx_synthMasterFader[vGroup].pauseDelta = (s32)(msx_synthMasterFader[vGroup].pauseTarget - msx_synthMasterFader[vGroup].pauseVol) / (s32)time;
        return;
    }
}

void synthInit(u32 mixFrq) {
    extern SYNTH_VOICE_RS_u11 synthVoice[32];
    extern u32 msx_synthTrackTime[9];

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

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
s32 synthSendKeyOff(u32 voiceid) {
    extern SYNTH_VOICE synthVoice[32];

  u32 i;
  s32 ret = -1;
  if (cast_walk_enable_latch != 0) {
    voiceid = vidGetInternalId(voiceid);
    while (voiceid != INVALID_HANDLE_U32) {
      i = voiceid & 0xff;
      if (synthVoice[i].id == voiceid) {
        synthVoice[i].cFlags |= 8;
        ret = 0;
      }
      voiceid = synthVoice[i].child;
    }
  }
  return ret;
}

void synthSetBpm(u32 bpm, u8 set) {
    if (set == 0xFF) {
        set = 8;
    }
    synthMidiTime[set] = ((bpm << 3) * 1536) / 240;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
void synthSetMusicVolumeType(u8 vGroup, u8 type) {
  if (sndActive) {
    msx_synthMasterFader[vGroup].type = type;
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
u32 synthIsFadeOutActive(u8 vGroup) {
  if (msx_synthMasterFader[vGroup].type != 4 && msx_synthMasterFader[vGroup].time != 0 && msx_synthMasterFader[vGroup].delta < 0) {
    return 1;
  }
  return 0;
}

s32 func_80083fbc(u16 arg0, u8 arg1, u8 arg2) {
    s32 var_s0;
    u8 var_s1;
    u8 var_s2;
    void *temp_v0;

    var_s1 = arg1;
    var_s2 = arg2;
    var_s0 = -1;
    temp_v0 = func_80089970(arg0);
    if (temp_v0 != NULL) {
        if (var_s1 == 0xFF) {
            var_s1 = (*(u8 *)((s8 *)(temp_v0) + (6)));
        }
        if (var_s2 == 0xFF) {
            var_s2 = (*(u8 *)((s8 *)(temp_v0) + (7)));
        }
        var_s0 = func_800824c4(((*(u16 *)((s8 *)(temp_v0) + (2))) << 0x10) | ((*(u8 *)((s8 *)(temp_v0) + (5))) << 8) | (*(u8 *)((s8 *)(temp_v0) + (4))), (*(u8 *)((s8 *)(temp_v0) + (8))) | 0x80, var_s1, var_s2, 0xFF, 0xFF, 0, 0xFF, (s32) (*(u8 *)((s8 *)(temp_v0) + (9))), 0);
    }
    return var_s0;
}

void synthHandle(void) {
    if (mix_tscale_num_w != 0) {
        cached_block_stride = (mix_tscale_num_w * 32000) / mix_tscale_den_w << 3;
        HandleVoices();
    }
}

u32 synthGetTicksPerSec(SYNTH_VOICE *svoice) {
    return synthMidiTime[svoice->midiSet == 0xFF ? 8 : svoice->midiSet];
}

void synthInitPortamento(SYNTH_VOICE_RS_u19 *svoice) {
    extern void inpSetMidiPortState(u8 midi, u8 midiSet, u8 state);

    if (!(svoice->cFlags & 0x40000)) {
        if (svoice->portType == 1) {
            svoice->portTime = 0;
        } else {
            svoice->portTime = svoice->portDuration;
        }
        svoice->portCurPitch = (u32)svoice->lastNote << 16;
    }
    if (svoice->midi != INVALID_IDX_U8) {
        inpSetMidiPortState(svoice->midi, svoice->midiSet, 1);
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
u16 synthGetVolume(u32 vid) {
    extern SYNTH_VOICE synthVoice[32];

  u32 i;
  vid = vidGetInternalId(vid);
  if (INVALID_HANDLE_U32 != vid) {
    i = vid & 0xff;
    if (synthVoice[i].id == vid && (synthVoice[i].cFlags & 0x2) == 0) {
      return synthVoice[i].curOutputVolume;
    }
  }
  return 0;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
s32 synthCheckPortamento(u8 key, u8 midi, u8 midiSet) {
    extern u8 inpGetMidiPortState(u8, u8);

  s32 v;
  if (midi != INVALID_IDX_U8 && inpGetMidiPortState(midi, midiSet) != 0) {
    if ((v = do_voice_portamento(key & 0x7f, midi, midiSet)) != -1) {
      return v;
    }
  }
  return -1;
}
