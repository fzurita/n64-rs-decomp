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
    u8 pad0[0x10];
    u32 pad_hi : 24;
    u32 b7 : 1;
    u32 pad64 : 3;
    u32 b3 : 1;
    u32 b2 : 1;
    u32 b1 : 1;
    u32 b0 : 1;
    u8 pad14[0xC];
    u8 vol[3];
} S1710_80062ef4;
extern void func_8005c54c(u8);
extern void func_8008d988(u8, s32, s32, s32);
extern void func_8008da28(u8);
extern S1710_80062ef4 D_80121710;
void func_80062ef4(void) {
    u8 music = D_80121710.vol[0];
    u8 effects = D_80121710.vol[1];
    u8 speech = D_80121710.vol[2];
    D_80121710.b1 = 0;
    D_80121710.b2 = 0;
    D_80121710.b3 = 0;
    if (music == 0) D_80121710.b1 = 1;
    if (effects == 0) D_80121710.b2 = 1;
    if (speech == 0) D_80121710.b3 = 1;
    func_8008d988(music, 0, 1, 0);
    func_8008d988(effects, 0, 0, 1);
    func_8005c54c(speech);
    func_8008da28(D_80121710.b7 ? 0x80 : 0);
}
