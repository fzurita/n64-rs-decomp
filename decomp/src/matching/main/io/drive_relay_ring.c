/* Merged Pure-C TU: main/io/drive_relay_ring (6 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct DmaReq {
    s32 len;
    s32 src;
    s32 dst;
    s32 mq;
    u8 type;
    u8 pad[3];
} DmaReq;
typedef struct {
    u32 transfer_size;
    s32 src_addr;
    void *dst_addr;
} SrcItem;
typedef struct {
    u32 size;
    s32 src_addr;
    void *dst_addr;
    void *tail_mq;
    u8 is_tail;
    u8 pad11[3];
} DriveRelayEntry;

extern s32 D_80102e60;
extern s32 D_80102e80;
extern s32 D_801042a0;
extern s32 D_801042a4;
extern volatile s32 D_801042a8;
extern s32 D_801042ac;
extern s32 D_80102e78;
extern s32 D_80102e44;

extern s32 drive_sync_wait_result(s32);
extern void engine_task_yield(s32);
extern s32 osPiStartDma();
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern u8 get_drive_dma_busy_flag(void);
extern s32 engine_task_alloc();
extern s32 engine_task_start();
extern s32 osCreateMesgQueue();
extern s32 drive_handle_position_compute();

void drive_result_relay_ring_daemon(void) {
    extern DmaReq D_80102ea0[];

    while (1) {
        drive_sync_wait_result(D_801042ac);
        D_801042a8 = 1;
        while (D_801042a0 != D_801042a4) {
            DmaReq *req = &D_80102ea0[D_801042a0];
            D_801042a0 = (D_801042a0 + 1) % 256;
            if (req->type == 0) {
                osPiStartDma(&D_80102e60, 1, 0, req->src, req->dst, req->len, &D_80102e80);
                osRecvMesg(&D_80102e80, 0, 1);
                engine_task_yield(D_801042ac);
            } else {
                if (D_801042a0 == D_801042a4) {
                    D_801042a8 = 0;
                }
                osSendMesg(req->mq, 1, 0);
            }
        }
        D_801042a8 = 0;
    }
}

s32 src_item_ring_enqueue_batch(SrcItem *items, s32 count, void *tail_mq) {
    extern s32 drive_completion_release(s32, s32, void *, s32);
    extern DriveRelayEntry D_80102ea0[256];

    u8 msg[0x18];
    s32 i;
    s32 used;

    if (D_801042a0 >= D_801042a4) {
        used = D_801042a0 - D_801042a4;
    } else {
        used = D_801042a4 - D_801042a0;
    }
    if (used + count + 1 >= 0x100) {
        return 0;
    }
    if (get_drive_dma_busy_flag() == 2) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        D_80102ea0[D_801042a4].size = items->transfer_size;
        D_80102ea0[D_801042a4].src_addr = items->src_addr;
        D_80102ea0[D_801042a4].dst_addr = items->dst_addr;
        D_80102ea0[D_801042a4].is_tail = 0;
        D_801042a4 = (D_801042a4 + 1) % 256;
        items++;
    }
    D_80102ea0[D_801042a4].is_tail = 1;
    D_80102ea0[D_801042a4].tail_mq = tail_mq;
    D_801042a4 = (D_801042a4 + 1) % 256;

    if (get_drive_dma_busy_flag() == 0) {
        if (D_801042a0 != D_801042a4 && D_801042a8 == 0) {
            drive_completion_release(D_801042ac, D_801042ac, msg, 0);
        }
    }
    return 1;
}

s32 secondary_task_bootstrap(void)
{
  s32 (*tmp0)();
  s32 temp_v0;
  long tmp3;
  s32 (*tmp2)();
  osCreateMesgQueue(&D_80102e80, &D_80102e78, 1);
  temp_v0 = 0;
  D_801042a4 = temp_v0;
  D_801042a0 = temp_v0;
  tmp2 = &drive_result_relay_ring_daemon;
  tmp2 = tmp2;
  tmp0 = tmp2;
  tmp3 = temp_v0;
  D_801042a8 = tmp3;
  temp_v0 = engine_task_alloc(4, 0x200, 0x78, tmp0);
  D_801042ac = temp_v0;
  engine_task_start(temp_v0);
  return 1;
}

s32 drive_dma_completion_release_cycle(void) {
    extern s32 drive_completion_release();

    s32 sp10[6];

    if (D_801042a0 != D_801042a4) {
        if (D_801042a8 == 0) {
            drive_completion_release(D_801042ac, D_801042ac, sp10, 0);
        }
        return 1;
    }
    return 0;
}

void drive_handle_position_compute_forward_thunk(void) {
    drive_handle_position_compute();
}

s32 set_drive_max_chunk_aligned16(s32 arg0) {
    s32 temp_v0;
    s32 var_a0;

    var_a0 = (arg0 + 0xF) & ~0xF;
    temp_v0 = D_80102e44;
    if (var_a0 == 0) {
        var_a0 = 0x10;
    }
    D_80102e44 = var_a0;
    return temp_v0;
}
