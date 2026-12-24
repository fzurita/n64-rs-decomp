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

extern s32 func_8004dcec();
extern s32 func_8004e714();
extern s32 ovl2_D_80096528;
extern s32 ovl2_D_80096544;
extern s32 ovl2_D_800a1af8;
void ovl2_func_800a00cc(u8 arg0, u8 arg1) {
    s32 temp_a0;

    temp_a0 = arg0;
    ovl2_D_800a1af8 = 0;
    if (((temp_a0 == 4) && (arg1 == 1)) || ((temp_a0 == 7) && !arg1)) {
        func_8004dcec(&ovl2_D_80096528, 0, 1, 0x10000);
        ovl2_D_800a1af8 = func_8004e714(&ovl2_D_80096544);
    }
}
