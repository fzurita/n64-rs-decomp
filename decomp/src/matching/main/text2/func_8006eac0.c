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
    u8 f_0x0;
    u8 pad_1[0xf];
    s32 f_0x10;
    u8 pad_14[2];
    u8 f_0x16;
    u8 pad_17[0xc];
    u8 f_0x23;
} Unk80121710;

extern Unk80121710 D_80121710;

extern u16 func_8006e8a4(u8);
extern void func_80003724(void);
void func_8006eac0(u8 arg0) {
    while (1) {
        u16 r = D_80121710.f_0x16 ? 0 : (u16)func_8006e8a4(arg0);
        if (!r) break;
        func_80003724();
    }
}
