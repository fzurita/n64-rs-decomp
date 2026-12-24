#include "musyx_types.h"
#include "types.h"
#include "bfn_constants.h"

extern u32 unseeded_ptr_cell;
extern void synthSendKeyOff(u32 id);

u32 HandleNotes(void) {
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
