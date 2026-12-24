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

void vidRemoveVoiceReferences(SYNTH_VOICE *svoice) {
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


