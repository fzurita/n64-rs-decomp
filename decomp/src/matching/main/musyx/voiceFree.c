#include "musyx_types.h"

extern void voiceRemovePriority(SYNTH_VOICE *svoice);
extern SYNTH_VOICELIST voiceList[64];
extern u8 voiceListRoot;
extern u8 voiceListInsert;
extern u8 voiceMusicRunning;
extern u8 voiceFxRunning;

void voiceFree(SYNTH_VOICE *svoice) {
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
