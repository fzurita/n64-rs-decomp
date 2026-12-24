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
    u16 prev;
    u16 next;
    s32 unk4;
    s32 unk8;
} NodeC;

extern NodeC *D_801281e4;
extern s32 D_80128614;

void func_8003f804(void) {
    s32 i;

    for (i = 5; i < D_80128614; i++) {
        D_801281e4[i].prev = i - 1;
        D_801281e4[i].next = i + 1;
    }
    D_801281e4[5].prev = 3;
    D_801281e4[D_80128614 - 1].next = 4;
    for (i = 0; i < 3; i++) {
        D_801281e4[i].next = 0xFFFF;
        D_801281e4[i].prev = 0xFFFF;
    }
    D_801281e4[3].prev = 0xFFFF;
    D_801281e4[3].next = 5;
    D_801281e4[4].prev = D_80128614 - 1;
    D_801281e4[4].next = 0xFFFF;
}
