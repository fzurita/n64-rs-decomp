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
    u16 next;
    u16 prev;
    s32 unk4;
    void *unk8;
} NodeC;

extern void *func_800020c0(s32, s32);
extern NodeC D_80129bf0[96];
extern u16 D_8012a064;
extern u16 D_8012a070;
extern u16 D_8012a080[25];
extern u16 D_8012a0b2;
extern u16 D_8012a0b4;
extern void *D_8012a0b8;
extern u8 D_8012a0c0[96];
extern u8 D_8012a120;
extern s32 D_8012a124;
extern u16 D_8012b030;
extern u8 D_8012b038[128];

void func_8004dbe0(void) {
    s32 i;
    u8 *p;

    for (i = 0; i < 96; i++) {
        D_80129bf0[i].next = i + 1;
    }
    D_8012a064 = 0xFFFF;
    for (i = 0; i < 25; i++) {
        D_8012a080[i] = 0xFFFF;
    }
    for (i = 0; i < 128; i++) {
        D_8012b038[i] = i + 1;
    }
    D_8012b030 = 0x7F;
    D_8012a070 = 0;
    D_8012a0b4 = 0;
    D_8012a0b2 = 0;
    D_8012a0b8 = func_800020c0(0x4380, 0);
    i = 95;
    p = &D_8012a0c0[i];
    do {
        *p-- = i--;
    } while (i >= 0);
    i = 96;
    D_8012a120 = i;
    D_8012a124 = 0;
}
