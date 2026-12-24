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

extern u8 D_8012a430;
extern s8 D_8012a434[4];
void func_80057f44(void) {
    s32 i = 3;
    s8 *p = D_8012a434 + i;
    do {
        *p = i;
        i--;
        p--;
    } while (i >= 0);
    D_8012a430 = 4;
}
