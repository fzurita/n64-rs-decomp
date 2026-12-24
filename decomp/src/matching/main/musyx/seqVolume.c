#include "musyx_types.h"
#include "types.h"
#include "bfn_constants.h"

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

static __inline__ u32 _seqGetPriv_n64_g9(u32 seqId);

static __inline__ void _seqKillNotes_n64(SEQ_INST_N64 *seq);

static __inline__ void _seqResetNotes_n64(SEQ_INST_N64 *seq);

static __inline__ u32 _seqGetPriv_n64_g10(u32 seqId);

static __inline__ void _seqKillNotes_n64_g10(SEQ_INST_N64 *seq);

static __inline__ void _seqResetNotes_n64_g10(SEQ_INST_N64 *seq);

static __inline__ u32 _seqGetPriv_n64_g12(u32 seqId);

static __inline__ u32 _seqGetPriv_n64_g13(u32 seqId);

static __inline__ u32 _seqGetPriv_n64_g14(u32 seqId);

static __inline__ void _seqClearNotes_n64(void);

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

u32 seqStartPlay(PAGE_N64 *norm, PAGE_N64 *drum, MIDISETUP_N64 *midiSetup,
                                            ARR_N64 *song, SND_PLAYPARA_N64 *para, u8 studio);

u32 seqHandlePatterns(void);

void seqUpdatePatTimes(void);

u32 HandleNotes(void);

void seqHandlePitchBend(void);

void seqHandleModulation(void);

u32 seqHandleTracks(void);

void seqRewindMTrack(s32 deltaTime);

void seqPause(u32 seqId);

void seqStop(u32 seqId);

void sndSeqSpeed(u32 seqId, u16 speedScale);

void seqContinue(u32 seqId);

void seqMute(u32 seqId, u32 mask1, u32 mask2);

void seqCrossFade(SND_CROSSFADE *ci, u32 *new_seqId, u8 irq_call);

void seqHandle(void);

void seqInit(void);

void sndSeqStop(u32 wrapped_arg);

void sndSeqPause(s32 seqIdxWord);

void sndSeqContinue(s32 seqIdxWord);

void sndSeqMute(s32 seqIdWord, s32 muteMask1Word, s32 muteMask2Word);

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



static __inline__ void BuildTransTab_n64(u8 *tab, PAGE_N64 *page) {
  u8 i;
  u8 *t = tab;
  PAGE_N64 *pg = page;
  for (i = 0; i < 128; ++i) {
    t[i] = 0xFF;
  }
  for (i = 0; pg->index != 0xFF; ++i, ++pg) {
    t[pg->index] = i;
  }
}



static __inline__ void DoPrgChange_n64(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
  PAGE_N64 *tab;
  SEQ_INST_N64 *s = seq;
  u8 p = prg;
  u8 m = midi;
  if (m != 9) {
    p = s->normTrans[p];
    if (p != 0xFF) {
      s->prgState[m] = ((u32)(tab = F5_PTR(PAGE_N64, s->normtab), tab[p].macro) << 16) | ((u32)F5_PTR(PAGE_N64, s->normtab)[p].prio << 8) | F5_PTR(PAGE_N64, s->normtab)[p].maxVoices;
    }
  } else {
    p = s->drumTrans[p];
    if (p != 0xFF) {
      s->prgState[9] = ((u32)(tab = F5_PTR(PAGE_N64, s->drumtab), tab[p].macro) << 16) | ((u32)F5_PTR(PAGE_N64, s->drumtab)[p].prio << 8) | F5_PTR(PAGE_N64, s->drumtab)[p].maxVoices;
    }
  }
}



static __inline__ u32 _GetPublicId_n64(u32 seqId) {
  u32 sid = seqId;
  u32 pub_id;
  u32 i;
  do {
    pub_id = chan_claim_count_w;
    chan_claim_count_w = (pub_id + 1) & 0x7FFFFFFF;
    for (i = 0; i < 8; ++i) {
      if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == pub_id) {
        pub_id = INVALID_HANDLE_U32;
        break;
      }
    }
  } while (pub_id == INVALID_HANDLE_U32);
  msx_seq_instances[sid].publicId = pub_id;
  return pub_id;
}



/* --- member 1: seqHandlePatterns --- */


static __inline__ NOTE_N64 *AllocateNote_n64(void) {
  NOTE_N64 *n = (NOTE_N64 *)msx_seq_note_free;
  if (n != NULL) {
    if ((msx_seq_note_free = (F5Ptr32)(u32)n->next) != 0) {
      ((NOTE_N64 *)msx_seq_note_free)->prev = (u32)NULL;
    }
    {
      NOTE_N64 *nr = F5_PTR(NOTE_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->noteRoot);
      n->next = (u32)nr;
      n->prev = (u32)NULL;
      if (nr != NULL) {
        nr->prev = (u32)n;
      }
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->noteRoot = (u32)n;
    }
  }
  return n;
}



static __inline__ void FreeNote_n64(NOTE_N64 *n) {
  if (F5_PTR(struct NOTE_N64, n->next) != NULL) {
    F5_PTR(struct NOTE_N64, n->next)->prev = F5_PTR(struct NOTE_N64, n->prev);
  }
  if (F5_PTR(struct NOTE_N64, n->prev) != NULL) {
    F5_PTR(struct NOTE_N64, n->prev)->next = (u32)F5_PTR(struct NOTE_N64, n->next);
  } else {
    ((SEQ_INST_N64 *)unseeded_ptr_cell)->noteRoot = (u32)F5_PTR(struct NOTE_N64, n->next);
  }
  if ((n->next = (u32)msx_seq_note_free) != 0) {
    ((NOTE_N64 *)msx_seq_note_free)->prev = (u32)n;
  }
  n->prev = (u32)NULL;
  msx_seq_note_free = (F5Ptr32)(u32)n;
}




/* --- member 6: seqHandleTracks --- */


static __inline__ void DoTrackPrgChange_n64(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
  if (midi != 9) {
    prg = seq->normTrans[prg];
    if (prg != 0xFF) {
      seq->prgState[midi] = ((u32)(F5_PTR_LOAD(&seq->normtab, PAGE_N64))[prg].macro << 16) | ((u32)(F5_PTR_LOAD(&seq->normtab, PAGE_N64))[prg].prio << 8) | (F5_PTR_LOAD(&seq->normtab, PAGE_N64))[prg].maxVoices;
    }
  } else {
    prg = seq->drumTrans[prg];
    if (prg != 0xFF) {
      seq->prgState[9] = ((u32)(F5_PTR_LOAD(&seq->drumtab, PAGE_N64))[prg].macro << 16) | ((u32)(F5_PTR_LOAD(&seq->drumtab, PAGE_N64))[prg].prio << 8) | (F5_PTR_LOAD(&seq->drumtab, PAGE_N64))[prg].maxVoices;
    }
  }
}


static __inline__ u32 _seqGetPriv_n64_g9(u32 seqId) {
  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}


static __inline__ void _seqKillNotes_n64(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}


static __inline__ void _seqResetNotes_n64(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  if ((n = F5_PTR(NOTE_N64, seq->noteRoot)) != NULL) {
    for (; F5_PTR(struct NOTE_N64, n->next) != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    }
    if (msx_seq_note_free != 0) {
      n->next = (u32)msx_seq_note_free;
      ((NOTE_N64 *)msx_seq_note_free)->prev = (u32)n;
    }
    msx_seq_note_free = seq->noteRoot;
    seq->noteRoot = 0;
  }
  if ((n = F5_PTR(NOTE_N64, seq->keyOffRoot)) != NULL) {
    for (; F5_PTR(struct NOTE_N64, n->next) != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    }
    if (msx_seq_note_free != 0) {
      n->next = (u32)msx_seq_note_free;
      ((NOTE_N64 *)msx_seq_note_free)->prev = (u32)n;
    }
    msx_seq_note_free = seq->keyOffRoot;
    seq->keyOffRoot = 0;
  }
}


static __inline__ u32 _seqGetPriv_n64_g10(u32 seqId) {
  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}


static __inline__ void _seqKillNotes_n64_g10(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}


static __inline__ void _seqResetNotes_n64_g10(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  if ((n = F5_PTR(NOTE_N64, seq->noteRoot)) != NULL) {
    for (; F5_PTR(struct NOTE_N64, n->next) != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    }
    if (msx_seq_note_free != 0) {
      n->next = (u32)msx_seq_note_free;
      ((NOTE_N64 *)msx_seq_note_free)->prev = (u32)n;
    }
    msx_seq_note_free = seq->noteRoot;
    seq->noteRoot = 0;
  }
  if ((n = F5_PTR(NOTE_N64, seq->keyOffRoot)) != NULL) {
    for (; F5_PTR(struct NOTE_N64, n->next) != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    }
    if (msx_seq_note_free != 0) {
      n->next = (u32)msx_seq_note_free;
      ((NOTE_N64 *)msx_seq_note_free)->prev = (u32)n;
    }
    msx_seq_note_free = seq->keyOffRoot;
    seq->keyOffRoot = 0;
  }
}




/* --- member 11: sndSeqSpeed (inlines _seqSpeed) --- */
static __inline__ u32 _seqGetPriv_n64_g11(u32 seqId) {
  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}


static __inline__ void _seqSpeed_inline(u32 seqId, u16 speedScale) {
  seqId = _seqGetPriv_n64_g11(seqId);
  if (seqId != INVALID_HANDLE_U32) {
    if ((seqId & 0x80000000) == 0) {
      msx_seq_instances[seqId].speed = speedScale;
    } else {
      seqId &= ~0x80000000;
      msx_seq_instances[seqId].syncCrossU.flat.speed2 = speedScale;
      msx_seq_instances[seqId].syncCrossU.flat.xfFlags |= 0x20;
    }
  }
}


static __inline__ u32 _seqGetPriv_n64_g12(u32 seqId) {
  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}


static __inline__ u32 _seqGetPriv_n64_g13(u32 seqId) {
  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}


static __inline__ u32 _seqGetPriv_n64_g14(u32 seqId) {
  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}




/* --- member 15: seqCrossFade --- */
/* musyx: seq.c (seqCrossFade) */


static __inline__ u32 _seqGetPrivateId_n64(u32 seqId) {
  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}



static __inline__ void _sndSeqVolume(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}



static __inline__ void _sndSeqContinue(u32 seqId) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}



static __inline__ void _sndSeqMute(u32 seqId, u32 mask1, u32 mask2) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}



static __inline__ void _sndSeqSpeed(u32 seqId, u16 speedScale) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqSpeed(seqId, speedScale);
    hwEnableIrq();
  }
}


static __inline__ void _seqClearNotes_n64(void) {
  NOTE_N64 *ln = NULL;
  s32 i;
  msx_seq_note_free = (F5Ptr32)(u32)&msx_seq_note_pool[0];
  for (i = 0; i < 256; ++i) {
    msx_seq_note_pool[i].prev = (u32)ln;
    if (ln != NULL) {
        ln->next = (u32)(&msx_seq_note_pool[i]);
    }
    ln = &msx_seq_note_pool[i];
  }
  ln->next = (u32)NULL;
}


static __inline__ u32 _seqGetPriv_n64(u32 seqId) {
  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}


void seqVolume(u8 volume, u16 time, u32 seqId, u8 mode) {
  u32 i;
  u32 pub_id = seqId;
  if ((seqId = _seqGetPriv_n64_g14(seqId)) != INVALID_HANDLE_U32) {
    if ((seqId & 0x80000000) == 0) {
      synthVolume(volume, time, msx_seq_instances[seqId].defVGroup, mode, pub_id);
      for (i = 0; i < 64; ++i) {
        if (msx_seq_instances[seqId].trackVolGroup[i] != msx_seq_instances[seqId].defVGroup) {
          synthVolume(volume, time, msx_seq_instances[seqId].trackVolGroup[i], 0, 0);
        }
      }
    } else {
      seqId &= ~0x80000000;
      switch (mode & 0xF) {
      case SEQ_VOL_MODE_NORMAL:
        msx_seq_instances[seqId].syncCrossU.flat.vol2 = volume;
        break;
      case SEQ_VOL_MODE_STOP:
        msx_seq_instances[seqId].syncCrossU.flat.syncSeqIdPtr = (u32)NULL;
        break;
      case SEQ_VOL_MODE_PAUSE:
        msx_seq_instances[seqId].syncCrossU.flat.vol2 = volume;
        msx_seq_instances[seqId].syncCrossU.flat.xfFlags |= 8;
        break;
      case SEQ_VOL_MODE_MUTE:
        msx_seq_instances[seqId].syncCrossU.flat.vol2 = volume;
        msx_seq_instances[seqId].syncCrossU.flat.xfFlags |= 0x80;
        break;
      }
    }
  }
}
