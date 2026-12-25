/* Merged Pure-C TU: main/io/heap (13 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x44];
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
typedef struct HeapBlockHdr_u2 {
    u16 flags;
    u8 tag;
    u8 pad3;
    u32 size;
    u32 pad8;
    u32 padc;
} HeapBlockHdr_u2;
typedef struct HeapPinEntry {
    void *block_ptr;
    u32 size;
} HeapPinEntry;
typedef struct HeapSaveState {
    HeapPinEntry *entries;
    u32 count;
    HeapBlockHdr *start;
    HeapBlockHdr *end;
} HeapSaveState;
typedef struct HeapHdr {
    u16 flags;
    u16 pad2;
    u32 size;
} HeapHdr;
typedef struct SysCfg {
    u8 pad[0x44];
    s32 flags;
} SysCfg;
typedef struct HeapDesc_u10 {
    u32 start;
    u32 size;
} HeapDesc_u10;

extern u8 D_8010c492;
extern u32 D_80107fc8[4];
extern u8 D_80101ad0;
extern s32 D_80101ae8;
extern HeapSaveState D_80101af8;
extern s32 D_8000031c;
extern s32 D_80000318;
extern const char D_80000440[];
extern u8 osAppNMIBuffer[];

extern u32 vi_free_slot_wait_value(void);
extern u32 coldtbl_wh_frame_size_bytes(void);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern void osCreateMesgQueue(void *, void *, s32);
extern s32 sprintf(char *, const char *, ...);
extern void mem_fill_byte_fast(void *, s32, u32);
extern void record_name_field_copy(void *, const char *, u32);
void heap_region_build_and_reserve_descs(HeapBlockHdr **head_pp, u32 count, HeapDesc_u10 *descs, u32 start, u32 end, u8 init_flag);

void heap_tertiary_region_lazy_build(void) {
    extern u32 D_80101aec;
    extern ModeCfg *D_801018a0;

    HeapDesc descs[1];
    u32 base;
    if (D_80101aec == 0 && D_8010c492 == 0 && (D_801018a0->mode_flags & 0x80) == 0) {
        base = vi_free_slot_wait_value();
        if ((D_801018a0->mode_flags & 0x200) != 0) {
            heap_region_build_and_reserve_descs(&D_80101aec, 0, 0, base, base + coldtbl_wh_frame_size_bytes(), 1);
        } else {
            descs[0].start = base + coldtbl_wh_frame_size_bytes();
            descs[0].size = D_80107fc8[3] - descs[0].start;
            if (descs[0].size == 0) {
                heap_region_build_and_reserve_descs(&D_80101aec, 0, 0, base, base + coldtbl_wh_frame_size_bytes(), 1);
            } else {
                heap_region_build_and_reserve_descs(&D_80101aec, 1, descs, base, D_80107fc8[3] + coldtbl_wh_frame_size_bytes(), 1);
            }
        }
    }
}

void *heap_alloc(u32 size, u16 flags) {
    extern HeapBlockHdr *D_80101b08;
    extern HeapBlockHdr *D_80101af0;
    extern HeapBlockHdr *D_80101aec;

    HeapBlockHdr *regions[2];
    u32 n_regions;
    u32 i;
    HeapBlockHdr *best;
    void *ret = NULL;

    if (size != 0) {
        osRecvMesg(&D_80101ad0, NULL, 1);
        size = (size + 0xF) & ~0xF;
        if (flags & 4) {
            heap_tertiary_region_lazy_build();
            if (D_80101aec == NULL) {
                goto unlock;
            }
            regions[0] = D_80101aec;
            n_regions = 1;
        } else if (D_80101af0 != NULL) {
            if (flags & 0x10) {
                regions[0] = D_80101af0;
                regions[1] = D_80101b08;
            } else {
                regions[0] = D_80101b08;
                regions[1] = D_80101af0;
            }
            n_regions = 2;
        } else {
            regions[0] = D_80101b08;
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
        osSendMesg(&D_80101ad0, NULL, 0);
    }
    return ret;
}

static __inline__ u8 heap_free_region(HeapBlockHdr_u2 *cur, HeapBlockHdr_u2 *target) {
    HeapBlockHdr_u2 *prev = NULL;
    while (!(cur->flags & 8)) {
        HeapBlockHdr_u2 *next = (HeapBlockHdr_u2 *)&(((u8 *)cur + cur->size))[0x10];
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
    extern HeapBlockHdr_u2 *D_80101b08;
    extern HeapBlockHdr_u2 *D_80101af0;
    extern HeapBlockHdr_u2 *D_80101aec;

    if (ptr != NULL) {
        HeapBlockHdr_u2 *target;
        osRecvMesg(&D_80101ad0, NULL, 1);
        target = (HeapBlockHdr_u2 *)((u8 *)ptr - 0x10);
        if (!heap_free_region(D_80101b08, target)) {
            if (D_80101af0 == NULL || !heap_free_region(D_80101af0, target)) {
                if (D_80101aec != NULL) {
                    heap_free_region(D_80101aec, target);
                }
            }
        }
        osSendMesg(&D_80101ad0, NULL, 0);
    }
}

static __inline__ void heap_inline_desc_init(HeapBlockHdr **head_pp, u32 count, HeapPinEntry *descs, HeapBlockHdr *start, HeapBlockHdr *end, u8 init_flag) {
    HeapBlockHdr *tail;
    HeapBlockHdr *cur;
    u32 i;

    osCreateMesgQueue(&D_80101ad0, &D_80101ae8, 1);
    osSendMesg(&D_80101ad0, NULL, 0);
    if (init_flag != 0) {
        *head_pp = start;
        (*head_pp)->flags = 1;
        (*head_pp)->tag = 0;
        (*head_pp)->size = ((u32)((u8 *)end - (u8 *)start)) - 0x20;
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
        HeapBlockHdr *target = (HeapBlockHdr *)((u8 *)descs[i].block_ptr - 0x10);
        u32 sz;
        cur = *head_pp;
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
    extern HeapBlockHdr *D_80101aec;
    extern HeapBlockHdr *D_80101af0;
    extern HeapBlockHdr *D_80101b08;

    u8 e_slot[4]; (void)e_slot;
    D_80101af8.entries = descs;
    D_80101af8.count = count;
    D_80101af8.start = start;
    D_80101af8.end = end;
    heap_inline_desc_init(&D_80101b08, count, descs, start, end, 1);
    D_80101af0 = NULL;
    D_80101aec = NULL;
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
    extern HeapBlockHdr *D_80101aec;
    extern HeapBlockHdr *D_80101af0;
    extern HeapBlockHdr *D_80101b08;

    HeapBlockHdr *cur;
    HeapBlockHdr *last;
    u32 i;
    u8 e_slot[4];
    HeapBlockHdr **head_pp;
    (void)e_slot;

    D_80101af8.entries = descs;
    D_80101af8.count = count;
    D_80101af8.start = start;
    D_80101af8.end = end;
    {
        HeapBlockHdr *c1 = D_80101b08;
        while (!(c1->flags & 8)) {
            if ((c1->flags & 6) && !(c1->tag & 0x80)) {
                heap_free_pinned(D_80101b08, c1);
            }
            c1 = (HeapBlockHdr *)&(((u8 *)c1 + c1->size))[0x10];
        }
    }
    head_pp = &D_80101b08;
    osCreateMesgQueue(&D_80101ad0, &D_80101ae8, 1);
    osSendMesg(&D_80101ad0, NULL, 0);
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
        cur = *head_pp;
        last = (HeapBlockHdr *)((u8 *)descs[i].block_ptr - 0x10);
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
    D_80101af0 = NULL;
    D_80101aec = NULL;
}

u32 heap_free_cell_size_sum(void) {
    extern HeapHdr *D_80101af0;
    extern HeapHdr *D_80101b08;

    u32 total = 0;
    u32 i;
    HeapHdr *cur = D_80101b08;
    for (i = 0; i < 2; i++) {
        if (cur == NULL) {
            break;
        }
        while (!(cur->flags & 8)) {
            if (cur->flags & 1) {
                total += cur->size;
            }
            cur = (HeapHdr *)((u8 *)cur + cur->size + 0x10);
        }
        cur = D_80101af0;
    }
    return total;
}

u32 heap_largest_free_cell_size(void) {
    extern HeapHdr *D_80101af0;
    extern HeapHdr *D_80101b08;

    u32 best = 0;
    u32 i;
    HeapHdr *cur = D_80101b08;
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
            cur = (HeapHdr *)((u8 *)cur + cur->size + 0x10);
        }
        cur = D_80101af0;
    }
    return best;
}

s32 heap_role_region_build_from_base_size(s32 arg0, s32 arg1) {
    extern s32 D_80101af0;

    if ((arg0 != 0) && (arg1 != 0)) {
        heap_region_build_and_reserve_descs(&D_80101af0, 0, 0, arg0, arg0 + arg1, 1);
    } else {
        D_80101af0 = 0;
    }
    return 1;
}

s32 write_app_nmi_buffer_addr_and_size(s32 *arg0, s32 *arg1) {
    *arg0 = (s32)&D_8000031c;
    *arg1 = (s32)0x80000400 - (s32)&D_8000031c;
    return 1;
}

s32 get_dslot_dev_base_offset(void) {
    extern SysCfg *D_801018a0;

    if (D_801018a0->flags & 0x2000) {
        return 0x400000;
    }
    return D_80000318;
}

void heap_region_build_and_reserve_descs(HeapBlockHdr **head_pp, u32 count, HeapDesc_u10 *descs, u32 start, u32 end, u8 init_flag) {
    HeapBlockHdr *blk;
    HeapBlockHdr *cur;
    u32 i;

    osCreateMesgQueue(&D_80101ad0, &D_80101ae8, 1);
    osSendMesg(&D_80101ad0, NULL, 0);
    if (init_flag != 0) {
        *head_pp = (HeapBlockHdr *)start;
        (*head_pp)->flags = 1;
        (*head_pp)->tag = 0;
        (*head_pp)->size = (end - start) - 0x20;
    } else {
        cur = (HeapBlockHdr *)start;
        do {
            blk = cur;
            cur = (HeapBlockHdr *)&(((u8 *)blk + blk->size))[0x10];
        } while ((cur->flags & 8) == 0);
        blk->size = (end - (u32)blk) - 0x20;
    }

    ((HeapBlockHdr *)(end - 0x10))->flags = 8;
    ((HeapBlockHdr *)(end - 0x10))->tag = 0;
    ((HeapBlockHdr *)(end - 0x10))->size = 0;

    for (i = 0; i < count; i++) {
        u32 r_sz;
        cur = *head_pp;
        blk = (HeapBlockHdr *)(descs[i].start - 0x10);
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
    extern s32 D_80101aec;

    D_80101aec = 0;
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

    len = sprintf(msgBuf, D_80000440, fileStr, lineNum, exprStr) + 1;
    get_nmi_buf(&nmiAddr, &nmiSize);
    mem_fill_byte_fast((void *)nmiAddr, 0, (len > nmiSize) ? nmiSize : len);
    record_name_field_copy((void *)nmiAddr, msgBuf, len);
    while (1) {
    }
}
