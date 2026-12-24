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

extern s32 func_80084290();
extern s32 D_80092ed0;
extern s32 D_8012a6ec;
extern s32 D_8012a6f0;
extern s32 D_8012a6f4;
s32 func_8005b368(u16 arg0) {
    func_80084290(D_8012a6f4, arg0, D_80092ed0, D_8012a6ec, D_8012a6f0);
    return 1;
}
