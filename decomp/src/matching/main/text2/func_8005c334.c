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
extern s32 func_800053a0();
extern s32 func_8008fc94();
extern s32 D_801294f0;
extern s32 D_8012a710;
extern s32 D_8012a714;
s32 func_8005c334(void) {
    func_8008fc94();
    if (D_8012a714 != 0) {
        func_8000227c(D_8012a714);
    } else {
        func_800053a0(D_801294f0, D_8012a710);
    }
    return 1;
}
