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

typedef struct M2cAutoElem_func_80060084_D_800937d0 { u8 pad_0[0x2C]; s16 f_0x2C; u8 pad_end[0x2]; } M2cAutoElem_func_80060084_D_800937d0;

extern s32 D_800937d0;
extern u8 D_80121710;
s16 func_80060084(void) {
    return ((M2cAutoElem_func_80060084_D_800937d0 *)&D_800937d0)[D_80121710].f_0x2C;
}
