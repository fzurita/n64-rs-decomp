/* @rodata_f32 0x3f800000=D_80033540 */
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

extern f32 D_8012a81c;
extern u8 D_8012a82d;
void func_8005c3f4(void) {
    D_8012a82d = 1;
    D_8012a81c = 1.0f;
}
