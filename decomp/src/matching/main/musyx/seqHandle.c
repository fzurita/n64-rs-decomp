#include "musyx_types.h"
#include "types.h"
#include "bfn_constants.h"

extern SEQ_INST_N64 msx_seq_instances[8];
extern u32 unseeded_ptr_cell;
extern u32 msx_seq_cur_id;
extern u8 msx_seq_cur_vgroup_vol;
extern F5Ptr32 msx_seq_note_free;
extern s32 mix_tscale_den_w;
extern u32 mix_tscale_num_w;
extern u8 synthIsFadeOutActive(u8);
extern void synthSetBpm(u32, u8);
extern u8 seqHandleTracks(void);
extern u8 seqHandlePatterns(void);
extern void seqHandlePitchBend(void);
extern void seqHandleModulation(void);
extern void seqUpdatePatTimes(void);
extern u8 HandleNotes(void);
extern u32 sndFXCheck(u32);

void seqHandle(void) {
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
