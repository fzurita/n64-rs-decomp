typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct HeapBlockHdr {
    u16 flags;
    u16 tag;
    u32 size;
    u32 pad8;
    u32 padc;
} HeapBlockHdr;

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

extern void osCreateMesgQueue(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);

extern u8 D_80101ad0;
extern s32 D_80101ae8;
extern HeapBlockHdr *D_80101aec;
extern HeapBlockHdr *D_80101af0;
extern HeapSaveState D_80101af8;
extern HeapBlockHdr *D_80101b08;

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

void func_80002708(u32 count, HeapPinEntry *descs, HeapBlockHdr *start, HeapBlockHdr *end) {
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
