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
    s32 unk0;
    u16 next;
    u16 prev;
} PoolNode;

extern void *func_800020c0(s32, s32);
extern PoolNode *D_80121780;
extern u16 D_80121784;

void func_80035930(void) {
    s32 i;

    D_80121780 = func_800020c0(0x4000, 0);
    for (i = 0; i < 0x800; i++) {
        D_80121780[i].unk0 = 0;
        D_80121780[i].prev = i - 1;
        D_80121780[i].next = i + 1;
    }
    D_80121784 = 2;
    D_80121780[0].prev = 0xFFFF;
    D_80121780[0].next = 1;
    D_80121780[1].prev = 0;
    D_80121780[1].next = 0xFFFF;
    D_80121780[1].prev = 0xFFFF;
    D_80121780[2].prev = 0xFFFF;
    D_80121780[0x7FF].next = 0xFFFF;
}
