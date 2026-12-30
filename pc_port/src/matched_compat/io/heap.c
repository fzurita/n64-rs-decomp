/* Merged Pure-C TU: main/io/heap (13 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s32 useDefaultMode;
    F5_PTR_CELL(void) entry;
    s32 timerCb;
    s32 timerMs;
    u16 modeFlags;
    s16 w;
    s16 h;
    s16 bpp;
    u8 swapMode;
    u8 tripleBuf;
    u32 audioFreq;
    u8 voiceNum;
    u8 maxMusic;
    u8 maxSfx;
    u16 audioFlags;
    u32 hwArg;
    u32 xformStreamBlocks;
    u32 dlArenaSize;
    u32 fifoSize;
    u32 mtxBufSize;
    u16 maxMat;
    u16 maxTex;
    u16 padTop;
    u16 padBottom;
    u32 mode_flags;
} ModeCfg;
typedef struct {
    u32 start;
    u32 size;
} HeapDesc;
typedef struct HeapBlockHdr {
    u16 flags;
    u16 tag;
    u32 size;
    u32 pad8;
    u32 padc;
} HeapBlockHdr;
typedef struct HeapPinEntry {
    F5_PTR_CELL(void) block_ptr;
    u32 size;
} HeapPinEntry;
typedef struct HeapSaveState {
    F5_PTR_CELL(HeapPinEntry) entries;
    u32 count;
    F5_PTR_CELL(HeapBlockHdr) start;
    F5_PTR_CELL(HeapBlockHdr) end;
} HeapSaveState;

extern u8 g_heap_tertiary_inhibit_flag;
extern u32 fb0_base_w[4];
extern u8 heap_mutex;
extern s32 g_heap_mutex_msgq_buf;
extern HeapSaveState heap_desc_array_p;
extern s32 g_os_app_nmi_buf_start;
extern s32 boot_type_flag_w;
extern const char assert_fail_format_copy_buffer[];
extern u8 osAppNMIBuffer[];
extern F5_PTR_CELL(HeapBlockHdr) heap_head_cell_p;
extern F5_PTR_CELL(HeapBlockHdr) g_heap_region_secondary_head;
extern F5_PTR_CELL(HeapBlockHdr) heap_region_tertiary_pp;
extern F5_PTR_CELL(ModeCfg) mode_starter_fptr_pp;

extern u32 vi_free_slot_wait_value(void);
extern u32 coldtbl_wh_frame_size_bytes(void);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern void osCreateMesgQueue(void *, void *, s32);
extern s32 sprintf(char *, const char *, ...);
extern void mem_fill_byte_fast(void *, s32, u32);
extern void * record_name_field_copy(void *, void *, s32);
void heap_region_build_and_reserve_descs(F5_PTR_CELL(HeapBlockHdr) *head_pp, u32 count, HeapDesc *descs, u32 start, u32 end, u8 init_flag);

void heap_tertiary_region_lazy_build(void) {
    HeapDesc descs[1];
    u32 base;
    if (F5_PTR_GET(heap_region_tertiary_pp, HeapBlockHdr) == NULL && g_heap_tertiary_inhibit_flag == 0 && (F5_PTR_GET(mode_starter_fptr_pp, ModeCfg)->mode_flags & 0x80) == 0) {
        base = vi_free_slot_wait_value();
        if ((F5_PTR_GET(mode_starter_fptr_pp, ModeCfg)->mode_flags & 0x200) != 0) {
            heap_region_build_and_reserve_descs(&heap_region_tertiary_pp, 0, 0, base, base + coldtbl_wh_frame_size_bytes(), 1);
        } else {
            descs[0].start = base + coldtbl_wh_frame_size_bytes();
            descs[0].size = fb0_base_w[3] - descs[0].start;
            if (descs[0].size == 0) {
                heap_region_build_and_reserve_descs(&heap_region_tertiary_pp, 0, 0, base, base + coldtbl_wh_frame_size_bytes(), 1);
            } else {
                heap_region_build_and_reserve_descs(&heap_region_tertiary_pp, 1, descs, base, fb0_base_w[3] + coldtbl_wh_frame_size_bytes(), 1);
            }
        }
    }
}

void *heap_alloc(u32 size, u16 flags) {
    HeapBlockHdr *regions[2];
    u32 n_regions;
    u32 i;
    HeapBlockHdr *best;
    void *ret = NULL;

    if (size != 0) {
        osRecvMesg(&heap_mutex, NULL, 1);
        size = (size + 0xF) & ~0xF;
        if (flags & 4) {
            heap_tertiary_region_lazy_build();
            if (F5_PTR_GET(heap_region_tertiary_pp, HeapBlockHdr) == NULL) {
                goto unlock;
            }
            regions[0] = F5_PTR_GET(heap_region_tertiary_pp, HeapBlockHdr);
            n_regions = 1;
        } else if (F5_PTR_GET(g_heap_region_secondary_head, HeapBlockHdr) != NULL) {
            if (flags & 0x10) {
                regions[0] = F5_PTR_GET(g_heap_region_secondary_head, HeapBlockHdr);
                regions[1] = F5_PTR_GET(heap_head_cell_p, HeapBlockHdr);
            } else {
                regions[0] = F5_PTR_GET(heap_head_cell_p, HeapBlockHdr);
                regions[1] = F5_PTR_GET(g_heap_region_secondary_head, HeapBlockHdr);
            }
            n_regions = 2;
        } else {
            regions[0] = F5_PTR_GET(heap_head_cell_p, HeapBlockHdr);
            n_regions = 1;
        }
        best = NULL;
        for (i = 0; i < n_regions; i++) {
            HeapBlockHdr *cur = regions[i];
            while (!(cur->flags & 8)) {
                if ((cur->flags & 1) && cur->size >= size) {
                    best = cur;
                    if ((flags & 0x88) != 8) {
                        break;
                    }
                }
                cur = (HeapBlockHdr *)&(((u8 *)cur + cur->size))[0x10];
            }
            if (best != NULL) {
                ret = best + 1;
                best->flags = 2;
                best->tag = flags;
                if (size != best->size && (best->size - size) >= 0x20) {
                    cur = (HeapBlockHdr *)&((u8 *)ret)[size];
                    cur->flags = 1;
                    cur->size = best->size - size - 0x10;
                    best->size = size;
                }
                break;
            }
        }
unlock:
        osSendMesg(&heap_mutex, NULL, 0);
    }
    return ret;
}

static __inline__ u8 heap_free_region(HeapBlockHdr *cur, HeapBlockHdr *target) {
    HeapBlockHdr *prev = NULL;
    while (!(cur->flags & 8)) {
        HeapBlockHdr *next = (HeapBlockHdr *)&(((u8 *)cur + cur->size))[0x10];
        if (cur->flags & 2) {
            if (target == cur) {
                if (!(cur->flags & 4)) {
                    target->flags = 1;
                    if ((next->flags & 1) && !(next->flags & 4)) {
                        target->size += 0x10 + next->size;
                    }
                    if (prev != NULL && (prev->flags & 1) && !(prev->flags & 4)) {
                        prev->size += 0x10 + cur->size;
                    }
                    return 1;
                }
                return 0;
            }
        }
        prev = cur;
        cur = next;
    }
    return 0;
}

void heap_free(void *ptr) {
    if (ptr != NULL) {
        HeapBlockHdr *target;
        osRecvMesg(&heap_mutex, NULL, 1);
        target = (HeapBlockHdr *)((u8 *)ptr - 0x10);
        if (!heap_free_region(F5_PTR_GET(heap_head_cell_p, HeapBlockHdr), target)) {
            if (F5_PTR_GET(g_heap_region_secondary_head, HeapBlockHdr) == NULL || !heap_free_region(F5_PTR_GET(g_heap_region_secondary_head, HeapBlockHdr), target)) {
                if (F5_PTR_GET(heap_region_tertiary_pp, HeapBlockHdr) != NULL) {
                    heap_free_region(F5_PTR_GET(heap_region_tertiary_pp, HeapBlockHdr), target);
                }
            }
        }
        osSendMesg(&heap_mutex, NULL, 0);
    }
}

static __inline__ void heap_inline_desc_init(F5_PTR_CELL(HeapBlockHdr) *head_pp, u32 count, HeapPinEntry *descs, HeapBlockHdr *start, HeapBlockHdr *end, u8 init_flag) {
    HeapBlockHdr *tail;
    HeapBlockHdr *cur;
    u32 i;

    osCreateMesgQueue(&heap_mutex, &g_heap_mutex_msgq_buf, 1);
    osSendMesg(&heap_mutex, NULL, 0);
    if (init_flag != 0) {
        F5_PTR_SET(*head_pp, HeapBlockHdr, start);
        F5_PTR_GET(*head_pp, HeapBlockHdr)->flags = 1;
        F5_PTR_GET(*head_pp, HeapBlockHdr)->tag = 0;
        F5_PTR_GET(*head_pp, HeapBlockHdr)->size = ((u32)((u8 *)end - (u8 *)start)) - 0x20;
    } else {
        HeapBlockHdr *next = start;
        do {
            tail = next;
            next = (HeapBlockHdr *)&(((u8 *)tail + tail->size))[0x10];
        } while (!(next->flags & 8));
        tail->size = ((u32)((u8 *)end - (u8 *)tail)) - 0x20;
    }

    end[-1].flags = 8;
    end[-1].tag = 0;
    end[-1].size = 0;

    for (i = 0; i < count; i++) {
        HeapBlockHdr *target = (HeapBlockHdr *)((u8 *)F5_PTR_GET(descs[i].block_ptr, void) - 0x10);
        u32 sz;
        cur = F5_PTR_GET(*head_pp, HeapBlockHdr);
        sz = (descs[i].size + 0xF) & ~0xF;
        while (!(cur->flags & 8)) {
            HeapBlockHdr *next = (HeapBlockHdr *)&(((u8 *)cur + cur->size))[0x10];
            if ((u32)target >= (u32)cur && (u32)target < (u32)next) {
                target->flags = 6;
                target->tag = 0;
                if (target != cur) {
                    cur->size = ((u32)((u8 *)target - (u8 *)cur)) - 0x10;
                }
                {
                    u32 avail = ((u32)((u8 *)next - (u8 *)target)) - 0x10;
                    if (avail != sz) {
                        if ((avail - sz) >= 0x21U) {
                            cur = (HeapBlockHdr *)&(((u8 *)target + sz))[0x10];
                            cur->flags = 1;
                            cur->tag = 0;
                            cur->size = (avail - sz) - 0x10;
                        } else {
                            sz = avail;
                        }
                    }
                    target->size = sz;
                }
                break;
            }
            cur = next;
        }
    }
}

void heap_region_init_reserve_desc_blocks(u32 count, HeapPinEntry *descs, HeapBlockHdr *start, HeapBlockHdr *end) {
    u8 e_slot[4]; (void)e_slot;
    F5_PTR_SET(heap_desc_array_p.entries, HeapPinEntry, descs);
    heap_desc_array_p.count = count;
    F5_PTR_SET(heap_desc_array_p.start, HeapBlockHdr, start);
    F5_PTR_SET(heap_desc_array_p.end, HeapBlockHdr, end);
    heap_inline_desc_init(&heap_head_cell_p, count, descs, start, end, 1);
    F5_PTR_SET(g_heap_region_secondary_head, HeapBlockHdr, NULL);
    F5_PTR_SET(heap_region_tertiary_pp, HeapBlockHdr, NULL);
}

static __inline__ void heap_free_pinned(HeapBlockHdr *cur, HeapBlockHdr *last) {
    HeapBlockHdr *prev = NULL;
    while (!(cur->flags & 8)) {
        HeapBlockHdr *next = (HeapBlockHdr *)&(((u8 *)cur + cur->size))[0x10];
        if (cur->flags & 2) {
            if (last == cur) {
                last->flags = 1;
                if ((next->flags & 1) && !(next->flags & 4)) {
                    last->size += 0x10 + next->size;
                }
                if (prev != NULL && (prev->flags & 1) && !(prev->flags & 4)) {
                    prev->size += 0x10 + cur->size;
                }
                return;
            }
        }
        prev = cur;
        cur = next;
    }
}

void heap_region_reinit_and_reserve_descs(u32 count, HeapPinEntry *descs, HeapBlockHdr *start, HeapBlockHdr *end) {
    HeapBlockHdr *cur;
    HeapBlockHdr *last;
    u32 i;
    u8 e_slot[4];
    F5_PTR_CELL(HeapBlockHdr) *head_pp;
    (void)e_slot;

    F5_PTR_SET(heap_desc_array_p.entries, HeapPinEntry, descs);
    heap_desc_array_p.count = count;
    F5_PTR_SET(heap_desc_array_p.start, HeapBlockHdr, start);
    F5_PTR_SET(heap_desc_array_p.end, HeapBlockHdr, end);
    {
        HeapBlockHdr *c1 = F5_PTR_GET(heap_head_cell_p, HeapBlockHdr);
        while (!(c1->flags & 8)) {
            if ((c1->flags & 6) && !(c1->tag & 0x80)) {
                heap_free_pinned(F5_PTR_GET(heap_head_cell_p, HeapBlockHdr), c1);
            }
            c1 = (HeapBlockHdr *)&(((u8 *)c1 + c1->size))[0x10];
        }
    }
    head_pp = &heap_head_cell_p;
    osCreateMesgQueue(&heap_mutex, &g_heap_mutex_msgq_buf, 1);
    osSendMesg(&heap_mutex, NULL, 0);
    cur = start;
    do {
        last = cur;
        cur = (HeapBlockHdr *)&(((u8 *)cur + cur->size))[0x10];
    } while (!(cur->flags & 8));
    last->size = ((u32)((u8 *)end - (u8 *)last)) - 0x20;
    end[-1].flags = 8;
    end[-1].tag = 0;
    end[-1].size = 0;

    for (i = 0; i < count; i++) {
        u32 sz;
        cur = F5_PTR_GET(*head_pp, HeapBlockHdr);
        last = (HeapBlockHdr *)((u8 *)F5_PTR_GET(descs[i].block_ptr, void) - 0x10);
        sz = (descs[i].size + 0xF) & ~0xF;
        while (!(cur->flags & 8)) {
            HeapBlockHdr *next = (HeapBlockHdr *)&(((u8 *)cur + cur->size))[0x10];
            if ((u32)last >= (u32)cur && (u32)last < (u32)next) {
                last->flags = 6;
                last->tag = 0;
                if (last != cur) {
                    cur->size = ((u32)((u8 *)last - (u8 *)cur)) - 0x10;
                }
                {
                    u32 avail = ((u32)((u8 *)next - (u8 *)last)) - 0x10;
                    if (avail != sz) {
                        if ((avail - sz) >= 0x21U) {
                            cur = (HeapBlockHdr *)&(((u8 *)last + sz))[0x10];
                            cur->flags = 1;
                            cur->tag = 0;
                            cur->size = (avail - sz) - 0x10;
                        } else {
                            sz = avail;
                        }
                    }
                    last->size = sz;
                }
                break;
            }
            cur = next;
        }
    }
    F5_PTR_SET(g_heap_region_secondary_head, HeapBlockHdr, NULL);
    F5_PTR_SET(heap_region_tertiary_pp, HeapBlockHdr, NULL);
}

u32 heap_free_cell_size_sum(void) {
    u32 total = 0;
    u32 i;
    HeapBlockHdr *cur = F5_PTR_GET(heap_head_cell_p, HeapBlockHdr);
    for (i = 0; i < 2; i++) {
        if (cur == NULL) {
            break;
        }
        while (!(cur->flags & 8)) {
            if (cur->flags & 1) {
                total += cur->size;
            }
            cur = (HeapBlockHdr *)((u8 *)cur + cur->size + 0x10);
        }
        cur = F5_PTR_GET(g_heap_region_secondary_head, HeapBlockHdr);
    }
    return total;
}

u32 heap_largest_free_cell_size(void) {
    u32 best = 0;
    u32 i;
    HeapBlockHdr *cur = F5_PTR_GET(heap_head_cell_p, HeapBlockHdr);
    for (i = 0; i < 2; i++) {
        if (cur == NULL) {
            break;
        }
        while (!(cur->flags & 8)) {
            if (cur->flags & 1) {
                if (cur->size > best) {
                    best = cur->size;
                }
            }
            cur = (HeapBlockHdr *)((u8 *)cur + cur->size + 0x10);
        }
        cur = F5_PTR_GET(g_heap_region_secondary_head, HeapBlockHdr);
    }
    return best;
}

s32 heap_role_region_build_from_base_size(void *basePtr, s32 regionSize) {
    if ((basePtr != NULL) && (regionSize != 0)) {
        heap_region_build_and_reserve_descs(&g_heap_region_secondary_head, 0, 0, (u32)basePtr, (u32)basePtr + regionSize, 1);
    } else {
        F5_PTR_SET(g_heap_region_secondary_head, HeapBlockHdr, NULL);
    }
    return 1;
}

s32 write_app_nmi_buffer_addr_and_size(s32 *outAddr, s32 *outSize) {
    *outAddr = (s32)&g_os_app_nmi_buf_start;
    *outSize = (s32)0x80000400 - (s32)&g_os_app_nmi_buf_start;
    return 1;
}

s32 get_dslot_dev_base_offset(void) {
    if (F5_PTR_GET(mode_starter_fptr_pp, ModeCfg)->mode_flags & 0x2000) {
        return 0x400000;
    }
    return boot_type_flag_w;
}

void heap_region_build_and_reserve_descs(F5_PTR_CELL(HeapBlockHdr) *head_pp, u32 count, HeapDesc *descs, u32 start, u32 end, u8 init_flag) {
    HeapBlockHdr *blk;
    HeapBlockHdr *cur;
    u32 i;

    osCreateMesgQueue(&heap_mutex, &g_heap_mutex_msgq_buf, 1);
    osSendMesg(&heap_mutex, NULL, 0);
    if (init_flag != 0) {
        F5_PTR_SET(*head_pp, HeapBlockHdr, F5_PTR(HeapBlockHdr, start));
        F5_PTR_GET(*head_pp, HeapBlockHdr)->flags = 1;
        F5_PTR_GET(*head_pp, HeapBlockHdr)->tag = 0;
        F5_PTR_GET(*head_pp, HeapBlockHdr)->size = (end - start) - 0x20;
    } else {
        cur = F5_PTR(HeapBlockHdr, start);
        do {
            blk = cur;
            cur = (HeapBlockHdr *)&(((u8 *)blk + blk->size))[0x10];
        } while ((cur->flags & 8) == 0);
        blk->size = (end - (u32)blk) - 0x20;
    }

    F5_PTR(HeapBlockHdr, end - 0x10)->flags = 8;
    F5_PTR(HeapBlockHdr, end - 0x10)->tag = 0;
    F5_PTR(HeapBlockHdr, end - 0x10)->size = 0;

    for (i = 0; i < count; i++) {
        u32 r_sz;
        cur = F5_PTR_GET(*head_pp, HeapBlockHdr);
        blk = F5_PTR(HeapBlockHdr, descs[i].start - 0x10);
        r_sz = (descs[i].size + 0xF) & ~0xFU;
        while ((cur->flags & 8) == 0) {
            HeapBlockHdr *next = (HeapBlockHdr *)&(((u8 *)cur + cur->size))[0x10];
            if ((u32)blk >= (u32)cur && (u32)blk < (u32)next) {
                u32 rem;
                blk->flags = 6;
                blk->tag = 0;
                if (blk != cur) {
                    cur->size = (u32)blk - (u32)cur - 0x10;
                }
                rem = (u32)next - (u32)blk - 0x10;
                if (rem != r_sz) {
                    u32 diff = rem - r_sz;
                    if (diff >= 0x21) {
                        cur = (HeapBlockHdr *)&(((u8 *)blk + r_sz))[sizeof(HeapBlockHdr)];
                        cur->flags = 1;
                        cur->tag = 0;
                        cur->size = diff - 0x10;
                    } else {
                        r_sz = rem;
                    }
                }
                blk->size = r_sz;
                break;
            }
            cur = next;
        }
    }
}

void heap_tertiary_region_ptr_zero(void) {
    F5_PTR_SET(heap_region_tertiary_pp, HeapBlockHdr, NULL);
}

static __inline__ void get_nmi_buf(u32 *addr, u32 *size) {
    *addr = (u32)osAppNMIBuffer;
    *size = 0x80000400U - (u32)osAppNMIBuffer;
}

void assert_fail_format_copy_and_halt(s32 fileStr, s32 exprStr, s32 lineNum) {
    char msgBuf[512];
    u32 nmiAddr;
    u32 nmiSize;
    u32 len;

    len = sprintf(msgBuf, assert_fail_format_copy_buffer, fileStr, lineNum, exprStr) + 1;
    get_nmi_buf(&nmiAddr, &nmiSize);
    mem_fill_byte_fast(F5_PTR(void, nmiAddr), 0, (len > nmiSize) ? nmiSize : len);
    record_name_field_copy(F5_PTR(void, nmiAddr), msgBuf, len);
    while (1) {
    }
}

/* [pc_port state] Heap state save/restore stub. */
int pc_state_heap_rw(int save, void *buf, unsigned int *io_len)
{
    (void)save; (void)buf;
    if (io_len) *io_len = 0;
    return 0;
}
