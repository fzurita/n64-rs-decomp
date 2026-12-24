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
    u8 pad_0[0xc];
    s32 f_0xc[1];
    s32 f_0x10;
    u8 pad_14[0xf];
    u8 f_0x23;
} Unk80121710;

extern Unk80121710 D_80121710;
extern u32 func_80002b44(void);

void func_800637a0(void) {
    u8 i;
    for (i = 0; i < 1; i++) {
        D_80121710.f_0xc[i] = 0x19B;
    }
    D_80121710.f_0x23 = (func_80002b44() > 0x400000U);
    D_80121710.f_0x10 &= ~1;
    if (D_80121710.f_0x23) {
        D_80121710.f_0x10 |= 1;
    }
}
