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
    s32 f_0xc[1];
    s32 f_0x10;
    u8 pad_14[4];
    s32 f_0x18[2];
    u8 f_0x20;
    u8 f_0x21;
    u8 f_0x22;
    u8 f_0x23;
} Unk80121710;

typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s32 f_0x8[2];
    u8 f_0x10;
    u8 f_0x11;
    u8 f_0x12;
    u8 f_0x13;
    u8 pad_14[0x94];
    u8 f_0xa8;
    u8 f_0xa9;
} SaveData;

extern Unk80121710 D_80121710;
extern SaveData D_8012b160;
extern u8 D_8012b209;
extern u8 func_80077014(u8);
extern void func_80062c48(void);

void func_80062aa4(void) {
    u8 i;
    D_80121710.f_0x10 = D_8012b160.f_0x0;
    for (i = 0; i < 1; i++) {
        D_80121710.f_0xc[i] = (D_80121710.f_0xc[i] & ~0xAB) | (D_8012b160.f_0x4 & 0xAB);
    }
    D_80121710.f_0x18[0] = 0;
    D_80121710.f_0x18[1] = 0;
    D_80121710.f_0x20 = D_8012b160.f_0x10;
    D_80121710.f_0x21 = D_8012b160.f_0x11;
    D_80121710.f_0x22 = D_8012b160.f_0x12;
    D_80121710.f_0x5 = D_8012b160.f_0x13;
    D_80121710.f_0x6 = D_8012b160.f_0xa8;
    for (i = 0; i < 29; i++) {
        u32 mask;
        if (D_8012b160.f_0x8[i >> 5] & (mask = 1 << (i & 31))) {
            if (func_80077014(i) != 0) {
                D_80121710.f_0x18[i >> 5] |= mask;
            }
        }
    }
    if (D_80121710.f_0x23 == 0) {
        D_80121710.f_0x10 &= ~1;
        if (D_8012b209 == 1) {
            func_80062c48();
        }
    } else if (D_8012b209 == 0) {
        D_80121710.f_0x10 |= 1;
        func_80062c48();
    }
}
