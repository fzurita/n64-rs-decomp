/* @rodata_f32 0x3e9eb852=ovl0_D_800991a4 */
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

typedef struct { u8 pad[0x24]; f32 f24; u8 pad2[8]; } ElemD1;
extern s32 func_8004fbc4();
extern s32 ovl0_func_800e2a60(void *, void *, f32, f32);
extern s32 ovl0_func_800e3340(void *, void *, s32, f32 *);
extern void ovl0_func_800e4860(void *, f32, s32);
extern s32 ovl0_func_800e4ab8(void *, s32, void *, void *, s32, f32, f32);
extern s32 func_800864bc(s32, void *, void *, f32, f32, s32, s32, s32, s32);
extern const char ovl0_D_800991a0[];
extern ElemD1 ovl0_D_800fc790[];
extern s32 D_801288b4;
s32 ovl0_func_800d1974(void *arg0, s32 arg1) {
    u8 sp28[0x30];
    f32 sp58;
    f32 temp_f2;
    u8 *temp_s0;
    u8 *temp_s2;

    temp_s0 = *(u8 **)((s8 *)arg0 + 4);
    temp_s2 = *(u8 **)(*(u8 **)(temp_s0 + 0x38) + 0x1A8);
    func_8004fbc4(*(s32 *)(temp_s0 + 0x30), ovl0_D_800991a0, arg1, sp28, 0, 0);
    if (arg1 != 3) {
        ovl0_func_800e4860(*(void **)(temp_s0 + 0x38), 1.0f / 30.0f, 0);
        if (arg1 == 0) {
            *(s32 *)(temp_s2 + 0x10) = 0;
        }
    }
    temp_f2 = *(f32 *)((u8 *)(D_801288b4 * 4 + *(u32 *)(temp_s0 + 0x34)) + 0xF4);
    if (temp_f2 != 0.0f) {
        ovl0_func_800e2a60(*(void **)(temp_s0 + 0x38), sp28, ovl0_D_800fc790[*(u8 *)(temp_s0 + 0xB2)].f24, temp_f2);
    }
    if ((ovl0_func_800e3340(*(void **)(temp_s0 + 0x38), sp28, 0, &sp58) & 0xFF) == 1) {
        ovl0_func_800e4ab8(*(void **)(temp_s0 + 0x38), 2, sp28, &ovl0_D_800fc790[*(u8 *)(temp_s0 + 0xB2)], 0, ovl0_D_800fc790[*(u8 *)(temp_s0 + 0xB2)].f24, sp58);
        func_800864bc(0, temp_s0, temp_s0 + 0x24, 15.0f, 0.31f, 0, 0x1C, 0x6E, 0x28);
    }
    return 0;
}
