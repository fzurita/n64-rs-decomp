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
extern s32 D_80092d70;
extern s32 D_80092d74;
extern s32 D_80092d78;
extern s32 D_801294f0;
void func_8004d0d4(void) {
    if (D_80092d70 != 0) {
        func_8000227c(D_80092d70);
    }
    if (D_80092d78 != 0) {
        func_8000227c(D_80092d78);
    }
    if (D_80092d74 != -1) {
        func_800053a0(D_801294f0, D_80092d74);
        D_80092d74 = -1;
    }
    D_80092d70 = 0;
    D_80092d78 = 0;
}
