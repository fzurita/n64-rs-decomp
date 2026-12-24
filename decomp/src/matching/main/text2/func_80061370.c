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

typedef struct M2cAutoElem_func_80061370_D_80128988 { u8 pad_0[0x294]; s32 f_0x294; u8 pad_end[0x8]; } M2cAutoElem_func_80061370_D_80128988;

extern u8 D_80128988;
s32 func_80061370(s32 arg0) {
    return ((M2cAutoElem_func_80061370_D_80128988 *)&D_80128988)[arg0].f_0x294;
}
