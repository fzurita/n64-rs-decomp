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

extern SEQ_INST_N64 msx_seq_instances[8];
extern u32 chan_claim_count_w;
extern u8 synth_voices_block_table[64];
extern void synthVolume(u8, u16, u8, u8, u32);
extern void synthSetBpm(u32, u8);
extern void synthSetMusicVolumeType(u8, u8);
extern void inpResetMidiCtrl(u8 ch, u8 seqId);
extern void inpSetMidiCtrl(u8, u8, u8, u8);

static __inline__ void BuildTransTab_n64(u8 *tab, RS_PAGE_N64 *page) {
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

static __inline__ void DoPrgChange_n64(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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

u32 seqStartPlay(RS_PAGE_N64 *norm, RS_PAGE_N64 *drum, RS_MIDISETUP_N64 *midiSetup,
                 ARR_N64 *song, SND_PLAYPARA_N64 *para) {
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
    BuildTransTab_n64(nseq->normTrans, F5_PTR(RS_PAGE_N64, nseq->normtab));
    BuildTransTab_n64(nseq->drumTrans, F5_PTR(RS_PAGE_N64, nseq->drumtab));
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
        DoPrgChange_n64(nseq, midiSetup->channel[i].program, i);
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
    seqId = _GetPublicId_n64(seqId);
    nseq->state = 0;
    return seqId;
  }
  return INVALID_HANDLE_U32;
}
