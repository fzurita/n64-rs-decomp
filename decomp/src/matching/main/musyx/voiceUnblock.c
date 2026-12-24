#include "musyx_types.h"
#include "bfn_constants.h"

extern SYNTH_VOICE synthVoice[32];
extern u8 hwIsActive(u32 v);
extern void hwBreak(u32 v);
extern void voiceFree(SYNTH_VOICE *svoice);

void voiceUnblock(u32 voice) {
    if (voice != INVALID_HANDLE_U32) {
        if (hwIsActive(voice)) {
            hwBreak(voice);
        }
        synthVoice[voice].id = voice;
        voiceFree(&synthVoice[voice]);
        synthVoice[voice].block = 0;
    }
}
