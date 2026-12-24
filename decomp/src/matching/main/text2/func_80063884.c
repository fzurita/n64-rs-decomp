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

extern s32 D_801216e8;
extern s32 D_8012171c;
void func_80063884(void) {
    D_801216e8 = D_8012171c & 0x7FFE00;
}
