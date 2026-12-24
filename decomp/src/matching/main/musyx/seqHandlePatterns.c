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

extern RS_SEQ_INST_N64 *unseeded_ptr_cell;
extern u32 msx_seq_cur_id;
extern u8 msx_seq_cur_vgroup_vol;
extern RS_NOTE_N64 *msx_seq_note_free;
extern void inpSetMidiCtrl(u8, u8, u8, u8);
extern void seqCrossFade(SND_CROSSFADE *ci, u32 *new_seqId, u8 irq_call);
extern u32 synthStartSound(u32 id_prio_max, u8 key, u8 vol, u8 panning, u8 midi, u8 midiSet, u16 step, u16 trackid, u8 vGroup, s16 prioOffset);

static __inline__ RS_NOTE_N64 *AllocateNote_n64(void) {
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

static __inline__ void FreeNote_n64(RS_NOTE_N64 *n) {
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

static __inline__ void DoPrgChange_n64(RS_SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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
          DoPrgChange_n64(unseeded_ptr_cell, key & 0x7F, midi);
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
              if ((n = AllocateNote_n64()) != NULL) {
                id_pm = synthStartSound(id_pm, key, vel, 0x40, midi, (u8)msx_seq_cur_id,
                                        0, trk, unseeded_ptr_cell->trackVolGroup[trk],
                                        msx_seq_cur_vgroup_vol != 0 ? -1 : 0);
                if (id_pm != INVALID_HANDLE_U32) {
                  n->id = id_pm;
                  n->endTime = t + F5_PTR(NOTE_DATA, unseeded_ptr_cell->cpat[i].addr)->length;
                  n->cur = unseeded_ptr_cell->cpat[i].cur;
                } else {
                  FreeNote_n64(n);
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
