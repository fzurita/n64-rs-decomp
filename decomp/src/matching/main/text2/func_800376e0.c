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

typedef struct { u16 prev; u16 next; u8 pad[0x68]; } Part_800376e0;
extern Part_800376e0 *func_800020c0(u32, s32);
extern void *func_8004c6f0(void *, s32, s32, s32, s32);
extern u8 *func_800592ac(void *);
extern u8 D_80031510[];
extern u8 D_8003151c[];
extern Part_800376e0 *D_801217a0;
extern u16 D_801217a4;
extern u8 *D_801217d4;
extern void *D_801217d8;
void func_800376e0(void) {
    s32 i;
    D_801217a0 = func_800020c0(0x3600, 0);
    for (i = 0; i < 128; i++) {
        D_801217a0[i].prev = (i != 0) ? (i - 1) : 0xFFFF;
        D_801217a0[i].next = (i != 127) ? (i + 1) : 0xFFFF;
    }
    D_801217a4 = 0;
    D_801217d8 = func_8004c6f0(D_80031510, 0, 0, 0, 0);
    D_801217d4 = func_800592ac(D_8003151c);
    for (i = 0; i < 128; i++) {
        D_801217d4[i * 4 + 3] = D_801217d4[i * 4 + 0x200];
    }
}
