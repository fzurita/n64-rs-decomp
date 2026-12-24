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

typedef struct M2cAutoStruct_func_8004aa7c_temp_v1 { u16 f_0x0; u8 pad_0[0x6]; s32 f_0x8; } M2cAutoStruct_func_8004aa7c_temp_v1;
typedef struct M2cAutoElem_func_8004aa7c_D_801298e8 { u8 pad_0[0x4]; void *f_0x4; u8 pad_end[0x13C]; } M2cAutoElem_func_8004aa7c_D_801298e8;

extern u8 D_80092c8c;
extern s32 D_80092c90;
extern s32 D_80092ce0;
extern s32 D_800fe5d0;
extern s32 D_800fe610;
extern s32 D_801298e8;
void func_8004aa7c(s32 arg0) {
    M2cAutoStruct_func_8004aa7c_temp_v1 *temp_v1;

    if ((D_800fe610 == 0) && ((temp_v1 = ((M2cAutoElem_func_8004aa7c_D_801298e8 *)&D_801298e8)[arg0].f_0x4, ((temp_v1->f_0x0 & 0x10) == 0)) || (temp_v1->f_0x8 == 3))) {
        D_80092c8c = 1;
        D_80092ce0 = D_80092c90;
        D_800fe5d0 |= 0x40;
    }
}
