#include "bfn_constants.h"
#include "musyx_types.h"
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)

extern SYNTH_VOICE synthVoice[32];

extern void voiceResetLastStarted();

extern VID_LIST vidList[32];

extern u32 vidRoot;

extern u32 vidFree;

extern u32 vidCurrentId;

extern SYNTH_VOICELIST voicePrioSortVoices[32];

extern u8 voicePrioSortVoicesRoot[256];

extern SYNTH_ROOTLIST voicePrioSortRootList[256];

extern u16 voicePrioSortRootListRoot;

extern u8 synthIdleWaitActive;

extern u8 voiceFxRunning;

extern u8 voiceMusicRunning;

extern u8 msx_synthInfo_maxMusic;

extern u8 msx_synthInfo_maxSFX;

extern u8 msx_synthInfo_voiceNum;

extern u8 voiceListRoot;

extern SYNTH_VOICELIST voiceList[32];

extern u8 voiceListInsert;

extern void hwBreak(s32 vid);

extern u32 hwIsActive(u32);

extern void hwOff(s32 vid);

extern u8 cast_walk_enable_latch;
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)

static __inline__ VID_LIST *get_vidlist(u32 vid);

static __inline__ u32 get_newvid();

static __inline__ void vidRemove(F5_PTR_CELL(VID_LIST) *vidList);
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)

static __inline__ void _voiceInitFreeList_n64(void);

static __inline__ void _voiceInitPrioSort_n64(void);
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)

static __inline__ VID_LIST *_get_vidlist_n64(u32 vid);

static __inline__ u32 _vidGetInternalId_n64(u32 vid);

static __inline__ void _voiceKill_n64(u32 vi);
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)

void vidRemoveVoiceReferences(SYNTH_VOICE *svoice);

extern __inline__ VID_LIST *get_vidlist(u32 vid);

extern __inline__ u32 get_newvid();

extern __inline__ void vidRemove(F5_PTR_CELL(VID_LIST) *vidList);

u32 vidMakeNew(SYNTH_VOICE *svoice);

void voiceRemovePriority(SYNTH_VOICE *svoice);

void voiceSetPriority(SYNTH_VOICE *svoice, u8 prio);

u32 voiceAllocate(u8 priority, u8 maxVoices, u16 allocId, u8 fxFlag);

void voiceFree(u8 *svoice);

extern __inline__ void _voiceInitFreeList_n64(void);

extern __inline__ void _voiceInitPrioSort_n64(void);

void synthInitAllocationAids(void);

u32 voiceBlock(u8 prio);

extern __inline__ VID_LIST *_get_vidlist_n64(u32 vid);

extern __inline__ u32 _vidGetInternalId_n64(u32 vid);

extern __inline__ void _voiceKill_n64(u32 vi);

s32 voiceKillSound(u32 voiceid);

void vidInit();

u32 vidGetInternalId(u32 vid);

void voiceUnblock(u32 voice);



void synthKillAllVoices(u8 musiconly) {
  s32 i;
  for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
    if (F5_PTR(MSTEP, synthVoice[i].addr) != NULL) {
      if (musiconly != 0 && synthVoice[i].fxFlag != 0) {
          continue;
      }
      vidRemoveVoiceReferences(&synthVoice[i]);
      synthVoice[i].age = 0;
      synthVoice[i].cFlags &= ~3;
      voiceFree(&synthVoice[i]);
      synthVoice[i].addr = (u32)NULL;
      synthVoice[i].cFlags &= ~3;
    }
    hwOff(i);
  }
}
