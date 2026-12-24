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

extern s32 func_800166d8(s32);
extern void func_80050dc0(s32, s32, s32, s32);
extern void func_80050e78(s32);
extern void sndSeqVolume(s32, s32, s32, s32);
extern void func_8008d91c(s32, s32, s32);
extern void ovl1_func_800a519c(s32, void *, f32);
extern void ovl1_func_800aaf9c(s32);

typedef struct {
    u8 pad0[0x44];
    s32 f44;
    u8 pad48[0x1C];
    s32 f64;
} Unk800bf050;

extern s32 ovl1_D_800befe0;
extern s32 ovl1_D_800bf03c;
extern s32 ovl1_D_800bf040;
extern Unk800bf050 ovl1_D_800bf050;
extern s32 ovl1_D_800bf310;

void ovl1_func_800a3694(void) {
    sndSeqVolume(0, 0x190, ovl1_D_800bf040, 1);
    func_8008d91c(0, 0x190, 0xFE);
    if (ovl1_D_800bf310 != 0) {
        ovl1_func_800aaf9c(ovl1_D_800bf310);
    }
    func_80050dc0(ovl1_D_800bf050.f44, 0, 0x10000000, 0);
    func_80050dc0(ovl1_D_800bf050.f64, 0, 0x10000000, 0);
    func_80050e78(ovl1_D_800bf050.f44);
    func_80050e78(ovl1_D_800bf050.f64);
    func_800166d8(1);
    ovl1_func_800a519c(ovl1_D_800bf03c, &ovl1_D_800befe0, 24.0f);
}
