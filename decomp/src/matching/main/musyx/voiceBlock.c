#include "musyx_types.h"
#include "bfn_constants.h"

extern u32 voiceAllocate(u8 prio, u8 maxVoices, u16 allocId, u8 fxFlag);
extern void vidRemoveVoiceReferences(SYNTH_VOICE *svoice);
extern u8 hwIsActive(u32 voice);
extern void hwBreak(u32 voice);
extern void voiceSetPriority(SYNTH_VOICE *svoice, u8 prio);
extern SYNTH_VOICE synthVoice[64];

u32 voiceBlock(u8 prio) {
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
