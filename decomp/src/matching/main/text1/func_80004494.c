typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u32 file_off;
    u32 f04;
    s32 stored_size;
    u8 flags;
} DriveFile;

typedef struct {
    u32 f00;
    DriveFile *file;
    u32 f08;
    u32 f0C;
    s32 slot_idx;
    s32 f14;
} DriveHandle;

typedef struct {
    u8 pad00[0x44];
    u32 blob_base;
    u32 f48;
    u16 read_inhibit;
    u16 pad4E;
} DriveSlot;

typedef struct {
    s32 handle_idx;
    u32 arg_word;
    u32 len;
    u8 *buf;
} DriveReqPart;

typedef struct {
    u8 pad00[0x18];
    DriveReqPart part;
} DriveRingReq;

typedef struct {
    u32 f00;
    DriveRingReq *req;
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
} DriveRingSlot;

extern void *func_800020c0(u32, u16);
extern void func_8000227c(void *);
extern s32 func_80003bb0(u32, void *, u32);
extern u8 func_80003f54(s32);
extern void inflateEnd(void *);
extern void inflateInit_(void *, const char *, s32);
extern s32 inflate(void *, s32);
extern void memcpy(void *, void *, u32);

extern const char D_80000474[];
extern DriveSlot D_80102670[];
extern DriveHandle D_801027b0[];
extern DriveRingSlot D_80102950[];
extern s32 D_80102e30;

s32 func_80004494(s8 *pStatus) {
    DriveRingReq *req = D_80102950[D_80102e30].req;
    DriveReqPart *req_part = &req->part;
    DriveHandle *handle = &D_801027b0[req->part.handle_idx];
    DriveRingSlot *slot = &D_80102950[D_80102e30];
    *pStatus = 0;
    if (handle->f14 != 0) return 0;

    if (handle->file->stored_size == -1 || (handle->file->flags & 4)) {
        if (D_80102670[handle->slot_idx].read_inhibit != 0) {
            return 0;
        }
        if (slot->flags & 0x8000) {
            if (func_80003f54(slot->dma_slot) == 1) {
                if (slot->odd_flag == 0) {
                    return 1;
                }
                if (slot->flags & 0x0400) {
                    memcpy(req_part->buf, slot->buf48, 1);
                    func_8000227c(slot->buf48);
                    slot->buf48 = NULL;
                    return 1;
                }
                slot->flags = (slot->flags & 0x7FFF) | 0x0800;
                return 0;
            }
            return 0;
        }
        if (slot->flags & 0x0800) {
            slot->buf48 = func_800020c0(0x10, 9);
            slot->flags |= 0x8400;
            req_part->arg_word += req_part->len - 1;
            req_part->buf += req_part->len - 1;
            slot->dma_slot = func_80003bb0(
                D_80102670[handle->slot_idx].blob_base + handle->file->file_off + req_part->arg_word,
                slot->buf48, 8);
        } else {
            slot->odd_flag = req_part->len & 1;
            if (req_part->len == 1) {
                slot->buf48 = func_800020c0(0x10, 9);
                slot->flags |= 0x8400;
                slot->dma_slot = func_80003bb0(
                    D_80102670[handle->slot_idx].blob_base + handle->file->file_off + req_part->arg_word,
                    slot->buf48, 8);
            } else {
                slot->flags |= 0x8000;
                slot->dma_slot = func_80003bb0(
                    D_80102670[handle->slot_idx].blob_base + handle->file->file_off + req_part->arg_word,
                    req_part->buf, req_part->len - slot->odd_flag);
            }
        }
        return 0;
    }

    if (D_80102670[handle->slot_idx].read_inhibit != 0) {
        return 0;
    }

    if (!(slot->flags & 0x4000)) {
        s32 odd;
        slot->flags |= 0x4000;
        slot->buf48 = func_800020c0(0x1000, 9);
        slot->rom_pos = D_80102670[handle->slot_idx].blob_base + handle->file->file_off;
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
        inflateInit_(&slot->next_in, D_80000474, 0x38);
    }

    if (slot->flags & 0x2000) {
        DriveRingReq *r2 = slot->req;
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
        slot->dma_slot = func_80003bb0(slot->rom_pos + slot->dma_off, slot->buf48, slot->last_dma);
        slot->dma_rem -= slot->last_dma;
        if (slot->dma_rem == 0 && slot->odd_flag != 0) {
            slot->last_dma -= 1;
        }
        slot->dma_off += slot->last_dma;
        slot->next_in = (u8 *)slot->buf48;
        slot->avail_in = slot->last_dma;
    } else if (func_80003f54(slot->dma_slot) == 1) {
        slot->flags = (slot->flags & 0x7FFF) | 0x2000;
    }
    return 0;
}
