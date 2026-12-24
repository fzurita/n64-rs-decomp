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
    u8 pad4[0xB8 - 4];
} ThingB8;

typedef struct {
    u16 prev;
    u16 next;
    s32 unk4;
    s32 unk8;
} NodeC;

extern NodeC *D_801281e4;
extern ThingB8 *D_8012862c;

void func_800406d4(void) {
    u16 id;
    s32 i;

    id = D_8012862c[2].next;
    if (id != 0xFFFF) {
        D_8012862c[id].prev = D_8012862c[4].prev;
        D_8012862c[D_8012862c[4].prev].next = id;
        while (D_8012862c[id].next != 0xFFFF) {
            id = D_8012862c[id].next;
        }
        D_8012862c[id].next = 4;
        D_8012862c[4].prev = id;
    }
    for (i = 2; i > 0; i--) {
        D_8012862c[i].next = D_8012862c[i - 1].next;
        if (D_8012862c[i].next != 0xFFFF) {
            D_8012862c[D_8012862c[i].next].prev = i;
        }
    }
    D_8012862c[0].next = 0xFFFF;

    id = D_801281e4[2].next;
    if (id != 0xFFFF) {
        D_801281e4[id].prev = D_801281e4[4].prev;
        D_801281e4[D_801281e4[4].prev].next = id;
        while (D_801281e4[id].next != 0xFFFF) {
            id = D_801281e4[id].next;
        }
        D_801281e4[id].next = 4;
        D_801281e4[4].prev = id;
    }
    for (i = 2; i > 0; i--) {
        D_801281e4[i].next = D_801281e4[i - 1].next;
        if (D_801281e4[i].next != 0xFFFF) {
            D_801281e4[D_801281e4[i].next].prev = i;
        }
    }
    D_801281e4[0].next = 0xFFFF;
}
