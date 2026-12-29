/* Merged Pure-C TU: main/libultra/io/siacs (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 __osSiAccessQueueEnabled;
extern s32 si_lock_queue_init_and_release_msgq_buf;
extern s32 si_lock_msgq;

extern s32 osCreateMesgQueue();
extern s32 osSendMesg();
extern s32 osRecvMesg();

void __osSiCreateAccessQueue(void) {
    __osSiAccessQueueEnabled = 1;
    osCreateMesgQueue(&si_lock_msgq, &si_lock_queue_init_and_release_msgq_buf, 1);
    osSendMesg(&si_lock_msgq, 0, 0);
}

void __osSiGetAccess(void) {
    s32 dummy;

    if (__osSiAccessQueueEnabled == 0) {
        __osSiAccessQueueEnabled = 1;
        osCreateMesgQueue(&si_lock_msgq, &si_lock_queue_init_and_release_msgq_buf, 1);
        osSendMesg(&si_lock_msgq, 0, 0);
    }
    osRecvMesg(&si_lock_msgq, &dummy, 1);
}
