/* @rodata_f32 0x40400000=ovl0_D_80097e34 0x41200000=ovl0_D_80097e38 0x41700000=ovl0_D_80097e3c */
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

extern void ovl0_func_800bda78(void);
extern s32 ovl0_func_800e3b5c(s32, void *, void *);
extern void ovl0_func_800e431c(s32, s32);
extern s32 ovl0_func_800e4374(s32, s32, s32, s32, f32);
extern s32 ovl0_func_800e4674(s32, s32, s32, s32, f32, void *, s32, f32, f32, f32);
extern s32 ovl0_func_800e4aac(s32, s32);
extern s32 D_801288b4;
void ovl0_func_800bd95c(void *arg0) {
    u8 *temp_s1 = *(u8 **)((u8 *)arg0 + 4);
    u8 *temp_a2 = *(u8 **)(temp_s1 + 0x34);
    s32 temp_s0 = ovl0_func_800e3b5c(*(s32 *)(temp_s1 + 0x38), temp_a2 + 0x6C, temp_a2);
    ovl0_func_800e431c(*(s32 *)(temp_s1 + 0x38), *(s32 *)(*(u8 **)(temp_s1 + 0x34) + 0xA0));
    if (temp_s0 > 0) {
        u8 *p = *(u8 **)(temp_s1 + 0x34);
        if (*(s32 *)(p + 0x4C) >= 0) {
            *(s8 *)(temp_s1 + 0xE6) = 0;
            *(f32 *)(temp_s1 + 0xF8) = *(f32 *)(*(u8 **)(temp_s1 + 0x34) + D_801288b4 * 4 + 0xB8) * 3.0f;
            ovl0_func_800e4374(*(s32 *)(temp_s1 + 0x38),
                *(s32 *)(p + D_801288b4 * 4 + 0xB0),
                *(s32 *)(p + D_801288b4 * 4 + 0xB4),
                *(s32 *)(p + D_801288b4 * 4 + 0xBC),
                *(f32 *)(p + D_801288b4 * 4 + 0xC0));
            ovl0_func_800e4674(*(s32 *)(temp_s1 + 0x38),
                *(s32 *)(p + 0xC4), *(s32 *)(p + 0xC8), *(s32 *)(p + 0xCC),
                *(f32 *)(p + 0xD0), (void *)&ovl0_func_800bda78, 0, 10.0f, 15.0f, 0.0f);
            ovl0_func_800e4aac(*(s32 *)(temp_s1 + 0x38), *(s32 *)(p + 0xD8));
        } else {
            *(s8 *)(temp_s1 + 0xE6) = 3;
        }
    } else {
        *(s8 *)(temp_s1 + 0xE6) = 4;
    }
}
