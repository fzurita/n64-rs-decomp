#include "musyx_types.h"
#include "types.h"
#include "bfn_constants.h"

extern u32 unseeded_ptr_cell;
extern u32 msx_seq_cur_id;
extern s32 mix_tscale_den_w;
extern u32 mix_tscale_num_w;
extern void synthSetBpm(u32, u8);

static __inline__ void HandleMasterTrack(void) {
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
  u32 tickDelta;
  tickDelta = ((((((SEQ_INST_N64 *)unseeded_ptr_cell)->bpm * 384 * 8) / 60) * ((s32)(mix_tscale_num_w << 16) / mix_tscale_den_w)) >> 3);
  tickDelta = (tickDelta * ((SEQ_INST_N64 *)unseeded_ptr_cell)->speed) >> 8;
  ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaLow = tickDelta & 0xFFFF;
  ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh = tickDelta >> 16;
  ((SEQ_INST_N64 *)unseeded_ptr_cell)->halfTick = ((SEQ_INST_N64 *)unseeded_ptr_cell)->tickDeltaHigh >> 1;
}

void seqRewindMTrack(s32 deltaTime) {
  if (F5_PTR(MTRACK_DATA_N64, ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackBase) != NULL) {
    ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackAddr = (u32)(((MTRACK_DATA_N64 *)((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackBase));
    ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackHigh = deltaTime;
    ((SEQ_INST_N64 *)unseeded_ptr_cell)->mTrackLow = 0;
    HandleMasterTrack();
    CalcTickDelta();
  }
}
