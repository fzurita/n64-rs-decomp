#include "musyx_types.h"
#include "bfn_constants.h"

extern SYNTH_VOICE synthVoice[32];
extern u32 vidGetInternalId(SND_VOICEID id);
extern void inpSetMidiCtrl(u8 ctrl, u8 channel, u8 set, u8 value);

s32 synthFXDoppler(u32 vid, u16 doppler) {
    u32 i;
    s32 ret;
    ret = -1;
    vid = vidGetInternalId(vid);
    while (vid != INVALID_HANDLE_U32) {
        i = vid & 0xFF;
        if (synthVoice[i].id == vid) {
            if ((synthVoice[i].cFlags & 0x2) != 0) {
                inpSetMidiCtrl(0x84, i, synthVoice[i].setup.midiSet, (u8)(doppler >> 7));
                inpSetMidiCtrl(0x85, i, synthVoice[i].setup.midiSet, (u8)(doppler & 0x7F));
            } else {
                inpSetMidiCtrl(0x84, i, synthVoice[i].midiSet, (u8)(doppler >> 7));
                inpSetMidiCtrl(0x85, i, synthVoice[i].midiSet, (u8)(doppler & 0x7F));
            }
            vid = synthVoice[i].child;
            ret = 0;
        } else {
            return ret;
        }
    }
    return ret;
}
