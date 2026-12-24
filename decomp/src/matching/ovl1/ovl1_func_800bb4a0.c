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

extern s32 func_8005c334();
extern s32 ovl1_func_800a5030();
void ovl1_func_800bb4a0(s32 arg0) {
    ovl1_func_800a5030();
    if (arg0 & 0xFF) {
        func_8005c334();
    }
}
