/* @rodata_f32 0x40a051ec=ovl1_D_800967f8 0x40a00000=ovl1_D_800967fc 0x40c00000=ovl1_D_80096800 */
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

extern u32 func_8006eaa0(u8);
extern s32 ovl1_func_800aaed0(s32, f32, s32);
extern void ovl1_func_800aaf9c(s32);
extern u8 ovl1_D_800bd724;
extern u8 ovl1_D_800bd744[];
extern s32 ovl1_D_800bd838[];
extern f32 ovl1_D_800be964;
extern u8 ovl1_D_800bea30;
extern u8 ovl1_D_800bea48;
extern u8 ovl1_D_800bed68[];
extern u8 ovl1_D_800bed70;
extern u8 ovl1_D_800bed71;
extern f32 ovl1_D_800bed74;
extern s32 ovl1_D_800bed78;

void ovl1_func_8009f2ec(void) {
    if (func_8006eaa0(ovl1_D_800bea30) & 0xF) {
        u8 idx = ovl1_D_800bd744[ovl1_D_800bea48];
        ovl1_D_800bed68[idx - 1] = 0;
        if (ovl1_D_800bed78 == 0) {
            ovl1_D_800bed74 = 5.01f;
        } else if (idx != ovl1_D_800bed71) {
            ovl1_func_800aaf9c(ovl1_D_800bed78);
            ovl1_D_800bed70 = 1;
        }
    }
    if (ovl1_D_800bd724 < 5) {
        ovl1_D_800bed74 += ovl1_D_800be964;
        if ((ovl1_D_800bed74 > 5.0f) && (ovl1_D_800bed74 < 6.0f)) {
            u8 idx = ovl1_D_800bd744[ovl1_D_800bea48];
            if (ovl1_D_800bed78 == 0) {
                u8 *base = ovl1_D_800bed68;
                s32 idx_m1 = idx - 1;
                u8 *flag = &base[idx_m1];
                if (*flag == 0) {
                    ovl1_D_800bed78 = ovl1_func_800aaed0(ovl1_D_800bd838[idx_m1], 0.7f, 0x78);
                    *flag = 1;
                    ovl1_D_800bed74 = 6.0f;
                    ovl1_D_800bed71 = idx;
                }
            }
        }
    }
}
