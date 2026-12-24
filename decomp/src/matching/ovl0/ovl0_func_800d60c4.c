/* @rodata_f32 0x3dcccccd=ovl0_D_800994f0 */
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

typedef struct { u8 pad[0x18]; f32 speed; u8 pad1C[4]; } WepSpec20;
extern void func_8004fbc4(s32, const char *, s32, void *, void *, s32);
extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern void ovl0_func_800e2a60(void *, void *, f32, f32);
extern u8 ovl0_func_800e3340(void *, void *, s32, f32 *);
extern u16 ovl0_func_800e4ab8(void *, s32, void *, void *, u8, f32, f32);
extern const char ovl0_D_800994ec[];
extern WepSpec20 ovl0_D_800fcba0[];
extern s32 D_801288b4;
s32 ovl0_func_800d60c4(void *arg0) {
    u8 sp28[0x30];
    u8 sp58[0x30];
    u8 sp88[0x30];
    f32 spB8;
    f32 spBC;
    f32 aim;
    u8 *s2 = *(u8 **)((u8 *)arg0 + 4);
    func_8004fbc4(*(s32 *)(s2 + 0x30), ovl0_D_800994ec, 0, sp28, sp88, 0);
    func_8004fbc4(*(s32 *)(s2 + 0x30), ovl0_D_800994ec, 1, sp58, sp88, 1);
    aim = *(f32 *)(*(u8 **)(s2 + 0x34) + D_801288b4 * 4 + 0xDC);
    if (aim != 0.0f) {
        ovl0_func_800e2a60(*(void **)(s2 + 0x38), sp28, ovl0_D_800fcba0[*(u8 *)(s2 + 0x99)].speed, aim);
        ovl0_func_800e2a60(*(void **)(s2 + 0x38), sp58, ovl0_D_800fcba0[*(u8 *)(s2 + 0x99)].speed, aim);
    }
    if (ovl0_func_800e3340(*(void **)(s2 + 0x38), sp28, 0, &spB8) == 1 &&
        ovl0_func_800e3340(*(void **)(s2 + 0x38), sp58, 0, &spBC) == 1) {
        *(f32 *)(s2 + 0xA4) = 0.0f;
        ovl0_func_800e4ab8(*(void **)(s2 + 0x38), 2, sp28, &ovl0_D_800fcba0[*(u8 *)(s2 + 0x99)], 1, ovl0_D_800fcba0[*(u8 *)(s2 + 0x99)].speed, spB8);
        ovl0_func_800e4ab8(*(void **)(s2 + 0x38), 2, sp58, &ovl0_D_800fcba0[*(u8 *)(s2 + 0x99)], 0, ovl0_D_800fcba0[*(u8 *)(s2 + 0x99)].speed, spBC);
        func_800864bc(0, s2, s2 + 0x24, 14.0f, 0.1f, 0, 0x1C, 0x78, 0x28);
    }
    return 0;
}
