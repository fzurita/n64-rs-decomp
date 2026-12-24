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

typedef struct HeapDesc {
    u32 start;
    u32 size;
} HeapDesc;

extern void osCreateMesgQueue(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);

extern u8 D_80101ad0;
extern s32 D_80101ae8;

void func_80002b70(HeapBlockHdr **head_pp, u32 count, HeapDesc *descs, u32 start, u32 end, u8 init_flag) {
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
