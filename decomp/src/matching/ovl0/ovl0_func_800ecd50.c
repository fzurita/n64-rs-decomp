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

typedef struct { s8 f0[4]; u8 f4; } S_1216e0;
typedef struct { u8 pad[0x10]; s32 f10; s32 f14; s32 f18; } S_121710;
extern void ovl0_func_800e1744(s32, s32, s32, s32);
extern void ovl0_func_800f09f4(void);
extern s32 ovl0_D_800fe5d0;
extern f32 ovl0_D_800fe5dc;
extern u8 ovl0_D_800fe5e0;
extern u8 ovl0_D_800fe608;
extern s32 ovl0_D_800fe610;
extern S_1216e0 D_801216e0;
extern u8 D_801216e4;
extern S_121710 D_80121710;
extern s32 D_80121740;
s32 ovl0_func_800ecd50(s32 arg0) {
    if (ovl0_D_800fe610 != 0) {
        return 0;
    }
    if (arg0 == 3) {
        ovl0_D_800fe610 = 3;
    } else if (arg0 == 2) {
        ovl0_D_800fe610 = 4;
    } else {
        if (D_80121710.f10 & 0x20) {
            ovl0_D_800fe5d0 |= 1;
            D_801216e4 = 4;
            return 1;
        }
        ovl0_func_800f09f4();
        if (D_80121740 == 0x10) {
            ovl0_D_800fe5d0 |= 4;
            return 1;
        }
        if (D_80121710.f18 & 0x400000) {
            D_801216e0.f0[ovl0_D_800fe608]++;
        }
        if (--D_801216e0.f0[ovl0_D_800fe608] == 0) {
            D_801216e0.f4 = 3;
            ovl0_D_800fe5d0 |= 1;
        } else {
            ovl0_func_800e1744(0x1D, 0x37, 0, 1);
            ovl0_D_800fe610 = 1;
        }
    }
    ovl0_D_800fe5e0 = 0;
    ovl0_D_800fe5dc = 0.0f;
    return 1;
}
