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
    s32 unk0;
    s32 unk4;
    u8 unk8;
} StructC028;

extern s32 func_8000a9d0(s32, s32);
extern StructC028 D_8010c028;

s32 func_80012fb8(s32 arg0, u8 *arg1, u8 arg2, s32 *arg3, s32 arg4) {
    u8 base;

    if (D_8010c028.unk8 + arg2 >= 0x41) {
        arg0 = func_8000a9d0(arg0, arg4);
    }
    base = D_8010c028.unk8 * 4;
    arg1[1] = base;
    if (arg2 == 1) {
        arg1[0] = base;
        arg1[3] = base;
        arg1[2] = base;
    } else {
        arg1[2] = base + 4;
        arg1[3] = base + 8;
        if (arg2 == 3) {
            arg1[0] = arg1[1];
        } else {
            arg1[0] = base + 0xC;
        }
    }
    *arg3 = D_8010c028.unk4 + (D_8010c028.unk8 * 4);
    D_8010c028.unk8 += arg2;
    return arg0;
}
