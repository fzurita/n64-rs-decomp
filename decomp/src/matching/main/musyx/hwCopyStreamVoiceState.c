#include "musyx_types.h"

/* --- member 0 (head): hwInitSamplePlayback --- */
/* @rodata_f32 0x3f800000=kHwInitSamplePlayback_DefaultSustain */
/* @rodata_f64 0x41f0000000000000=kRodata_msx_strm_init_sample_two32_f64 */


extern u32 obj_rec_tbl_pp;

extern void hwResetVoice(u16 v, u32 z);

extern void hwAddVoiceToStudio(u8, u8);

extern s32 osRecvMesg();

extern s32 hwIrqLevel;

extern s32 global_crit_section_mutex;

extern s32 osSendMesg();

extern u8 msx_hw_ai_paused;

extern u8 audio_voice_count_is_24_flag;

extern u32 voice_rate_factor_h;

extern SYNTH_INFO_N64 synth_global_info_block;

extern void hwInitSyncQueue();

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

extern u8 sndActive;

extern SAL_HOOKS_N64 msx_hw_hooks;

extern void hwStopVoice(HW_VOICE_N64 *);

extern int hwActivateVoice();

extern void salCalcVolume(s16 *outL, s16 *outR, u32 vol, u32 pan, u32 span, s16 *outS, u32 auxVol, s16 *outAux);

extern s32 hwRemoveVoiceFromStudio(u8);

extern void hwAllocStudioBuf(u8, void *);

extern int hwFreeStudioBuf();

extern int os_writeback_dcache();

extern s32 msx_hw_hooks_transAddr;

extern s32 msgq_sync_init_pair();
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()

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

void hwSetHooks(SAL_HOOKS_N64 *hooksTablePtr);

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

s32 hwTransAddr(s32 sampleAddrWord);

void hwSetActive(void);

void hwInitSyncQueue(void);



/* --- member 25: hwCopyStreamVoiceState --- */


void hwCopyStreamVoiceState(u16 *src_ptr, int dstByteOffset)
{
  u16 *srcPtr;
  u16 *dstPtr;
  char copyIdx2;
  char copyIdx2Store;
  dstPtr = src_ptr - (-dstByteOffset);
  srcPtr = &(*src_ptr);
  *dstPtr = *srcPtr;
  copyIdx2 = 2;
  dstPtr[1] = src_ptr[1];
  dstPtr[copyIdx2Store = copyIdx2] = src_ptr[copyIdx2];
  dstPtr[3] = src_ptr[3];
  os_writeback_dcache(dstPtr, 8);
  return;
}
