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
extern s32 func_800077ec();
extern s32 D_80102940;
extern s32 D_80102944;
s32 func_80005708(void) {
    func_800077ec(D_80102944);
    if (D_80102940 != 0) {
        func_8000227c(D_80102940);
    }
    return 1;
}
