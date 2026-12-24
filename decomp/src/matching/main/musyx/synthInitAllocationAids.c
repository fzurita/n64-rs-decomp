#include "musyx_types.h"

extern u8 msx_synthInfo_voiceNum;
extern SYNTH_VOICELIST voiceList[64];
extern u8 voiceListRoot;
extern u8 voiceListInsert;
extern SYNTH_VOICELIST voicePrioSortVoices[64];
extern u8 voicePrioSortVoicesRoot[256];
extern u16 voicePrioSortRootListRoot;
extern u8 voiceMusicRunning;
extern u8 voiceFxRunning;

static __inline__ void _voiceInitFreeList_n64(void) {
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
void synthInitAllocationAids(void) {
    _voiceInitFreeList_n64();
    _voiceInitPrioSort_n64();
    voiceMusicRunning = 0;
    voiceFxRunning = 0;
}
