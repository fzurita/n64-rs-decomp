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

typedef struct BlockNode {
    struct BlockNode *next;
    struct BlockNode *prev;
    u32 data[64];
} BlockNode;

typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[0x1C];
    u32 f2C;
    u8 pad30[0x14];
    BlockNode *f44[2];
    BlockNode *f4C[2];
    u8 pad54[4];
    BlockNode *f58;
} Obj8890;

void func_80008890(Obj8890 *arg0) {
    if ((arg0->flags & 0x10) && (arg0->flags & 0x60)) {
        BlockNode *p2;
        BlockNode *p1;
        BlockNode *pt;
        s32 i;

        arg0->flags &= ~0x60;
        p2 = arg0->f44[(arg0->f2C & 0x80000000U) == 0];
        pt = arg0->f58;
        p1 = arg0->f4C[(arg0->f2C & 0x80000000U) == 0];
        while (p2->next != NULL) {
            p2 = p2->next;
        }
        while (p1->next != NULL) {
            p1 = p1->next;
        }
        while (pt->next != NULL) {
            pt = pt->next;
        }
        i = 0;
        while (p2 != NULL || p1 != NULL) {
            u32 entry = pt->data[i++];
            u32 *cmd = (u32 *)((entry & 0xFFFFFF) | 0x80000000U);
            switch (entry >> 24) {
            case 0:
                cmd[1] = (u32)p2->data;
                p2 = p2->prev;
                break;
            case 1:
                cmd[1] = (u32)p1->data;
                p1 = p1->prev;
                break;
            }
            if (i == 0x40) {
                pt = pt->prev;
                i = 0;
            }
        }
    }
}
