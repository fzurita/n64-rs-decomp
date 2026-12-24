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

typedef struct M2cAutoElem_func_8005ff64_D_800937d0 { u8 pad_0[0x18]; s32 f_0x18; u8 pad_end[0x14]; } M2cAutoElem_func_8005ff64_D_800937d0;

extern s32 D_800937d0;
extern u8 D_80121710;
s32 func_8005ff64(void) {
    return ((M2cAutoElem_func_8005ff64_D_800937d0 *)&D_800937d0)[D_80121710].f_0x18;
}
