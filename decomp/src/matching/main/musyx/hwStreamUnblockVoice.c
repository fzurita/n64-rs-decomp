#include "musyx_types.h"

extern u32 hwGetPos();

extern u8 msx_synthInfo_voiceNum;
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()

extern HW_STREAM_VOICE_N64 msx_strm_voices[32];

extern void hwFlushStream(s16 *, u32);

extern void hwSetPitch(int, u16);

extern void hwEnableIrq();

extern void hwDisableIrq();

extern u32 voiceBlock(u8 prio);

extern s32 mix_tscale_den_w;

extern u8 cast_walk_enable_latch;

extern void hwInitSamplePlayback(u32, u8, SAMPLE_INFO_N64 *, u8);

extern void hwSetVolume();

extern void hwStart(u32);

extern s32 voiceUnblock();

extern u8 sndActive;

extern void hwCopyStreamVoiceState(u32, u32);

typedef struct MsxStrmVoiceSlot {
    u8 state;
    u8 pad[7];
    u32 a;
    u32 b;
    u8 pad2[8];
} MsxStrmVoiceSlot;

void hwStreamUpdate(void);

s32 hwStreamAlloc(u8 prio, s16 *buf, u32 len, u32 frq, u8 vol, u8 pan, u8 span, u8 fx, HW_STRM_CB_N64 cb, u32 user);

s32 hwStreamAllocStudio(u8 prio, s16 *buf, u32 len, u32 frq, u8 vol, u8 pan, u8 span, u8 fx, u8 studio, HW_STRM_CB_N64 cb, u32 user);

int hwStreamGetBufSize(int bufSizeArg);

void SetHWMix(s32 voiceId, u8 volByte, u8 panByte, u8 spanByte, u8 fxByte);

void hwStreamClearVoices(void);

void hwStreamFlushVoices(void);



/* --- member 4: hwStreamUnblockVoice --- */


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
