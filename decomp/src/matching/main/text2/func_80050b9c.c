typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct ListItem {
    struct ListItem *next;
    struct ListItem *prev;
    s32 val;
    u8 padC[0x5C - 0xC];
} ListItem;

typedef struct {
    u8 pad0[0x10];
    ListItem *head;
    u8 pad14[0x4C - 0x14];
} Slot4C;

typedef struct {
    u16 count;
    u16 limit;
} SubHdr;

typedef struct {
    u16 pad0;
    u16 limit;
    s32 data[1];
} TableInfo;

typedef struct {
    u8 pad0[0x14];
    SubHdr *sub;
    TableInfo *tables[1];
} ModelHdr;

typedef struct {
    ModelHdr *hdr;
    u8 pad4[6];
    s8 curTable;
    u8 padB;
    Slot4C slots[1];
} Container;

void func_80050b9c(Container *arg0, s32 arg1) {
    TableInfo *tbl = arg0->hdr->tables[arg1];

    if (tbl != NULL) {
        SubHdr *sub = arg0->hdr->sub;
        s32 *src = tbl->data;

        if (sub->limit >= tbl->limit) {
            s32 count = sub->count;
            s32 i = 0;
            ListItem *cur = (ListItem *)&arg0->slots[count];

            if (count != 0) {
                ListItem **headp = &arg0->slots[0].head;
                s32 *vp = &cur->val;

                do {
                    ListItem *prev = NULL;

                    if (*src != 0) {
                        *headp = cur;
                    inner:
                        cur->next = (src[1] != 0) ? (cur + 1) : NULL;
                        do {
                            *(ListItem **)(vp - 1) = prev;
                            prev = cur;
                        } while (0);
                        cur++;
                        *vp = *src++;
                        vp += 23;
                        if (*src != 0) {
                            goto inner;
                        }
                    } else {
                        *headp = NULL;
                    }
                    i++;
                    headp += 19;
                    src++;
                } while (i < count);
            }
            if ((((u32)count << 1) & 1U)) {
                do { do { do { do {
                    arg0->curTable = count;
                    arg0->padB = count;
                    arg0->pad4[0] = count;
                    arg0->pad4[1] = count;
                    arg0->pad4[2] = count;
                    arg0->pad4[3] = count;
                } while (0); } while (0); } while (0); } while (0);
                do { do { do {
                    arg0->pad4[4] = (s8)(u32)cur;
                    arg0->pad4[5] = (s8)(u32)cur;
                } while (0); } while (0); } while (0);
            }
            arg0->curTable = arg1;
        }
    }
}
