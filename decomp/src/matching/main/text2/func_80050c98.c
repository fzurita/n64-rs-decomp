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
    u8 name[9];
    u8 idx;
} EntryA;

typedef struct {
    u8 pad0[0x14];
    s32 *unk14;
    u8 pad18[0x10];
    EntryA *unk28;
} Header;

typedef struct {
    Header *hdr;
    u8 pad4[8];
    u8 slots[1][0x4C];
} Container;

void *func_80050c98(Container *arg0, u8 *arg1, s32 *arg2) {
    EntryA *p = arg0->hdr->unk28;

    if (p == NULL) {
        return NULL;
    }
    while (p->name[0] != 0) {
        s32 i;
        for (i = 0; i < 9; i++) {
            if (p->name[i] != arg1[i]) {
                break;
            }
            if (p->name[i] == 0) {
                if (arg2 != NULL) {
                    *arg2 = *(s32 *)((u8 *)arg0->hdr->unk14 + (p->idx << 3) + 8);
                }
                return &arg0->slots[p->idx];
            }
        }
        p++;
    }
    return NULL;
}
