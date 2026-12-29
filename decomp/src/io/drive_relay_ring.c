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
    F5_PTR_CELL(void) dst_addr;
} SrcItem;
typedef struct {
    u32 size;
    s32 src_addr;
    F5_PTR_CELL(void) dst_addr;
    F5_PTR_CELL(void) tail_mq;
    u8 is_tail;
    u8 pad11[3];
} DriveRelayEntry;

extern s32 drive_result_relay_ring_ptr_value;
extern s32 drive_result_relay_ring_msgq;
extern s32 g_drive_relay_ring_head_idx;
extern s32 g_drive_relay_ring_tail_idx;
extern volatile s32 async_ring_worker_busy_b;
extern s32 secondary_task_handle_w;
extern s32 secondary_task_bootstrap_msgq_buf;
extern s32 drive_max_chunk_w;
extern DriveRelayEntry drive_relay_entry_entries[256];

extern void * drive_sync_wait_result(s32);
extern s32 engine_task_yield(s32);
extern s32 osPiStartDma(void *, s32, s32, u32, void *, u32, void *);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern u8 get_drive_dma_busy_flag(void);
extern s32 engine_task_alloc(u16, u32, u8, void *);
extern s32 engine_task_start(s32);
extern void osCreateMesgQueue(void *, void *, s32);
extern s32 drive_handle_position_compute(s32);
extern s32 drive_completion_release(s32, s32, void *, s32);

void drive_result_relay_ring_daemon(void) {
    while (1) {
        drive_sync_wait_result(secondary_task_handle_w);
        async_ring_worker_busy_b = 1;
        while (g_drive_relay_ring_head_idx != g_drive_relay_ring_tail_idx) {
            DmaReq *req = (DmaReq *)&drive_relay_entry_entries[g_drive_relay_ring_head_idx];
            g_drive_relay_ring_head_idx = (g_drive_relay_ring_head_idx + 1) % 256;
            if (req->type == 0) {
                osPiStartDma(&drive_result_relay_ring_ptr_value, 1, 0, req->src, F5_PTR(void, req->dst), req->len, &drive_result_relay_ring_msgq);
                osRecvMesg(&drive_result_relay_ring_msgq, 0, 1);
                engine_task_yield(secondary_task_handle_w);
            } else {
                if (g_drive_relay_ring_head_idx == g_drive_relay_ring_tail_idx) {
                    async_ring_worker_busy_b = 0;
                }
                osSendMesg(F5_PTR(void, req->mq), F5_PTR(void, 1), 0);
            }
        }
        async_ring_worker_busy_b = 0;
    }
}

s32 src_item_ring_enqueue_batch(SrcItem *items, s32 count, void *tail_mq) {
    u8 msg[0x18];
    s32 i;
    s32 used;

    if (g_drive_relay_ring_head_idx >= g_drive_relay_ring_tail_idx) {
        used = g_drive_relay_ring_head_idx - g_drive_relay_ring_tail_idx;
    } else {
        used = g_drive_relay_ring_tail_idx - g_drive_relay_ring_head_idx;
    }
    if (used + count + 1 >= 0x100) {
        return 0;
    }
    if (get_drive_dma_busy_flag() == 2) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        drive_relay_entry_entries[g_drive_relay_ring_tail_idx].size = items->transfer_size;
        drive_relay_entry_entries[g_drive_relay_ring_tail_idx].src_addr = items->src_addr;
        F5_PTR_SET(drive_relay_entry_entries[g_drive_relay_ring_tail_idx].dst_addr, void, F5_PTR_GET(items->dst_addr, void));
        drive_relay_entry_entries[g_drive_relay_ring_tail_idx].is_tail = 0;
        g_drive_relay_ring_tail_idx = (g_drive_relay_ring_tail_idx + 1) % 256;
        items++;
    }
    drive_relay_entry_entries[g_drive_relay_ring_tail_idx].is_tail = 1;
    F5_PTR_SET(drive_relay_entry_entries[g_drive_relay_ring_tail_idx].tail_mq, void, tail_mq);
    g_drive_relay_ring_tail_idx = (g_drive_relay_ring_tail_idx + 1) % 256;

    if (get_drive_dma_busy_flag() == 0) {
        if (g_drive_relay_ring_head_idx != g_drive_relay_ring_tail_idx && async_ring_worker_busy_b == 0) {
            drive_completion_release(secondary_task_handle_w, secondary_task_handle_w, msg, 0);
        }
    }
    return 1;
}

s32 secondary_task_bootstrap(void)
{
  s32 (*daemonFn)();
  s32 taskHandle;
  long busyInit;
  s32 (*daemonEntry)();
  osCreateMesgQueue(&drive_result_relay_ring_msgq, &secondary_task_bootstrap_msgq_buf, 1);
  taskHandle = 0;
  g_drive_relay_ring_tail_idx = taskHandle;
  g_drive_relay_ring_head_idx = taskHandle;
  daemonEntry = &drive_result_relay_ring_daemon;
  daemonEntry = daemonEntry;
  daemonFn = daemonEntry;
  busyInit = taskHandle;
  async_ring_worker_busy_b = busyInit;
  taskHandle = engine_task_alloc(4, 0x200, 0x78, daemonFn);
  secondary_task_handle_w = taskHandle;
  engine_task_start(taskHandle);
  return 1;
}

s32 drive_dma_completion_release_cycle(s32 unused) {
    s32 msgBuf[6];

    (void)unused;
    if (g_drive_relay_ring_head_idx != g_drive_relay_ring_tail_idx) {
        if (async_ring_worker_busy_b == 0) {
            drive_completion_release(secondary_task_handle_w, secondary_task_handle_w, msgBuf, 0);
        }
        return 1;
    }
    return 0;
}

s32 drive_handle_position_compute_forward_thunk(s32 handle) {
    return drive_handle_position_compute(handle);
}

s32 set_drive_max_chunk_aligned16(s32 chunkSize) {
    s32 prevMaxChunk;
    s32 alignedSize;

    alignedSize = (chunkSize + 0xF) & ~0xF;
    prevMaxChunk = drive_max_chunk_w;
    if (alignedSize == 0) {
        alignedSize = 0x10;
    }
    drive_max_chunk_w = alignedSize;
    return prevMaxChunk;
}
