#include "musyx_types.h"
#include "types.h"
#include "bfn_constants.h"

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

extern RS_SEQ_INST *unseeded_ptr_cell;
extern u32 msx_seq_cur_id;
extern void inpSetMidiCtrl(u8, u8, u8, u8);

void seqHandleModulation(void) {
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
