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

extern s32 ovl1_func_800a5640(s32, void *, s32, u16, u16, s32, u8);

typedef struct {
    u8 pad[4];
    u16 f04;
    u16 f06;
} Unk800a55e0Sub;

typedef struct {
    u8 pad0[0xC];
    s32 f0C;
    Unk800a55e0Sub *f10;
    u8 pad14[0xC];
    s32 f20;
} Unk800a55e0;

void ovl1_func_800a55e0(s32 arg0, Unk800a55e0 *arg1, s32 arg2, u8 arg3) {
    Unk800a55e0Sub *sub = arg1->f10;
    s32 f0c = arg1->f0C;

    ovl1_func_800a5640(arg0, &arg1->f20, f0c, sub->f04, sub->f06, arg2, arg3);
}
