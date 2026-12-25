/* Merged Pure-C TU: main/io/drive_mount (32 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "f5_main_types.h"
#include "f5_main_ext_types.h"

typedef struct {
    u8 raw[0x18];
} MsgQ_u0;
typedef struct {
    u8 raw[0x18];
} MsgQ_u1;
typedef struct {
    u8 raw[0x18];
} MsgQ_u2;
typedef struct DirNode_u3 {
    u32 file_off;
    u32 uncomp_size;
    u32 stored_size;
    u8 flags;
    u8 pad_d;
    u16 size;
    u8 name[16];
} DirNode_u3;
typedef struct DriveSlot_u3 {
    u8 f0[0x20];
    u8 f20[0x20];
    DirNode_u3 *image_buf;
    u32 blob_base;
    s32 node_count;
    u16 read_inhibit;
    u8 active;
    u8 pad4f;
} DriveSlot_u3;
typedef struct {
    u8 pad0;
    u8 kind;
} TaskArg_u4;
typedef struct {
    u8 kind;
    u8 active;
    u16 seq;
    TaskArg_u4 *req;
    u16 flags;
    u8 padA[0x3E];
    u32 buf48;
    u8 pad4c[0x28];
} DriveRingSlot_u4;
typedef struct {
    u8 active;
    u8 pad1[3];
    u32 file;
    u32 f8;
    u16 flags;
    u16 pad_e;
    u32 slot_idx;
    u32 f14;
} DriveHandle_u5;
typedef struct {
    u8 pad0[0x18];
    u32 entry;
    u32 drive_idx;
    u16 flags;
} DriveRingReq_u5;
typedef struct {
    u8 pad0[4];
    DriveRingReq_u5 *req;
    u8 pad8[0x6C];
} DriveRingSlot_u5;
typedef struct {
    u32 file_off;
    u32 f04;
    s32 stored_size;
    u8 flags;
} DriveFile_u6;
typedef struct {
    u32 f00;
    DriveFile_u6 *file;
    u32 f08;
    u32 f0C;
    s32 slot_idx;
    s32 f14;
} DriveHandle_u6;
typedef struct {
    u8 pad00[0x44];
    u32 blob_base;
    u32 f48;
    u16 read_inhibit;
    u16 pad4E;
} DriveSlot_u6;
typedef struct {
    s32 handle_idx;
    u32 arg_word;
    u32 len;
    u8 *buf;
} DriveReqPart_u6;
typedef struct {
    u8 pad00[0x18];
    DriveReqPart_u6 part;
} DriveRingReq_u6;
typedef struct {
    u32 f00;
    DriveRingReq_u6 *req;
    u16 flags;
    u16 pad0A;
    s32 dma_slot;
    u8 *next_in;
    u32 avail_in;
    u32 total_in;
    u8 *next_out;
    u32 avail_out;
    u32 total_out;
    void *msg;
    void *state;
    void *zalloc;
    void *zfree;
    void *z_opaque;
    s32 data_type;
    u32 adler;
    u32 reserved;
    void *buf48;
    u32 f4C;
    u32 rom_pos;
    s32 dma_off;
    u32 dma_rem;
    u32 last_dma;
    u32 out_pos;
    u32 chunk_len;
    u32 prev_total_out;
    u32 out_rem;
    u8 odd_flag;
    u8 pad71[3];
} DriveRingSlot_u6;
typedef struct {
    u8 pad0[0xC];
    s32 result;
} DriveReply_u7;
typedef struct {
    u8 pad0[0x10];
    DriveReply_u7 *reply;
    s32 task;
    s32 handle_idx;
} DriveRingReq_u7;
typedef struct {
    u8 kind;
    u8 active;
    u16 seq;
    DriveRingReq_u7 *req;
    u8 pad8[0x40];
    void *buf48;
    u8 pad4c[0x28];
} DriveRingSlot_u7;
typedef struct {
    u8 active;
    u8 pad1[0x17];
} DriveHandle_u7;
typedef struct OSMesgQueue { u8 pad[0x18]; } OSMesgQueue;
typedef struct DriveSlot_u8 { u8 pad[0x4E]; u8 active; u8 pad4f; } DriveSlot_u8;
typedef struct FileHandle { u8 active; u8 pad[0x17]; } FileHandle;
typedef struct SysCfg { u8 pad[0x31]; u8 flag31; } SysCfg;
typedef struct {
    u8 name[0x18];
    s32 entry_state;
    u32 blob_off;
} DriveDirEntry_u9;
typedef struct {
    u8 f0[0x20];
    u8 f20[0x20];
    void *image_buf;
    u32 blob_base;
    u32 node_count;
    u16 read_inhibit;
    u8 active;
    u8 pad4f;
} DriveSlot_u9;
typedef struct DriveSlot_u10 {
    u8 pad0[0x40];
    void *buf;
    u8 pad44[0xA];
    u8 active;
    u8 pad4f;
} DriveSlot_u10;
typedef struct FileHandle_u10 {
    u8 active;
    u8 pad1[0xF];
    u32 drive;
    s32 f14;
} FileHandle_u10;
typedef struct {
    u8 pad0[0x4E];
    u8 active;
    u8 pad4f;
} DriveSlot_u11;
typedef struct {
    u16 op;
    u8 pad2[0xE];
    void *reply;
    s32 task;
    void *entry;
    s32 drive_idx;
    u16 flags;
    u16 pad22;
    u32 pad24;
} ResMsg;
typedef struct {
    u16 status;
    u16 pad2;
    u32 pad4;
    u32 pad8;
    s32 result;
    u32 pad10;
} DriveReply_u11;
typedef struct ResMsg_u12
{
  u16 type;
  u8 pad2[0xE];
  u16 *reply;
  s32 task;
  s32 handle;
  u8 pad1c[0xC];
} ResMsg_u12;
typedef struct {
    u32 file_off;
    u32 uncomp_size;
    u32 stored_size;
    u8 flags;
} DirNode_u13;
typedef struct {
    u8 pad0[0x4C];
    u16 read_inhibit;
    u8 active;
    u8 pad4f;
} DriveSlot_u13;
typedef struct ResMsg_u14 {
    u16 type;
    u8 pad2[0xE];
    u16 *reply;
    s32 task;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
} ResMsg_u14;
typedef struct DriveSlot_u19 {
    u8 pad0[0x20];
    u8 name[0x30];
} DriveSlot_u19;
typedef struct {
    u8 pad0[0x4E];
    u8 active;
    u8 pad4F;
} Slot80;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 unkC;
} ResEntry;
typedef struct ElemA {
    s32 f0;
    s32 *f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
} ElemA;
typedef struct ElemB {
    u8 pad0[0x44];
    s32 f44;
    u8 pad48[0x8];
} ElemB;

extern s32 boot_asset_task_msgq;
extern s32 boot_asset_idx;
extern s32 drive_slot_countdown_w;
extern u8 *drive_boot_tasks_table[8];
extern u32 drive_dma_slot_request_table[8];
extern u32 drive_boot_tasks_table_first[8];
extern u32 drive_slot_read_offsets[8];
extern u32 g_drive_dma_slot_rem_bytes[8];
extern u32 drive_slot_transferred_bytes[8];
extern volatile u8 g_drive_dma_busy_flag;
extern u8 dir_tree_entry_name_byte_buffer[];
extern s32 drive_cmd_slot_index_w;
extern SysCfg *mode_starter_fptr_pp;
extern s32 g_pi_mgr_cmd_buf;
extern s32 g_pi_mgr_cmd_queue;
extern s32 spawn_boot_asset_tasks_msgq_buf_first[8];
extern s32 spawn_boot_asset_tasks_msgq_buf_second;
extern s32 g_drive_cache_arena_size;
extern s32 g_drive_cache_arena_capacity;
extern u8 g_drive_dir_table_rom_addr[];
extern u8 g_drive_blob_data_rom_addr[];
extern u8 boot_asset_tasks_byte_buffer[];
extern s32 drive_ring_handle;
extern u8 g_drive_worker_task_name[];
extern s32 rom_read_complete_sync;
extern s32 rom_read_complete_msgq_buf;
extern s32 g_drive_task_ring_tail_idx;
extern s32 drive_dispatch_counter;
extern s32 drive_worker_head_index;
extern const char inst_rec_table_author_ptr_value[];
extern s32 drive_free_slot_count;
extern s32 rom_dma_request_queue;

extern s32 osRecvMesg(void *, void *, s32);
extern void osWritebackDCache(void *, u32);
extern s32 osPiStartDma(void *, s32, s32, u32, void *, u32, void *);
extern u8 drive_dma_completion_release_cycle(s32);
extern void engine_task_yield(s32);
extern void osYieldThread(void);
extern void osInvalDCache(void *, u32);
extern s32 strlen(u8 *);
extern void dir_name_entry_walk(u8 *, u8 *);
extern u8 *strchr(u8 *, s32);
extern void record_name_field_copy(u8 *, u8 *, s32);
extern s32 string_compare_max_len_bound(u8 *, u8 *, s32);
extern void inflateEnd(void *);
extern s32 inflate(void *, s32);
extern void memcpy(void *, void *, u32);
extern void *queue_sync_acquire_gate(s32);
extern s32 gsys_InitArena(void *, s32);
extern void secondary_task_bootstrap(void);
extern s32 engine_task_alloc(s32, s32, s32, void *);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osCreatePiManager(s32, void *, void *, s32);
extern s32 string_compare_strlen_bound(u8 *, u8 *);
extern u8 gsys_GetMsgResult(u16 *);
extern s32 engine_task_destroy();
extern void * heap_alloc(u32, u16);
extern s32 engine_task_alloc_thunk(s32, s32, s32, void (*)(void *), void *);
extern s32 engine_task_start(s32);
extern void name_table_entry_walk(u8 *, DriveSlot *);
extern s32 get_string_length(u8 *);
extern u8 *str_char_search(u8 *, s32);
extern void heap_free();
extern void c_memcpy(void *, u32, s32);
extern void *engine_task_self(void);
extern void mem_zero_dcache();
s32 drive_dma_read_slot_request(u32 slotCmdWord, u8 *pBuf, u32 byteCountWord);
void drive_dma_remainder_chunk_pump(s32 slot);
void drive_task_ring_worker_loop(s32 *pQueueWord);
s32 drive_handle_position_compute(s32 handleIdx);
void msgq_sync_init_pair(u32 queue_base);
u8 spawn_boot_asset_tasks(s32 arg0);
u8 drive_dma_single_chunk_step(s32 slot);
DirNode_u3 *dir_tree_find_entry_by_name(s32 dirIdx, u8 *name, s32 unused);
s32 drive_task_ring_stage_by_kind(TaskArg_u4 *arg0);
s32 drive_handle_slot_allocate(s32 *arg0);
s32 inst_rec_table_author_family(s8 *pStatus);
s32 drive_mount_load(u8 *mountEntryName);
s32 drive_mount_release(s32 mountIdx);
extern __inline__ void *find_drive_entry(s32 *drive_idx, char *name);
s32 drive_ring_post_open(s32 arg0, DriveReply_u11 *arg1, s32 arg2, u8 *arg3, u16 arg4);
void drive_ring_post_close(s32 fd);
s32 drive_ring_post_read(s32 arg0, u16 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 drive_entry_kind_lookup(u32 arg0, u32 arg1);
u32 drive_entry_stored_size(s32 drive_idx, u8 *name);
s32 drive_entry_size_field_select(u32 arg0, u32 arg1);
void rom_block_read_wait(s32 romHandle, s32 romOffsetBytes, s32 byteCount, u32 dstAddr);
void drive_dma_slot_request_then_remainder_pump(u32 slotCmdWord, u8 *pBuf, u32 byteCountWord);
void heap_free_forward_arg_thunk(s32 arg0);
void *heap_sized_zero_alloc_with_flag_fallback(s32 arg0, s32 arg1);
u8 get_drive_dma_busy_flag(void);
int engine_mutex_create(void);
extern void mem_fill_byte_fast(void *, s32, s32);
extern s32 engine_task_set_priority();

static __inline__ u32 min_u32(u32 a, u32 b) {
    if (a < b) {
        return a;
    }
    return b;
}

s32 drive_dma_read_slot_request(u32 rom_addr, u8 *buf, u32 len) {
    extern s32 osSendMesg(void *, void *, s32);
    extern MsgQ_u0 msg_q_table[8];
    extern MsgQ_u0 spawn_boot_asset_tasks_msgq[8];
    extern u32 drive_max_chunk_w;

    s32 slot;
    u32 chunk;

    osRecvMesg(&boot_asset_task_msgq, NULL, 1);
    slot = boot_asset_idx;
    boot_asset_idx = (slot + 1) % 8;
    drive_boot_tasks_table[slot] = buf;
    drive_dma_slot_request_table[slot] = len;
    drive_boot_tasks_table_first[slot] = rom_addr;
    g_drive_dma_slot_rem_bytes[slot] = len;
    drive_slot_read_offsets[slot] = 0;
    if (len <= drive_max_chunk_w) {
        chunk = len;
    } else {
        chunk = drive_max_chunk_w;
    }
    drive_slot_transferred_bytes[slot] = chunk;
    while (drive_dma_completion_release_cycle(0) == 1) {
        engine_task_yield(drive_ring_handle);
    }
    g_drive_dma_busy_flag = 0;
    osWritebackDCache(buf, chunk);
    osPiStartDma(&msg_q_table[slot], 0, 0, rom_addr, buf, chunk, &spawn_boot_asset_tasks_msgq[slot]);
    g_drive_dma_busy_flag = 1;
    drive_slot_countdown_w--;
    osSendMesg(&boot_asset_task_msgq, (void *)1, 1);
    return slot;
}

void drive_dma_remainder_chunk_pump(s32 slot) {
    extern MsgQ_u1 msg_q_table[8];
    extern MsgQ_u1 spawn_boot_asset_tasks_msgq[8];
    extern u32 drive_max_chunk_w;

    do {
        u32 chunk;
        u8 *dst;
        u32 src;

        osRecvMesg(&spawn_boot_asset_tasks_msgq[slot], NULL, 1);
        osYieldThread();
        osInvalDCache(drive_boot_tasks_table[slot] + drive_slot_read_offsets[slot], drive_slot_transferred_bytes[slot]);
        g_drive_dma_slot_rem_bytes[slot] -= drive_slot_transferred_bytes[slot];
        drive_slot_read_offsets[slot] += drive_slot_transferred_bytes[slot];
        g_drive_dma_busy_flag = 0;
        if (g_drive_dma_slot_rem_bytes[slot] == 0) {
            break;
        }
        if (g_drive_dma_slot_rem_bytes[slot] <= drive_max_chunk_w) {
            chunk = g_drive_dma_slot_rem_bytes[slot];
        } else {
            chunk = drive_max_chunk_w;
        }
        drive_slot_transferred_bytes[slot] = chunk;
        dst = drive_boot_tasks_table[slot] + drive_slot_read_offsets[slot];
        src = drive_boot_tasks_table_first[slot] + drive_slot_read_offsets[slot];
        while (drive_dma_completion_release_cycle(0) == 1) {
            engine_task_yield(drive_ring_handle);
        }
        osWritebackDCache(dst, chunk);
        osPiStartDma(&msg_q_table[slot], 0, 0, src, dst, chunk, &spawn_boot_asset_tasks_msgq[slot]);
        g_drive_dma_busy_flag = 1;
    } while (g_drive_dma_slot_rem_bytes[slot] != 0);
    drive_slot_countdown_w++;
    drive_dma_completion_release_cycle(1);
}

u8 drive_dma_single_chunk_step(s32 slot) {
    extern MsgQ_u2 msg_q_table[8];
    extern MsgQ_u2 spawn_boot_asset_tasks_msgq[8];
    extern u32 drive_max_chunk_w;

    if (osRecvMesg(&spawn_boot_asset_tasks_msgq[slot], NULL, 1) != -1) {
        osYieldThread();
        osInvalDCache(drive_boot_tasks_table[slot] + drive_slot_read_offsets[slot], drive_slot_transferred_bytes[slot]);
        g_drive_dma_slot_rem_bytes[slot] -= drive_slot_transferred_bytes[slot];
        drive_slot_read_offsets[slot] += drive_slot_transferred_bytes[slot];
        g_drive_dma_busy_flag = 0;
        if (g_drive_dma_slot_rem_bytes[slot] != 0) {
            u32 chunk;
            u8 *dst;
            u32 src;
            if (g_drive_dma_slot_rem_bytes[slot] <= drive_max_chunk_w) {
                chunk = g_drive_dma_slot_rem_bytes[slot];
            } else {
                chunk = drive_max_chunk_w;
            }
            drive_slot_transferred_bytes[slot] = chunk;
            dst = drive_boot_tasks_table[slot] + drive_slot_read_offsets[slot];
            src = drive_boot_tasks_table_first[slot] + drive_slot_read_offsets[slot];
            while (drive_dma_completion_release_cycle(0) == 1) {
                engine_task_yield(drive_ring_handle);
            }
            osWritebackDCache(dst, chunk);
            osPiStartDma(&msg_q_table[slot], 0, 0, src, dst, chunk, &spawn_boot_asset_tasks_msgq[slot]);
            g_drive_dma_busy_flag = 1;
            return 0;
        }
        drive_slot_countdown_w++;
        drive_dma_completion_release_cycle(1);
        return 1;
    }
    return 0;
}

DirNode_u3 *dir_tree_find_entry_by_name(s32 dirIdx, u8 *name, s32 unused) {
    extern DriveSlot_u3 drive_slot_entries[4];

    u8 buf[256];
    u8 part[24];
    DirNode_u3 *dir;
    s32 rem;
    u8 *cur;
    u8 *slash;

    name_table_entry_walk(buf, drive_slot_entries[dirIdx].f20);
    if (buf[0] != 0 && buf[strlen(buf) - 1] != '/') {
        dir_name_entry_walk(buf, dir_tree_entry_name_byte_buffer);
    }
    dir_name_entry_walk(buf, name);
    dir_name_entry_walk(buf, dir_tree_entry_name_byte_buffer);

    dir = drive_slot_entries[dirIdx].image_buf;
    rem = drive_slot_entries[dirIdx].node_count;
    cur = buf;
    slash = strchr(cur, '/');
    record_name_field_copy(part, cur, slash - cur);
    part[slash - cur] = 0;
    cur = slash + 1;

    do {
        if (string_compare_max_len_bound(part, dir->name, 16) != 0) {
            if (dir->flags & 0x80) {
                u32 skip = dir->size >> 5;
                dir += skip;
                rem -= skip;
            } else {
                dir++;
                rem--;
            }
        } else {
            if (dir->flags & 0x80) {
                rem = dir->size >> 5;
                slash = strchr(cur, '/');
                dir++;
                record_name_field_copy(part, cur, slash - cur);
                part[slash - cur] = 0;
                cur = slash + 1;
                rem--;
            } else {
                return dir;
            }
        }
    } while (rem > 0);
    return NULL;
}

s32 drive_task_ring_stage_by_kind(TaskArg_u4 *arg0) {
    extern DriveRingSlot_u4 g_drive_task_ring_slots[8];

    s32 idx = g_drive_task_ring_tail_idx;

    g_drive_task_ring_tail_idx = (g_drive_task_ring_tail_idx + 1) % 8;
    drive_dispatch_counter--;
    g_drive_task_ring_slots[idx].seq = 0;
    g_drive_task_ring_slots[idx].req = arg0;
    g_drive_task_ring_slots[idx].active = 1;
    switch (arg0->kind) {
    case 0:
        g_drive_task_ring_slots[idx].kind = 0;
        break;
    case 1:
        g_drive_task_ring_slots[idx].kind = 1;
        break;
    case 2:
        g_drive_task_ring_slots[idx].kind = 2;
        g_drive_task_ring_slots[idx].flags = 0;
        g_drive_task_ring_slots[idx].buf48 = 0;
        break;
    }
    return 1;
}

s32 drive_handle_slot_allocate(s32 *arg0) {
    extern DriveHandle_u5 drive_handle_table[16];
    extern DriveRingSlot_u5 g_drive_task_ring_slots[8];

    s32 i;
    for (i = 0; i < 16; i++) {
        if (drive_handle_table[i].active == 0) {
            break;
        }
    }
    if (drive_handle_table[i].active == 0) {
        drive_handle_table[i].active = 1;
        drive_handle_table[i].file = g_drive_task_ring_slots[drive_worker_head_index].req->entry;
        drive_handle_table[i].flags = g_drive_task_ring_slots[drive_worker_head_index].req->flags;
        drive_handle_table[i].f8 = 0;
        drive_handle_table[i].slot_idx = g_drive_task_ring_slots[drive_worker_head_index].req->drive_idx;
        drive_handle_table[i].f14 = 0;
        *arg0 = i;
    }
    return 1;
}

s32 inst_rec_table_author_family(s8 *pStatus) {
    extern void inflateInit_(void *, const char *, s32);
    extern DriveSlot_u6 drive_slot_entries[];
    extern DriveHandle_u6 drive_handle_table[];
    extern DriveRingSlot_u6 g_drive_task_ring_slots[];

    DriveRingReq_u6 *req = g_drive_task_ring_slots[drive_worker_head_index].req;
    DriveReqPart_u6 *req_part = &req->part;
    DriveHandle_u6 *handle = &drive_handle_table[req->part.handle_idx];
    DriveRingSlot_u6 *slot = &g_drive_task_ring_slots[drive_worker_head_index];
    *pStatus = 0;
    if (handle->f14 != 0) return 0;

    if (handle->file->stored_size == -1 || (handle->file->flags & 4)) {
        if (drive_slot_entries[handle->slot_idx].read_inhibit != 0) {
            return 0;
        }
        if (slot->flags & 0x8000) {
            if (drive_dma_single_chunk_step(slot->dma_slot) == 1) {
                if (slot->odd_flag == 0) {
                    return 1;
                }
                if (slot->flags & 0x0400) {
                    memcpy(req_part->buf, slot->buf48, 1);
                    heap_free(slot->buf48);
                    slot->buf48 = NULL;
                    return 1;
                }
                slot->flags = (slot->flags & 0x7FFF) | 0x0800;
                return 0;
            }
            return 0;
        }
        if (slot->flags & 0x0800) {
            slot->buf48 = heap_alloc(0x10, 9);
            slot->flags |= 0x8400;
            req_part->arg_word += req_part->len - 1;
            req_part->buf += req_part->len - 1;
            slot->dma_slot = drive_dma_read_slot_request(
                drive_slot_entries[handle->slot_idx].blob_base + handle->file->file_off + req_part->arg_word,
                slot->buf48, 8);
        } else {
            slot->odd_flag = req_part->len & 1;
            if (req_part->len == 1) {
                slot->buf48 = heap_alloc(0x10, 9);
                slot->flags |= 0x8400;
                slot->dma_slot = drive_dma_read_slot_request(
                    drive_slot_entries[handle->slot_idx].blob_base + handle->file->file_off + req_part->arg_word,
                    slot->buf48, 8);
            } else {
                slot->flags |= 0x8000;
                slot->dma_slot = drive_dma_read_slot_request(
                    drive_slot_entries[handle->slot_idx].blob_base + handle->file->file_off + req_part->arg_word,
                    req_part->buf, req_part->len - slot->odd_flag);
            }
        }
        return 0;
    }

    if (drive_slot_entries[handle->slot_idx].read_inhibit != 0) {
        return 0;
    }

    if (!(slot->flags & 0x4000)) {
        s32 odd;
        slot->flags |= 0x4000;
        slot->buf48 = heap_alloc(0x1000, 9);
        slot->rom_pos = drive_slot_entries[handle->slot_idx].blob_base + handle->file->file_off;
        slot->dma_off = 0;
        odd = handle->file->stored_size & 1;
        slot->odd_flag = odd;
        slot->dma_rem = (((u32)(handle->file->stored_size + 1)) >> 1) * 2;
        slot->last_dma = 0;
        slot->out_pos = 0;
        slot->prev_total_out = 0;
        slot->out_rem = slot->req->part.len;
        if (req_part->arg_word != 0) {
            slot->flags |= 0x1000;
        } else {
            slot->flags |= 0x0200;
        }
        slot->zalloc = NULL;
        slot->zfree = NULL;
        slot->z_opaque = NULL;
        inflateInit_(&slot->next_in, inst_rec_table_author_ptr_value, 0x38);
    }

    if (slot->flags & 0x2000) {
        DriveRingReq_u6 *r2 = slot->req;
        u32 out_pos = slot->out_pos;
        u32 target = r2->part.arg_word;
        u32 req_len = r2->part.len;
        if (out_pos < target) {
            s32 ok;
            if (!(slot->flags & 0x0800)) {
u32 diff = target - out_pos; u32 rem; if (diff > req_len) rem = req_len; else rem = diff; slot->chunk_len = rem; if (rem >= 0x1001U) slot->chunk_len = 0x1000U;
                slot->next_out = slot->req->part.buf;
                slot->avail_out = slot->chunk_len;
            } else {
                slot->flags &= 0xF7FF;
            }
            if (slot->flags & 0x0400) {
                slot->flags &= 0xFBFF;
                slot->next_out = slot->req->part.buf;
                slot->avail_out = slot->chunk_len;
            }
            ok = (u32)inflate(&slot->next_in, 1) < 2U;
            slot->out_pos += slot->total_out - slot->prev_total_out;
            slot->prev_total_out = slot->total_out;
            if (ok) {
                if (slot->avail_in == 0) {
                    if (slot->avail_out != 0) {
                        slot->flags |= 0x0800;
                    }
                    slot->flags &= 0xDFFF;
                }
                if (slot->avail_out == 0) {
                    slot->next_out = slot->req->part.buf;
                    slot->avail_out = slot->chunk_len;
                }
                if (slot->out_pos >= target) {
                    slot->flags |= 0x0200;
                }
                return 0;
            }
        } else {
            s32 zret;
            if (slot->flags & 0x0200) {
                slot->flags &= 0xFDFF;
                slot->next_out = slot->req->part.buf;
            }
            if (slot->avail_out == 0) {
                u32 rem = slot->out_rem;
                if (rem >= 0x1001U) {
                    rem = 0x1000U;
                }
                slot->avail_out = rem;
            }
            zret = inflate(&slot->next_in, 1);
            slot->out_rem -= slot->total_out - slot->prev_total_out;
            slot->out_pos += slot->total_out - slot->prev_total_out;
            slot->prev_total_out = slot->total_out;
            if ((u32)zret < 2U) {
                if (slot->avail_in == 0) {
                    slot->flags &= 0xDFFF;
                }
                if (zret != 0) {
                    inflateEnd(&slot->next_in);
                    return 1;
                }
                return 0;
            }
        }
    }

    if (!(slot->flags & 0x8000)) {
        u32 rem = slot->dma_rem;
        slot->flags |= 0x8000;
        if (rem >= 0x1000U) {
            slot->last_dma = 0x1000U;
        } else {
            slot->last_dma = rem;
        }
        slot->dma_slot = drive_dma_read_slot_request(slot->rom_pos + slot->dma_off, slot->buf48, slot->last_dma);
        slot->dma_rem -= slot->last_dma;
        if (slot->dma_rem == 0 && slot->odd_flag != 0) {
            slot->last_dma -= 1;
        }
        slot->dma_off += slot->last_dma;
        slot->next_in = (u8 *)slot->buf48;
        slot->avail_in = slot->last_dma;
    } else if (drive_dma_single_chunk_step(slot->dma_slot) == 1) {
        slot->flags = (slot->flags & 0x7FFF) | 0x2000;
    }
    return 0;
}

void drive_task_ring_worker_loop(s32 *arg0) {
    extern void *drive_sync_wait_result(s32);
    extern s32 drive_completion_release(s32, s32, DriveReply_u7 *, s32);
    extern DriveRingSlot_u7 g_drive_task_ring_slots[8];
    extern DriveHandle_u7 drive_handle_table[16];

    s32 i;
    u8 busy;
    s32 done;
    s32 open_handle;
    u8 read_status;

    for (i = 7; i >= 0; i--) {
        g_drive_task_ring_slots[i].active = 0;
    }
    busy = 0;
    g_drive_task_ring_tail_idx = 0;
    drive_cmd_slot_index_w = 0;
    drive_free_slot_count = 8;
    drive_dispatch_counter = 8;
    drive_worker_head_index = 0;

    while (1) {
        if (!busy) {
            busy = 1;
            drive_task_ring_stage_by_kind(drive_sync_wait_result(*arg0));
        } else {
            void *msg = queue_sync_acquire_gate(*arg0);
            if (msg != 0) {
                drive_task_ring_stage_by_kind(msg);
                busy = 1;
            }
            {
                DriveRingSlot_u7 *slot = &g_drive_task_ring_slots[drive_worker_head_index];
                if (slot->active == 1) {
                    switch (slot->kind) {
                    case 0:
                        done = drive_handle_slot_allocate(&open_handle);
                        if ((u8)done == 1) {
                            slot->req->reply->result = open_handle;
                        }
                        break;
                    case 1:
                        done = 1;
                        drive_handle_table[slot->req->handle_idx].active = 0;
                        break;
                    case 2:
                        done = inst_rec_table_author_family(&read_status);
                        if ((u8)done == 1) {
                            heap_free(slot->buf48);
                            slot->req->reply->result = read_status;
                        }
                        break;
                    }
                    if ((u8)done == 1) {
                        drive_completion_release(drive_ring_handle, slot->req->task, slot->req->reply, 1);
                        g_drive_task_ring_slots[drive_worker_head_index].active = 0;
                        drive_worker_head_index = (drive_worker_head_index + 1) % 8;
                        drive_free_slot_count++;
                        drive_dispatch_counter++;
                    }
                    if (g_drive_task_ring_slots[drive_worker_head_index].active == 0) {
                        busy = 0;
                    }
                }
            }
            engine_task_yield(drive_ring_handle);
        }
    }
}

u8 spawn_boot_asset_tasks(s32 arg0) {
    extern void osSendMesg(void *, s32, s32);
    extern OSMesgQueue spawn_boot_asset_tasks_msgq[8];
    extern void *drive_dir_table_base;
    extern DriveSlot_u8 drive_slot_entries[4];
    extern FileHandle drive_handle_table[16];
    extern u32 drive_dir_entry_count;
    extern s32 drive_blob_data_base;
    extern void *g_drive_cache_arena_base;
    extern s32 drive_max_chunk_w;

    u32 i;
    drive_max_chunk_w = 0x4000;
    for (i = 0; (s32)i < 8; i++) {
        osCreateMesgQueue(&spawn_boot_asset_tasks_msgq[i], &spawn_boot_asset_tasks_msgq_buf_first[i], 1);
    }
    osCreateMesgQueue(&boot_asset_task_msgq, &spawn_boot_asset_tasks_msgq_buf_second, 1);
    osSendMesg(&boot_asset_task_msgq, 1, 0);
    osCreatePiManager(0x96, &g_pi_mgr_cmd_queue, &g_pi_mgr_cmd_buf, 8);
    for (i = 3; (s32)i >= 0; i--) {
        drive_slot_entries[i].active = 0;
    }
    for (i = 15; (s32)i >= 0; i--) {
        drive_handle_table[i].active = 0;
    }
    if (mode_starter_fptr_pp->flag31 != 0) {
        g_drive_cache_arena_capacity = arg0;
        g_drive_cache_arena_size = arg0;
        if (arg0 != 0) {
            g_drive_cache_arena_base = heap_alloc(arg0, 0x81);
        }
    } else {
        g_drive_cache_arena_capacity = 0;
        g_drive_cache_arena_size = 0;
        g_drive_cache_arena_base = NULL;
    }
    gsys_InitArena(g_drive_cache_arena_base, g_drive_cache_arena_size);
    i = (u32)boot_asset_tasks_byte_buffer;
    boot_asset_idx = 0;
    drive_slot_countdown_w = 8;
    g_drive_dma_busy_flag = 0;
    drive_dir_entry_count = i >> 5;
    drive_dir_table_base = heap_alloc(i, 0x81);
    drive_dma_remainder_chunk_pump(drive_dma_read_slot_request(g_drive_dir_table_rom_addr, drive_dir_table_base, i));
    drive_blob_data_base = (s32)g_drive_blob_data_rom_addr;
    secondary_task_bootstrap();
    drive_ring_handle = engine_task_alloc(8, 0x2000, 0x20, &drive_task_ring_worker_loop);
    return engine_task_start(drive_ring_handle);
}

s32 drive_mount_load(u8 *arg0) {
    extern s32 drive_dir_entry_count;
    extern DriveDirEntry_u9 *drive_dir_table_base;
    extern DriveSlot_u9 drive_slot_entries[4];
    extern u32 drive_blob_data_base;

    s32 i;
    s32 slot;
    u32 off;
    u32 *hdr;
    u32 d_off;
    u32 d_sz;
    void *buf;
    s32 req;
    u32 base;
    DriveSlot_u9 *ds;

    for (i = 0; i < drive_dir_entry_count; i++) {
        if (string_compare_strlen_bound(drive_dir_table_base[i].name, arg0) == 0) {
            break;
        }
    }
    off = drive_dir_table_base[i].blob_off;
    for (slot = 0; slot < 4; slot++) {
        if (drive_slot_entries[slot].active == 0) {
            break;
        }
    }
    hdr = (u32 *)heap_alloc(8, 9);
    ds = &drive_slot_entries[slot];
    if (drive_dir_table_base[i].entry_state == 0) {
        req = drive_dma_read_slot_request(drive_blob_data_base + off, hdr, 8);
        drive_dma_remainder_chunk_pump(req);
        d_off = hdr[0];
        d_sz = hdr[1] & 0x7FFFFFFF;
        heap_free(hdr);
        ds->image_buf = heap_alloc(d_sz, 9);
        ds->active = 1;
        ds->blob_base = drive_blob_data_base + off;
        ds->f0[0] = 0;
        ds->f20[0] = 0;
        ds->node_count = d_sz >> 5;
        ds->read_inhibit = 0;
        req = drive_dma_read_slot_request(drive_blob_data_base + off + d_off, ds->image_buf, d_sz);
        drive_dma_remainder_chunk_pump(req);
    }
    return slot;
}

s32 drive_mount_release(s32 arg0) {
    extern DriveSlot_u10 drive_slot_entries[4];
    extern FileHandle_u10 drive_handle_table[16];

    u32 j;
    if (arg0 == -1) {
        u32 i;
        for (i = 0; i < 4; i++) {
            if (drive_slot_entries[i].active == 1) {
                for (j = 0; j < 16; j++) {
                    if (drive_handle_table[j].active == 1 && drive_handle_table[j].drive == i) {
                        drive_handle_table[j].active = 0;
                    }
                }
                heap_free(drive_slot_entries[i].buf);
                drive_slot_entries[i].active = 0;
            }
        }
    } else {
        DriveSlot_u10 *m = &drive_slot_entries[arg0];
        for (j = 0; j < 16; j++) {
            if (drive_handle_table[j].active == 1 && drive_handle_table[j].drive == (u32)arg0) {
                drive_handle_table[j].active = 0;
            }
        }
        heap_free(m->buf);
        m->active = 0;
    }
    return 1;
}

static __inline__ void *find_drive_entry_u11(s32 *drive_idx, u8 *name) {
    extern DriveSlot_u11 drive_slot_entries[4];

    if (*drive_idx == -1) {
        u32 i;
        for (i = 0; i < 4; i++) {
            if (drive_slot_entries[i].active) {
                void *ent = dir_tree_find_entry_by_name(i, name, 0);
                if (ent != NULL) {
                    *drive_idx = i;
                    return ent;
                }
            }
        }
        return NULL;
    }
    return dir_tree_find_entry_by_name(*drive_idx, name, 0);
}

s32 drive_ring_post_open(s32 arg0, DriveReply_u11 *arg1, s32 arg2, u8 *arg3, u16 arg4) {
    extern DriveReply_u11 *drive_sync_wait_result(s32);
    extern s32 drive_completion_release(s32, s32, ResMsg *, s32);
    extern s32 gsys_PutbackMsg(s32, DriveReply_u11 *);
    extern ResMsg drive_cmd_stage_records_tbl[];

    DriveReply_u11 reply;
    void *ent;
    s32 idx;
    DriveReply_u11 *recv;

    ent = find_drive_entry_u11(&arg2, arg3);
    if (ent == NULL) {
        return 0;
    }
    idx = drive_cmd_slot_index_w;
    drive_cmd_slot_index_w = (drive_cmd_slot_index_w + 1) % 8;
    drive_free_slot_count--;
    (&drive_cmd_stage_records_tbl[idx])->op = 0x8000;
    (&drive_cmd_stage_records_tbl[idx])->task = arg0;
    (&drive_cmd_stage_records_tbl[idx])->entry = ent;
    (&drive_cmd_stage_records_tbl[idx])->flags = arg4;
    (&drive_cmd_stage_records_tbl[idx])->drive_idx = arg2;
    if (arg1 == NULL) {
        (&drive_cmd_stage_records_tbl[idx])->reply = &reply;
        reply.status = 0x80FF;
        drive_completion_release(arg0, drive_ring_handle, &drive_cmd_stage_records_tbl[idx], 1);
        do {
            recv = drive_sync_wait_result(arg0);
            if (recv->status == 0x80FF) {
                break;
            }
            gsys_PutbackMsg(arg0, recv);
        } while (recv->status != 0x80FF);
        return recv->result;
    }
    arg1->status = 0xFFFF;
    (&drive_cmd_stage_records_tbl[idx])->reply = arg1;
    drive_completion_release(arg0, drive_ring_handle, &drive_cmd_stage_records_tbl[idx], 1);
    return -1;
}

s32 gsys_UnloadResource(s32 arg0, s32 arg1)
{
    extern u16 *drive_sync_wait_result(s32);
    extern s32 drive_completion_release(s32, s32, ResMsg_u12 *, s32);
    extern s32 gsys_PutbackMsg(s32, u16 *);
    extern ResMsg_u12 drive_cmd_stage_records_tbl[];

  u16 reply[10];
  ResMsg_u12 *msg;
  u16 *recv;
  s32 idx;
  idx = drive_cmd_slot_index_w;
  drive_cmd_slot_index_w = (drive_cmd_slot_index_w + 1) % 8;
  ;
  (&drive_cmd_stage_records_tbl[idx])->type = 0x8001;
  (&drive_cmd_stage_records_tbl[idx])->reply = reply;
  (&drive_cmd_stage_records_tbl[idx])->task = arg0;
  (&drive_cmd_stage_records_tbl[idx])->handle = arg1;
  reply[0] = 0x80FF;
  drive_free_slot_count--;
  drive_completion_release(arg0, drive_ring_handle, &drive_cmd_stage_records_tbl[idx], 1);
  do
  {
    recv = drive_sync_wait_result(arg0);
    if ((*recv) == 0x80FF)
    {
      break;
    }
    gsys_PutbackMsg(arg0, recv);
  }
  while ((*recv) != 0x80FF);
  return 1;
}

static __inline__ DirNode_u13 *find_drive_entry_u13(s32 *drive_idx, u8 *name) {
    extern DriveSlot_u13 drive_slot_entries[4];

    if (*drive_idx == -1) {
        u32 i;
        for (i = 0; i < 4; i++) {
            if (drive_slot_entries[i].active) {
                DirNode_u13 *ent = dir_tree_find_entry_by_name(i, name, 0);
                if (ent != NULL) {
                    *drive_idx = i;
                    return ent;
                }
            }
        }
        return NULL;
    }
    return dir_tree_find_entry_by_name(*drive_idx, name, 0);
}

u32 drive_entry_stored_size(s32 drive_idx, u8 *name) {
    extern DriveSlot_u13 drive_slot_entries[4];

    DirNode_u13 *ent = find_drive_entry_u13(&drive_idx, name);
    u32 pad;
    if (ent == NULL) {
        return 0;
    }
    pad = 0;
    if (drive_slot_entries[drive_idx].read_inhibit != 0) {
        if (ent->stored_size != 0xFFFFFFFFU) {
            pad = ((ent->flags & 0x44) == 0) << 6;
        }
    }
    if (!(ent->flags & 4)) {
        return ent->uncomp_size + pad;
    }
    return ent->stored_size + pad;
}

s32 drive_ring_post_read(s32 arg0, u16 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern u16 *drive_sync_wait_result(s32);
    extern s32 drive_completion_release(s32, s32, ResMsg_u14 *, s32);
    extern s32 gsys_PutbackMsg(s32, u16 *);
    extern ResMsg_u14 drive_cmd_stage_records_tbl[];

    u16 reply[10];
    s32 idx;
    u16 *recv;

    idx = drive_cmd_slot_index_w;
    drive_cmd_slot_index_w = (drive_cmd_slot_index_w + 1) % 8;
    drive_free_slot_count--;
    (&drive_cmd_stage_records_tbl[idx])->type = 0x8002;
    (&drive_cmd_stage_records_tbl[idx])->task = arg0;
    (&drive_cmd_stage_records_tbl[idx])->f18 = arg2;
    (&drive_cmd_stage_records_tbl[idx])->f1c = arg3;
    (&drive_cmd_stage_records_tbl[idx])->f20 = arg4;
    (&drive_cmd_stage_records_tbl[idx])->f24 = arg5;
    if (arg1 == NULL) {
        (&drive_cmd_stage_records_tbl[idx])->reply = reply;
        reply[0] = 0x80FF;
        drive_completion_release(arg0, drive_ring_handle, &drive_cmd_stage_records_tbl[idx], 1);
        do {
            recv = drive_sync_wait_result(arg0);
            if (*recv == 0x80FF) {
                break;
            }
            gsys_PutbackMsg(arg0, recv);
        } while (*recv != 0x80FF);
        engine_task_yield(arg0);
        return gsys_GetMsgResult(recv);
    }
    {
        s32 dst = drive_ring_handle;
        *arg1 = 0xFFFF;
        (&drive_cmd_stage_records_tbl[idx])->reply = arg1;
        drive_completion_release(arg0, dst, &drive_cmd_stage_records_tbl[idx], 1);
    }
    return 0;
}

void drive_debug_log_stub(s32 arg0, ...) {
}

void drive_flush_stub(void) {

}

void drive_reset_halt_stub(void) {

}

s32 gsys_ShutdownResourceManager(void) {
    extern s32 g_drive_cache_arena_base;

    engine_task_destroy(drive_ring_handle);
    if (g_drive_cache_arena_base != 0) {
        heap_free(g_drive_cache_arena_base);
    }
    return 1;
}

s32 drive_mount_set_dir(s32 arg0, u8 *arg1) {
    extern DriveSlot_u19 drive_slot_entries[];

    if (arg0 == -1) {
        return 0;
    }
    if (arg1 != NULL) {
        name_table_entry_walk(drive_slot_entries[arg0].name, arg1);
    } else {
        drive_slot_entries[arg0].name[0] = 0;
    }
    return 1;
}

static __inline__ ResEntry *find_res(u32 *slot, u32 id) {
    extern Slot80 drive_slot_entries[4];

    if (*slot == -1U) {
        u32 i;
        for (i = 0; i < 4; i++) {
            if (drive_slot_entries[i].active) {
                ResEntry *e = dir_tree_find_entry_by_name(i, id, 1);
                if (e != NULL) {
                    *slot = i;
                    return e;
                }
            }
        }
        return NULL;
    }
    return dir_tree_find_entry_by_name(*slot, id, 1);
}

s32 drive_entry_kind_lookup(u32 arg0, u32 arg1) {
    ResEntry *e = find_res(&arg0, arg1);
    if (e == NULL) {
        return 0;
    }
    if (e->unkC & 0x80) {
        return 2;
    }
    return 1;
}

static __inline__ ResEntry *find_res_u21(u32 *slot, u32 id) {
    extern Slot80 drive_slot_entries[4];

    if (*slot == -1U) {
        u32 i;
        for (i = 0; i < 4; i++) {
            if (drive_slot_entries[i].active) {
                ResEntry *e = dir_tree_find_entry_by_name(i, id, 0);
                if (e != NULL) {
                    *slot = i;
                    return e;
                }
            }
        }
        return NULL;
    }
    return dir_tree_find_entry_by_name(*slot, id, 0);
}

s32 drive_entry_size_field_select(u32 arg0, u32 arg1) {
    ResEntry *e = find_res_u21(&arg0, arg1);
    if (e != NULL) {
        if (e->unkC & 4) {
            return e->unk8;
        }
        return e->unk4;
    }
    return 0;
}

s32 drive_get_error_stub(void) {
    return 0;
}

void drive_dma_slot_request_then_remainder_pump(u32 a, u8 *b, u32 c) {
    drive_dma_remainder_chunk_pump(drive_dma_read_slot_request(a, b, c));
}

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
void heap_alloc_with_fallback(u32 allocSize)

{
  u32 allocPtr;
  
  allocPtr = (u32)heap_alloc(allocSize,4);
  if (allocPtr == 0) {
    heap_alloc(allocSize,8);
  }
  return;
}

void heap_free_forward_arg_thunk(s32 arg0) {

    if (arg0 != 0) {
        heap_free();
    }
}

static __inline__ void *alloc_fallback(s32 sz) {

    void *p = heap_alloc(sz, 4);
    if (p == NULL) {
        p = heap_alloc(sz, 8);
    }
    return p;
}

void *heap_sized_zero_alloc_with_flag_fallback(s32 arg0, s32 arg1) {
    s32 size = arg0 * arg1;
    void *p = alloc_fallback(size);
    if (p != NULL) {
        mem_fill_byte_fast(p, 0, size);
    }
    return p;
}

s32 drive_stub_return_neg1(void) {
    return -1;
}

s32 drive_stub_return_zero(void) {
    return 0;
}

s32 drive_handle_position_compute(s32 arg0) {
    extern ElemB drive_slot_entries[];
    extern ElemA drive_handle_table[];

    return drive_slot_entries[drive_handle_table[arg0].f10].f44 + *drive_handle_table[arg0].f4;
}

u8 get_drive_dma_busy_flag(void) {
    return g_drive_dma_busy_flag;
}

void drive_worker_set_priority(s32 arg0) {
    s32 var_a1;

    var_a1 = arg0;
    if (var_a1 <= 0) {
        var_a1 = 0x20;
    }
    engine_task_set_priority(drive_ring_handle, var_a1 & 0xFF);
}
