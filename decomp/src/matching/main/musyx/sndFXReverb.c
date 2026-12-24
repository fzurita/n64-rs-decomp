#include "bfn_constants.h"
#include "musyx_types.h"
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)

extern s32 mix_tscale_den_w;

extern void hwEnableIrq();

extern void hwDisableIrq();

extern SYNTH_VOICE synthVoice[32];

extern u8 cast_walk_enable_latch;

extern u32 vidGetInternalId();

extern void inpSetMidiCtrl(u8, u8, u8, u8);

extern int hwSetHooks();

extern int hwSetActive();

extern s32 synthVolume();

extern u8 sndActive;

extern unsigned char msx_synthIdleWaitActive;

extern s32 synthPauseVolume();

extern s32 seqKillAllInstances();

extern s32 synthKillAllVoices();

extern s32 hwGlobalActivity(void);

extern s32 hwIsActive();

extern volatile u8 synthIdleWaitActive;

extern u8 msx_synthInfo_voiceNum;

extern s32 synthFXStart();

extern s32 synthSendKeyOff();

extern s32 synthFXPanning();

extern s32 synthFXSurroundPanning();

extern s32 synthFXPitchbend();

extern s32 synthFXDoppler();

extern s32 synthFXVolume();

extern u8 *dataGetFX(u16);

extern void synthSetMusicVolumeType(u8, s32);

extern s16 synthGlobalVariable[];

extern void hwAddInput(s32, void *);

extern void hwRemoveInput(s32);

extern s32 hwInitStudioVolume();

extern s32 hwSetStudioVolume();

extern void hwDeactivateVoice(s32 vid);

extern void hwDeactivateStudio(u8);

extern s32 voiceKillSound(u32 voiceid);

extern s32 hwAddStudioCallback();

extern s32 hwRemoveStudioCallback();
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()

typedef char *va_list;

extern void streamKillAll(void);

u32 synthTicks2Samples(u32 ticks);

s32 sndFXModulation(u32 vid, u16 mod);

s32 sndFXPedal(u32 vid, u8 ped);

void sndSetHooks(void *hooks);

void sndSetActive(void);

void sndVolume(u8 passthru_a,u16 passthru_b,u8 passthru_c);

void sndMasterVolume(u8 masterVolume, u16 fadeTime, u8 musicFlag, u8 fxFlag);

void sndOutputMode(u8 stored_byte);

void sndPauseVolume(u8 b_passthru_1,u16 w_passthru_2,u8 b_passthru_3);

void sndSilence(void);

s32 sndIsIdle(void);

u32
sndFXStartEx
          (u16 table_entry_key,u8 arg_flag_2,u8 arg_flag_3,
          u8 entry_option_byte);

SND_VOICEID sndFXCheck(SND_VOICEID vid);

s32 sndFXKeyOff(s32 voiceIdWord);

u32 sndFXPanning(u32 voiceIdWord,u8 panByteValue);

u32 sndFXSurroundPanning(u32 passthru_a,u8 passthru_b);

u32 sndFXPitchbend(u32 voiceIdWord,u16 pitchBendWord);

s32 sndFXDoppler(s32 voiceIdWord, u16 dopplerWord);

u32 sndFXVolume(u32 passthru_a,u8 passthru_b);

void sndFXAssignVolGroup2FXId(u16 passthru_a, u8 scalar_arg_2);

s16 sndReadFlag(s32 flag_index_num);

s16 sndWriteFlag(u8 num, s16 value);

void sndAddStudioInput(u8 inputByte, void *in);

void sndRemoveStudioInput(s32 inputIdWord);

void sndChangeStudioMasterMix(u8 studioIdxByte, u8 mixVolumeByte);

void sndSetStudioVolume(u8 studioIdxByte, u8 studioVolumeByte);

void sndDeactivateStudio(u8 studio);

u8 sndAddStudioCallback(u8 callbackStudioIdxByte,u32 callbackWord);

u8 sndRemoveStudioCallback(u8 callbackStudioIdxByte,u32 callbackWord);

void synthChangeStudioMasterMix(u8 studio_idx_byte,u8 mix_volume_byte);

void synthDeactivateStudio(u8 studio);

void synthSetStudioVolume(u8 studio_idx_byte,u8 volume_byte);

void synthAddStudioCallback(u8 forwarded_studio_arg, void *cb);

void synthRemoveStudioCallback(u8 forwarded_studio_arg, void *cb);

void synthAddStudioInput(u8 studioByteForward, void *in);

void synthRemoveStudioInput(u8 studioByteForward);




/* --- member 2: sndFXReverb --- */
/* musyx: snd_synthapi.c (sndFXReverb, iso:sndFXReverb, n64_ijim) */


s32 sndFXReverb(u32 vid, u8 rev) {
  u32 i;
  s32 ret;
  ret = -1;
  if (cast_walk_enable_latch != 0) {
    hwDisableIrq();
    vid = vidGetInternalId(vid);
    while (vid != INVALID_HANDLE_U32) {
      i = vid & 0xFF;
      if (synthVoice[i].id == vid) {
        if ((synthVoice[i].cFlags & 0x2) != 0) {
          inpSetMidiCtrl(0x5B, i, synthVoice[i].setup.midiSet, rev);
        } else {
          inpSetMidiCtrl(0x5B, i, synthVoice[i].midiSet, rev);
        }
        vid = synthVoice[i].child;
        ret = 0;
      } else {
        hwEnableIrq();
        return ret;
      }
    }
    hwEnableIrq();
  }
  return ret;
}
