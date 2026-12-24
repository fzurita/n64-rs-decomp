/* @rodata_f32 0x3f800000=ovl0_D_800984e4 0x41200000=ovl0_D_800984e8 0x41700000=ovl0_D_800984ec */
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

extern f32 ovl0_func_800c09ec();
extern s32 ovl0_func_800e3b5c();
extern s32 ovl0_func_800e431c();
extern s32 ovl0_func_800e4374(s32, s32, s32, s32, f32);
extern s32 ovl0_func_800e4674(s32, s32, s32, s32, f32, s32 *, s32, f32, f32, s32);
extern s32 D_801288b4;
void ovl0_func_800c44cc(void *arg0) {
    void *temp_s0;
    void *temp_s1;
    void *temp_v0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (4)));
    temp_s1 = (*(s32 **)((s8 *)(temp_s0) + (0x34)));
    (*(f32 *)((s8 *)(temp_s0) + (0x64))) = 1.0f;
    (*(s32 *)((s8 *)(temp_s0) + (0x68))) = 0;
    if (ovl0_func_800e3b5c((*(s32 *)((s8 *)(temp_s0) + (0x38))), (unsigned char *)(temp_s1) + 0x6C, temp_s1) > 0) {
        (*(s8 *)((s8 *)(temp_s0) + (0xFA))) = 0;
        (*(s8 *)((s8 *)(temp_s0) + (0x7C))) = 0;
        temp_v0 = (void *)((u32)(D_801288b4 * 4) + (u32)(temp_s1));
        (*(f32 *)((s8 *)(temp_s0) + (0x60))) = (f32) (*(f32 *)((s8 *)(temp_v0) + (0xBC)));
        ovl0_func_800e4374((*(s32 *)((s8 *)(temp_s0) + (0x38))), (*(s32 *)((s8 *)(temp_v0) + (0xB4))), (*(s32 *)((s8 *)(temp_v0) + (0xB8))), (*(s32 *)((s8 *)(temp_v0) + (0xC0))), (*(f32 *)((s8 *)(temp_v0) + (0xC4))));
        ovl0_func_800e4674((*(s32 *)((s8 *)(temp_s0) + (0x38))), (*(s32 *)((s8 *)(temp_s1) + (0xC8))), (*(s32 *)((s8 *)(temp_s1) + (0xCC))), (*(s32 *)((s8 *)(temp_s1) + (0xD0))), (*(f32 *)((s8 *)(temp_s1) + (0xD4))), &ovl0_func_800c09ec, 0, 10.0f, 15.0f, 0);
        ovl0_func_800e431c((*(s32 *)((s8 *)(temp_s0) + (0x38))), (*(s32 *)((s8 *)(temp_s1) + (0xA0))));
        return;
    }
    (*(s8 *)((s8 *)(temp_s0) + (0xFA))) = 2;
}
