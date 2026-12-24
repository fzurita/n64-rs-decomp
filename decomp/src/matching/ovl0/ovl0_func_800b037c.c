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
    u16 f0;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
} Struct6;

typedef struct {
    s32 f0;
    u16 f4;
    u8 f6;
    u8 f7;
} DemoFrame;

extern s32 ovl0_D_800fb6d0;
extern s32 ovl0_D_800fe5d0;
extern u8 D_801216e4;
extern Struct6 D_80121758[];

void ovl0_func_800b037c(s32 arg0, DemoFrame *arg1) {
    if (ovl0_D_800fb6d0 == 0x348 || (D_80121758[arg0].f0 != 0 && D_80121758[arg0].f4 == 1)) {
        ovl0_D_800fe5d0 |= 1;
        if (D_80121758[arg0].f0 != 0) {
            D_801216e4 = 5;
        } else {
            D_801216e4 = 4;
        }
    }
    if (ovl0_D_800fb6d0 < 0x384) {
        D_80121758[arg0].f2 = arg1[ovl0_D_800fb6d0].f6;
        D_80121758[arg0].f3 = arg1[ovl0_D_800fb6d0].f7;
        D_80121758[arg0].f0 = arg1[ovl0_D_800fb6d0].f4;
        ovl0_D_800fb6d0++;
    } else {
        D_80121758[arg0].f2 = 0;
        D_80121758[arg0].f3 = 0;
        D_80121758[arg0].f0 = 0;
    }
    D_80121758[arg0].f4 = 1;
}
