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
    s32 f0;
    f32 f4;
    u8 pad[4];
    s8 fC;
    s8 fD;
    u8 fE;
    u8 fF;
} Defer10;
extern Defer10 ovl0_D_800fe2d0[];
s32 ovl0_func_800ebd9c(s32 arg0, f32 arg1) {
    s32 i;
    for (i = 0; i < 0x30; i++) {
        if (ovl0_D_800fe2d0[i].fE == 0) {
            break;
        }
    }
    if (i == 0x30) {
        return 0;
    }
    ovl0_D_800fe2d0[i].fE = 1;
    ovl0_D_800fe2d0[i].fD = 0;
    ovl0_D_800fe2d0[i].fC = 1;
    ovl0_D_800fe2d0[i].f0 = arg0;
    ovl0_D_800fe2d0[i].f4 = arg1;
    return 1;
}
