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

extern u16 func_8004ccd8();
extern s32 D_800322d8;
extern u16 D_8012a308;
void func_80056548(void) {
    D_8012a308 = func_8004ccd8(&D_800322d8, 0, 0);
}
