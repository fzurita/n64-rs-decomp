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
    u8 pad_0[0x14];
    s32 f_0x14;
    s32 f_0x18;
    f32 f_0x1c;
    f32 f_0x20;
    u8 pad_24[4];
    u8 f_0x28;
    u8 f_0x29;
    u8 f_0x2a;
    u8 pad_2b;
    s16 f_0x2c;
    u8 pad_2e[2];
} Unk800937d0;

extern Unk800937d0 D_800937d0[];
extern u8 D_80121710;

void func_8005ffe8(u8 *arg0) {
    arg0[0] = D_800937d0[D_80121710].f_0x28;
    arg0[1] = D_800937d0[D_80121710].f_0x29;
    arg0[2] = D_800937d0[D_80121710].f_0x2a;
}
