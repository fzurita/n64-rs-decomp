/* Merged Pure-C TU: main/musyx/runtime/snd_service (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "musyx_types.h"

extern s16 sndSintab[1024];
extern s32 last_rnd;
typedef void (*SalAllocCb)(void *, s32);
extern F5_FPTR_CELL(SalAllocCb) global_alloc_fptr_w;
typedef void (*SalVoidCb)(void);
extern F5_FPTR_CELL(SalVoidCb) msx_hw_hooks_freeFn;

extern u32 synthGetTicksPerSec(SYNTH_VOICE *);
s32 sndRand(void);
void sndConvertMs(int *word_ptr);
void sndConvertTicks(u32 *outTicksPtrWord, SYNTH_VOICE *svoice);
u32 sndConvert2Ms(u32 time);

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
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

s32 sndRand(void) {
    s32 nextRnd;

    nextRnd = last_rnd * 0xA8351D63;
    last_rnd = nextRnd;
    return ((u32) nextRnd >> 6) & 0xFFFF;
}

void salMalloc(void *p) {
    F5_FPTR_GET(global_alloc_fptr_w, SalAllocCb)(p, 0);
}

void salFree(void) {
    F5_FPTR_GET(msx_hw_hooks_freeFn, SalVoidCb)();
}

#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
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

void sndConvertMs(s32 *timeMs) {
    *timeMs <<= 8;
}

void sndConvertTicks(u32 *ticks, SYNTH_VOICE *svoice) {
    *ticks = (u32) (((u32) (*ticks << 0x10) / synthGetTicksPerSec(svoice)) * 0x3E8) >> 5;
}

u32 sndConvert2Ms(u32 timeFixed) {
    return timeFixed >> 8;
}
