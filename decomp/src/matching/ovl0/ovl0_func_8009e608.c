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

typedef struct { u8 pad[0x18]; s8 f18; u8 pad2[7]; } Msg20;
extern s32 func_80035cac(u16, s32, Msg20 *);
extern s32 func_80061370(s32);
extern u8 *ovl0_D_800fd2c0;
void ovl0_func_8009e608(void) {
    Msg20 sp10;

    if (func_80061370(0) == 4 && ovl0_D_800fd2c0[0x2C] != 0 && ovl0_D_800fd2c0[0x2D] != 0) {
        sp10.f18 = 0xD;
        func_80035cac(*(u16 *)(ovl0_D_800fd2c0 + 0xF0), 9, &sp10);
    }
}
