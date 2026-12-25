/* Merged Pure-C TU: main/musyx/runtime/snd_synthapi_4 (14 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "musyx_types.h"
#include "types.h"
#include "bfn_constants.h"

extern u8 sndActive;
extern volatile u8 synthIdleWaitActive;
extern u8 msx_synthInfo_voiceNum;
extern u8 D_80095660;
extern s32 mix_tscale_den_w;
extern SYNTH_VOICE synthVoice[32];
extern u8 cast_walk_enable_latch;
extern unsigned char msx_synthIdleWaitActive;
extern s16 synthGlobalVariable[];

extern s32 func_80081380();
extern s32 func_800813c8();
extern s32 func_80083fbc();
extern void hwEnableIrq();
extern void hwDisableIrq();
extern u32 vidGetInternalId();
extern void inpSetMidiCtrl(u8, u8, u8, u8);
extern int hwSetHooks();
extern int hwSetActive();
extern s32 synthVolume();
extern s32 synthPauseVolume();
extern s32 seqKillAllInstances();
extern s32 synthKillAllVoices();
extern s32 synthFXStart();
extern s32 synthSendKeyOff();
extern s32 synthFXPanning();
extern s32 synthFXSurroundPanning();
extern s32 synthFXPitchbend();
extern s32 synthFXDoppler();
extern s32 synthFXVolume();
extern u8 *dataGetFX(u16);
extern void synthSetMusicVolumeType(u8, s32);
extern void hwAddInput(s32, void *);
extern void hwRemoveInput(s32);
extern s32 hwInitStudioVolume();
extern s32 hwSetStudioVolume();
extern void hwDeactivateVoice(s32 vid);
extern void hwDeactivateStudio(u8);
extern s32 voiceKillSound(u32 voiceid);
extern s32 hwAddStudioCallback();
extern s32 hwRemoveStudioCallback();
extern void streamKillAll(void);
u32 synthTicks2Samples(u32 ticks);
s32 sndFXModulation(u32 vid, u16 mod);
s32 sndFXReverb(u32 vid, u8 rev);
s32 sndFXPedal(u32 vid, u8 ped);
void sndSetHooks(void *hooks);
void sndSetActive(void);
void sndVolume(u8 passthru_a,u16 passthru_b,u8 passthru_c);
void sndMasterVolume(u8 masterVolume, u16 fadeTime, u8 musicFlag, u8 fxFlag);
void sndOutputMode(u8 stored_byte);
void sndPauseVolume(u8 b_passthru_1,u16 w_passthru_2,u8 b_passthru_3);
void sndSilence(void);
u32
sndFXStartEx
          (u16 table_entry_key,u8 arg_flag_2,u8 arg_flag_3,
          u8 entry_option_byte);
s32 sndFXKeyOff(s32 voiceIdWord);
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
extern s32 func_80083e50();
extern void func_80081868();
extern s32 func_80081884();

bool sndIsIdle(void) {
    extern u8 hwGlobalActivity(void);
    extern u8 hwIsActive(u32 v);

    u8 res;
    s32 i;

    res = 0;
    if (sndActive != 0) {
        synthIdleWaitActive = 1;
        if (hwGlobalActivity() == 0) {
            for (i = 0; i < msx_synthInfo_voiceNum; i++) {
                res |= hwIsActive(i);
            }
        } else {
            res = 1;
        }
        synthIdleWaitActive = 0;
    }
    return res == 0;
}

s32 func_8008db88(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_s0;

    var_s0 = -1;
    if (D_80095660 != 0) {
        func_80081380();
        var_s0 = func_80083fbc(arg0 & 0xFFFF, arg1 & 0xFF, arg2 & 0xFF);
        func_800813c8();
    }
    return var_s0;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
typedef char *va_list;

SND_VOICEID sndFXCheck(SND_VOICEID vid) {
  ;
  if (vidGetInternalId(vid) != -1) {
    return vid;
  }
  return -1;
}

s32 func_8008dc34(s32 arg0) {
    s32 var_s0;

    var_s0 = -1;
    if (D_80095660 != 0) {
        func_80081380();
        var_s0 = func_80083e50(arg0);
        func_800813c8();
    }
    return var_s0;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
u32 sndFXPanning(u32 voiceIdWord,u8 panByteValue)

{
  u32 val_u1;
  
  val_u1 = INVALID_HANDLE_U32;
  if (sndActive != 0) {
    hwDisableIrq();
    val_u1 = synthFXPanning(voiceIdWord,panByteValue);
    hwEnableIrq();
  }
  return val_u1;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
u32 sndFXSurroundPanning(u32 passthru_a,u8 passthru_b)

{
  u32 calc_val_1;
  
  calc_val_1 = INVALID_HANDLE_U32;
  if (sndActive != 0) {
    hwDisableIrq();
    calc_val_1 = synthFXSurroundPanning(passthru_a,passthru_b);
    hwEnableIrq();
  }
  return calc_val_1;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
u32 sndFXPitchbend(u32 voiceIdWord,u16 pitchBendWord)

{
  u32 val_u1;
  
  val_u1 = INVALID_HANDLE_U32;
  if (sndActive != 0) {
    hwDisableIrq();
    val_u1 = synthFXPitchbend(voiceIdWord,pitchBendWord);
    hwEnableIrq();
  }
  return val_u1;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
s32 sndFXDoppler(s32 voiceIdWord, u16 dopplerWord) {
    s32 ret;

    ret = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        ret = synthFXDoppler(voiceIdWord, dopplerWord & 0xFFFF);
        hwEnableIrq();
    }
    return ret;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
u32 sndFXVolume(u32 passthru_a,u8 passthru_b)

{
  u32 calc_val_1;
  
  calc_val_1 = INVALID_HANDLE_U32;
  if (sndActive != 0) {
    hwDisableIrq();
    calc_val_1 = synthFXVolume(passthru_a,passthru_b);
    hwEnableIrq();
  }
  return calc_val_1;
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
void sndFXAssignVolGroup2FXId(u16 passthru_a, u8 scalar_arg_2) {
    u8 *rec;
    if (sndActive != 0) {
        hwDisableIrq();
        rec = dataGetFX(passthru_a);
        if (rec != 0) {
            if (scalar_arg_2 != 0xfe) {
                rec[9] = scalar_arg_2;
                synthSetMusicVolumeType(scalar_arg_2, 3);
            } else {
                rec[9] = 0x1f;
            }
        }
        hwEnableIrq();
    }
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
s16 sndReadFlag(s32 flag_index_num) {
    return synthGlobalVariable[flag_index_num & 0xF];
}

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
s16 sndWriteFlag(u8 num, s16 value) {
  s16 old;
  num &= 0xf;
  hwDisableIrq();
  old = synthGlobalVariable[num];
  synthGlobalVariable[num] = value;
  hwEnableIrq();
  return old;
}

void func_8008df84(void) {
    if (D_80095660 != 0) {
        func_80081868();
    }
}

void func_8008dfac(void) {
    if (D_80095660 != 0) {
        func_80081380();
        func_80081884();
        func_800813c8();
    }
}
