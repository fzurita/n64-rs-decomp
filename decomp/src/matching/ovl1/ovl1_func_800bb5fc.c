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

typedef struct StarCfg {
    u16 f00;
    u16 f02;
    u8 pad04[0x0E];
    u8 f12;
    u8 pad13[0x07];
    u8 f1A;
    u8 f1B;
    u8 f1C;
    u8 pad1D;
    u16 f1E;
    u16 f20;
    u16 f22;
    u16 f24;
} StarCfg;

extern s32 func_8005afcc(s32, s32);
extern u8 func_8005b368(s32);
extern void func_8008d91c(s32, s32, s32);
extern s32 func_8008df84(StarCfg *);
extern StarCfg ovl1_D_800c0810;
extern s32 D_801294f0;

void ovl1_func_800bb5fc(void) {
    func_8005b368(0x1D);
    func_8005afcc(D_801294f0, 0x3B);
    func_8008d91c(0x7F, 0x32, 0xFE);
    func_8008d91c(0x78, 0x32, 0xFD);
    ovl1_D_800c0810.f00 = 0xA0;
    ovl1_D_800c0810.f1A = 1;
    ovl1_D_800c0810.f02 = 0x9B;
    ovl1_D_800c0810.f12 = 0x78;
    ovl1_D_800c0810.f1B = 0x41;
    ovl1_D_800c0810.f1E = 0x51E;
    ovl1_D_800c0810.f20 = 0xF5C;
    ovl1_D_800c0810.f22 = 0x1999;
    ovl1_D_800c0810.f1C = 1;
    ovl1_D_800c0810.f24 = 0x800;
    func_8008df84(&ovl1_D_800c0810);
}
