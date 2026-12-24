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
    u8 pad_0[0xa2];
    u8 f_0xa2;
    u8 f_0xa3[6];
    u8 f_0xa9;
    u8 pad_aa[2];
    s32 f_0xac;
} SaveData;

typedef struct {
    u8 pad_0[0x23];
    u8 f_0x23;
    u8 pad_24[4];
    s32 f_0x28;
    u8 f_0x2c;
} Unk80121710;

extern SaveData D_8012b160;
extern Unk80121710 D_80121710;
extern s32 D_80093c60;
extern void func_800077ec(s32);
extern u8 func_80006ec8(s32, s32, s32, void *, void *, s32);

void func_80062dec(u8 arg0) {
    u8 buf[0x10];
    if (((D_8012b160.f_0xa3[arg0 / 8] >> (arg0 & 7)) & 1) == 0) {
        D_8012b160.f_0xa3[arg0 / 8] |= 1 << (arg0 & 7);
        if (D_80093c60 != -1) {
            func_800077ec(D_80093c60);
        }
        D_80093c60 = -1;
        D_8012b160.f_0xa2 = 0x6C;
        D_8012b160.f_0xa9 = D_80121710.f_0x23;
        D_8012b160.f_0xac = D_80121710.f_0x28;
        if (func_80006ec8(1, 0, 0, buf, &D_8012b160, 0xB0) == 0) {
            D_80121710.f_0x2c = 1;
        }
        if (func_80006ec8(1, 0, 1, buf, &D_8012b160, 0xB0) == 0) {
            D_80121710.f_0x2c = 1;
        }
    }
}
