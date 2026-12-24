#include "f5_main_types.h"
#include "f5_main_ext_types.h"
#define DRIVE_DMA_MAX_CHUNK         0x4000
#define DRIVE_PI_MGR_PRI            0x96
#define DRIVE_DIR_HEAP_FLAGS        0x80
#define DRIVE_WORKER_STACK_SIZE     0x1000
#define DRIVE_WORKER_TASK_PRI       0x20
#define DRIVE_DCACHE_LINE_SIZE      0x10
#define DRIVE_DCACHE_LINE_MASK      0xF
#define DRIVE_DCACHE_LINE_MASK_U    0xFU
#define DRIVE_DIR_NAME_MAX_LEN      0x10
#define DRIVE_DIR_FLAG_SUBDIR       0x80
#define DRIVE_DIR_FLAG_UNCOMP_EXT   0x44
#define DRIVE_ODD_BUF_SIZE          0x10
#define DRIVE_ZLIB_CHUNK_SIZE       0x1000
#define DRIVE_ZLIB_CHUNK_SIZE_U     0x1000U
#define DRIVE_ZLIB_CHUNK_OVERFLOW_U 0x1001U
#define DRIVE_ZSTREAM_SIZE          0x38
#define DRIVE_HDR_SIZE_MASK         0x7FFFFFFF
#define DRIVE_MSGQ_ALLOC_SIZE       0x1C
#define DRIVE_MSGQ_BUF_OFFSET       0x18
#define DRIVE_SLOT_FLAG_OUT_INIT    0x0200
#define DRIVE_SLOT_FLAG_TAIL_DMA    0x0400
#define DRIVE_SLOT_FLAG_TAIL_PEND   0x0800
#define DRIVE_SLOT_FLAG_SEEK_START  0x1000
#define DRIVE_SLOT_FLAG_INFLATE     0x2000
#define DRIVE_SLOT_FLAG_ZLIB_INIT   0x4000
#define DRIVE_SLOT_FLAG_DMA_ACTIVE  0x8000
#define DRIVE_SLOT_FLAG_DMA_TAIL    (DRIVE_SLOT_FLAG_DMA_ACTIVE | DRIVE_SLOT_FLAG_TAIL_DMA)
#define DRIVE_SLOT_CLEAR_OUT_INIT   0xFDFF
#define DRIVE_SLOT_CLEAR_TAIL_DMA   0xFBFF
#define DRIVE_SLOT_CLEAR_TAIL_PEND  0xF7FF
#define DRIVE_SLOT_CLEAR_INFLATE    0xDFFF
#define DRIVE_SLOT_CLEAR_DMA_ACTIVE 0x7FFF
#define DRIVE_CMD_OP_OPEN           0x8000
#define DRIVE_CMD_OP_CLOSE          0x8001
#define DRIVE_CMD_OP_READ           0x8002
#define DRIVE_REPLY_STATUS_SYNC     0x80FF
#define DRIVE_REPLY_STATUS_ASYNC    0xFFFF

extern u32 drive_max_chunk_w;

extern MsgQ spawn_boot_asset_tasks_msgq[8];

extern s32 spawn_boot_asset_tasks_msgq_buf_first[8];

extern s32 boot_asset_task_msgq;

extern s32 spawn_boot_asset_tasks_msgq_buf_second;

extern s32 g_pi_mgr_cmd_queue;

extern s32 g_pi_mgr_cmd_buf;

extern DriveHandle drive_handle_table[16];

extern s32 boot_asset_idx;

extern s32 drive_slot_countdown_w;

extern volatile u8 g_drive_dma_busy_flag;

extern u32 drive_dir_table_base;

extern u8 boot_asset_tasks_byte_buffer[];

extern u8 g_drive_dir_table_rom_addr[];

extern u8 g_drive_blob_data_rom_addr[];

extern u32 drive_blob_data_base;

extern u32 drive_ring_handle;

extern u8 g_drive_worker_task_name[];

extern s32 rom_read_complete_sync;

extern s32 rom_read_complete_msgq_buf;

extern u32 drive_boot_tasks_table[8];

extern u32 drive_dma_slot_request_table[8];

extern u32 drive_boot_tasks_table_first[8];

extern u32 g_drive_dma_slot_rem_bytes[8];

extern u32 drive_slot_read_offsets[8];

extern u32 drive_slot_transferred_bytes[8];

extern MsgQ msg_q_table[8];

extern u8 dir_tree_entry_name_byte_buffer[];

extern signed char g_drive_task_ring_tail_idx;

extern u8 drive_dispatch_counter;

extern DriveRingSlot g_drive_task_ring_slots[];

extern s8 drive_worker_head_index;

extern s32 inst_rec_table_author_ptr_value;

extern u8 drive_free_slot_count;

extern DriveCmdRec drive_cmd_stage_records_tbl[8];

extern s32 rom_dma_request_queue;

extern s32 osSendMesg();

extern void osCreatePiManager(s32, void *, void *, s32);

extern void * heap_alloc(u32, u16);

extern void secondary_task_bootstrap(void);

extern s32 engine_task_alloc_thunk(s32, s32, s32, void (*)(void *), void *);

extern void engine_task_start(s32);

extern void osYieldThread(void);

extern s32 drive_dma_completion_release_cycle(void);

extern void name_table_entry_walk(u8 *, DriveSlot *);

extern s32 get_string_length(u8 *);

extern void dir_name_entry_walk(u8 *, u8 *);

extern u8 *str_char_search(u8 *, s32);

extern void record_name_field_copy(u8 *, u8 *, s32);

extern s32 string_compare_max_len_bound(u8 *, u8 *, s32);

extern void heap_free();

extern void c_memcpy(void *, u32, s32);

extern void inflateEnd(void *);

extern void inflateInit_(void *, void *, s32);

extern s32 inflate(void *, s32);

extern s32 queue_sync_acquire_gate(s32);

extern s32 string_compare_strlen_bound(u8 *, u8 *);

extern void *engine_task_self(void);

extern void mem_zero_dcache();

s32 drive_dma_read_slot_request(u32 slotCmdWord, u8 *pBuf, u32 byteCountWord);

void drive_dma_remainder_chunk_pump(s32 slot);

void drive_task_ring_worker_loop(s32 *pQueueWord);

s32 drive_handle_position_compute(s32 handleIdx);

void msgq_sync_init_pair(u32 queue_base);

void spawn_boot_asset_tasks(void);

s32 drive_dma_read_slot_request(u32 slotCmdWord, u8 *pBuf, u32 byteCountWord);

void drive_dma_remainder_chunk_pump(s32 slot);

s32 drive_dma_single_chunk_step(s32 slot);

DirNode *dir_tree_find_entry_by_name(s32 dirIdxWord, u8 *pNameToFind);

s32 drive_task_ring_stage_by_kind(TaskArg *taskArgPtr);

void drive_handle_slot_allocate(u32 *handleIdxOut);

s32 inst_rec_table_author_family(u8 *pStatusOutByte);

void drive_task_ring_worker_loop(s32 *pQueueWord);

s32 drive_mount_load(u8 *mountEntryName);

s32 drive_mount_release(s32 mountIdx);

extern __inline__ void *find_drive_entry(s32 *drive_idx, char *name);

s32 drive_ring_post_open(DriveReply *async_reply, s32 drive_idx, char *name, u16 flags);

void drive_ring_post_close(s32 fd);

u8 drive_ring_post_read(DriveReply *async_reply, s32 fd, s32 offset, s32 size, void *buf);

s32 drive_entry_kind_lookup(s32 driveSlotIdx, const char *entryNamePtr);

s32 drive_entry_stored_size(s32 driveSlotIdx, const char *entryNamePtr);

s32 drive_entry_size_field_select(s32 driveSlotIdxArg, const char *entryNamePtr);

void rom_block_read_wait(s32 romHandle, s32 romOffsetBytes, s32 byteCount, u32 dstAddr);

void drive_dma_slot_request_then_remainder_pump(u32 slotCmdWord, u8 *pBuf, u32 byteCountWord);

s32 drive_handle_position_compute(s32 handleIdx);

void heap_free_forward_arg_thunk(void *ptr);

u32 heap_sized_zero_alloc_with_flag_fallback(int elemCount, int elemSize);

s32 get_drive_dma_busy_flag(void);

int engine_mutex_create(void);

void msgq_sync_init_pair(u32 queue_base);



void heap_alloc_with_fallback(u32 allocSize)

{
  u32 allocPtr;
  
  allocPtr = (u32)heap_alloc(allocSize,4);
  if (allocPtr == 0) {
    heap_alloc(allocSize,8);
  }
  return;
}
