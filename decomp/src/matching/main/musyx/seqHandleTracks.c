#include "musyx_types.h"
#include "types.h"
#include "bfn_constants.h"

extern u32 unseeded_ptr_cell;
extern u32 msx_seq_cur_id;
extern void inpSetMidiCtrl(u8, u8, u8, u8);
extern void seqRewindMTrack(s32 deltaTime);

typedef struct RS_PAGE_N64 {
  u16 macro;
  u8 prio;
  u8 maxVoices;
  u8 defChan;
  u8 index;
  u16 pad;
} RS_PAGE_N64;

static __inline__ void DoTrackPrgChange_n64(SEQ_INST_N64 *seq, u8 prg, u8 midi) {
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
            DoTrackPrgChange_n64((SEQ_INST_N64 *)unseeded_ptr_cell, te->prgChange, ((SEQ_INST_N64 *)unseeded_ptr_cell)->cpat[i].midi);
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
