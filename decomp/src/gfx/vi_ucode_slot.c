/* Merged Pure-C TU: main/gfx/vi_ucode_slot (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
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

void vi_rsp_ucode_set(s32 ucodePtr, s32 ucodeDataPtr) {
    g_vi_rsp_ucode_ptr = ucodePtr;
    g_vi_rsp_ucode_data_ptr = ucodeDataPtr;
}
