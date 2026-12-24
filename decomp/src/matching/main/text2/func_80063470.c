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

typedef struct { u8 f0; u8 f1; u8 f2; u8 f3; } S1710_80063470;
typedef struct { u8 pad[2]; u8 f2[1]; u8 f3[1]; u8 pad4; s8 f5; s8 f6; s8 f7; } S16e0_80063470;
extern s32 func_80007ff0(void *, s32, s32);
extern s8 func_80063f1c(u8, u8);
extern S16e0_80063470 D_801216e0;
extern S1710_80063470 D_80121710;
extern u8 D_80121748[];
void func_80063470(void) {
    u32 i;
    for (i = 0; i < 1; i++) {
        D_801216e0.f2[i] = D_80121710.f3;
        D_801216e0.f3[i] = func_80063f1c(D_80121710.f1, D_80121710.f3);
    }
    D_801216e0.f5 = 0;
    D_801216e0.f6 = 0;
    D_801216e0.f7 = 0;
    func_80007ff0(D_80121748, 0, 0x10);
}
