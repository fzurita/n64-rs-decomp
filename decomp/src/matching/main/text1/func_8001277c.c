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

extern s32 func_80002d40();
extern s32 func_80016820();
extern u8 D_8010c492;
s32 func_8001277c(void) {
    func_80016820();
    D_8010c492 = 1;
    func_80002d40();
    return 1;
}
