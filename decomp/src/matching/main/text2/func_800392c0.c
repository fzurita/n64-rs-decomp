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

extern void *func_800020c0(s32, s32);
extern u16 D_80127b90;
extern u16 D_80127b98;
extern NodeC *D_80127b9c;

void func_800392c0(s32 arg0) {
    s32 i;
    u16 inv;

    D_80127b9c = func_800020c0(arg0 * 0xC, 0);
    for (i = 0; i < arg0; i++) {
        D_80127b9c[i].prev = i - 1;
        D_80127b9c[i].next = i + 1;
        D_80127b9c[i].unk8 = 0;
    }
    inv = 0xFFFF;
    D_80127b98 = inv;
    D_80127b90 = 0;
    D_80127b9c[arg0 - 1].next = inv;
    D_80127b9c[0].prev = inv;
}
