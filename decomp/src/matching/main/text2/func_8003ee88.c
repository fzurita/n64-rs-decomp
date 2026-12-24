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
extern s32 D_801281a0;
extern s32 D_801281a8;
void func_8003ee88(void) {
    func_8000227c(D_801281a0);
    D_801281a0 = 0;
    func_8000227c((*(s32 *)(&D_801281a8)));
    func_8000227c((*(s32 *)((s8 *)(&D_801281a8) + (0x1C))));
}
