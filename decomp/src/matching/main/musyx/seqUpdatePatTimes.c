#include "musyx_types.h"
#include "types.h"
#include "bfn_constants.h"

/* --- member 0 (head): seqStartPlay --- */


extern SEQ_INST_N64 msx_seq_instances[3];

extern u32 chan_claim_count_w;

extern u8 synth_voices_block_table[64];

extern void synthVolume(u8, u16, u8, u8, u32);

extern void synthSetBpm(u32, u8);

extern void synthSetMusicVolumeType(u8, u8);

extern void inpResetMidiCtrl(u8 ch, u8 seqId);

extern void inpSetMidiCtrl(u8, u8, u8, u8);

extern u32 unseeded_ptr_cell;

extern u32 msx_seq_cur_id;

extern u8 msx_seq_cur_vgroup_vol;

extern F5Ptr32 msx_seq_note_free;

extern void seqCrossFade(SND_CROSSFADE *ci, u32 *new_seqId, u8 irq_call);

extern u32 synthStartSound(u32 id_prio_max, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u16 step, u16 trackid, u8 vGroup, s16 prioOffset, u8 studio);

extern void synthSendKeyOff(u32 id);

extern void seqRewindMTrack();

extern s32 mix_tscale_den_w;

extern u32 mix_tscale_num_w;

extern u8 msx_seq_cur_idx;

extern u8 cast_walk_enable_latch;

extern void voiceKillSound(u32);

extern void hwDisableIrq();

extern void hwEnableIrq();

extern u32 seqPlaySong(u16 gid, u16 sid, void *arr, SND_PLAYPARA_N64 *pp, u8 irq, u8 studio);

extern u32 sndSeqPlayEx(u16 gid, u16 sid, void *arr, SND_PLAYPARA_N64 *pp, u8 studio);

extern u8 synthIsFadeOutActive(u8);

extern u32 sndFXCheck(u32);

extern NOTE_N64 msx_seq_note_pool[256];

extern u8 sndActive;

/* --- member 9: seqPause --- */
/* musyx: seq.c (seqPause, inl_prev:seqPause, n64_ijim) */


static __inline__ u32 _seqGetPriv_n64_g9(u32 seqId);

static __inline__ void _seqKillNotes_n64(SEQ_INST_N64 *seq);

static __inline__ void _seqResetNotes_n64(SEQ_INST_N64 *seq);

/* --- member 10: seqStop --- */
/* musyx: seq.c (seqStop, inl_prev:seqStop, n64_ijim) */


static __inline__ u32 _seqGetPriv_n64_g10(u32 seqId);

static __inline__ void _seqKillNotes_n64_g10(SEQ_INST_N64 *seq);

static __inline__ void _seqResetNotes_n64_g10(SEQ_INST_N64 *seq);

/* --- member 12: seqContinue --- */
/* musyx: seq.c (seqContinue, inl_prev:seqContinue, n64_ijim) */


static __inline__ u32 _seqGetPriv_n64_g12(u32 seqId);

/* --- member 13: seqMute --- */
/* musyx: seq.c (seqMute, inl_prev:seqMute, n64_ijim) */


static __inline__ u32 _seqGetPriv_n64_g13(u32 seqId);

/* --- member 14: entry_id_span_record_update --- */
/* musyx: seq.c (seqVolume, inl_prev:seqVolume, n64_ijim) */


static __inline__ u32 _seqGetPriv_n64_g14(u32 seqId);

/* --- member 17: seqInit --- */
/* musyx: seq.c (seqInit, inl_prev:seqInit, n64_ijim) */


static __inline__ void _seqClearNotes_n64(void);

/* --- member 8: sndSeqGetLoopCount --- */
/* musyx: seq.c (sndSeqGetLoopCount, inl_prev:sndSeqGetLoopCount, n64_ijim) */


static __inline__ u32 _seqGetPriv_n64(u32 seqId);
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

static __inline__ u32 _seqGetPrivateId_n64(u32 seqId);
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)

extern __inline__ void BuildTransTab_n64(u8 *tab, PAGE_N64 *page);

extern __inline__ void DoPrgChange_n64(SEQ_INST_N64 *seq, u8 prg, u8 midi);

extern __inline__ u32 _GetPublicId_n64(u32 seqId);

u32 seqStartPlay(PAGE_N64 *norm, PAGE_N64 *drum, MIDISETUP_N64 *midiSetup,
                                            ARR_N64 *song, SND_PLAYPARA_N64 *para, u8 studio);

extern __inline__ NOTE_N64 *AllocateNote_n64(void);

extern __inline__ void FreeNote_n64(NOTE_N64 *n);

u32 seqHandlePatterns(void);

u32 HandleNotes(void);

void seqHandlePitchBend(void);

void seqHandleModulation(void);

extern __inline__ void DoTrackPrgChange_n64(SEQ_INST_N64 *seq, u8 prg, u8 midi);

u32 seqHandleTracks(void);

void seqRewindMTrack(s32 deltaTime);

extern __inline__ u32 _seqGetPriv_n64_g9(u32 seqId);

extern __inline__ void _seqKillNotes_n64(SEQ_INST_N64 *seq);

extern __inline__ void _seqResetNotes_n64(SEQ_INST_N64 *seq);

void seqPause(u32 seqId);

extern __inline__ u32 _seqGetPriv_n64_g10(u32 seqId);

extern __inline__ void _seqKillNotes_n64_g10(SEQ_INST_N64 *seq);

extern __inline__ void _seqResetNotes_n64_g10(SEQ_INST_N64 *seq);

void seqStop(u32 seqId);

extern __inline__ u32 _seqGetPriv_n64_g11(u32 seqId);

extern __inline__ void _seqSpeed_inline(u32 seqId, u16 speedScale);

void sndSeqSpeed(u32 seqId, u16 speedScale);

extern __inline__ u32 _seqGetPriv_n64_g12(u32 seqId);

void seqContinue(u32 seqId);

extern __inline__ u32 _seqGetPriv_n64_g13(u32 seqId);

void seqMute(u32 seqId, u32 mask1, u32 mask2);

extern __inline__ u32 _seqGetPriv_n64_g14(u32 seqId);

void seqVolume(u8 volume, u16 time, u32 seqId, u8 mode);

extern __inline__ u32 _seqGetPrivateId_n64(u32 seqId);

extern __inline__ void _sndSeqVolume(u8 vol, u16 time, u32 seqId, u8 mode);

extern __inline__ void _sndSeqContinue(u32 seqId);

extern __inline__ void _sndSeqMute(u32 seqId, u32 mask1, u32 mask2);

extern __inline__ void _sndSeqSpeed(u32 seqId, u16 speedScale);

void seqCrossFade(SND_CROSSFADE *ci, u32 *new_seqId, u8 irq_call);

void seqHandle(void);

extern __inline__ void _seqClearNotes_n64(void);

void seqInit(void);

void sndSeqStop(u32 wrapped_arg);

void sndSeqPause(s32 seqIdxWord);

void sndSeqContinue(s32 seqIdxWord);

void sndSeqMute(s32 seqIdWord, s32 muteMask1Word, s32 muteMask2Word);

extern __inline__ u32 _seqGetPriv_n64(u32 seqId);

u16 sndSeqGetLoopCount(u32 seqId);

u32 sndSeqLoop(u32 seqId, u8 on);

u32 sndSeqGetValid(u32 seqId);

void sndSeqVolume(u8 passthru_a,u16 passthru_b,u32 passthru_c,u8 passthru_d);

u8 sndSeqGetVolGroup(u32 seqId);

void sndSeqAssignVolGroup2Track(u32 seqId, u8 track, u8 vGroup);

void sndSeqCrossFade(s32 crossfadeInfoPtrWord, s32 newSeqIdWord);

s32 sndSeqCrossFadeDone(u32 *new_seq_id_ptr);

s32 seqKillAllInstances(void);

void seqSpeed(u32 seqId, u16 speedScale);



/* --- member 2: seqUpdatePatTimes --- */
/* musyx: seq.c (seqUpdatePatTimes, iso:seqUpdatePatTimes, n64_ijim) */


void seqUpdatePatTimes(void) {
  s32 i;
  for (i = 0; i < 64; ++i) {
    if (((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].addr != (F5Ptr32)0 || ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr != (F5Ptr32)0 || ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr != (F5Ptr32)0) {
      s32 lo = ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].lTime + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaLow;
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].lTime = lo & 0xFFFF;
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].baseTime += (lo >> 16) + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh;
    }
  }
}
