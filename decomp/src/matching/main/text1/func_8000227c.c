typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct HeapBlockHdr {
    u16 flags;
    u8 tag;
    u8 pad3;
    u32 size;
    u32 pad8;
    u32 padc;
} HeapBlockHdr;

extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern u8 D_80101ad0;
extern HeapBlockHdr *D_80101b08;
extern HeapBlockHdr *D_80101af0;
extern HeapBlockHdr *D_80101aec;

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

void func_8000227c(void *ptr) {
    if (ptr != NULL) {
        HeapBlockHdr *target;
        osRecvMesg(&D_80101ad0, NULL, 1);
        target = (HeapBlockHdr *)((u8 *)ptr - 0x10);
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
