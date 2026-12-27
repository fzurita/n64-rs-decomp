/* Merged Pure-C TU: main/musyx/runtime/snd_volume_api (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "musyx_types.h"

extern u32 obj_rec_tbl_pp;
extern s32 hwIrqLevel;
extern s32 global_crit_section_mutex;
extern u8 msx_hw_ai_paused;
extern u8 audio_voice_count_is_24_flag;
extern u32 voice_rate_factor_h;
extern SYNTH_INFO_N64 synth_global_info_block;
extern u8 sndActive;
extern SAL_HOOKS_N64 msx_hw_hooks;
extern s32 msx_hw_hooks_transAddr;
extern u8 g_musyx_snd_active;
extern u8 g_sndMonoOutput;

extern void hwResetVoice(u16 v, u32 z);
extern void hwAddVoiceToStudio(u8, u8);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
void hwInitSyncQueue(void);
extern void hwSpawnDaemon(u32 *frq);
extern void hwInitMixerBufs(u32 frq);
extern void hwInitObjTables(u32 numVoices, u32 frq);
extern void hwInitCaches(u32 numVoices, u32 frq, u32 mode);
extern void hwInitStudioRates(u32 frq, u16 *rates);
extern void hwRegisterMixerUpdate(void);
extern void hwSetAiFrequency(u32 *frq);
extern s32 hwFreeSampleCache();
extern s32 hwFreeStreamCache();
extern s32 hwFreeVoiceTable();
extern s32 hwFreeAllStudios();
extern s32 hwFreeMixerBufs();
extern s32 hwYieldWait();
extern s32 hwFreeObjTables();
extern s32 hwFrameDone();
extern void hwStopVoice(HW_VOICE_N64 *);
extern int hwActivateVoice();
extern void salCalcVolume(s16 *outL, s16 *outR, u32 vol, u32 pan, u32 span, s16 *outS, u32 auxVol, s16 *outAux);
extern s32 hwRemoveVoiceFromStudio(u8);
extern void hwAllocStudioBuf(void *);
extern int hwFreeStudioBuf();
extern int os_writeback_dcache();
extern s32 msgq_sync_init_pair();
void hwInitSamplePlayback(u32 v, u8 studio, SAMPLE_INFO_N64 *smp, u8 set_defadsr);
void hwDisableIrq(void);
void hwEnableIrq(void);
void hwIRQEnterCritical(void);
void hwIRQLeaveCritical(void);
extern __inline__ void hwInitBody(u32 *frq, u16 numVoices, u16 rate, s8 mode);
void hwInit(u32 *frq, u16 numVoices, u16 rate, u32 flags);
extern __inline__ void hwInitBody_g1(u32 *frq, u16 numVoices, u16 rate, s8 mode);
void hwInitEx(u32 *frq, u16 numVoices, u16 rate, u32 flags);
void hwExit(void);
s32 hwIsActive(s32 voiceIndex);
u32 hwGlobalActivity(void);
void hwRelease(u32 v, u8 flag);
void hwSetADSR(u32 v, ADSR_N64 *_adsr);
void hwStart(u32 voiceIdx);
void hwKeyOff(int slot_idx);
void hwSetPitch(int slot, u16 val);
void hwSetVolume
               (int rec_table_index,u32 volFixed,u32 panFixed,
               u32 spanFixed,u32 fxFixed);
void hwBreak(u32 vid);
void hwChangeStudio(u32 voiceIdWord, u8 destStudioByte);
void hwOff(u32 vid);
void hwDeactivateVoice(u32 voiceIdRaw);
void hwAddInput(u8 forwarded_studio_input_arg, void *in);
void hwRemoveInput(u8 forwarded_studio_input_arg);
u32 hwGetPos(int slot_idx);
void hwFlushStream(u32 flushBufPtr,int word_count);
void hwCopyStreamVoiceState(u16 *src_ptr, int dstByteOffset);
s32 hwTransAddr(s32 sampleAddrWord);
void hwSetActive(void);
extern void synthVolume(u8, u16, u8, u8, u32);
extern void synthPauseVolume(u8, u16, u8);
extern void seqKillAllInstances(void);
extern void streamKillAll(void);
extern void synthKillAllVoices(u8);

#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
void hwSetHooks(SAL_HOOKS_N64 *hooksTablePtr) {
    msx_hw_hooks = *hooksTablePtr;
}

void sndSetActive(void) {
    hwSetActive();
}

void sndVolume(s32 volume, s32 time, s32 volGroup) {
    if (g_musyx_snd_active != 0) {
        hwDisableIrq();
        synthVolume(volume & 0xFF, time & 0xFFFF, volGroup & 0xFF, 0, 0);
        hwEnableIrq();
    }
}

void sndMasterVolume(s32 volume, s32 time, s32 music, s32 fx) {
    if (g_musyx_snd_active != 0) {
        hwDisableIrq();
        if (music & 0xFF) {
            synthVolume(volume & 0xFF, time & 0xFFFF, 0x15, 0, 0);
        }
        if (fx & 0xFF) {
            synthVolume(volume & 0xFF, time & 0xFFFF, 0x16, 0, 0);
        }
        hwEnableIrq();
    }
}

void sndOutputMode(u8 mono) {
    g_sndMonoOutput = mono;
}

void sndPauseVolume(s32 volume, s32 time, s32 volGroup) {
    if (g_musyx_snd_active != 0) {
        hwDisableIrq();
        synthPauseVolume(volume & 0xFF, time & 0xFFFF, volGroup & 0xFF);
        hwEnableIrq();
    }
}

void sndSilence(void) {
    if (g_musyx_snd_active != 0) {
        hwDisableIrq();
        seqKillAllInstances();
        streamKillAll();
        synthKillAllVoices(0);
        hwEnableIrq();
    }
}
