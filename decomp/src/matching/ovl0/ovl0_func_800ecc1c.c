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

typedef struct { u8 pad0[0x1A]; u16 f1A; u8 pad1[8]; } BindEC;
typedef struct { u8 f0; u8 pad[0x29F]; } CraftEC;
extern s32 pad_record_flags_clear_by_channel(u8);
extern s32 func_8005c414(void);
extern s32 func_8008da34(s32, s32, s32);
extern BindEC ovl0_D_800fda08[];
extern u16 ovl0_D_800fdb98[];
extern u8 ovl0_D_800fe5e1;
extern s32 ovl0_D_800fe60c;
extern s32 ovl0_D_800fe610;
extern u8 D_801288c4;
extern CraftEC D_80128988[];
extern u8 D_80129408;
extern u8 D_801294f5;
s32 ovl0_func_800ecc1c(void) {
    s32 i;

    if (ovl0_D_800fe610 == 5) {
        ovl0_D_800fe610 = 0;
        ovl0_D_800fe60c &= ~1;
        if (ovl0_D_800fe5e1 != 0) {
            ovl0_D_800fe60c &= ~0x100;
        }
        D_801288c4 = 0;
        D_801294f5 = 0;
        func_8008da34(0x7F, 0x1F4, 0xFD);
        func_8008da34(0x7F, 0x1F4, 0xFE);
        func_8005c414();
        for (i = 0; i < 1; i++) {
            if (D_80128988[i].f0 != 0 && D_801288c4 == 0 && D_80129408 == 0) {
                ovl0_D_800fdb98[i] &= ~ovl0_D_800fda08[i].f1A;
            }
            pad_record_flags_clear_by_channel(i);
        }
    }
    return 1;
}
