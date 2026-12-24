#include "musyx_types.h"
#include "types.h"
#include "bfn_constants.h"

extern SEQ_INST_N64 msx_seq_instances[8];
extern F5Ptr32 msx_seq_note_free;
extern void voiceKillSound(u32);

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
void seqStop(u32 seqId) {
  if ((seqId = _seqGetPriv_n64_g10(seqId)) != INVALID_HANDLE_U32) {
    if ((seqId & 0x80000000) == 0) {
      if (msx_seq_instances[seqId].active != 0 && msx_seq_instances[seqId].state == 0) {
        msx_seq_instances[seqId].active = 0;
        _seqKillNotes_n64_g10(&msx_seq_instances[seqId]);
        _seqResetNotes_n64_g10(&msx_seq_instances[seqId]);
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
