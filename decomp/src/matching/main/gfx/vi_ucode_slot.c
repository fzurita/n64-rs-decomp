/* Merged Pure-C TU: main/text1/tu_80016c20 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u32 addrs[3];
    u16 counters[3];
    u8 states[3];
    u8 count;
} FrameRecTbl;

extern FrameRecTbl D_8011aa98;
extern volatile u8 D_8002e798;
extern s32 D_8011a8f0;
extern s32 D_8002e750;
extern s32 D_8002e754;

extern s32 osRecvMesg(void *, void *, s32);
extern void osYieldThread(void);

u32 vi_free_slot_wait_value(void) {
    while (1) {
        s32 i;
        for (i = 0; i < D_8011aa98.count; i++) {
            if (D_8011aa98.states[i] == 0) {
                return D_8011aa98.addrs[i];
            }
        }
        D_8002e798 = 1;
        osRecvMesg(&D_8011a8f0, NULL, 1);
        D_8002e798 = 0;
        osYieldThread();
    }
}

void vi_rsp_ucode_set(s32 arg0, s32 arg1) {
    D_8002e750 = arg0;
    D_8002e754 = arg1;
}
