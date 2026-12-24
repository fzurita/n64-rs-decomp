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

extern s32 func_800075f4();
extern s32 func_800077ec();
extern s32 ovl1_D_800bdb98;
extern s32 D_801294f0;
void ovl1_func_800a5030(void) {
    func_800077ec(ovl1_D_800bdb98);
    do {

    } while (func_800075f4(D_801294f0) != 0);
    ovl1_D_800bdb98 = -1;
}
