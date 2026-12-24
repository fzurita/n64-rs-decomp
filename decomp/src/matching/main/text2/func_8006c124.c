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

typedef struct M2cAutoStruct_func_8006c124_arg0 { f32 f_0x0; f32 f_0x4; f32 f_0x8; } M2cAutoStruct_func_8006c124_arg0;
typedef struct M2cAutoStruct_func_8006c124_temp_v0 { u8 pad_0[0x24]; f32 f_0x24; f32 f_0x28; f32 f_0x2C; } M2cAutoStruct_func_8006c124_temp_v0;

extern f32 func_800188a4();
extern s32 D_801298ec;
void func_8006c124(M2cAutoStruct_func_8006c124_arg0 *arg0) {
    f32 sp10[3];
    M2cAutoStruct_func_8006c124_temp_v0 *temp_v0;
    temp_v0 = D_801298ec + 0x28;
    sp10[0] = arg0->f_0x0 - temp_v0->f_0x24;
    sp10[1] = arg0->f_0x4 - temp_v0->f_0x28;
    sp10[2] = arg0->f_0x8 - temp_v0->f_0x2C;
    func_800188a4(sp10);
}
