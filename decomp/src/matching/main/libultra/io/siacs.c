/* Merged Pure-C TU: main/libultra/io/siacs (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 D_80030120;
extern s32 D_80120400;
extern s32 D_80120408;

extern s32 osCreateMesgQueue();
extern s32 osSendMesg();
extern s32 osRecvMesg();

void __osSiCreateAccessQueue(void) {
    D_80030120 = 1;
    osCreateMesgQueue(&D_80120408, &D_80120400, 1);
    osSendMesg(&D_80120408, 0, 0);
}

void __osSiGetAccess(void) {
    s32 sp10;

    if (D_80030120 == 0) {
        D_80030120 = 1;
        osCreateMesgQueue(&D_80120408, &D_80120400, 1);
        osSendMesg(&D_80120408, 0, 0);
    }
    osRecvMesg(&D_80120408, &sp10, 1);
}
