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

extern s32 func_800020c0();
extern s32 ovl1_func_800b33d4();
void *ovl1_func_800bbb3c(void) {
    void *temp_s0;

    temp_s0 = func_800020c0(0x18, 0);
    (*(s32 *)((s8 *)(temp_s0) + (0x14))) = ovl1_func_800b33d4();
    return temp_s0;
}
