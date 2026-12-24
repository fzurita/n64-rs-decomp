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

void func_80002550(u32 count, HeapPinEntry *descs, HeapBlockHdr *start, HeapBlockHdr *end) {
    u8 e_slot[4]; (void)e_slot;
    D_80101af8.entries = descs;
    D_80101af8.count = count;
    D_80101af8.start = start;
    D_80101af8.end = end;
    heap_inline_desc_init(&D_80101b08, count, descs, start, end, 1);
    D_80101af0 = NULL;
    D_80101aec = NULL;
}
