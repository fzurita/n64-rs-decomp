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
extern s32 D_8012861c;
extern s32 D_80128624;
extern s32 D_8012862c;
extern s32 D_80128638;
void func_8004092c(void) {
    func_8000227c(D_8012862c);
    func_8000227c(D_80128624);
    func_8000227c(D_8012861c);
    func_8000227c(D_80128638);
}
