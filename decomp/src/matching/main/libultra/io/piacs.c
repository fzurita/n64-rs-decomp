/* Merged Pure-C TU: main/libultra/io/piacs (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern s32 pi_devmgr_mutex_flag_w;
extern s32 pi_devmgr_mutex_create_and_unlock_msgq_buf;
extern s32 pi_devmgr_mutex_msgq;

extern s32 osCreateMesgQueue();
extern s32 osSendMesg();
extern s32 osRecvMesg();

void __osPiCreateAccessQueue(void) {
    pi_devmgr_mutex_flag_w = 1;
    osCreateMesgQueue(&pi_devmgr_mutex_msgq, &pi_devmgr_mutex_create_and_unlock_msgq_buf, 1);
    osSendMesg(&pi_devmgr_mutex_msgq, 0, 0);
}

void __osPiGetAccess(void) {
    s32 dummy_msg;

    if (pi_devmgr_mutex_flag_w == 0) {
        pi_devmgr_mutex_flag_w = 1;
        osCreateMesgQueue(&pi_devmgr_mutex_msgq, &pi_devmgr_mutex_create_and_unlock_msgq_buf, 1);
        osSendMesg(&pi_devmgr_mutex_msgq, 0, 0);
    }
    osRecvMesg(&pi_devmgr_mutex_msgq, &dummy_msg, 1);
}

void __osPiRelAccess(void) {
    osSendMesg(&pi_devmgr_mutex_msgq, 0, 0);
}
