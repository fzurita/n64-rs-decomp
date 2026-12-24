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

typedef struct { u8 b[4]; } Bytes4;
typedef struct { u16 f0; u16 f2; Bytes4 f4; u8 pad8[4]; u16 fC; u16 padE; s32 f10; u8 pad14[0x10]; } Elem24;
typedef struct { u16 flags; u16 idx; } Slot4;
typedef struct { u16 f0; u8 f2; u8 pad3; u16 f4; Bytes4 f6; u8 padA[2]; s32 fC; s32 f10; } OutD474;

extern u16 func_8001917c(u16);
extern Slot4 *D_8010c034;
extern Elem24 *D_8011ab08;

s32 func_8001d474(u16 arg0, OutD474 *arg1) {
    Slot4 *s = (Slot4 *)((u32)(arg0 * 4) + (u32)D_8010c034);
    if (s->flags & 1) {
        u16 idx = s->idx;
        arg1->f0 = arg0;
        arg1->fC = D_8011ab08[idx].fC;
        arg1->f10 = D_8011ab08[idx].f10;
        arg1->f6 = D_8011ab08[idx].f4;
        arg1->f4 = func_8001917c(D_8011ab08[idx].f0);
        arg1->f2 = 0;
        return 1;
    }
    return 0;
}
