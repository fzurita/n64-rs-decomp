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

typedef struct { s32 f0; u8 pad[0x20]; } ElemBA;
extern s32 func_8007a2b0(void);
extern ElemBA ovl0_D_800fe090[];
s32 ovl0_func_800ebaec(void) {
    s32 i;
    func_8007a2b0();
    for (i = 0xF; i >= 0; i--) {
        ovl0_D_800fe090[i].f0 = 0;
    }
    return 1;
}
