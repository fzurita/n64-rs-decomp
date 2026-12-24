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
extern s32 ovl1_D_800bfe10;
extern s32 ovl1_D_800bfe14;
extern s32 ovl1_D_800bfe7c;
void ovl1_func_800aaa9c(void) {
    func_8000227c(ovl1_D_800bfe7c);
    func_80079960(3);
    func_8000227c(ovl1_D_800bfe14);
    func_8000227c(ovl1_D_800bfe10);
}
