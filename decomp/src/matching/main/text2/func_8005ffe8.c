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

typedef struct M2cAutoStruct_func_8005ffe8_arg0 { u8 f_0x0; u8 f_0x1; u8 f_0x2; } M2cAutoStruct_func_8005ffe8_arg0;
typedef struct M2cAutoElem_func_8005ffe8_D_800937d0 { u8 pad_0[0x28]; u8 f_0x28; u8 f_0x29; u8 f_0x2A; u8 pad_end[0x5]; } M2cAutoElem_func_8005ffe8_D_800937d0;

extern s32 D_800937d0;
extern u8 D_80121710;
void func_8005ffe8(M2cAutoStruct_func_8005ffe8_arg0 *arg0) {
    arg0->f_0x0 = (u8) ((M2cAutoElem_func_8005ffe8_D_800937d0 *)&D_800937d0)[D_80121710].f_0x28;
    arg0->f_0x1 = (u8) ((M2cAutoElem_func_8005ffe8_D_800937d0 *)&D_800937d0)[D_80121710].f_0x29;
    arg0->f_0x2 = (u8) ((M2cAutoElem_func_8005ffe8_D_800937d0 *)&D_800937d0)[D_80121710].f_0x2A;
}
