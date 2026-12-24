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
    u16 buttons;
    u8 pad_2[2];
    u8 connected;
    u8 pad_5;
} PadState;

extern PadState D_80121758[];
extern u8 D_80121726;
extern f32 func_8006ebb8(u8);
extern f32 func_8006ebf8(u8);

u32 func_8006e8a4(u8 arg0) {
    u32 res = 0;
    f32 v;
    if (D_80121758[arg0].connected == 1) {
        res = D_80121758[arg0].buttons;
    }
    v = D_80121726 ? 0.0f : func_8006ebb8(arg0);
    if (v < -0.53f) res |= 0x800000;
    v = D_80121726 ? 0.0f : func_8006ebb8(arg0);
    if (v > 0.53f) res |= 0x400000;
    v = D_80121726 ? 0.0f : func_8006ebf8(arg0);
    if (v < -0.53f) res |= 0x100000;
    v = D_80121726 ? 0.0f : func_8006ebf8(arg0);
    if (v > 0.53f) res |= 0x200000;
    return res;
}
