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

void voiceRemovePriority(SYNTH_VOICE *svoice);

void voiceSetPriority(SYNTH_VOICE *svoice, u8 prio);

u32 voiceAllocate(u8 priority, u8 maxVoices, u16 allocId, u8 fxFlag);

void voiceFree(u8 *svoice);

void synthInitAllocationAids(void);

u32 voiceBlock(u8 prio);

s32 voiceKillSound(u32 voiceid);

void synthKillAllVoices(u8 musiconly);

void vidInit();

u32 vidGetInternalId(u32 vid);

void voiceUnblock(u32 voice);


static __inline__ VID_LIST *get_vidlist(u32 vid) {
  VID_LIST *vl = (VID_LIST *)vidRoot;
  while (vl != NULL) {
    if (vl->vid == vid) {
      return vl;
    }
    if (vl->vid > vid) {
      break;
    }
    vl = F5_PTR(struct VID_LIST, vl->next);
  }
  return NULL;
}


static __inline__ u32 get_newvid() {
  u32 vid;
  do {
    vid = vidCurrentId++;
  } while (vid == INVALID_HANDLE_U32);
  return vid;
}


static __inline__ void vidRemove(F5_PTR_CELL(VID_LIST) *vidList) {
  if (F5_PTR(struct VID_LIST, (F5_PTR_LOAD(vidList, VID_LIST))->prev) != NULL) {
    F5_PTR(struct VID_LIST, (F5_PTR_LOAD(vidList, VID_LIST))->prev)->next = F5_PTR(struct VID_LIST, (F5_PTR_LOAD(vidList, VID_LIST))->next);
  } else {
    vidRoot = (u32)F5_PTR(struct VID_LIST, (F5_PTR_LOAD(vidList, VID_LIST))->next);
  }
  if (F5_PTR(struct VID_LIST, (F5_PTR_LOAD(vidList, VID_LIST))->next) != NULL) {
    F5_PTR(struct VID_LIST, (F5_PTR_LOAD(vidList, VID_LIST))->next)->prev = F5_PTR(struct VID_LIST, (F5_PTR_LOAD(vidList, VID_LIST))->prev);
  }
  (F5_PTR_LOAD(vidList, VID_LIST))->next =vidFree;
  if (vidFree != 0) {
    ((VID_LIST *)vidFree)->prev = (u32)(F5_PTR_LOAD(vidList, VID_LIST));
  }
  (F5_PTR_LOAD(vidList, VID_LIST))->prev = (u32)NULL;
  vidFree = (u32)*vidList;
  F5_PTR_STORE(vidList, VID_LIST, NULL);
}


static __inline__ void _voiceInitFreeList_n64(void) {
  u32 i;
  for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
    voiceList[i].prev = i - 1;
    voiceList[i].next = i + 1;
    voiceList[i].user = 1;
  }
  voiceListRoot = 0;
  voiceList[0].prev = 0xff;
  voiceList[msx_synthInfo_voiceNum - 1].next = 0xff;
  voiceListInsert = msx_synthInfo_voiceNum - 1;
}


static __inline__ void _voiceInitPrioSort_n64(void) {
  u32 i;
  for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
    voicePrioSortVoices[i].user = 0;
  }
  for (i = 0; i < 256; ++i) {
    voicePrioSortVoicesRoot[i] = 0xff;
  }
  voicePrioSortRootListRoot = 0xffff;
}


static __inline__ VID_LIST *_get_vidlist_n64(u32 vid) {
  VID_LIST *vl = (VID_LIST *)vidRoot;
  while (vl != NULL) {
    if (vl->vid == vid) {
        return vl;
    }
    if (vl->vid > vid) {
        break;
    }
    vl = F5_PTR(struct VID_LIST, vl->next);
  }
  return NULL;
}


static __inline__ u32 _vidGetInternalId_n64(u32 vid) {
  VID_LIST *vl;
  if (vid != INVALID_HANDLE_U32) {
    if ((vl = _get_vidlist_n64(vid)) != NULL) {
        return vl->root;
    }
  }
  return INVALID_HANDLE_U32;
}


static __inline__ void _voiceKill_n64(u32 vi) {
  SYNTH_VOICE *sv = &synthVoice[vi];
  if (F5_PTR(MSTEP, sv->addr) != NULL) {
    vidRemoveVoiceReferences(sv);
    sv->age = 0;
    sv->cFlags &= ~3;
    voiceFree(sv);
  }
  hwOff(vi);
}


u32 vidMakeNew(SYNTH_VOICE *svoice) {
  u32 vid;
  VID_LIST *nvl;
  VID_LIST *lvl;
  VID_LIST *vl;
  vid = get_newvid();
  lvl = NULL;
  nvl = (VID_LIST *)vidRoot;
  while (nvl != NULL && nvl->vid <= vid) {
    if (nvl->vid == vid) {
      vid = get_newvid();
    }
    lvl = nvl;
    nvl = F5_PTR(struct VID_LIST, nvl->next);
  }
  if ((vl = (VID_LIST *)vidFree) == 0) {
    return INVALID_HANDLE_U32;
  }
  if ((vidFree = ((VID_LIST *)vidFree)->next) != 0) {
    ((VID_LIST *)vidFree)->prev = (u32)NULL;
  }
  if (lvl == NULL) {
    vidRoot = (u32)(vl);
  } else {
    lvl->next = (u32)vl;
  }
  vl->prev = (u32)lvl;
  vl->next = (u32)nvl;
  if (nvl != NULL) {
    nvl->prev = (u32)vl;
  }
  vl->vid = vid;
  vl->root = svoice->id;
  F5_PTR_STORE(&svoice->vidList, void, vl);
  return vid;
}
