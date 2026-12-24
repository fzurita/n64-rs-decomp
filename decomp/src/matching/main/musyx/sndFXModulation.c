#include "musyx_types.h"
#include "bfn_constants.h"

extern u8 sndActive;
extern SYNTH_VOICE synthVoice[32];
extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern u32 vidGetInternalId(SND_VOICEID id);
extern void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, u8 value);

s32 sndFXModulation(u32 vid, u16 mod) {
    u32 i;
    s32 ret = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        vid = vidGetInternalId(vid);
        while (vid != INVALID_HANDLE_U32) {
            i = vid & 0xFF;
            if (synthVoice[i].id == vid) {
                if ((synthVoice[i].cFlags & 0x2) != 0) {
                    inpSetMidiCtrl(1, i, synthVoice[i].setup.midiSet, (u8)(mod >> 7));
                    inpSetMidiCtrl(33, i, synthVoice[i].setup.midiSet, (u8)(mod & 0x7F));
                } else {
                    inpSetMidiCtrl(1, i, synthVoice[i].midiSet, (u8)(mod >> 7));
                    inpSetMidiCtrl(33, i, synthVoice[i].midiSet, (u8)(mod & 0x7F));
                }
                vid = synthVoice[i].child;
                ret = 0;
            } else {
                break;
            }
        }
        hwEnableIrq();
    }
    return ret;
}
