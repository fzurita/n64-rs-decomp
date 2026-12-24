/* @rodata_f32 0x41880000=ovl0_D_8009aac4 0x40a00000=ovl0_D_8009aac8 */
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

extern f32 ovl0_func_800b916c();
extern void ovl0_func_800b962c();
extern s32 ovl0_D_8009aa70;
extern s32 ovl0_D_8009aab4;
extern s32 ovl0_D_800fecb0;
extern s32 ovl0_D_800fecb4;
extern f32 ovl0_D_800fecb8;
void ovl0_func_800f68bc(f32 arg0) {
    f32 temp_f0;

    if (ovl0_D_800fecb4 != 0) {
        if (ovl0_func_800b916c(&ovl0_D_8009aab4) < 17.0f) {
            if (ovl0_D_800fecb0 == 0) {
                ovl0_D_800fecb0 = 1;
                ovl0_func_800b962c(&ovl0_D_8009aa70, 1);
            }
            ovl0_D_800fecb8 = 5.0f;
            return;
        }
        if (ovl0_D_800fecb0 != 0) {
            temp_f0 = ovl0_D_800fecb8 - arg0;
            ovl0_D_800fecb8 = temp_f0;
            if (temp_f0 <= 0.0f) {
                ovl0_D_800fecb0 = 0;
                ovl0_func_800b962c(&ovl0_D_8009aa70, 0);
            }
        }
    }
}
