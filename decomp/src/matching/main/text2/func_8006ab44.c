/* @rodata_f32 0x3f000000=D_80033fb4 */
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

typedef struct M2cAutoStruct_func_8006ab44_arg1 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_8006ab44_arg1;
typedef struct M2cAutoStruct_func_8006ab44_arg2 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_8006ab44_arg2;
typedef struct M2cAutoStruct_func_8006ab44_arg3 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_8006ab44_arg3;

extern void func_80013e38();
extern void * func_8003752c();
extern void func_800513b0(void *, void *, f32);
extern void func_80069674();
void func_8006ab44(u16 arg0, M2cAutoStruct_func_8006ab44_arg1 *arg1, M2cAutoStruct_func_8006ab44_arg2 *arg2, M2cAutoStruct_func_8006ab44_arg3 *arg3, f32 arg4) {
    f32 sp10[3];
    f32 sp20[3];
    f32 sp30[3];
    f32 sp40[12];
    s32 temp_s0;
    temp_s0 = arg0;
    func_800513b0(sp40, func_8003752c(temp_s0), 1.0f);
    func_80069674(temp_s0, sp10, sp20);
    sp30[0] = sp20[0] - (sp10[0] * 0.5f * arg4);
    sp30[1] = sp20[1] + (sp10[1] * 0.5f * arg4);
    sp30[2] = sp20[2] - (sp10[2] * 0.5f * arg4);
    func_80013e38(sp40, sp30, arg1);
    sp30[0] = sp20[0] + (sp10[0] * 0.5f * arg4);
    sp30[1] = sp20[1] + (sp10[1] * 0.5f * arg4);
    sp30[2] = sp20[2] - (sp10[2] * 0.5f * arg4);
    func_80013e38(sp40, sp30, sp30);
    arg2->f_0x0 = (f32) (sp30[0] - arg1->f_0x0);
    arg2->f_0x4 = (f32) (sp30[1] - arg1->f_0x4);
    arg2->f_0x8 = (f32) (sp30[2] - arg1->f_0x8);
    sp30[0] = sp20[0] - (sp10[0] * 0.5f * arg4);
    sp30[1] = sp20[1] + (sp10[1] * 0.5f * arg4);
    sp30[2] = sp20[2] + (sp10[2] * 0.5f * arg4);
    func_80013e38(sp40, sp30, sp30);
    arg3->f_0x0 = (f32) (sp30[0] - arg1->f_0x0);
    arg3->f_0x4 = (f32) (sp30[1] - arg1->f_0x4);
    arg3->f_0x8 = (f32) (sp30[2] - arg1->f_0x8);
}
