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
    s8 unk4;
    s8 unk5;
    s8 unk6;
    u8 unk7;
    s32 unk8;
    s8 unkC;
    s8 unkD;
    u8 unkE;
    u8 unkF;
} Slot_800ebd1c;

extern Slot_800ebd1c ovl0_D_800fe2d0[48];

s32 ovl0_func_800ebd1c(s32 arg0, s8 arg1, s8 arg2, s8 arg3, s32 arg4, u8 arg5) {
    s32 i;

    for (i = 0; i < 48; i++) {
        if (ovl0_D_800fe2d0[i].unkE == 0) {
            break;
        }
    }
    if (i == 48) {
        return 0;
    }
    ovl0_D_800fe2d0[i].unkE = 1;
    ovl0_D_800fe2d0[i].unkD = 0;
    ovl0_D_800fe2d0[i].unkC = 0;
    ovl0_D_800fe2d0[i].unk0 = arg0;
    ovl0_D_800fe2d0[i].unk4 = arg1;
    ovl0_D_800fe2d0[i].unk5 = arg2;
    ovl0_D_800fe2d0[i].unk6 = arg3;
    ovl0_D_800fe2d0[i].unk8 = arg4;
    ovl0_D_800fe2d0[i].unk7 = arg5;
    return 1;
}
