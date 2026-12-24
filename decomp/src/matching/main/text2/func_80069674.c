/* @rodata_f32 0x3f000000=D_80033ecc */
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
#include "f5_fpu_intrinsics.h"

typedef struct M2cAutoStruct_func_80069674_arg1 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_80069674_arg1;
typedef struct M2cAutoStruct_func_80069674_arg2 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_80069674_arg2;
typedef struct M2cAutoStruct_func_80069674_temp_s0 { u8 pad_0[0x4]; f32 f_0x4; f32 f_0x8; f32 f_0xC; f32 f_0x10; f32 f_0x14; f32 f_0x18; f32 f_0x1C; f32 f_0x20; } M2cAutoStruct_func_80069674_temp_s0;
typedef struct M2cAutoStruct_func_80069674_temp_s1 { void *f_0x0; u8 pad_0[0x24]; f32 f_0x28; } M2cAutoStruct_func_80069674_temp_s1;
typedef struct M2cAutoStruct_func_80069674_temp_s2 { u8 pad_0[0x5C]; f32 f_0x5C; u8 pad_1[0x8]; f32 f_0x68; } M2cAutoStruct_func_80069674_temp_s2;
typedef struct M2cAutoStruct_func_80069674_temp_s3 { u8 pad_0[0x4]; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_80069674_temp_s3;
typedef struct M2cAutoStruct_func_80069674_temp_s4 { u8 pad_0[0x4]; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_80069674_temp_s4;

extern void func_80013e38();
extern void func_8001700c();
extern f32 func_8002bad0(f32);
extern void * func_8003750c();
extern void * func_8003752c();
extern void func_800513b0(void *, void *, f32);
void func_80069674(u16 arg0, M2cAutoStruct_func_80069674_arg1 *arg1, M2cAutoStruct_func_80069674_arg2 *arg2) {
    f32 sp10[12];
    f32 sp40[12];
    f32 sp70[3];
    f32 sp80[3];
    M2cAutoStruct_func_80069674_temp_s0 *temp_s0;
    M2cAutoStruct_func_80069674_temp_s3 *temp_s3;
    M2cAutoStruct_func_80069674_temp_s4 *temp_s4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    s32 temp_s7;
    M2cAutoStruct_func_80069674_temp_s1 *temp_s1;
    M2cAutoStruct_func_80069674_temp_s2 *temp_s2;
    temp_s7 = arg0;
    temp_s1 = (*(s32 **)((s8 *)(func_8003750c(temp_s7)) + (0xC)));
    temp_s0 = (unsigned char *)(temp_s1) + 0x28;
    temp_s2 = temp_s1->f_0x0;
    temp_s4 = (unsigned char *)(temp_s2) + 0x5C;
    func_80013e38(temp_s0, temp_s4, sp70);
    temp_s3 = (unsigned char *)(temp_s2) + 0x68;
    func_80013e38(temp_s0, temp_s3, sp80);
    temp_f4 = temp_s1->f_0x28;
    temp_f0 = temp_s0->f_0xC;
    temp_f2 = temp_s0->f_0x18;
    arg1->f_0x0 = (f32) ((temp_s2->f_0x68 - temp_s2->f_0x5C) * sqrtf((temp_f4 * temp_f4) + (temp_f0 * temp_f0) + (temp_f2 * temp_f2)));
    temp_f4_2 = temp_s0->f_0x4;
    temp_f0_2 = temp_s0->f_0x10;
    temp_f2_2 = temp_s0->f_0x1C;
    arg1->f_0x4 = (f32) ((temp_s3->f_0x4 - temp_s4->f_0x4) * sqrtf((temp_f4_2 * temp_f4_2) + (temp_f0_2 * temp_f0_2) + (temp_f2_2 * temp_f2_2)));
    temp_f4_3 = temp_s0->f_0x8;
    temp_f0_3 = temp_s0->f_0x14;
    temp_f2_3 = temp_s0->f_0x20;
    arg1->f_0x8 = (f32) ((temp_s3->f_0x8 - temp_s4->f_0x8) * sqrtf((temp_f4_3 * temp_f4_3) + (temp_f0_3 * temp_f0_3) + (temp_f2_3 * temp_f2_3)));
    if (arg2 != NULL) {
        arg2->f_0x0 = sp70[0] + ((sp80[0] - sp70[0]) * 0.5f);
        arg2->f_0x4 = (f32) (sp70[1] + ((sp80[1] - sp70[1]) * 0.5f));
        arg2->f_0x8 = (f32) (sp70[2] + ((sp80[2] - sp70[2]) * 0.5f));
        func_800513b0(sp40, func_8003752c(temp_s7), 1.0f);
        func_8001700c(sp10, sp40);
        func_80013e38(sp10, arg2, arg2);
    }
}
