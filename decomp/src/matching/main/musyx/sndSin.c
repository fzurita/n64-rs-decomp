#include "musyx_types.h"
#pragma pack(push, 4)
#pragma pack(pop)

extern s16 sndSintab[1024];

extern s32 last_rnd;

extern s32 synthGetTicksPerSec();
#pragma pack(push, 4)
#pragma pack(pop)

u32 sndRand(void);

void *sndBSearch(void *key, void *base, s32 num, s32 len, SND_COMPARE cmp);

void sndConvertMs(int *word_ptr);

void sndConvertTicks(u32 *outTicksPtrWord, s32 svoicePtrWord);

u32 sndConvert2Ms(u32 time);



s16 sndSin(u16 angle) {
  angle &= 0xFFF;
  if (angle < 1024) {
    return sndSintab[angle];
  }
  if (angle < 2048) {
    return sndSintab[(sizeof(sndSintab) / sizeof(u16) - 1) - (angle & (sizeof(sndSintab) / sizeof(u16) - 1))];
  }
  if (angle < 3072) {
    return (s16)-sndSintab[angle & (sizeof(sndSintab) / sizeof(u16) - 1)];
  }
  return -sndSintab[(sizeof(sndSintab) / sizeof(u16) - 1) - (angle & (sizeof(sndSintab) / sizeof(u16) - 1))];
}
