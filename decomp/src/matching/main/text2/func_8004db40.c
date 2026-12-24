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
extern s32 func_80079960();
extern s32 D_80129be0;
extern u16 D_80129be4;
void func_8004db40(void) {
    func_80079960(D_80129be4);
    func_8000227c(D_80129be0);
}
