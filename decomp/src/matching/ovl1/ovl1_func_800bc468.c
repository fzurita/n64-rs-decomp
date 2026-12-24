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

typedef struct Shuttle {
    u8 f00;
    s8 f01;
    u8 pad02[2];
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    u8 pad14[0x3C];
} Shuttle;

typedef struct Entry10 {
    s32 f00;
    u8 pad04[0x0C];
} Entry10;

extern void *func_800020c0(s32, s32);
extern s16 func_80003b60(void);
extern void func_80007ff0(void *, s32, s32);
extern void func_8004dcec(s32, s32, s32, s32);
extern void func_8006e5c0(void);
extern Entry10 ovl1_D_800be598[];

Shuttle *ovl1_func_800bc468(void) {
    Shuttle *s;
    u8 i;

    s = func_800020c0(0x50, 0);
    func_80007ff0(s, 0, 0x50);
    for (i = 0; i < 0x12; i++) {
        func_8004dcec(ovl1_D_800be598[i].f00, 0, 0, 0);
    }
    func_8006e5c0();
    s->f00 = 2;
    s->f01 = func_80003b60() % 0x12;
    s->f04 = 0;
    s->f08 = 0;
    s->f10 = 0;
    return s;
}
