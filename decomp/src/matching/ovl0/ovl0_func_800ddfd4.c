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

extern s32 func_8000227c();
extern s32 ovl0_D_800fdcc0;
extern s32 ovl0_D_800fdcc4;
void ovl0_func_800ddfd4(void) {
    s32 temp_a0;
    s32 temp_a0_2;

    if (ovl0_D_800fdcc0 != 0) {
        do {
            temp_a0 = ovl0_D_800fdcc0;
            ovl0_D_800fdcc0 = (*(s32 *)((s8 *)(temp_a0) + (0xC)));
            func_8000227c(temp_a0);
        } while (ovl0_D_800fdcc0 != 0);
    }
    if (ovl0_D_800fdcc4 != 0) {
        do {
            temp_a0_2 = ovl0_D_800fdcc4;
            ovl0_D_800fdcc4 = (*(s32 *)((s8 *)(temp_a0_2) + (0xC)));
            func_8000227c(temp_a0_2);
        } while (ovl0_D_800fdcc4 != 0);
    }
}
