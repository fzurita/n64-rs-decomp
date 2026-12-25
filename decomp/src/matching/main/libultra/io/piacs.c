/* Merged Pure-C TU: main/libultra/io/piacs (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 D_80030110;
extern s32 D_80120360;
extern s32 D_80120368;

extern s32 osCreateMesgQueue();
extern s32 osSendMesg();
extern s32 osRecvMesg();

void __osPiCreateAccessQueue(void) {
    D_80030110 = 1;
    osCreateMesgQueue(&D_80120368, &D_80120360, 1);
    osSendMesg(&D_80120368, 0, 0);
}

void __osPiGetAccess(void) {
    s32 sp10;

    if (D_80030110 == 0) {
        D_80030110 = 1;
        osCreateMesgQueue(&D_80120368, &D_80120360, 1);
        osSendMesg(&D_80120368, 0, 0);
    }
    osRecvMesg(&D_80120368, &sp10, 1);
}

void __osPiRelAccess(void) {
    osSendMesg(&D_80120368, 0, 0);
}
