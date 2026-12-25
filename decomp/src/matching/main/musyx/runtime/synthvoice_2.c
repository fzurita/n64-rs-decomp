/* Merged Pure-C TU: main/musyx/runtime/synthvoice_2 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "bfn_constants.h"
#include "musyx_types.h"

extern SYNTH_VOICE synthVoice[32];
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
extern u8 cast_walk_enable_latch;

extern void voiceResetLastStarted();
extern void hwOff(s32 vid);
void vidRemoveVoiceReferences(SYNTH_VOICE *svoice);
u32 vidMakeNew(SYNTH_VOICE *svoice);
void voiceRemovePriority(SYNTH_VOICE *svoice);
void voiceSetPriority(SYNTH_VOICE *svoice, u8 prio);
u32 voiceAllocate(u8 priority, u8 maxVoices, u16 allocId, u8 fxFlag);
void synthInitAllocationAids(void);
u32 voiceBlock(u8 prio);
s32 voiceKillSound(u32 voiceid);
void synthKillAllVoices(u8 musiconly);

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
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
#pragma pack(2)
#pragma pack()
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
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
void vidInit() {
  int i;
  VID_LIST *lvl;
  vidCurrentId = 0;
  vidRoot = 0;
  vidFree = (u32)vidList;
  lvl = NULL;
  for (i = 0; i < 32; ++i) {
    vidList[i].prev = (u32)lvl;
    if (lvl != NULL) {
      lvl->next = (u32)(&vidList[i]);
    }
    lvl = &vidList[i];
  }
  lvl->next = (u32)NULL;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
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
#pragma pack(2)
#pragma pack()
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
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
static __inline__ VID_LIST *get_vidlist_u1(u32 vid) {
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

static __inline__ u32 get_newvid_u1() {
  u32 vid;
  do {
    vid = vidCurrentId++;
  } while (vid == INVALID_HANDLE_U32);
  return vid;
}

static __inline__ void vidRemove_u1(F5_PTR_CELL(VID_LIST) *vidList) {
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

static __inline__ void _voiceInitFreeList_n64_u1(void) {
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

static __inline__ void _voiceInitPrioSort_n64_u1(void) {
  u32 i;
  for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
    voicePrioSortVoices[i].user = 0;
  }
  for (i = 0; i < 256; ++i) {
    voicePrioSortVoicesRoot[i] = 0xff;
  }
  voicePrioSortRootListRoot = 0xffff;
}

static __inline__ VID_LIST *_get_vidlist_n64_u1(u32 vid) {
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

static __inline__ u32 _vidGetInternalId_n64_u1(u32 vid) {
  VID_LIST *vl;
  if (vid != INVALID_HANDLE_U32) {
    if ((vl = _get_vidlist_n64_u1(vid)) != NULL) {
        return vl->root;
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _voiceKill_n64_u1(u32 vi) {
    extern void voiceFree(u8 *svoice);

  SYNTH_VOICE *sv = &synthVoice[vi];
  if (F5_PTR(MSTEP, sv->addr) != NULL) {
    vidRemoveVoiceReferences(sv);
    sv->age = 0;
    sv->cFlags &= ~3;
    voiceFree(sv);
  }
  hwOff(vi);
}

u32 vidGetInternalId(u32 vid) {
  VID_LIST *vl;
  if (vid != INVALID_HANDLE_U32) {
    if ((vl = get_vidlist_u1(vid)) != NULL) {
      return vl->root;
    }
  }
  return INVALID_HANDLE_U32;
}

void voiceUnblock(u32 voice) {
    extern u8 hwIsActive(u32 v);
    extern void hwBreak(u32 v);
    extern void voiceFree(SYNTH_VOICE *svoice);

    if (voice != INVALID_HANDLE_U32) {
        if (hwIsActive(voice)) {
            hwBreak(voice);
        }
        synthVoice[voice].id = voice;
        voiceFree(&synthVoice[voice]);
        synthVoice[voice].block = 0;
    }
}
