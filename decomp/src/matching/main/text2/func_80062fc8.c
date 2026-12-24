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
    u8 pad_14[0xc];
    u8 f_0x20;
    u8 f_0x21;
    u8 f_0x22;
    u8 f_0x23;
    u8 pad_24[8];
    u8 f_0x2c;
    u8 pad_2d[3];
} Unk80121710;

extern Unk80121710 D_80121710;
extern u8 D_801216e0[0x28];
extern u8 D_80121748[0x10];
extern void func_80007ff0(void *, s32, s32);
extern u32 func_80002b44(void);

void func_80062fc8(void) {
    u8 i;
    func_80007ff0(&D_80121710, 0, 0x30);
    func_80007ff0(D_801216e0, 0, 0x28);
    func_80007ff0(D_80121748, 0, 0x10);
    D_80121710.f_0x10 = 0x10;
    D_80121710.f_0x2c = 0;
    for (i = 0; i < 1; i++) {
        D_80121710.f_0xc[i] = 0x19B;
    }
    D_80121710.f_0x23 = (func_80002b44() > 0x400000U);
    D_80121710.f_0x10 &= ~1;
    if (D_80121710.f_0x23) {
        D_80121710.f_0x10 |= 1;
    }
    D_80121710.f_0x20 = 0x7F;
    D_80121710.f_0x21 = 0x7F;
    D_80121710.f_0x22 = 0x7F;
    D_80121710.f_0x10 &= ~0x80;
    D_80121710.f_0x10 &= ~0x04;
    D_80121710.f_0x10 &= ~0x08;
    D_80121710.f_0x10 |= 0x10;
}
