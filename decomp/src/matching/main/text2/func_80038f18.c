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
extern s32 D_801217a0;
extern s32 D_801217d4;
extern s32 D_801217d8;
void func_80038f18(void) {
    func_8000227c(D_801217a0);
    func_8000227c(D_801217d8);
    func_8000227c(D_801217d4);
}
