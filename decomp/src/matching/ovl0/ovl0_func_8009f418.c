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

typedef struct { u8 pad[0x40]; u8 sub[0xB8]; } LinkF8;
extern LinkF8 *func_800020c0(s32, s32);
extern void func_8004dcec(const char *, s32, s32, s32);
extern s32 func_8004f3b0(const char *);
extern void func_80050af8(s32, void *);
extern void func_80050dc0(void *, s32, s32, s32);
extern const char ovl0_D_800963b0[];
extern const char ovl0_D_800963c8[];
extern LinkF8 *ovl0_D_800fd2d0;
extern s32 ovl0_D_800fd328;
extern s32 D_80121720;
void ovl0_func_8009f418(void) {
    s32 model;
    u32 i;
    ovl0_D_800fd2d0 = func_800020c0(0x3A20, 0);
    func_8004dcec(ovl0_D_800963b0, 0, 0, 0);
    model = func_8004f3b0(ovl0_D_800963c8);
    for (i = 0; i < 0x3C; i++) {
        func_80050af8(model, ovl0_D_800fd2d0[i].sub);
    }
    if (!(D_80121720 & 1)) {
        func_80050dc0(ovl0_D_800fd2d0[0].sub, 0, 0x30000000, 0);
    }
    ovl0_D_800fd328 = 0;
}
