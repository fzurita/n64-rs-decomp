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
    u8 f_0x0[4];
    u8 f_0x4;
    u8 f_0x5;
    u8 f_0x6[5];
    u8 pad_b;
    s32 f_0xc;
    u8 f_0x10;
    u8 pad_11[3];
} SaveSlot;

typedef struct {
    u8 pad_0;
    u8 f_0x1;
    u8 pad_2[0xa];
    u8 f_0xc[0x13];
    u8 f_0x1f;
    u8 pad_20[4];
    u8 f_0x24;
} Unk801216e0;

typedef struct {
    u8 pad_0[7];
    u8 f_0x7[5];
    s32 f_0xc;
} Unk80121710;

extern SaveSlot D_8012b0f0;
extern Unk801216e0 D_801216e0;
extern Unk80121710 D_80121710;
extern void func_80007d2c(void *, void *);
extern void func_80063620(SaveSlot *, u8 *);
extern void func_80063960(SaveSlot *, u8);

SaveSlot *func_80063538(u8 arg0) {
    func_80007d2c(&D_8012b0f0, D_80121710.f_0x7);
    D_8012b0f0.f_0x4 = D_801216e0.f_0x1;
    D_8012b0f0.f_0x5 = D_801216e0.f_0x1f;
    D_8012b0f0.f_0xc = D_80121710.f_0xc & 0x7FFE00;
    D_8012b0f0.f_0x10 = D_801216e0.f_0x24;
    func_80063620(&D_8012b0f0, D_801216e0.f_0xc);
    func_80063960(&D_8012b0f0, arg0);
    return &D_8012b0f0;
}
