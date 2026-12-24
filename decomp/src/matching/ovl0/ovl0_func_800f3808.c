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

extern s32 ovl0_func_800b8e68(s32);
extern s32 ovl0_func_800b8ee8(s32);
extern void ovl0_func_800b8f7c(s32);
extern void ovl0_func_800b9004(void);
extern void ovl0_func_800b9038(void);
extern void ovl0_func_800b95e8(s32, f32);
extern s32 ovl0_D_800fec30;
s32 ovl0_func_800f3808(void) {
    s32 temp_v0;

    if (ovl0_D_800fec30 == 0) {
        if (ovl0_func_800b8ee8(0xD) >= 5) {
            ovl0_func_800b9004();
            ovl0_func_800b95e8(0x50, 1.0f);
            ovl0_D_800fec30 = 1;
        }
        temp_v0 = ovl0_func_800b8e68(6);
        if (temp_v0 == 1) {
            ovl0_D_800fec30 = temp_v0;
            ovl0_func_800b9038();
            ovl0_func_800b8f7c(1);
        }
    }
    return 0;
}
