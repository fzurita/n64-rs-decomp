#include "bfn_constants.h"
/* MATCHING TIER-1 GROUP TU (13 fns): vidRemoveVoiceReferences + vidMakeNew + voiceRemovePriority + voiceSetPriority + voiceAllocate + voiceFree + synthInitAllocationAids + voiceBlock + voiceKillSound + synthKillAllVoices + vidInit + search_key_slot_scan + voiceUnblock
   union 0x4002bc60..0x4002cc8c (4140 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "musyx_types.h"

/* --- member 0 (head): vidRemoveVoiceReferences --- */
/* musyx: synthvoice.c (vidRemoveVoiceReferences, iso:vidRemoveVoiceReferences, n64_ijim) */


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


extern void voiceRemovePriority(SYNTH_VOICE *svoice);
void voiceSetPriority(SYNTH_VOICE *svoice, u8 prio) {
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


