#include "musyx_types.h"
#pragma pack(push, 4)
#pragma pack(pop)

extern s16 sndSintab[1024];

extern s32 last_rnd;

extern s32 synthGetTicksPerSec();
#pragma pack(push, 4)
#pragma pack(pop)

s16 sndSin(u16 angle);

u32 sndRand(void);

void sndConvertMs(int *word_ptr);

void sndConvertTicks(u32 *outTicksPtrWord, s32 svoicePtrWord);

u32 sndConvert2Ms(u32 time);



void *sndBSearch(void *key, void *base, s32 num, s32 len, SND_COMPARE cmp) {
  long l;
  long r;
  long m;
  long c;
  void *ptr;
  if (num != 0) {
    l = 1;
    r = num;
    do {
      if ((c = cmp(key, (ptr = (void *)((size_t)base + len * ((m = (l + r) >> 1) - 1))))) == 0) {
        return ptr;
      }
      if (c < 0) {
        r = m - 1;
      } else {
        l = m + 1;
      }
    } while (l <= r);
  }
  return NULL;
}
