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
    u8 pad_0[5];
    u8 f_0x5;
    u8 f_0x6;
    u8 pad_7[5];
    s32 f_0xc;
    s32 f_0x10;
    u8 pad_14[4];
    s32 f_0x18[2];
    u8 f_0x20;
    u8 f_0x21;
    u8 f_0x22;
    u8 f_0x23;
    u8 pad_24[4];
    s32 f_0x28;
    u8 f_0x2c;
} Unk80121710;

typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s32 f_0x8[2];
    u8 f_0x10;
    u8 f_0x11;
    u8 f_0x12;
    u8 f_0x13;
    u8 pad_14[0x8e];
    u8 f_0xa2;
    u8 pad_a3[5];
    u8 f_0xa8;
    u8 f_0xa9;
    u8 pad_aa[2];
    s32 f_0xac;
} SaveData;

extern Unk80121710 D_80121710;
extern SaveData D_8012b160;
extern s32 D_80093c60;
extern u8 func_80077014(u8);
extern u8 func_80006ec8(s32, s32, s32, void *, void *, s32);
extern void func_80063d30(void);

static inline void save_flush(void) {
    u8 buf[0x10];
    D_8012b160.f_0xa2 = 0x6C;
    D_8012b160.f_0xa9 = D_80121710.f_0x23;
    D_8012b160.f_0xac = D_80121710.f_0x28;
    if (D_80093c60 == -1) {
        if (func_80006ec8(1, 0, 0, buf, &D_8012b160, 0xB0) == 0) {
            D_80121710.f_0x2c = 1;
        }
        if (func_80006ec8(1, 0, 1, buf, &D_8012b160, 0xB0) == 0) {
            D_80121710.f_0x2c = 1;
        }
    } else {
        func_80063d30();
    }
}

void func_80062c48(void) {
    u8 i;
    D_8012b160.f_0x0 = D_80121710.f_0x10;
    D_8012b160.f_0x4 = D_80121710.f_0xc & 0xAB;
    D_8012b160.f_0x8[0] = 0;
    D_8012b160.f_0x8[1] = 0;
    D_8012b160.f_0x10 = D_80121710.f_0x20;
    D_8012b160.f_0x11 = D_80121710.f_0x21;
    D_8012b160.f_0x12 = D_80121710.f_0x22;
    D_8012b160.f_0x13 = D_80121710.f_0x5;
    D_8012b160.f_0xa8 = D_80121710.f_0x6;
    for (i = 0; i < 29; i++) {
        u32 mask;
        if (D_80121710.f_0x18[i >> 5] & (mask = 1 << (i & 31))) {
            if (func_80077014(i) != 0) {
                D_8012b160.f_0x8[i >> 5] |= mask;
            }
        }
    }
    save_flush();
}
