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
    u16 f_0x0;
    u8 pad_2[4];
    u16 f_0x6;
} UnkInner;

typedef struct {
    u8 pad_0[0xc];
    UnkInner *f_0xc;
} UnkObj;

extern u16 func_8003726c(void *, void *, s32, s32);
extern void func_80035cac(u16, s32, f32 *);
extern s32 D_800ccb04;
extern s32 D_800c5220;
extern s32 D_800c6ba8;
extern s32 D_800c17e0;
extern s32 D_800d92d0;

u16 func_8005a0d4(UnkObj *arg0) {
    f32 sp10;
    u16 id = 0xFFFF;
    switch (arg0->f_0xc->f_0x0) {
    case 0x0c:
    case 0x12:
    case 0x13:
    case 0x29:
    case 0x43:
        id = func_8003726c(&D_800ccb04, arg0, 0x22, 0x55);
        break;
    case 0x24:
    case 0x2c:
    case 0x48:
    case 0x4d:
        id = func_8003726c(&D_800c5220, arg0, 0x22, 0x55);
        break;
    case 0x21:
        id = func_8003726c(&D_800c6ba8, arg0, 0x22, 0x55);
        break;
    case 0x1f:
        id = func_8003726c(&D_800c17e0, arg0, 0x22, 0x55);
        break;
    case 0x3b:
    case 0x3c:
    case 0x3d:
    case 0x50:
        id = func_8003726c(&D_800d92d0, arg0, 0x22, 0x55);
        break;
    }
    sp10 = 1.0f / 30.0f;
    if (id != 0xFFFF) {
        arg0->f_0xc->f_0x6 = id;
        func_80035cac(id, 3, &sp10);
    }
    return id;
}
