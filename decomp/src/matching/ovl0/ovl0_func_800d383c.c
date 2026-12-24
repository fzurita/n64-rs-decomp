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
    u16 pad0;
    u16 idx;
} Ref_800d383c;

typedef struct {
    u16 type;
    u8 pad2[4];
    u16 unk6;
    u8 pad8[0xC0];
    s32 unkC8;
    s32 unkCC;
    u8 padD0[4];
    s32 unkD4;
    s32 unkD8;
    u8 padDC[0x40];
    s32 unk11C;
    s32 unk120;
    u8 pad124[0x10];
    s32 unk134;
    s32 unk138;
} Node_800d383c;

typedef struct {
    u8 pad0[0x34];
    Node_800d383c *unk34;
    u8 pad38[0x7A];
    u8 unkB2;
    u8 padB3[0x17];
    u16 unkCA[16];
    u8 unkEA[16];
    s16 unkFA;
    s8 unkFC;
    u8 unkFD;
} Obj_800d383c;

typedef struct {
    s32 unk0;
    Node_800d383c **nodes;
} Table_800d383c;

extern Table_800d383c *D_801281a8;

void ovl0_func_800d383c(Obj_800d383c *arg0) {
    if (arg0->unkFD == 0) {
        if (--arg0->unkFC <= 0) {
            Ref_800d383c *ref;
            s32 i;
            s32 hasNext;

            arg0->unkFD = 1;
            if (arg0->unkB2 == 0) {
                Node_800d383c *sub = arg0->unk34;
                if (sub->unk134 == 0) {
                    arg0->unkFA = 0;
                    return;
                }
                ref = (Ref_800d383c *)((u8 *)sub + (sub->unk138 + 0x134));
            } else {
                Node_800d383c *sub = arg0->unk34;
                if (sub->unkD4 == 0) {
                    arg0->unkFA = 0;
                    return;
                }
                ref = (Ref_800d383c *)((u8 *)sub + (sub->unkD8 + 0xD4));
            }

            for (i = 0, hasNext = 1; i < 16 && hasNext != 0; i++) {
                Node_800d383c *node = D_801281a8->nodes[ref->idx];
                arg0->unkCA[i] = node->unk6;
                arg0->unkEA[i] = 1;
                switch (node->type) {
                case 0x2F:
                    hasNext = node->unk134;
                    ref = (Ref_800d383c *)((u8 *)node + (node->unk138 + 0x134));
                    break;
                case 0x30:
                    hasNext = node->unk11C;
                    ref = (Ref_800d383c *)((u8 *)node + (node->unk120 + 0x11C));
                    break;
                case 0x34:
                    hasNext = node->unkD4;
                    ref = (Ref_800d383c *)((u8 *)node + (node->unkD8 + 0xD4));
                    break;
                case 0x31:
                case 0x35:
                    hasNext = node->unkC8;
                    ref = (Ref_800d383c *)((u8 *)node + (node->unkCC + 0xC8));
                    break;
                }
            }
            arg0->unkFA = i;
        }
    }
}
