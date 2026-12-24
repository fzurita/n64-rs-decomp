/* @rodata_f32 0x41200000=ovl0_D_80098958 0x3f800000=ovl0_D_8009895c */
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

extern s32 func_80007ff0();
extern s32 func_80050c98();
extern s32 ovl0_func_800e3b5c();
extern s32 ovl0_func_800e431c();
extern s32 ovl0_func_800e4374(s32, s32, s32, s32, f32);
extern s32 ovl0_D_80098940;
extern s32 ovl0_D_8009894c;
extern s32 D_801288b4;
void ovl0_func_800c9220(void *arg0) {
    void *temp_s0;
    void *temp_s1;
    void *temp_v0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (4)));
    temp_s1 = (*(s32 **)((s8 *)(temp_s0) + (0x34)));
    func_80007ff0((unsigned char *)(temp_s0) + 0x68, 0, 0x30);
    if (ovl0_func_800e3b5c((*(s32 *)((s8 *)(temp_s0) + (0x38))), (unsigned char *)(temp_s1) + 0x6C, temp_s1) > 0) {
        temp_v0 = (void *)((u32)(D_801288b4 * 4) + (u32)(temp_s1));
        ovl0_func_800e4374((*(s32 *)((s8 *)(temp_s0) + (0x38))), (*(s32 *)((s8 *)(temp_v0) + (0xC0))), (*(s32 *)((s8 *)(temp_v0) + (0xC4))), (*(s32 *)((s8 *)(temp_v0) + (0xC8))), (*(f32 *)((s8 *)(temp_v0) + (0xCC))));
        ovl0_func_800e431c((*(s32 *)((s8 *)(temp_s0) + (0x38))), (*(s32 *)((s8 *)(temp_s1) + (0xAC))));
        (*(s8 *)((s8 *)(temp_s0) + (0x5C))) = 0;
    } else {
        (*(s8 *)((s8 *)(temp_s0) + (0x5C))) = 4;
        (*(s8 *)((s8 *)(temp_s0) + (0x84))) = 1;
    }
    (*(s8 *)((s8 *)(temp_s0) + (0x53))) = 0;
    (*(s8 *)((s8 *)(temp_s0) + (0xF4))) = 0;
    if ((*(s32 *)((s8 *)(temp_s1) + (0x8C))) == 0) {
        if ((*(s32 *)((s8 *)(temp_s1) + (0xB4))) == 0) {
            (*(f32 *)((s8 *)(temp_s0) + (0xE4))) = 0.0f;
            (*(f32 *)((s8 *)(temp_s0) + (0xE8))) = 0.0f;
        } else {
            (*(f32 *)((s8 *)(temp_s0) + (0xE4))) = 10.0f;
            (*(f32 *)((s8 *)(temp_s0) + (0xE8))) = 1.0f;
        }
        (*(s32 *)((s8 *)(temp_s0) + (0xEC))) = 0;
        (*(s32 *)((s8 *)(temp_s0) + (0x98))) = func_80050c98((*(s32 *)((s8 *)(temp_s0) + (0x30))), &ovl0_D_80098940, 0);
        (*(s32 *)((s8 *)(temp_s0) + (0x9C))) = func_80050c98((*(s32 *)((s8 *)(temp_s0) + (0x30))), &ovl0_D_8009894c, 0);
        (*(s8 *)((s8 *)(temp_s0) + (0xF0))) = 0;
    }
}
