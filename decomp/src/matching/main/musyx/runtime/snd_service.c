/* Merged Pure-C TU: main/musyx/runtime/snd_service (8 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "musyx_types.h"

extern s16 sndSintab[1024];
extern s32 last_rnd;
extern s32 D_80095670;
extern void (*D_80135378)(void *, s32);
extern s32 D_8013537c;

extern s32 synthGetTicksPerSec();
u32 sndRand(void);
void sndConvertMs(int *word_ptr);
void sndConvertTicks(u32 *outTicksPtrWord, s32 svoicePtrWord);
u32 sndConvert2Ms(u32 time);
extern s32 func_800840f0();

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

s32 func_80086f4c(void) {
    s32 temp_lo;

    temp_lo = D_80095670 * 0xA8351D63;
    D_80095670 = temp_lo;
    return ((u32) temp_lo >> 6) & 0xFFFF;
}

void func_80086f74(void *p) {
    D_80135378(p, 0);
}

void func_80086f98(void) {
    ((s32 (*)()) D_8013537c)();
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

void func_80087084(s32 *arg0) {
    *arg0 <<= 8;
}

void func_80087094(u32 *arg0, s32 arg1) {
    *arg0 = (u32) (((u32) (*arg0 << 0x10) / func_800840f0(arg1)) * 0x3E8) >> 5;
}

u32 func_800870f4(u32 arg0) {
    return arg0 >> 8;
}
