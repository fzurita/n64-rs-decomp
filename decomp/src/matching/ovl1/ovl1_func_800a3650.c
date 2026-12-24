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

extern s32 ovl1_func_800aad70(s32, f32);
extern s32 ovl1_D_800bf310;
void ovl1_func_800a3650(f32 arg0) {
    if ((ovl1_D_800bf310 != 0) && ((ovl1_func_800aad70(ovl1_D_800bf310, arg0) & 0xFF) == 1)) {
        ovl1_D_800bf310 = 0;
    }
}
