/* Merged Pure-C TU: main/musyx/runtime/stream_core (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "musyx_types.h"

typedef u8 (*HW_STRM_CB_RS)(s16 *, u32, s16 *, u32, u32);
typedef struct SAMPLE_INFO_RS {
    u32 info;
    u32 addr;
    u32 offset;
    u32 length;
    u32 loop;
    u32 loopLength;
    u8 compType;
    u8 pad[7];
} SAMPLE_INFO_RS;

extern u8 msx_synthInfo_voiceNum;
extern HW_STREAM_VOICE_N64 msx_strm_voices[32];
extern u8 g_musyx_snd_active;
extern s32 mix_tscale_den_raw;
extern s32 mix_tscale_den_w;
extern u8 cast_walk_enable_latch;
extern u8 sndActive;

extern u32 hwGetPos(s32);
extern void hwFlushStream(s16 *, u32);
extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern s32 voiceBlock(u8);
extern void hwInitSamplePlayback(s32, SAMPLE_INFO_RS *, u8);
extern void hwSetPitch(s32, u16);
extern void hwSetVolume(s32, u32, u32, u32, u32);
extern void hwStart(s32);
extern void voiceUnblock(u32);
extern void hwCopyStreamVoiceState(u32, u32);
void hwStreamUpdate(void);
s32 hwStreamAlloc(u8 prio, s16 *buf, u32 len, u32 frq, u8 vol, u8 pan, u8 span, u8 fx, HW_STRM_CB_N64 cb, u32 user);
s32 hwStreamAllocStudio(u8 prio, s16 *buf, u32 len, u32 frq, u8 vol, u8 pan, u8 span, u8 fx, u8 studio, HW_STRM_CB_N64 cb, u32 user);
int hwStreamGetBufSize(int bufSizeArg);
void SetHWMix(s32 voiceId, u8 volByte, u8 panByte, u8 spanByte, u8 fxByte);
void hwStreamClearVoices(void);

void hwStreamUpdate(void) {
    s32 i;
    u32 pos;

    for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
        if (msx_strm_voices[i].active == 1) {
            pos = hwGetPos(i);
            if (msx_strm_voices[i].lastPos != pos) {
                if (msx_strm_voices[i].lastPos < pos) {
                    if (((HW_STRM_CB_RS)F5_PTR(void, msx_strm_voices[i].cb))(
                            F5_PTR(s16, msx_strm_voices[i].buf) + msx_strm_voices[i].lastPos,
                            pos - msx_strm_voices[i].lastPos, NULL, 0,
                            msx_strm_voices[i].user) != 0) {
                        hwFlushStream(F5_PTR(s16, msx_strm_voices[i].buf) + msx_strm_voices[i].lastPos,
                                      pos - msx_strm_voices[i].lastPos);
                    }
                } else {
                    if (((HW_STRM_CB_RS)F5_PTR(void, msx_strm_voices[i].cb))(
                            F5_PTR(s16, msx_strm_voices[i].buf) + msx_strm_voices[i].lastPos,
                            msx_strm_voices[i].len - msx_strm_voices[i].lastPos,
                            F5_PTR(s16, msx_strm_voices[i].buf), pos,
                            msx_strm_voices[i].user) != 0) {
                        hwFlushStream(F5_PTR(s16, msx_strm_voices[i].buf) + msx_strm_voices[i].lastPos,
                                      msx_strm_voices[i].len - msx_strm_voices[i].lastPos);
                        hwFlushStream(F5_PTR(s16, msx_strm_voices[i].buf), pos);
                    }
                }
            }
            msx_strm_voices[i].lastPos = pos;
        }
    }
}

s32 sndStreamAlloc(u8 prio, s16 *buf, u32 len, u32 frq, u8 vol, u8 pan, u8 span, u8 fx, HW_STRM_CB_RS cb, u32 user) {
    s32 v;
    SAMPLE_INFO_RS smp;

    if (g_musyx_snd_active) {
        hwDisableIrq();
        if ((v = voiceBlock(prio)) != -1) {
            msx_strm_voices[v].buf = (u32)buf;
            msx_strm_voices[v].len = len;
            msx_strm_voices[v].cb = (F5Ptr32)(u32)cb;
            msx_strm_voices[v].active = 1;
            msx_strm_voices[v].lastPos = 0;
            msx_strm_voices[v].user = user;
            smp.info = frq | 0x400000;
            smp.addr = (u32)buf;
            smp.offset = 0;
            smp.length = len;
            smp.loop = 0;
            smp.loopLength = len;
            smp.compType = 0;
            hwInitSamplePlayback(v, &smp, 1);
            hwSetPitch(v, (u16)(u32)(((f32)frq / (f32)mix_tscale_den_raw) * 4096.0f));
            hwSetVolume(v, vol << 16, pan << 16, span << 16, fx << 16);
            hwStart(v);
        }
        hwEnableIrq();
        return v;
    }
    return -1;
}

s32 sndStreamAllocLength(s32 numSamples) {
    return (numSamples + 4) * 2;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
typedef struct MsxStrmVoiceSlot {
    u8 state;
    u8 pad[7];
    u32 a;
    u32 b;
    u8 pad2[8];
} MsxStrmVoiceSlot;

void hwStreamUnblockVoice(int rec_index)
{
  int voiceSlotIndexCopy;
  voiceSlotIndexCopy = rec_index;
  if (sndActive != 0)
  {
    hwDisableIrq();
    if ((((volatile unsigned char *)msx_strm_voices))[rec_index * 0x18] == 1)
    {
      (((volatile unsigned char *)msx_strm_voices))[rec_index * 0x18] = '\0';
      voiceUnblock(voiceSlotIndexCopy);
    }
    hwEnableIrq();
  }
  return;
}

void sndStreamMixParameter(s32 voiceId, u8 vol, u8 pan, u8 span, u8 fx) {
    if (g_musyx_snd_active != 0 && voiceId != -1) {
        hwDisableIrq();
        hwSetVolume(voiceId, vol << 16, pan << 16, span << 16, fx << 16);
        hwEnableIrq();
    }
}

void hwStreamClearVoices(void) {
    s32 i;
    for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
        msx_strm_voices[i].active = 0;
    }
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
void hwStreamFlushVoices(void) {
    s32 i;
    for (i = 0; i < msx_synthInfo_voiceNum; i++) {
        if (((MsxStrmVoiceSlot *)msx_strm_voices)[i].state == 1) {
            hwCopyStreamVoiceState(((MsxStrmVoiceSlot *)msx_strm_voices)[i].a, ((MsxStrmVoiceSlot *)msx_strm_voices)[i].b);
        }
    }
}
