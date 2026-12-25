/* Merged Pure-C TU: main/text1/tu_80016c20 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u32 addrs[3];
    u16 counters[3];
    u8 states[3];
    u8 count;
} FrameRecTbl;

extern FrameRecTbl vi_frame_record_table;
extern volatile u8 g_vi_reset_halt_flag;
extern s32 l7_audio_cmd_worker_port;
extern s32 g_vi_rsp_ucode_ptr;
extern s32 g_vi_rsp_ucode_data_ptr;

extern s32 osRecvMesg(void *, void *, s32);
extern void osYieldThread(void);

u32 vi_free_slot_wait_value(void) {
    while (1) {
        s32 i;
        for (i = 0; i < vi_frame_record_table.count; i++) {
            if (vi_frame_record_table.states[i] == 0) {
                return vi_frame_record_table.addrs[i];
            }
        }
        g_vi_reset_halt_flag = 1;
        osRecvMesg(&l7_audio_cmd_worker_port, NULL, 1);
        g_vi_reset_halt_flag = 0;
        osYieldThread();
    }
}

void vi_rsp_ucode_set(s32 arg0, s32 arg1) {
    g_vi_rsp_ucode_ptr = arg0;
    g_vi_rsp_ucode_data_ptr = arg1;
}
