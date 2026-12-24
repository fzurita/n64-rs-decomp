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

typedef struct M2cAutoStruct_ovl0_func_800b8a04_arg0 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_ovl0_func_800b8a04_arg0;
typedef struct M2cAutoStruct_ovl0_func_800b8a04_arg1 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_ovl0_func_800b8a04_arg1;
typedef struct M2cAutoStruct_ovl0_func_800b8a04_arg2 { u8 pad_0[0x10]; f32 f_0x10; f32 f_0x14; f32 f_0x18; f32 f_0x1C; f32 f_0x20; f32 f_0x24; } M2cAutoStruct_ovl0_func_800b8a04_arg2;

extern void func_80013f98();
void ovl0_func_800b8a04(M2cAutoStruct_ovl0_func_800b8a04_arg0 *arg0, M2cAutoStruct_ovl0_func_800b8a04_arg1 *arg1, M2cAutoStruct_ovl0_func_800b8a04_arg2 *arg2) {
    f32 sp10[3];
    func_80013f98(sp10, (unsigned char *)(arg2) + 0x1C, (unsigned char *)(arg2) + 0x10);
    arg0->f_0x0 = (f32) (arg0->f_0x0 + ((sp10[0] * arg1->f_0x0) + (arg2->f_0x1C * arg1->f_0x4) + (arg2->f_0x10 * arg1->f_0x8)));
    arg0->f_0x4 = (f32) (arg0->f_0x4 + ((sp10[1] * arg1->f_0x0) + (arg2->f_0x20 * arg1->f_0x4) + (arg2->f_0x14 * arg1->f_0x8)));
    arg0->f_0x8 = (f32) (arg0->f_0x8 + ((sp10[2] * arg1->f_0x0) + (arg2->f_0x24 * arg1->f_0x4) + (arg2->f_0x18 * arg1->f_0x8)));
}
