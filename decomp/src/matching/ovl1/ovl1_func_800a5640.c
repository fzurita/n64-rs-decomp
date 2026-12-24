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

extern s32 func_800020c0();
extern s32 func_80007ff0();
extern s32 func_80058cc0();
extern s32 ovl1_D_800bfa50;
extern u16 ovl1_D_800bfa52;
void ovl1_func_800a5640(s32 arg0, void *arg1, s32 arg2, s16 arg3, s32 arg4, f32 arg5, u8 arg6) {
    s32 temp_s3;
    void *temp_v0;
    void *temp_v0_2;

    temp_v0 = func_800020c0(0x30, 0);
    (*(s32 **)(arg1)) = temp_v0;
    temp_v0_2 = func_800020c0(0x30, 0);
    (*(s32 **)((s8 *)(arg1) + (4))) = temp_v0_2;
    func_80007ff0(temp_v0, 0, 0x30);
    func_80007ff0(temp_v0_2, 0, 0x30);
    (*(s32 *)((s8 *)(arg1) + (8))) = arg2;
    (*(s16 *)((s8 *)(arg1) + (0x10))) = arg3;
    temp_s3 = arg6;
    (*(f32 *)((s8 *)(arg1) + (0xC))) = arg5;
    (*(s16 *)((s8 *)(arg1) + (0x12))) = (s16) arg4;
    (*(s32 **)((s8 *)(temp_v0) + (0xC))) = &ovl1_D_800bfa50;
    (*(u16 **)((s8 *)(temp_v0_2) + (0xC))) = &ovl1_D_800bfa52;
    (*(s16 *)((s8 *)(temp_v0_2) + (0xA))) = 1;
    (*(s16 *)((s8 *)(temp_v0_2) + (8))) = 1;
    (*(s16 *)((s8 *)(temp_v0) + (0xA))) = 1;
    (*(s16 *)((s8 *)(temp_v0) + (8))) = 1;
    (*(s32 *)((s8 *)(temp_v0_2) + (0x14))) = 0x23;
    (*(s32 *)((s8 *)(temp_v0) + (0x14))) = 0x23;
    func_80058cc0(arg0, temp_v0, temp_s3);
    func_80058cc0(arg0, temp_v0_2, temp_s3);
}
