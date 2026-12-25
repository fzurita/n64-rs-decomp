/* Merged Pure-C TU: main/musyx/runtime/seq (31 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "musyx_types.h"
#include "types.h"
#include "bfn_constants.h"

typedef struct RS_PAGE_N64 {
  u16 macro;
  u8 prio;
  u8 maxVoices;
  u8 defChan;
  u8 index;
  u16 pad;
} RS_PAGE_N64;
typedef struct RS_MIDI_CHAN_N64 {
  u8 program;
  u8 volume;
  u8 panning;
  u8 reverb;
  u8 chorus;
  u8 pad[3];
} RS_MIDI_CHAN_N64;
typedef struct RS_MIDISETUP_N64 {
  u16 songId;
  u16 reserved;
  RS_MIDI_CHAN_N64 channel[16];
} RS_MIDISETUP_N64;
typedef struct RS_TICKS {
  s32 low;
  s32 high;
} RS_TICKS;
typedef struct RS_NOTE_N64 {
  struct RS_NOTE_N64 *next;
  struct RS_NOTE_N64 *prev;
  u32 id;
  s32 endTime;
  RS_TICKS cur;
} RS_NOTE_N64;
typedef struct RS_CPAT_N64 {
  RS_TICKS cur;
  u32 curTime;
  F5Ptr32 addr;
  F5Ptr32 pbAddr;
  F5Ptr32 modAddr;
  u16 pbVal;
  u16 modVal;
  u32 pbTime;
  u32 modTime;
  u8 midi;
  s8 velocityAdd;
  s8 transpose;
  u8 track;
} RS_CPAT_N64;
typedef struct RS_SEQ_INST_N64 {
  u32 publicId;
  u32 normtab;
  u8 normTrans[128];
  u32 drumtab;
  u8 drumTrans[128];
  u32 arrbase;
  u32 trackMute[2];
  s32 tickDeltaLow;
  s32 tickDeltaHigh;
  s32 halfTick;
  u32 bpm;
  TRACK_N64 track[64];
  u8 trackVolGroup[64];
  RS_CPAT_N64 cpat[64];
  u32 mTrackBase;
  u32 mTrackAddr;
  u32 mTrackLow;
  s32 mTrackHigh;
  RS_NOTE_N64 *noteRoot;
  RS_NOTE_N64 *keyOffRoot;
  u32 prgState[16];
  u8 active;
  u8 state;
  u16 speed;
  u8 defVGroup;
  u8 loopDisable;
  u16 loopCnt;
  union {
    SND_CROSSFADE_N64 syncCrossInfo;
    struct {
      u32 cf_seqId1;
      u16 cf_time1;
      u8 cf_pad06[2];
      u32 cf_seqId2;
      u16 cf_time2;
      u8 cf_pad0e[2];
      u32 cf_arr2;
      u16 cf_gid2;
      u16 cf_sid2;
      u8 vol2;
      u8 cf_studio2;
      u8 pad_a1a[2];
      u32 trackMute2[2];
      u16 speed2;
      u8 xfFlags;
      u8 pad_a27;
      u32 syncSeqIdPtr;
      u8 syncActive;
      u8 defStudio;
      u8 pad_tail_a2e[2];
    } flat;
  } syncCrossU;
} RS_SEQ_INST_N64;
typedef struct RS_CPAT {
  s32 lTime;
  s32 baseTime;
  u32 curTime;
  u8 *addr;
  u8 *pbAddr;
  u8 *modAddr;
  u16 pbVal;
  u16 modVal;
  u32 pbTime;
  u32 modTime;
  u8 midi;
  s8 velocityAdd;
  s8 transpose;
  u8 track;
} RS_CPAT;
typedef struct RS_SEQ_INST {
  u8 pad_000[0x120];
  s32 halfTick;
  u8 pad_124[0x444];
  RS_CPAT cpat[64];
} RS_SEQ_INST;

extern u32 chan_claim_count_w;
extern u8 synth_voices_block_table[64];
extern u32 msx_seq_cur_id;
extern u8 msx_seq_cur_vgroup_vol;
extern s32 mix_tscale_den_w;
extern u32 mix_tscale_num_w;
extern u8 msx_seq_cur_idx;
extern u8 cast_walk_enable_latch;
extern NOTE_N64 msx_seq_note_pool[256];
extern u8 sndActive;
extern u8 D_80095660;
extern s32 D_8012d000;

extern void synthVolume(u8, u16, u8, u8, u32);
extern void synthSetBpm(u32, u8);
extern void synthSetMusicVolumeType(u8, u8);
extern void inpResetMidiCtrl(u8 ch, u8 seqId);
extern void inpSetMidiCtrl(u8, u8, u8, u8);
extern void synthSendKeyOff(u32 id);
extern void voiceKillSound(u32);
extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern u32 sndSeqPlayEx(u16 gid, u16 sid, void *arr, SND_PLAYPARA_N64 *pp, u8 studio);
extern u8 synthIsFadeOutActive(u8);
extern u32 sndFXCheck(u32);
extern __inline__ void BuildTransTab_n64(u8 *tab, PAGE_N64 *page);
extern __inline__ void DoPrgChange_n64(SEQ_INST_N64 *seq, u8 prg, u8 midi);
extern __inline__ u32 _GetPublicId_n64(u32 seqId);
extern __inline__ NOTE_N64 *AllocateNote_n64(void);
extern __inline__ void FreeNote_n64(NOTE_N64 *n);
extern __inline__ void DoTrackPrgChange_n64(SEQ_INST_N64 *seq, u8 prg, u8 midi);
extern __inline__ u32 _seqGetPriv_n64_g11(u32 seqId);
extern __inline__ void _seqSpeed_inline(u32 seqId, u16 speedScale);
extern __inline__ void _sndSeqVolume(u8 vol, u16 time, u32 seqId, u8 mode);
extern __inline__ void _sndSeqContinue(u32 seqId);
extern __inline__ void _sndSeqMute(u32 seqId, u32 mask1, u32 mask2);
extern __inline__ void _sndSeqSpeed(u32 seqId, u16 speedScale);
void sndSeqStop(u32 wrapped_arg);
void sndSeqPause(s32 seqIdxWord);
void sndSeqContinue(s32 seqIdxWord);
void sndSeqMute(s32 seqIdWord, s32 muteMask1Word, s32 muteMask2Word);
void sndSeqCrossFade(s32 crossfadeInfoPtrWord, s32 newSeqIdWord);
s32 seqKillAllInstances(void);
extern u32 sndSeqPlay(u16 gid, u16 sid, void *arr, SND_PLAYPARA *pp);
extern s32 func_8007cc48();
extern s32 func_80081380();
extern s32 func_800813c8();
extern s32 func_8007ca48();
extern s32 func_8007cf60();
extern s32 func_8007d024();
extern s32 func_8007d2fc();
void seqRewindMTrack(s32 deltaTime);
void seqContinue(u32 seqId);
void seqMute(u32 seqId, u32 mask1, u32 mask2);
void seqVolume(u8 volume, u16 time, u32 seqId, u8 mode);
void seqCrossFade(SND_CROSSFADE *ci, u32 *new_seqId, u8 irq_call);
void seqSpeed(u32 seqId, u16 speedScale);

static __inline__ void BuildTransTab_n64_u0(u8 *tab, RS_PAGE_N64 *page) {
  u8 i;
  u8 *t = tab;
  RS_PAGE_N64 *pg = page;
  for (i = 0; i < 128; ++i) {
    t[i] = 0xFF;
  }
  for (i = 0; pg->index != 0xFF; ++i, ++pg) {
    t[pg->index] = i;
  }
}

static __inline__ void DoPrgChange_n64_u0(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
  RS_PAGE_N64 *tab;
  SEQ_INST_N64 *s = seq;
  u8 p = prg;
  u8 m = midi;
  if (m != 9) {
    p = s->normTrans[p];
    if (p != 0xFF) {
      s->prgState[m] = ((u32)(tab = F5_PTR(RS_PAGE_N64, s->normtab), tab[p].macro) << 16) | ((u32)F5_PTR(RS_PAGE_N64, s->normtab)[p].prio << 8) | F5_PTR(RS_PAGE_N64, s->normtab)[p].maxVoices;
    }
  } else {
    p = s->drumTrans[p];
    if (p != 0xFF) {
      s->prgState[m] = ((u32)(tab = F5_PTR(RS_PAGE_N64, s->drumtab), tab[p].macro) << 16) | ((u32)F5_PTR(RS_PAGE_N64, s->drumtab)[p].prio << 8) | F5_PTR(RS_PAGE_N64, s->drumtab)[p].maxVoices;
    }
  }
}

static __inline__ u32 _GetPublicId_n64_u0(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[8];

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

u32 seqStartPlay(RS_PAGE_N64 *norm, RS_PAGE_N64 *drum, RS_MIDISETUP_N64 *midiSetup,
                 ARR_N64 *song, SND_PLAYPARA_N64 *para) {
    extern SEQ_INST_N64 msx_seq_instances[8];

  u32 seqId;
  SEQ_INST_N64 *nseq;
  s32 i;
  u32 *tracktab;

  for (seqId = 0; seqId < 8; ++seqId) {
    if (msx_seq_instances[seqId].state != 0) {
      break;
    }
  }
  if (seqId != 8) {
    nseq = &msx_seq_instances[seqId];
    nseq->syncCrossU.flat.syncActive = 0;
    nseq->normtab = (u32)norm;
    nseq->drumtab = (u32)drum;
    nseq->arrbase = (u32)song;
    BuildTransTab_n64_u0(nseq->normTrans, F5_PTR(RS_PAGE_N64, nseq->normtab));
    BuildTransTab_n64_u0(nseq->drumTrans, F5_PTR(RS_PAGE_N64, nseq->drumtab));
    nseq->defVGroup = seqId + 0x17;
    for (i = 0; i < 64; ++i) {
      nseq->trackVolGroup[i] = nseq->defVGroup;
    }

    if (para == NULL) {
      nseq->trackMute[0] = INVALID_HANDLE_U32;
      nseq->trackMute[1] = INVALID_HANDLE_U32;
      nseq->speed = 0x100;
    } else {
      if (para->flags & 1) {
        nseq->trackMute[0] = para->trackMute[0];
        nseq->trackMute[1] = para->trackMute[1];
      } else {
        nseq->trackMute[0] = INVALID_HANDLE_U32;
        nseq->trackMute[1] = INVALID_HANDLE_U32;
      }
      if (para->flags & 2) {
        nseq->speed = para->speed;
      } else {
        nseq->speed = 0x100;
      }
      if (para->flags & 8) {
        for (i = 0; i < para->numSeqVolDef; ++i) {
          nseq->trackVolGroup[F5_PTR(SND_SEQVOLDEF, para->seqVolDef)[i].track] = F5_PTR(SND_SEQVOLDEF, para->seqVolDef)[i].volGroup;
          synthSetMusicVolumeType(F5_PTR(SND_SEQVOLDEF, para->seqVolDef)[i].volGroup, 0);
        }
      }
      if (para->flags & 4) {
        synthVolume(para->volume.target, para->volume.time, nseq->defVGroup, 0, 0);
        for (i = 0; i < para->numFaded; ++i) {
          synthVolume(para->volume.target, para->volume.time, F5_PTR(u8, para->faded)[i], 0, 0);
        }
      }
    }

    nseq->bpm = song->info;
    synthSetBpm(nseq->bpm, seqId);
    if (song->mTrack != 0) {
      void *mt = (void *)(song->mTrack + (u32)song);
      nseq->mTrackBase = (u32)mt;
      nseq->mTrackAddr = (u32)mt;
      nseq->mTrackLow = 0;
      nseq->mTrackHigh = 0;
    } else {
      nseq->mTrackBase = (u32)NULL;
    }
    nseq->loopDisable = 0;

    tracktab = (u32 *)(song->tTab + (u32)song);
    for (i = 0; i < 64; ++i) {
      synth_voices_block_table[i] = 0x7F;
      nseq->track[i].low = 0;
      nseq->track[i].high = 0;
      nseq->cpat[i].addr = (F5Ptr32)0;
      nseq->cpat[i].pbAddr = (F5Ptr32)0;
      nseq->cpat[i].modAddr = (F5Ptr32)0;
      if (tracktab[i] != 0) {
        nseq->track[i].addr = (F5Ptr32)(nseq->track[i].base_u.base_h = tracktab[i] + (u32)song);
      } else {
        nseq->track[i].addr = (F5Ptr32)(nseq->track[i].base_u.base_h = 0);
      }
    }

    nseq->noteRoot = (u32)NULL;
    nseq->keyOffRoot = (u32)NULL;
    for (i = 0; i < 16; ++i) {
      inpResetMidiCtrl(i, seqId);
    }
    for (i = 0; i < 16; ++i) {
      nseq->prgState[i] = INVALID_HANDLE_U32;
    }
    {
      RS_PAGE_N64 *page = F5_PTR(RS_PAGE_N64, nseq->normtab);
      u8 *map = nseq->normTrans;
      s32 pass;
      for (pass = 0; pass < 2; ++pass) {
        for (i = 0; i < 128; ++i) {
          u8 idx = map[i];
          if (idx != 0xFF) {
            u8 ch = page[idx].defChan;
            if (ch != 0xFF) {
              nseq->prgState[ch] = ((u32)page[idx].macro << 16) | ((u32)page[idx].prio << 8) | page[idx].maxVoices;
            }
          }
        }
        page = F5_PTR(RS_PAGE_N64, nseq->drumtab);
        map = nseq->drumTrans;
      }
    }
    if (midiSetup != NULL) {
      for (i = 0; i < 16; ++i) {
        DoPrgChange_n64_u0(nseq, midiSetup->channel[i].program, i);
        inpSetMidiCtrl(7, i, seqId, midiSetup->channel[i].volume);
        inpSetMidiCtrl(10, i, seqId, midiSetup->channel[i].panning);
        inpSetMidiCtrl(91, i, seqId, midiSetup->channel[i].reverb);
        inpSetMidiCtrl(93, i, seqId, midiSetup->channel[i].chorus);
      }
    }
    nseq->loopCnt = 0;
    if (para == NULL || (para->flags & 0x10) == 0) {
      nseq->active = 1;
    }
    seqId = _GetPublicId_n64_u0(seqId);
    nseq->state = 0;
    return seqId;
  }
  return INVALID_HANDLE_U32;
}

static __inline__ RS_NOTE_N64 *AllocateNote_n64_u1(void) {
    extern RS_SEQ_INST_N64 *unseeded_ptr_cell;
    extern RS_NOTE_N64 *msx_seq_note_free;

  RS_NOTE_N64 *n = msx_seq_note_free;
  if (n != NULL) {
    if ((msx_seq_note_free = n->next) != NULL) {
      msx_seq_note_free->prev = NULL;
    }
    n->prev = NULL;
    if ((n->next = unseeded_ptr_cell->noteRoot) != NULL) {
      unseeded_ptr_cell->noteRoot->prev = n;
    }
    unseeded_ptr_cell->noteRoot = n;
  }
  return n;
}

static __inline__ void FreeNote_n64_u1(RS_NOTE_N64 *n) {
    extern RS_SEQ_INST_N64 *unseeded_ptr_cell;
    extern RS_NOTE_N64 *msx_seq_note_free;

  if (n->next != NULL) {
    n->next->prev = n->prev;
  }
  if (n->prev != NULL) {
    n->prev->next = n->next;
  } else {
    unseeded_ptr_cell->noteRoot = n->next;
  }
  if ((n->next = msx_seq_note_free) != NULL) {
    msx_seq_note_free->prev = n;
  }
  n->prev = NULL;
  msx_seq_note_free = n;
}

static __inline__ void DoPrgChange_n64_u1(RS_SEQ_INST_N64 *seq, u8 prg, u8 midi) {
  if (midi != 9) {
    prg = seq->normTrans[prg];
    if (prg != 0xFF) {
      seq->prgState[midi] = ((u32)((RS_PAGE_N64 *)seq->normtab)[prg].macro << 16) | ((u32)((RS_PAGE_N64 *)seq->normtab)[prg].prio << 8) | ((RS_PAGE_N64 *)seq->normtab)[prg].maxVoices;
    }
  } else {
    prg = seq->drumTrans[prg];
    if (prg != 0xFF) {
      seq->prgState[9] = ((u32)((RS_PAGE_N64 *)seq->drumtab)[prg].macro << 16) | ((u32)((RS_PAGE_N64 *)seq->drumtab)[prg].prio << 8) | ((RS_PAGE_N64 *)seq->drumtab)[prg].maxVoices;
    }
  }
}

u8 seqHandlePatterns(void) {
    extern RS_SEQ_INST_N64 *unseeded_ptr_cell;
    extern u32 synthStartSound(u32 id_prio_max, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u16 step, u16 trackid, u8 vGroup, s16 prioOffset);

  s32 i;
  u8 active = 0;

  for (i = 0; i < 64; ++i) {
    if (unseeded_ptr_cell->cpat[i].addr != (F5Ptr32)0) {
      active = 1;
      while (unseeded_ptr_cell->cpat[i].addr != (F5Ptr32)0) {
        u32 t = F5_PTR(NOTE_DATA, unseeded_ptr_cell->cpat[i].addr)->time + unseeded_ptr_cell->cpat[i].curTime;
        s32 key;
        s32 vel;
        u8 midi;
        s32 adv;

        if (unseeded_ptr_cell->cpat[i].cur.high + unseeded_ptr_cell->halfTick < t) {
          break;
        }
        unseeded_ptr_cell->cpat[i].curTime = t;
        midi = unseeded_ptr_cell->cpat[i].midi;
        key = F5_PTR(NOTE_DATA, unseeded_ptr_cell->cpat[i].addr)->key;
        vel = F5_PTR(NOTE_DATA, unseeded_ptr_cell->cpat[i].addr)->velocity;
        if (key == 0xFF && vel == 0xFF) {
          unseeded_ptr_cell->cpat[i].addr = (F5Ptr32)0;
          continue;
        }
        adv = 4;
        if ((key & 0x80) != 0 && vel == 0) {
          DoPrgChange_n64_u1(unseeded_ptr_cell, key & 0x7F, midi);
        } else if ((key & 0x80) != 0 && vel == 1) {
          inpSetMidiCtrl(0x82, midi, (u8)msx_seq_cur_id, key & 0x7F);
        } else if ((key & 0x80) != 0 && (vel & 0x80) != 0) {
          if ((vel & 0x7F) == 0x68) {
            if (unseeded_ptr_cell->syncCrossU.flat.syncActive != 0) {
              seqCrossFade((SND_CROSSFADE *)&unseeded_ptr_cell->syncCrossU.syncCrossInfo, (u32 *)unseeded_ptr_cell->syncCrossU.flat.syncSeqIdPtr, 1);
              unseeded_ptr_cell->syncCrossU.flat.syncActive = 0;
            }
          } else {
            inpSetMidiCtrl(vel & 0x7F, midi, (u8)msx_seq_cur_id, key & 0x7F);
          }
        } else if (key != 0 || vel != 0) {
          s32 trk = unseeded_ptr_cell->cpat[i].track;
          adv = 6;
          if ((unseeded_ptr_cell->trackMute[trk / 32] & (1 << (trk & 0x1F))) != 0) {
            u32 id_pm = unseeded_ptr_cell->prgState[midi];
            if (id_pm != INVALID_HANDLE_U32) {
              RS_NOTE_N64 *n;
              key += unseeded_ptr_cell->cpat[i].transpose;
              key = key >= 0x80 ? 0x7F : key < 0 ? 0 : key;
              vel += unseeded_ptr_cell->cpat[i].velocityAdd;
              vel = vel >= 0x80 ? 0x7F : vel < 0 ? 0 : vel;
              if ((n = AllocateNote_n64_u1()) != NULL) {
                id_pm = synthStartSound(id_pm, key, vel, 0x40, midi, (u8)msx_seq_cur_id,
                                        0, trk, unseeded_ptr_cell->trackVolGroup[trk],
                                        msx_seq_cur_vgroup_vol != 0 ? -1 : 0);
                if (id_pm != INVALID_HANDLE_U32) {
                  n->id = id_pm;
                  n->endTime = t + F5_PTR(NOTE_DATA, unseeded_ptr_cell->cpat[i].addr)->length;
                  n->cur = unseeded_ptr_cell->cpat[i].cur;
                } else {
                  FreeNote_n64_u1(n);
                }
              }
            }
          }
        }
        unseeded_ptr_cell->cpat[i].addr = (F5Ptr32)((u32)unseeded_ptr_cell->cpat[i].addr + adv);
      }
    }
  }
  return active;
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
void seqUpdatePatTimes(void) {
    extern u32 unseeded_ptr_cell;

  s32 i;
  for (i = 0; i < 64; ++i) {
    if (((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].addr != (F5Ptr32)0 || ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr != (F5Ptr32)0 || ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr != (F5Ptr32)0) {
      s32 lo = ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].lTime + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaLow;
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].lTime = lo & 0xFFFF;
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].baseTime += (lo >> 16) + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh;
    }
  }
}

u32 HandleNotes(void) {
    extern u32 unseeded_ptr_cell;

  NOTE_N64 *n;
  NOTE_N64 *next;
  if (F5_PTR(NOTE_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->noteRoot) == NULL) {
    return 0;
  }
  n = F5_PTR(NOTE_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->noteRoot);
  do {
    next = F5_PTR(struct NOTE_N64, n->next);
    if (n->curHigh + ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick >= n->endTime) {
      synthSendKeyOff(n->id);
      if (F5_PTR(struct NOTE_N64, n->next) != NULL) {
        F5_PTR(struct NOTE_N64, n->next)->prev = F5_PTR(struct NOTE_N64, n->prev);
      }
      if (F5_PTR(struct NOTE_N64, n->prev) != NULL) {
        F5_PTR(struct NOTE_N64, n->prev)->next = (u32)F5_PTR(struct NOTE_N64, n->next);
      } else {
        ((SEQ_INST_N64 *)unseeded_ptr_cell)->noteRoot = (u32)F5_PTR(struct NOTE_N64, n->next);
      }
      if ((n->next = (u32)((SEQ_INST_N64 *)unseeded_ptr_cell)->keyOffRoot) != 0) {
        F5_PTR(NOTE_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->keyOffRoot)->prev = (u32)n;
      }
      n->prev = (u32)NULL;
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->keyOffRoot = (u32)n;
    } else {
      s32 lo = n->curLow + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaLow;
      n->curLow = lo & 0xFFFF;
      lo >>= 16;
      n->curHigh += lo + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh;
    }
    n = next;
  } while (n != NULL);
  return 1;
}

void seqHandlePitchBend(void) {
    extern RS_SEQ_INST *unseeded_ptr_cell;

  s32 i;
  u8 done;
  u8 b0, b1;
  u32 dt;
  s32 adv;
  s16 dv;
  for (i = 0; i < 64; ++i) {
    if (unseeded_ptr_cell->cpat[i].pbAddr != NULL) {
      done = 0;
      do {
        b0 = unseeded_ptr_cell->cpat[i].pbAddr[0];
        b1 = unseeded_ptr_cell->cpat[i].pbAddr[1];
        if (b0 == 0x80 && b1 == 0) {
          unseeded_ptr_cell->cpat[i].pbAddr = NULL;
          done = 1;
        } else {
          if (b0 & 0x80) {
            dt = ((b0 & 0x7F) << 8) | b1;
            adv = 2;
          } else {
            dt = b0;
            adv = 1;
          }
          {
            u32 nt = dt + unseeded_ptr_cell->cpat[i].pbTime;
            if (nt <= (u32)(unseeded_ptr_cell->cpat[i].baseTime + unseeded_ptr_cell->halfTick)) {
              unseeded_ptr_cell->cpat[i].pbAddr += adv;
              unseeded_ptr_cell->cpat[i].pbTime = nt;
              b0 = unseeded_ptr_cell->cpat[i].pbAddr[0];
              b1 = unseeded_ptr_cell->cpat[i].pbAddr[1];
              if (b0 & 0x80) {
                dv = ((b0 & 0x7F) << 8) | b1;
                dv <<= 1;
                dv >>= 1;
                unseeded_ptr_cell->cpat[i].pbAddr += 2;
              } else {
                dv = b0;
                dv <<= 9;
                dv >>= 9;
                unseeded_ptr_cell->cpat[i].pbAddr += 1;
              }
              unseeded_ptr_cell->cpat[i].pbVal += dv;
              inpSetMidiCtrl(0x80, unseeded_ptr_cell->cpat[i].midi, msx_seq_cur_id, (unseeded_ptr_cell->cpat[i].pbVal >> 7) & 0xFF);
              inpSetMidiCtrl(0x81, unseeded_ptr_cell->cpat[i].midi, msx_seq_cur_id, unseeded_ptr_cell->cpat[i].pbVal & 0x7F);
            } else {
              done = 1;
            }
          }
        }
      } while (!done);
    }
  }
}

void seqHandleModulation(void) {
    extern RS_SEQ_INST *unseeded_ptr_cell;

  s32 i;
  u8 done;
  u8 b0, b1;
  s32 adv;
  s16 v;
  for (i = 0; i < 64; ++i) {
    if (unseeded_ptr_cell->cpat[i].modAddr != NULL) {
      done = 0;
      do {
        b0 = unseeded_ptr_cell->cpat[i].modAddr[0];
        b1 = unseeded_ptr_cell->cpat[i].modAddr[1];
        if (b0 == 0x80 && b1 == 0) {
          unseeded_ptr_cell->cpat[i].modAddr = NULL;
          done = 1;
        } else {
          if (b0 & 0x80) {
            v = ((b0 & 0x7F) << 8) | b1;
            adv = 2;
          } else {
            v = b0;
            adv = 1;
          }
          {
            u32 nt = unseeded_ptr_cell->cpat[i].modTime + v;
            if (nt <= (u32)(unseeded_ptr_cell->cpat[i].baseTime + unseeded_ptr_cell->halfTick)) {
              unseeded_ptr_cell->cpat[i].modAddr += adv;
              unseeded_ptr_cell->cpat[i].modTime = nt;
              b0 = unseeded_ptr_cell->cpat[i].modAddr[0];
              b1 = unseeded_ptr_cell->cpat[i].modAddr[1];
              if (b0 & 0x80) {
                v = ((b0 & 0x7F) << 8) | b1;
                v <<= 1;
                v >>= 1;
                unseeded_ptr_cell->cpat[i].modAddr += 2;
              } else {
                v = (s8)b0;
                unseeded_ptr_cell->cpat[i].modAddr += 1;
              }
              unseeded_ptr_cell->cpat[i].modVal += v;
              inpSetMidiCtrl(0x01, unseeded_ptr_cell->cpat[i].midi, msx_seq_cur_id, (unseeded_ptr_cell->cpat[i].modVal >> 7) & 0xFF);
              inpSetMidiCtrl(0x21, unseeded_ptr_cell->cpat[i].midi, msx_seq_cur_id, unseeded_ptr_cell->cpat[i].modVal & 0x7F);
            } else {
              done = 1;
            }
          }
        }
      } while (!done);
    }
  }
}

static __inline__ void DoTrackPrgChange_n64_u6(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
  if (midi != 9) {
    prg = seq->normTrans[prg];
    if (prg != 0xFF) {
      seq->prgState[midi] = ((u32)(F5_PTR_LOAD(&seq->normtab, RS_PAGE_N64))[prg].macro << 16) | ((u32)(F5_PTR_LOAD(&seq->normtab, RS_PAGE_N64))[prg].prio << 8) | (F5_PTR_LOAD(&seq->normtab, RS_PAGE_N64))[prg].maxVoices;
    }
  } else {
    prg = seq->drumTrans[prg];
    if (prg != 0xFF) {
      seq->prgState[9] = ((u32)(F5_PTR_LOAD(&seq->drumtab, RS_PAGE_N64))[prg].macro << 16) | ((u32)(F5_PTR_LOAD(&seq->drumtab, RS_PAGE_N64))[prg].prio << 8) | (F5_PTR_LOAD(&seq->drumtab, RS_PAGE_N64))[prg].maxVoices;
    }
  }
}

u8 seqHandleTracks(void) {
    extern u32 unseeded_ptr_cell;

  s32 i;
  u8 rewind = 1;
  u8 active = 0;
  u32 tmp;

  for (i = 0; i < 64; ++i) {
    if (((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr != (F5Ptr32)0) {
      active = 1;
      while (F5_PTR(TENTRY, ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr)->time <=
             ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].high + ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick) {
        TENTRY *te = F5_PTR(TENTRY, ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr);
        switch (te->pattern) {
        case SEQ_TRACK_END:
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr = (F5Ptr32)0;
          goto next_track;
        case SEQ_TRACK_LOOP:
          if (((SEQ_INST_N64 *)unseeded_ptr_cell)->loopDisable != 0) {
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr = (F5Ptr32)0;
            goto next_track;
          }
          tmp = *(u16 *)&te->transpose;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr = (F5Ptr32)(u32)&F5_PTR(TENTRY_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].base_u.base_h)[tmp];
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].high = ((ARR_N64 *)(*(F5Ptr32B *)&((SEQ_INST_N64 *)unseeded_ptr_cell)->arrbase))->loopPoint;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].low = 0;
          if (rewind != 0) {
            seqRewindMTrack(((ARR_N64 *)(*(F5Ptr32B *)&((SEQ_INST_N64 *)unseeded_ptr_cell)->arrbase))->loopPoint);
            rewind = 0;
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->loopCnt++;
          }
          break;
        default: {
          ARR_N64 *arr = F5_PTR(ARR_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->arrbase);
          u32 *pTab = (u32 *)(arr->pTab + (u32)arr);
          SEQ_PATTERN *pptr = (SEQ_PATTERN *)(pTab[te->pattern] + (u32)arr);
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].baseTime = 0;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].lTime = 0;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].curTime = 0;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].addr = (F5Ptr32)(u32)&pptr->noteData;
          if (pptr->pitchBend != 0) {
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr = (F5Ptr32)(u32)&F5_PTR(u8, pptr->pitchBend)[((SEQ_INST_N64 *)unseeded_ptr_cell)->arrbase];
          } else {
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbAddr = (F5Ptr32)0;
          }
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbTime = 0;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].pbVal = 0x2000;
          if (pptr->modulation != 0) {
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr = (F5Ptr32)(u32)&F5_PTR(u8, pptr->modulation)[((SEQ_INST_N64 *)unseeded_ptr_cell)->arrbase];
          } else {
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modAddr = (F5Ptr32)0;
          }
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modTime = 0;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].modVal = 0;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].midi = ((u8 *)(((ARR_N64 *)(*(F5Ptr32B *)&((SEQ_INST_N64 *)unseeded_ptr_cell)->arrbase))->tmTab + ((SEQ_INST_N64 *)unseeded_ptr_cell)->arrbase))[i];
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].velocityAdd = te->velocityAdd;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].transpose = te->transpose;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].track = i;
          if (te->prgChange != 0xFF) {
            DoTrackPrgChange_n64_u6((SEQ_INST_N64 *)unseeded_ptr_cell, te->prgChange, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].midi);
          }
          {
            u8 vel = te->velocity;
            if (vel != 0xFF) {
              inpSetMidiCtrl(7, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].midi, (u8)msx_seq_cur_id, vel);
            }
          }
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr = (F5Ptr32)((u32)((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].addr + sizeof(TENTRY_N64));
          break;
        }
        }
      }
      tmp = ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].low + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaLow;
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].low = tmp & 0xFFFF;
      tmp >>= 16;
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->track[i].high += tmp + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh;
    }
next_track:;
  }
  return active;
}

static __inline__ void HandleMasterTrack(void) {
    extern u32 unseeded_ptr_cell;

  if (F5_PTR(MTRACK_DATA_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackBase) != NULL) {
    while (F5_PTR(MTRACK_DATA_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr)->time != INVALID_HANDLE_U32 &&
           ((MTRACK_DATA_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr)->time <= (u32)(((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackHigh + ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick)) {
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->bpm = ((MTRACK_DATA_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr)->bpm;
      synthSetBpm(((SEQ_INST_N64 *)unseeded_ptr_cell)->bpm, msx_seq_cur_id);
      ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr += sizeof(MTRACK_DATA_N64);
    }
  }
}

static __inline__ void CalcTickDelta(void) {
    extern u32 unseeded_ptr_cell;

  u32 tickDelta;
  tickDelta = ((((((SEQ_INST_N64 *)unseeded_ptr_cell)->bpm * 384 * 8) / 60) * ((s32)(mix_tscale_num_w << 16) / mix_tscale_den_w)) >> 3);
  tickDelta = (tickDelta * ((SEQ_INST_N64 *)unseeded_ptr_cell)->speed) >> 8;
  ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaLow = tickDelta & 0xFFFF;
  ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh = tickDelta >> 16;
  ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick = ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh >> 1;
}

void seqRewindMTrack(s32 deltaTime) {
    extern u32 unseeded_ptr_cell;

  if (F5_PTR(MTRACK_DATA_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackBase) != NULL) {
    ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr = (u32)(((MTRACK_DATA_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackBase));
    ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackHigh = deltaTime;
    ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackLow = 0;
    HandleMasterTrack();
    CalcTickDelta();
  }
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ void BuildTransTab_n64_u8(u8 *tab, PAGE_N64 *page) {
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

static __inline__ void DoPrgChange_n64_u8(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _GetPublicId_n64_u8(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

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

static __inline__ NOTE_N64 *AllocateNote_n64_u8(void) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void FreeNote_n64_u8(NOTE_N64 *n) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void DoTrackPrgChange_n64_u8(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _seqGetPriv_n64_g9_u8(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_u8(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_u8(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g10_u8(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_g10_u8(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_g10_u8(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g11_u8(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqSpeed_inline_u8(u32 seqId, u16 speedScale) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  seqId = _seqGetPriv_n64_g11_u8(seqId);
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

static __inline__ u32 _seqGetPriv_n64_g12_u8(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g13_u8(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g14_u8(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPrivateId_n64_u8(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _sndSeqVolume_u8(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue_u8(u32 seqId) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute_u8(u32 seqId, u32 mask1, u32 mask2) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqSpeed_u8(u32 seqId, u16 speedScale) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqSpeed(seqId, speedScale);
    hwEnableIrq();
  }
}

static __inline__ void _seqClearNotes_n64_u8(void) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_u8(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

void seqPause(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  if ((seqId = _seqGetPriv_n64_g9_u8(seqId)) != INVALID_HANDLE_U32) {
    if ((seqId & 0x80000000) == 0) {
      if (msx_seq_instances[seqId].active != 0 && msx_seq_instances[seqId].state == 0) {
        msx_seq_instances[seqId].active = 0;
        _seqKillNotes_n64_u8(&msx_seq_instances[seqId]);
        _seqResetNotes_n64_u8(&msx_seq_instances[seqId]);
      }
    } else {
      seqId &= ~0x80000000;
      if (msx_seq_instances[seqId].active != 0 && msx_seq_instances[seqId].state == 0) {
        msx_seq_instances[seqId].syncCrossU.flat.xfFlags |= 8;
      }
    }
  }
}

static __inline__ u32 _seqGetPriv_n64_g10_u9(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[8];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_g10_u9(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_g10_u9(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

void seqStop(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[8];

  if ((seqId = _seqGetPriv_n64_g10_u9(seqId)) != INVALID_HANDLE_U32) {
    if ((seqId & 0x80000000) == 0) {
      if (msx_seq_instances[seqId].active != 0 && msx_seq_instances[seqId].state == 0) {
        msx_seq_instances[seqId].active = 0;
        _seqKillNotes_n64_g10_u9(&msx_seq_instances[seqId]);
        _seqResetNotes_n64_g10_u9(&msx_seq_instances[seqId]);
      }
      msx_seq_instances[seqId].state = 1;
    } else {
      seqId &= ~0x80000000;
      if (msx_seq_instances[seqId].active != 0 && msx_seq_instances[seqId].state == 0) {
        msx_seq_instances[seqId].syncCrossU.flat.syncSeqIdPtr = 0;
      }
    }
  }
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ void BuildTransTab_n64_u10(u8 *tab, PAGE_N64 *page) {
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

static __inline__ void DoPrgChange_n64_u10(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _GetPublicId_n64_u10(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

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

static __inline__ NOTE_N64 *AllocateNote_n64_u10(void) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void FreeNote_n64_u10(NOTE_N64 *n) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void DoTrackPrgChange_n64_u10(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _seqGetPriv_n64_g9_u10(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_u10(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_u10(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g10_u10(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_g10_u10(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_g10_u10(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g11_u10(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqSpeed_inline_u10(u32 seqId, u16 speedScale) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  seqId = _seqGetPriv_n64_g11_u10(seqId);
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

static __inline__ u32 _seqGetPriv_n64_g12_u10(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g13_u10(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g14_u10(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPrivateId_n64_u10(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _sndSeqVolume_u10(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue_u10(u32 seqId) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute_u10(u32 seqId, u32 mask1, u32 mask2) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqSpeed_u10(u32 seqId, u16 speedScale) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqSpeed(seqId, speedScale);
    hwEnableIrq();
  }
}

static __inline__ void _seqClearNotes_n64_u10(void) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_u10(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

void sndSeqSpeed(u32 seqId, u16 speedScale) {
  if (sndActive != 0) {
    hwDisableIrq();
    _seqSpeed_inline_u10(seqId, speedScale);
    hwEnableIrq();
  }
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ void BuildTransTab_n64_u11(u8 *tab, PAGE_N64 *page) {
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

static __inline__ void DoPrgChange_n64_u11(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _GetPublicId_n64_u11(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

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

static __inline__ NOTE_N64 *AllocateNote_n64_u11(void) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void FreeNote_n64_u11(NOTE_N64 *n) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void DoTrackPrgChange_n64_u11(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _seqGetPriv_n64_g9_u11(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_u11(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_u11(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g10_u11(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_g10_u11(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_g10_u11(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g11_u11(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqSpeed_inline_u11(u32 seqId, u16 speedScale) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  seqId = _seqGetPriv_n64_g11_u11(seqId);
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

static __inline__ u32 _seqGetPriv_n64_g12_u11(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g13_u11(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g14_u11(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPrivateId_n64_u11(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _sndSeqVolume_u11(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue_u11(u32 seqId) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute_u11(u32 seqId, u32 mask1, u32 mask2) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqSpeed_u11(u32 seqId, u16 speedScale) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqSpeed(seqId, speedScale);
    hwEnableIrq();
  }
}

static __inline__ void _seqClearNotes_n64_u11(void) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_u11(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

void seqContinue(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  if ((seqId = _seqGetPriv_n64_g12_u11(seqId)) != INVALID_HANDLE_U32) {
    if ((seqId & 0x80000000) == 0) {
      msx_seq_instances[seqId].active = 1;
    } else {
      msx_seq_instances[seqId & 0x7FFFFFFF].syncCrossU.flat.xfFlags &= ~8;
    }
  }
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ void BuildTransTab_n64_u12(u8 *tab, PAGE_N64 *page) {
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

static __inline__ void DoPrgChange_n64_u12(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _GetPublicId_n64_u12(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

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

static __inline__ NOTE_N64 *AllocateNote_n64_u12(void) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void FreeNote_n64_u12(NOTE_N64 *n) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void DoTrackPrgChange_n64_u12(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _seqGetPriv_n64_g9_u12(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_u12(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_u12(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g10_u12(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_g10_u12(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_g10_u12(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g11_u12(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqSpeed_inline_u12(u32 seqId, u16 speedScale) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  seqId = _seqGetPriv_n64_g11_u12(seqId);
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

static __inline__ u32 _seqGetPriv_n64_g12_u12(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g13_u12(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g14_u12(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPrivateId_n64_u12(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _sndSeqVolume_u12(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue_u12(u32 seqId) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute_u12(u32 seqId, u32 mask1, u32 mask2) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqSpeed_u12(u32 seqId, u16 speedScale) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqSpeed(seqId, speedScale);
    hwEnableIrq();
  }
}

static __inline__ void _seqClearNotes_n64_u12(void) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_u12(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

void seqMute(u32 seqId, u32 mask1, u32 mask2) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  seqId = _seqGetPriv_n64_g13_u12(seqId);
  if (seqId != INVALID_HANDLE_U32) {
    if ((seqId & 0x80000000) == 0) {
      msx_seq_instances[seqId].trackMute[0] = mask1;
      msx_seq_instances[seqId].trackMute[1] = mask2;
    } else {
      seqId &= ~0x80000000;
      msx_seq_instances[seqId].syncCrossU.flat.xfFlags |= 0x10;
      msx_seq_instances[seqId].syncCrossU.flat.trackMute2[0] = mask1;
      msx_seq_instances[seqId].syncCrossU.flat.trackMute2[1] = mask2;
    }
  }
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ void BuildTransTab_n64_u13(u8 *tab, PAGE_N64 *page) {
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

static __inline__ void DoPrgChange_n64_u13(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _GetPublicId_n64_u13(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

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

static __inline__ NOTE_N64 *AllocateNote_n64_u13(void) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void FreeNote_n64_u13(NOTE_N64 *n) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void DoTrackPrgChange_n64_u13(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _seqGetPriv_n64_g9_u13(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_u13(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_u13(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g10_u13(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_g10_u13(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_g10_u13(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g11_u13(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqSpeed_inline_u13(u32 seqId, u16 speedScale) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  seqId = _seqGetPriv_n64_g11_u13(seqId);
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

static __inline__ u32 _seqGetPriv_n64_g12_u13(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g13_u13(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g14_u13(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPrivateId_n64_u13(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _sndSeqVolume_u13(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue_u13(u32 seqId) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute_u13(u32 seqId, u32 mask1, u32 mask2) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqSpeed_u13(u32 seqId, u16 speedScale) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqSpeed(seqId, speedScale);
    hwEnableIrq();
  }
}

static __inline__ void _seqClearNotes_n64_u13(void) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_u13(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

void seqVolume(u8 volume, u16 time, u32 seqId, u8 mode) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  u32 pub_id = seqId;
  if ((seqId = _seqGetPriv_n64_g14_u13(seqId)) != INVALID_HANDLE_U32) {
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

static __inline__ u32 _seqGetPrivateId_n64_u14(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[8];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqSpeed_inline_u14(u32 seqId, u16 speedScale) {
    extern SEQ_INST_N64 msx_seq_instances[8];

  seqId = _seqGetPrivateId_n64_u14(seqId);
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

static __inline__ void _sndSeqVolume_u14(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (sndActive) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue_u14(u32 seqId) {
  if (sndActive) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute_u14(u32 seqId, u32 mask1, u32 mask2) {
  if (sndActive) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

void seqCrossFade(SND_CROSSFADE *ci, u32 *new_seqId, u8 irq_call) {
    extern SEQ_INST_N64 msx_seq_instances[8];
    extern u32 seqPlaySong(u16 gid, u16 sid, void *arr, SND_PLAYPARA *pp, u8 irq);

  SND_PLAYPARA pp;
  u32 seqId;

  seqId = _seqGetPrivateId_n64_u14(ci->seqId1);
  if (seqId == INVALID_HANDLE_U32) {
    return;
  }

  if ((ci->flags & 4) != 0) {
    msx_seq_instances[seqId].syncCrossU.syncCrossInfo = *(SND_CROSSFADE_N64 *)ci;
    msx_seq_instances[seqId].syncCrossU.flat.syncActive = 1;
    msx_seq_instances[seqId].syncCrossU.flat.syncSeqIdPtr = (u32)new_seqId;
    msx_seq_instances[seqId].syncCrossU.syncCrossInfo.flags &= ~4;
    *new_seqId = ci->seqId1 | 0x80000000;
    return;
  }

  if (irq_call) {
    if ((ci->flags & 1) != 0) {
      seqVolume(0, ci->time1, ci->seqId1, 2);
    } else if ((ci->flags & 0x40) != 0) {
      seqVolume(0, ci->time1, ci->seqId1, 3);
    } else {
      seqVolume(0, ci->time1, ci->seqId1, 1);
    }
  } else {
    if ((ci->flags & 1) != 0) {
      _sndSeqVolume_u14(0, ci->time1, ci->seqId1, 2);
    } else if ((ci->flags & 0x40) != 0) {
      _sndSeqVolume_u14(0, ci->time1, ci->seqId1, 3);
    } else {
      _sndSeqVolume_u14(0, ci->time1, ci->seqId1, 1);
    }
  }

  if (new_seqId == NULL) {
    return;
  }

  if ((ci->flags & 2) != 0) {
    if (_seqGetPrivateId_n64_u14(ci->seqId2) != INVALID_HANDLE_U32) {
      if (irq_call) {
        seqContinue(ci->seqId2);
        seqVolume(ci->vol2, ci->time2, ci->seqId2, 0);
        if ((ci->flags & 0x10) != 0) {
          seqMute(ci->seqId2, ci->trackMute2[0], ci->trackMute2[1]);
        }
        if ((ci->flags & 0x20) != 0) {
          _seqSpeed_inline_u14(ci->seqId2, ci->speed2);
        }
      } else {
        _sndSeqContinue_u14(ci->seqId2);
        _sndSeqVolume_u14(ci->vol2, ci->time2, ci->seqId2, 0);
        if ((ci->flags & 0x10) != 0) {
          _sndSeqMute_u14(ci->seqId2, ci->trackMute2[0], ci->trackMute2[1]);
        }
        if ((ci->flags & 0x20) != 0) {
          sndSeqSpeed(ci->seqId2, ci->speed2);
        }
      }
      *new_seqId = ci->seqId2;
    } else {
      *new_seqId = INVALID_HANDLE_U32;
    }
  } else {
    pp.flags = 4;
    if ((ci->flags & 8) != 0) {
      pp.flags |= 0x10;
    }
    if ((ci->flags & 0x20) != 0) {
      pp.flags |= 2;
      pp.speed = ci->speed2;
    }
    if ((ci->flags & 0x10) != 0) {
      pp.flags |= 1;
      pp.trackMute[0] = ci->trackMute2[0];
      pp.trackMute[1] = ci->trackMute2[1];
    }
    pp.volume.time = ci->time2;
    pp.volume.target = ci->vol2;
    pp.numFaded = 0;
    if (irq_call != 0) {
      if ((*new_seqId = seqPlaySong(ci->gid2, ci->sid2, F5_PTR(void, ci->arrfile2), &pp, 1)) != INVALID_HANDLE_U32 &&
          (ci->flags & 0x80) != 0) {
        seqMute(*new_seqId, 0, 0);
      }
    } else {
      if ((*new_seqId = sndSeqPlay(ci->gid2, ci->sid2, F5_PTR(void, ci->arrfile2), &pp)) != INVALID_HANDLE_U32 &&
          (ci->flags & 0x80) != 0) {
        _sndSeqMute_u14(*new_seqId, 0, 0);
      }
    }
  }
}

void seqHandle(void) {
    extern SEQ_INST_N64 msx_seq_instances[8];
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

  u32 i;
  if (mix_tscale_num_w != 0) {
    for (i = 0; i < 8; ++i) {
      if (msx_seq_instances[i].active != 0) {
        u32 tickDelta;
        u8 r2, r1, r3;
        NOTE_N64 *n, *next;
        unseeded_ptr_cell = (u32)(&msx_seq_instances[i]);
        msx_seq_cur_id = i;
        msx_seq_cur_vgroup_vol = synthIsFadeOutActive(msx_seq_instances[i].defVGroup);
        if (F5_PTR(MTRACK_DATA_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackBase) != NULL) {
          while (F5_PTR(MTRACK_DATA_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr)->time != INVALID_HANDLE_U32 &&
                 ((MTRACK_DATA_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr)->time <= (u32)(((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackHigh + ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick)) {
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->bpm = ((MTRACK_DATA_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr)->bpm;
            synthSetBpm(((SEQ_INST_N64 *)unseeded_ptr_cell)->bpm, msx_seq_cur_id);
            ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr += sizeof(MTRACK_DATA_N64);
          }
        }
        tickDelta = ((((((SEQ_INST_N64 *)unseeded_ptr_cell)->bpm * 384 * 8) / 60) * ((s32)(mix_tscale_num_w << 16) / mix_tscale_den_w)) >> 3);
        tickDelta = (tickDelta * ((SEQ_INST_N64 *)unseeded_ptr_cell)->speed) >> 8;
        ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaLow = tickDelta & 0xFFFF;
        ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh = tickDelta >> 16;
        ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick = ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh >> 1;
        if (F5_PTR(MTRACK_DATA_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackBase) != NULL) {
          u32 lo = ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackLow + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaLow;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackLow = lo & 0xFFFF;
          lo >>= 16;
          ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackHigh += lo + ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh;
        }
        r1 = seqHandleTracks();
        r2 = seqHandlePatterns();
        seqHandlePitchBend();
        seqHandleModulation();
        seqUpdatePatTimes();
        r3 = HandleNotes();
        n = F5_PTR(NOTE_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->keyOffRoot);
        while (n != NULL) {
          next = F5_PTR(struct NOTE_N64, n->next);
          if (sndFXCheck(n->id) == INVALID_HANDLE_U32) {
            if (F5_PTR(struct NOTE_N64, n->next) != NULL) {
                F5_PTR(struct NOTE_N64, n->next)->prev = F5_PTR(struct NOTE_N64, n->prev);
            }
            if (F5_PTR(struct NOTE_N64, n->prev) != NULL) {
                F5_PTR(struct NOTE_N64, n->prev)->next = (u32)F5_PTR(struct NOTE_N64, n->next);
            }
            else {
                ((SEQ_INST_N64 *)unseeded_ptr_cell)->keyOffRoot = (u32)F5_PTR(struct NOTE_N64, n->next);
            }
            if ((n->next = (u32)msx_seq_note_free) != 0) {
                ((NOTE_N64 *)msx_seq_note_free)->prev = (u32)n;
            }
            n->prev = (u32)NULL;
            msx_seq_note_free = (F5Ptr32)(u32)n;
          }
          n = next;
        }
        if (r1 == 0 && r2 == 0 && r3 == 0) {
          msx_seq_instances[i].active = 0;
          msx_seq_instances[i].state = 1;
        }
      }
    }
  }
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ void BuildTransTab_n64_u16(u8 *tab, PAGE_N64 *page) {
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

static __inline__ void DoPrgChange_n64_u16(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _GetPublicId_n64_u16(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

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

static __inline__ NOTE_N64 *AllocateNote_n64_u16(void) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void FreeNote_n64_u16(NOTE_N64 *n) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void DoTrackPrgChange_n64_u16(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _seqGetPriv_n64_g9_u16(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_u16(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_u16(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g10_u16(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_g10_u16(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_g10_u16(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g11_u16(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqSpeed_inline_u16(u32 seqId, u16 speedScale) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  seqId = _seqGetPriv_n64_g11_u16(seqId);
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

static __inline__ u32 _seqGetPriv_n64_g12_u16(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g13_u16(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g14_u16(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPrivateId_n64_u16(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _sndSeqVolume_u16(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue_u16(u32 seqId) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute_u16(u32 seqId, u32 mask1, u32 mask2) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqSpeed_u16(u32 seqId, u16 speedScale) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqSpeed(seqId, speedScale);
    hwEnableIrq();
  }
}

static __inline__ void _seqClearNotes_n64_u16(void) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_u16(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

void seqInit(void) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    msx_seq_instances[i].active = 0;
    msx_seq_instances[i].state = 1;
  }
  _seqClearNotes_n64_u16();
  chan_claim_count_w = 0;
}

void func_8007dc6c(s32 arg0) {
    if (D_80095660 != 0) {
        func_80081380();
        func_8007cc48(arg0);
        func_800813c8();
    }
}

void func_8007dcb0(s32 arg0) {
    if (D_80095660 != 0) {
        func_80081380();
        func_8007ca48(arg0);
        func_800813c8();
    }
}

void func_8007dcf4(s32 arg0) {
    if (D_80095660 != 0) {
        func_80081380();
        func_8007cf60(arg0);
        func_800813c8();
    }
}

void func_8007dd38(s32 arg0, s32 arg1, s32 arg2) {
    if (D_80095660 != 0) {
        func_80081380();
        func_8007d024(arg0, arg1, arg2);
        func_800813c8();
    }
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ void BuildTransTab_n64_u21(u8 *tab, PAGE_N64 *page) {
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

static __inline__ void DoPrgChange_n64_u21(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _GetPublicId_n64_u21(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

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

static __inline__ NOTE_N64 *AllocateNote_n64_u21(void) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void FreeNote_n64_u21(NOTE_N64 *n) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void DoTrackPrgChange_n64_u21(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _seqGetPriv_n64_g9_u21(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_u21(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_u21(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g10_u21(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_g10_u21(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_g10_u21(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g11_u21(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqSpeed_inline_u21(u32 seqId, u16 speedScale) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  seqId = _seqGetPriv_n64_g11_u21(seqId);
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

static __inline__ u32 _seqGetPriv_n64_g12_u21(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g13_u21(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g14_u21(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPrivateId_n64_u21(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _sndSeqVolume_u21(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue_u21(u32 seqId) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute_u21(u32 seqId, u32 mask1, u32 mask2) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqSpeed_u21(u32 seqId, u16 speedScale) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqSpeed(seqId, speedScale);
    hwEnableIrq();
  }
}

static __inline__ void _seqClearNotes_n64_u21(void) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_u21(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

u16 sndSeqGetLoopCount(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  if (cast_walk_enable_latch) {
    if ((seqId = _seqGetPriv_n64_u21(seqId)) != INVALID_HANDLE_U32) {
      if ((seqId & 0x80000000) == 0) {
        return msx_seq_instances[seqId].loopCnt;
      }
    }
  }
  return 0;
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ void BuildTransTab_n64_u22(u8 *tab, PAGE_N64 *page) {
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

static __inline__ void DoPrgChange_n64_u22(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _GetPublicId_n64_u22(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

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

static __inline__ NOTE_N64 *AllocateNote_n64_u22(void) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void FreeNote_n64_u22(NOTE_N64 *n) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void DoTrackPrgChange_n64_u22(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _seqGetPriv_n64_g9_u22(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_u22(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_u22(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g10_u22(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_g10_u22(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_g10_u22(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g11_u22(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqSpeed_inline_u22(u32 seqId, u16 speedScale) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  seqId = _seqGetPriv_n64_g11_u22(seqId);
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

static __inline__ u32 _seqGetPriv_n64_g12_u22(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g13_u22(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g14_u22(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPrivateId_n64_u22(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _sndSeqVolume_u22(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue_u22(u32 seqId) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute_u22(u32 seqId, u32 mask1, u32 mask2) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqSpeed_u22(u32 seqId, u16 speedScale) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqSpeed(seqId, speedScale);
    hwEnableIrq();
  }
}

static __inline__ void _seqClearNotes_n64_u22(void) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_u22(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

u32 sndSeqLoop(u32 seqId, u8 on) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  if (cast_walk_enable_latch) {
    if ((seqId = _seqGetPrivateId_n64_u22(seqId)) != INVALID_HANDLE_U32) {
      if ((seqId & 0x80000000) == 0) {
        msx_seq_instances[seqId].loopDisable = !on;
        return 1;
      }
    }
  }
  return 0;
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ void BuildTransTab_n64_u23(u8 *tab, PAGE_N64 *page) {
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

static __inline__ void DoPrgChange_n64_u23(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _GetPublicId_n64_u23(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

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

static __inline__ NOTE_N64 *AllocateNote_n64_u23(void) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void FreeNote_n64_u23(NOTE_N64 *n) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void DoTrackPrgChange_n64_u23(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _seqGetPriv_n64_g9_u23(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_u23(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_u23(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g10_u23(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_g10_u23(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_g10_u23(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g11_u23(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqSpeed_inline_u23(u32 seqId, u16 speedScale) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  seqId = _seqGetPriv_n64_g11_u23(seqId);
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

static __inline__ u32 _seqGetPriv_n64_g12_u23(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g13_u23(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g14_u23(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPrivateId_n64_u23(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _sndSeqVolume_u23(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue_u23(u32 seqId) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute_u23(u32 seqId, u32 mask1, u32 mask2) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqSpeed_u23(u32 seqId, u16 speedScale) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqSpeed(seqId, speedScale);
    hwEnableIrq();
  }
}

static __inline__ void _seqClearNotes_n64_u23(void) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_u23(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

u32 sndSeqGetValid(u32 seqId) {
  if (cast_walk_enable_latch) {
    return _seqGetPrivateId_n64_u23(seqId) != INVALID_HANDLE_U32;
  }
  return 0;
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
void sndSeqVolume(u8 passthru_a,u16 passthru_b,u32 passthru_c,u8 passthru_d)

{
  if (sndActive != 0) {
    hwDisableIrq();
    seqVolume(passthru_a,passthru_b,passthru_c,passthru_d);
    hwEnableIrq();
  }
  return;
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ void BuildTransTab_n64_u25(u8 *tab, PAGE_N64 *page) {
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

static __inline__ void DoPrgChange_n64_u25(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _GetPublicId_n64_u25(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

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

static __inline__ NOTE_N64 *AllocateNote_n64_u25(void) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void FreeNote_n64_u25(NOTE_N64 *n) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void DoTrackPrgChange_n64_u25(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _seqGetPriv_n64_g9_u25(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_u25(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_u25(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g10_u25(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_g10_u25(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_g10_u25(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g11_u25(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqSpeed_inline_u25(u32 seqId, u16 speedScale) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  seqId = _seqGetPriv_n64_g11_u25(seqId);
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

static __inline__ u32 _seqGetPriv_n64_g12_u25(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g13_u25(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g14_u25(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPrivateId_n64_u25(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _sndSeqVolume_u25(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue_u25(u32 seqId) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute_u25(u32 seqId, u32 mask1, u32 mask2) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqSpeed_u25(u32 seqId, u16 speedScale) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqSpeed(seqId, speedScale);
    hwEnableIrq();
  }
}

static __inline__ void _seqClearNotes_n64_u25(void) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_u25(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

u8 sndSeqGetVolGroup(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  if (cast_walk_enable_latch) {
    if ((seqId = _seqGetPrivateId_n64_u25(seqId)) != INVALID_HANDLE_U32) {
      return msx_seq_instances[seqId].defVGroup;
    }
  }
  return 0;
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ void BuildTransTab_n64_u26(u8 *tab, PAGE_N64 *page) {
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

static __inline__ void DoPrgChange_n64_u26(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _GetPublicId_n64_u26(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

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

static __inline__ NOTE_N64 *AllocateNote_n64_u26(void) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void FreeNote_n64_u26(NOTE_N64 *n) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void DoTrackPrgChange_n64_u26(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _seqGetPriv_n64_g9_u26(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_u26(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_u26(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g10_u26(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_g10_u26(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_g10_u26(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g11_u26(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqSpeed_inline_u26(u32 seqId, u16 speedScale) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  seqId = _seqGetPriv_n64_g11_u26(seqId);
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

static __inline__ u32 _seqGetPriv_n64_g12_u26(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g13_u26(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g14_u26(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPrivateId_n64_u26(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _sndSeqVolume_u26(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue_u26(u32 seqId) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute_u26(u32 seqId, u32 mask1, u32 mask2) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqSpeed_u26(u32 seqId, u16 speedScale) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqSpeed(seqId, speedScale);
    hwEnableIrq();
  }
}

static __inline__ void _seqClearNotes_n64_u26(void) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_u26(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

void sndSeqAssignVolGroup2Track(u32 seqId, u8 track, u8 vGroup) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  if (cast_walk_enable_latch) {
    if ((seqId = _seqGetPrivateId_n64_u26(seqId)) != INVALID_HANDLE_U32) {
      msx_seq_instances[seqId].trackVolGroup[track] = vGroup;
      synthSetMusicVolumeType(vGroup, 2);
    }
  }
}

void func_8007e0f8(s32 arg0, s32 arg1) {
    if (D_80095660 != 0) {
        func_80081380();
        func_8007d2fc(arg0, arg1, 0);
        func_800813c8();
    }
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
s32 sndSeqCrossFadeDone(u32 *new_seq_id_ptr)
{
  u32 new_seq_id_value;
  new_seq_id_value = *new_seq_id_ptr;
  if (new_seq_id_value != (-1U))
  {
    return (new_seq_id_value >> 0x1F) ^ 1;
  }
  return 1;
}

void func_8007e170(void) {
    s32 *var_s0;
    s32 temp_a0;
    u32 var_s1;

    var_s1 = 0;
    var_s0 = &D_8012d000;
    do {
        temp_a0 = *var_s0;
        var_s0 += 0x3FE;
        var_s1 += 1;
        func_8007cc48(temp_a0);
    } while (var_s1 < 8U);
}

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
#pragma pack(2)
#pragma pack()
#pragma pack(push, 4)
#pragma pack(pop)
#pragma pack(push, 1)
#pragma pack(pop)
static __inline__ void BuildTransTab_n64_u30(u8 *tab, PAGE_N64 *page) {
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

static __inline__ void DoPrgChange_n64_u30(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _GetPublicId_n64_u30(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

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

static __inline__ NOTE_N64 *AllocateNote_n64_u30(void) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void FreeNote_n64_u30(NOTE_N64 *n) {
    extern u32 unseeded_ptr_cell;
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ void DoTrackPrgChange_n64_u30(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

static __inline__ u32 _seqGetPriv_n64_g9_u30(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_u30(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_u30(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g10_u30(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqKillNotes_n64_g10_u30(SEQ_INST_N64 *seq) {
  NOTE_N64 *n;
  for (n = F5_PTR(NOTE_N64, seq->noteRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
  for (n = F5_PTR(NOTE_N64, seq->keyOffRoot); n != NULL; n = F5_PTR(struct NOTE_N64, n->next)) {
    voiceKillSound(n->id);
  }
}

static __inline__ void _seqResetNotes_n64_g10_u30(SEQ_INST_N64 *seq) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_g11_u30(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _seqSpeed_inline_u30(u32 seqId, u16 speedScale) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  seqId = _seqGetPriv_n64_g11_u30(seqId);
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

static __inline__ u32 _seqGetPriv_n64_g12_u30(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g13_u30(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPriv_n64_g14_u30(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ u32 _seqGetPrivateId_n64_u30(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

static __inline__ void _sndSeqVolume_u30(u8 vol, u16 time, u32 seqId, u8 mode) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqVolume(vol, time, seqId, mode);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqContinue_u30(u32 seqId) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqContinue(seqId);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqMute_u30(u32 seqId, u32 mask1, u32 mask2) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqMute(seqId, mask1, mask2);
    hwEnableIrq();
  }
}

static __inline__ void _sndSeqSpeed_u30(u32 seqId, u16 speedScale) {
  if (cast_walk_enable_latch) {
    hwDisableIrq();
    seqSpeed(seqId, speedScale);
    hwEnableIrq();
  }
}

static __inline__ void _seqClearNotes_n64_u30(void) {
    extern F5Ptr32 msx_seq_note_free;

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

static __inline__ u32 _seqGetPriv_n64_u30(u32 seqId) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  u32 i;
  for (i = 0; i < 8; ++i) {
    if (msx_seq_instances[i].state == 0 && msx_seq_instances[i].publicId == (seqId & 0x7FFFFFFF)) {
      return i | (seqId & 0x80000000);
    }
  }
  return INVALID_HANDLE_U32;
}

void seqSpeed(u32 seqId, u16 speedScale) {
    extern SEQ_INST_N64 msx_seq_instances[3];

  seqId = _seqGetPriv_n64_g11_u30(seqId);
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
