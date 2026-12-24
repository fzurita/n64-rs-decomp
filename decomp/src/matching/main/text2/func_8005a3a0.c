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
    s32 f_0x0;
    s32 f_0x4;
    s32 f_0x8;
    u8 pad_c[3];
    u8 f_0xf;
} Action;

typedef struct {
    u16 f_0x0;
    u8 pad_2[0x26];
    s32 f_0x28;
    s32 f_0x2c;
    s32 f_0x30;
    u8 pad_34[4];
    Action act[3];
} UnkObj;

extern u8 D_80129470[];
extern s32 D_80128c30[];

void func_8005a3a0(UnkObj *arg0, u8 arg1) {
    Action *act;
    switch (arg0->f_0x0) {
    case 0x18:
        act = &arg0->act[0];
        if (arg0->f_0x28 != 0 && D_80129470[arg0->f_0x28 - 1] == 0) {
            return;
        }
        if (arg0->f_0x2c != 0 && D_80128c30[arg0->f_0x2c - 1] < arg0->f_0x30) {
            return;
        }
        break;
    case 0x19:
        act = &arg0->act[1];
        break;
    default:
        return;
    }
    if (arg1 != 1) {
        act++;
    }
    if (act->f_0x0 != 0) {
        D_80128c30[act->f_0x0 - 1] += act->f_0x4;
    }
    if (act->f_0x8 != 0) {
        D_80129470[act->f_0x8 - 1] = act->f_0xf;
    }
}
