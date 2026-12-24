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

extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern void func_80001f90(void);

extern u8 D_80101ad0;
extern HeapBlockHdr *D_80101b08;
extern HeapBlockHdr *D_80101af0;
extern HeapBlockHdr *D_80101aec;

void *func_800020c0(u32 size, u16 flags) {
    HeapBlockHdr *regions[2];
    u32 n_regions;
    u32 i;
    HeapBlockHdr *best;
    void *ret = NULL;

    if (size != 0) {
        osRecvMesg(&D_80101ad0, NULL, 1);
        size = (size + 0xF) & ~0xF;
        if (flags & 4) {
            func_80001f90();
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
