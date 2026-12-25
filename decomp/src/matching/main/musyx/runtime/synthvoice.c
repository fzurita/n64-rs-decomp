/* Merged Pure-C TU: main/musyx/runtime/synthvoice (10 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "bfn_constants.h"
#include "musyx_types.h"

extern VID_LIST vidList[32];
extern u32 vidRoot;
extern u32 vidFree;
extern u32 vidCurrentId;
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
extern u8 voiceListInsert;
extern u8 cast_walk_enable_latch;

extern void voiceResetLastStarted();
extern void hwOff(s32 vid);
void vidInit();
u32 vidGetInternalId(u32 vid);
void voiceUnblock(u32 voice);
void voiceFree(SYNTH_VOICE *svoice);

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
void vidRemoveVoiceReferences(SYNTH_VOICE *svoice) {
    extern SYNTH_VOICE synthVoice[32];

  voiceResetLastStarted(svoice);
  if (svoice->id == INVALID_HANDLE_U32) {
    return;
  }
  if (svoice->parent != INVALID_HANDLE_U32) {
    synthVoice[svoice->parent & 0xFF].child = svoice->child;
    if (svoice->child != INVALID_HANDLE_U32) {
      synthVoice[svoice->child & 0xFF].parent = svoice->parent;
    }
  } else if (svoice->child != INVALID_HANDLE_U32) {
    (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->root = svoice->child;
    synthVoice[svoice->child & 0xFF].parent = INVALID_HANDLE_U32;
    synthVoice[svoice->child & 0xFF].vidList = (u32)F5_PTR(VID_LIST, svoice->vidList);
  } else {
    VID_LIST *vl;
    if (F5_PTR(struct VID_LIST, (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->prev) != NULL) {
      F5_PTR(struct VID_LIST, (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->prev)->next = F5_PTR(struct VID_LIST, (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->next);
    } else {
      vidRoot = (u32)F5_PTR(struct VID_LIST, (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->next);
    }
    if (F5_PTR(struct VID_LIST, (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->next) != NULL) {
      F5_PTR(struct VID_LIST, (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->next)->prev = F5_PTR(struct VID_LIST, (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->prev);
    }
    (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->next = vidFree;
    if (vidFree != 0) {
      ((VID_LIST *)vidFree)->prev = (u32)(F5_PTR_LOAD(&svoice->vidList, VID_LIST));
    }
    (F5_PTR_LOAD(&svoice->vidList, VID_LIST))->prev = (u32)NULL;
    vidFree = (u32)(F5_PTR_LOAD(&svoice->vidList, VID_LIST));
  }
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
    extern SYNTH_VOICELIST voiceList[32];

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
    extern SYNTH_VOICELIST voicePrioSortVoices[32];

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
    extern SYNTH_VOICE synthVoice[32];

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
  vid = get_newvid_u1();
  lvl = NULL;
  nvl = (VID_LIST *)vidRoot;
  while (nvl != NULL && nvl->vid <= vid) {
    if (nvl->vid == vid) {
      vid = get_newvid_u1();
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
void voiceRemovePriority(SYNTH_VOICE *svoice) {
    extern SYNTH_VOICELIST voicePrioSortVoices[32];

  SYNTH_VOICELIST *vps;
  SYNTH_ROOTLIST *rps;
  vps = &voicePrioSortVoices[svoice->id & 0xFF];
  if (vps->user != 1) {
    return;
  }
  if (vps->prev != 0xFF) {
    voicePrioSortVoices[vps->prev].next = vps->next;
  } else {
    voicePrioSortVoicesRoot[svoice->prio] = vps->next;
  }
  if (vps->next != 0xFF) {
    voicePrioSortVoices[vps->next].prev = vps->prev;
  } else if (vps->prev == 0xFF) {
    rps = &voicePrioSortRootList[svoice->prio];
    if (rps->prev != INVALID_IDX_U16) {
      voicePrioSortRootList[rps->prev].next = rps->next;
    } else {
      voicePrioSortRootListRoot = rps->next;
    }
    if (rps->next != INVALID_IDX_U16) {
      voicePrioSortRootList[rps->next].prev = rps->prev;
    }
  }
  vps->user = 0;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
void voiceSetPriority(SYNTH_VOICE *svoice, u8 prio) {
    extern SYNTH_VOICELIST voicePrioSortVoices[32];

  u16 li;
  SYNTH_VOICELIST *vps;
  u16 i;
  u32 v;
  v = svoice->id & 0xFF;
  vps = &voicePrioSortVoices[v];
  if (vps->user == 1) {
    if (svoice->prio == prio) {
      return;
    }
    voiceRemovePriority(svoice);
  }
  vps->user = 1;
  vps->prev = 0xff;
  if ((vps->next = voicePrioSortVoicesRoot[prio]) != 0xFF) {
    voicePrioSortVoices[voicePrioSortVoicesRoot[prio]].prev = v;
  } else if (voicePrioSortRootListRoot != INVALID_IDX_U16) {
    if (prio >= voicePrioSortRootListRoot) {
      for (i = voicePrioSortRootListRoot; i != INVALID_IDX_U16 && i <= prio; i = voicePrioSortRootList[i].next) {
        li = i;
      }
      voicePrioSortRootList[li].next = (u16)prio;
      voicePrioSortRootList[prio].prev = li;
      voicePrioSortRootList[prio].next = i;
      if (i != INVALID_IDX_U16) {
        voicePrioSortRootList[i].prev = prio;
      }
    } else {
      voicePrioSortRootList[prio].next = voicePrioSortRootListRoot;
      voicePrioSortRootList[prio].prev = 0xFFFF;
      voicePrioSortRootList[voicePrioSortRootListRoot].prev = prio;
      voicePrioSortRootListRoot = prio;
    }
  } else {
    voicePrioSortRootList[prio].next = 0xFFFF;
    voicePrioSortRootList[prio].prev = 0xFFFF;
    voicePrioSortRootListRoot = prio;
  }
  voicePrioSortVoicesRoot[prio] = v;
  svoice->prio = prio;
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
u32 voiceAllocate(u8 priority, u8 maxVoices, u16 allocId, u8 fxFlag) {
    extern SYNTH_VOICE synthVoice[32];
    extern SYNTH_VOICELIST voicePrioSortVoices[32];
    extern SYNTH_VOICELIST voiceList[32];

    s32 i;
    s32 num;
    s32 voice;
    u16 p;
    u8 type_alloc;
    SYNTH_VOICELIST *sfv;

    if (!synthIdleWaitActive) {
        if (fxFlag) {
            type_alloc = (voiceMusicRunning >= msx_synthInfo_maxSFX && msx_synthInfo_voiceNum > msx_synthInfo_maxSFX);
            if (msx_synthInfo_maxSFX <= maxVoices) {
                goto _skip_alloc;
            }
            goto _do_alloc;
        } else {
            type_alloc = (voiceFxRunning >= msx_synthInfo_maxMusic && msx_synthInfo_voiceNum > msx_synthInfo_maxMusic);
            if (msx_synthInfo_maxMusic <= maxVoices) {
                goto _skip_alloc;
            }
        _do_alloc:;
        }

        num = 0;
        voice = -1;
        p = voicePrioSortRootListRoot;
        while (p != INVALID_IDX_U16 && priority >= p && voice == -1) {
            for (i = voicePrioSortVoicesRoot[p]; i != 0xFF; i = voicePrioSortVoices[i].next) {
                if (synthVoice[i].block)
                    continue;
                if (synthVoice[i].allocId != allocId)
                    continue;
                ++num;
                if (!type_alloc || synthVoice[i].fxFlag == fxFlag) {
                    if (synthVoice[i].cFlags & 2)
                        continue;
                    if (voice != -1) {
                        if (synthVoice[i].age < synthVoice[voice].age)
                            voice = i;
                    } else {
                        voice = i;
                    }
                }
            }
            p = voicePrioSortRootList[p].next;
        }

        if (num < maxVoices) {
            while (p != INVALID_IDX_U16 && num < maxVoices) {
                i = voicePrioSortVoicesRoot[p];
                while (i != 0xFF) {
                    if (!synthVoice[i].block) {
                        if (synthVoice[i].allocId == allocId) {
                            num++;
                        }
                    }
                    i = voicePrioSortVoices[i].next;
                }
                p = voicePrioSortRootList[p].next;
            }
            if (num < maxVoices) {
            _skip_alloc:
                voice = -1;
                if (voiceListRoot != 0xFF && type_alloc == 0) {
                    voice = voiceListRoot;
                    goto _update;
                }
                if (priority < voicePrioSortRootListRoot) {
                    return -1;
                }
                p = voicePrioSortRootListRoot;
                while (p != INVALID_IDX_U16 && priority >= p && voice == -1) {
                    for (i = voicePrioSortVoicesRoot[p]; i != 0xFF; i = voicePrioSortVoices[i].next) {
                        if (synthVoice[i].block != 0)
                            continue;
                        if (!type_alloc || synthVoice[i].fxFlag == fxFlag) {
                            if (synthVoice[i].cFlags & 2)
                                continue;
                            if (voice != -1) {
                                if (synthVoice[voice].age > synthVoice[i].age)
                                    voice = i;
                            } else {
                                voice = i;
                            }
                        }
                    }
                    p = voicePrioSortRootList[p].next;
                }
                if (voice == -1) {
                    return INVALID_HANDLE_U32;
                }
            _update:
                if (synthVoice[voice].prio > priority) {
                    goto _fail;
                }
            }
        }
        if (voice == -1) {
            goto _fail;
        }
        if (voiceList[voice].user == 1) {
            sfv = &voiceList[voice];
            i = sfv->prev;
            if (i != 0xFF) {
                voiceList[i].next = sfv->next;
            } else {
                voiceListRoot = sfv->next;
            }
            i = sfv->next;
            if (i != 0xFF) {
                voiceList[i].prev = sfv->prev;
            }
            if (voice == voiceListInsert) {
                voiceListInsert = sfv->prev;
            }
            sfv->user = 0;
        } else if (synthVoice[voice].fxFlag) {
            voiceMusicRunning--;
        } else {
            voiceFxRunning--;
        }
        if (fxFlag != 0) {
            ++voiceMusicRunning;
        } else {
            ++voiceFxRunning;
        }
        return voice;
    }
_fail:
    return -1;
}

void voiceFree(SYNTH_VOICE *svoice) {
    extern SYNTH_VOICELIST voiceList[64];

    u32 idx;
    SYNTH_VOICELIST *slot;
    voiceRemovePriority(svoice);
    idx = (u8)svoice->id;
    svoice->addr = 0;
    svoice->prio = 0;
    slot = &voiceList[idx];
    if (slot->user == 0) {
        slot->user = 1;
        if (voiceListRoot != 0xFF) {
            slot->next = 0xFF;
            slot->prev = voiceListInsert;
            voiceList[voiceListInsert].next = idx;
        } else {
            slot->next = 0xFF;
            slot->prev = 0xFF;
            voiceListRoot = idx;
        }
        voiceListInsert = idx;
        if (svoice->fxFlag != 0) {
            voiceMusicRunning--;
        } else {
            voiceFxRunning--;
        }
    }
    svoice->id = (u32)-1;
}

static __inline__ void _voiceInitFreeList_n64_u6(void) {
    extern SYNTH_VOICELIST voiceList[64];

    u32 i;
    for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
        voiceList[i].prev = i - 1;
        voiceList[i].next = i + 1;
        voiceList[i].user = 1;
    }
    voiceList[0].prev = 0xff;
    voiceList[msx_synthInfo_voiceNum - 1].next = 0xff;
    voiceListRoot = 0;
    voiceListInsert = msx_synthInfo_voiceNum - 1;
}

static __inline__ void _voiceInitPrioSort_n64_u6(void) {
    extern SYNTH_VOICELIST voicePrioSortVoices[64];

    u32 i;
    for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
        voicePrioSortVoices[i].user = 0;
    }
    for (i = 0; i < 256; ++i) {
        voicePrioSortVoicesRoot[i] = 0xff;
    }
    voicePrioSortRootListRoot = 0xffff;
}

void synthInitAllocationAids(void) {
    _voiceInitFreeList_n64_u6();
    _voiceInitPrioSort_n64_u6();
    voiceMusicRunning = 0;
    voiceFxRunning = 0;
}

u32 voiceBlock(u8 prio) {
    extern u8 hwIsActive(u32 voice);
    extern void hwBreak(u32 voice);
    extern SYNTH_VOICE synthVoice[64];

    u32 voice;
    if ((voice = voiceAllocate(prio, 0xFF, 0xFFFF, 1)) != INVALID_HANDLE_U32) {
        synthVoice[voice].block = 1;
        synthVoice[voice].fxFlag = 1;
        vidRemoveVoiceReferences(&synthVoice[voice]);
        synthVoice[voice].id = voice | 0xFFFFFF00;
        if (hwIsActive(voice)) {
            hwBreak(voice);
        }
        synthVoice[voice].addr = (u32)NULL;
        voiceSetPriority(&synthVoice[voice], prio);
    }
    return voice;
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
static __inline__ VID_LIST *get_vidlist_u8(u32 vid) {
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

static __inline__ u32 get_newvid_u8() {
  u32 vid;
  do {
    vid = vidCurrentId++;
  } while (vid == INVALID_HANDLE_U32);
  return vid;
}

static __inline__ void vidRemove_u8(F5_PTR_CELL(VID_LIST) *vidList) {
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

static __inline__ void _voiceInitFreeList_n64_u8(void) {
    extern SYNTH_VOICELIST voiceList[32];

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

static __inline__ void _voiceInitPrioSort_n64_u8(void) {
    extern SYNTH_VOICELIST voicePrioSortVoices[32];

  u32 i;
  for (i = 0; i < msx_synthInfo_voiceNum; ++i) {
    voicePrioSortVoices[i].user = 0;
  }
  for (i = 0; i < 256; ++i) {
    voicePrioSortVoicesRoot[i] = 0xff;
  }
  voicePrioSortRootListRoot = 0xffff;
}

static __inline__ VID_LIST *_get_vidlist_n64_u8(u32 vid) {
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

static __inline__ u32 _vidGetInternalId_n64_u8(u32 vid) {
  VID_LIST *vl;
  if (vid != INVALID_HANDLE_U32) {
    if ((vl = _get_vidlist_n64_u8(vid)) != NULL) {
        return vl->root;
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _voiceKill_n64_u8(u32 vi) {
    extern SYNTH_VOICE synthVoice[32];

  SYNTH_VOICE *sv = &synthVoice[vi];
  if (F5_PTR(MSTEP, sv->addr) != NULL) {
    vidRemoveVoiceReferences(sv);
    sv->age = 0;
    sv->cFlags &= ~3;
    voiceFree(sv);
  }
  hwOff(vi);
}

s32 voiceKillSound(u32 voiceid) {
    extern SYNTH_VOICE synthVoice[32];

  s32 ret = -1;
  u32 next_voiceid;
  u32 i;
  if (cast_walk_enable_latch != 0) {
    for (voiceid = _vidGetInternalId_n64_u8(voiceid); voiceid != INVALID_HANDLE_U32; voiceid = next_voiceid) {
      i = voiceid & 0xff;
      next_voiceid = synthVoice[i].child;
      if (synthVoice[i].id == voiceid) {
        _voiceKill_n64_u8(i);
        ret = 0;
      }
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
void synthKillAllVoices(u8 musiconly) {
    extern SYNTH_VOICE synthVoice[32];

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
