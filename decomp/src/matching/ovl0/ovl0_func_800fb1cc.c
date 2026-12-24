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

extern u8 ovl0_func_800b8e0c(s32, s32);
void ovl0_func_800fb1cc(void) {
    s32 i;
    for (i = 0xA; i < 0x19; i++) {
        ovl0_func_800b8e0c(i, 1);
    }
}
