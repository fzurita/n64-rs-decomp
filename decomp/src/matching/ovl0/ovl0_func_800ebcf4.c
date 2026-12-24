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

typedef struct { u8 pad[0xE]; s8 fE; u8 fF; } ElemCF4;
extern ElemCF4 ovl0_D_800fe2d0[];
s32 ovl0_func_800ebcf4(void) {
    s32 i;
    for (i = 0x2F; i >= 0; i--) {
        ovl0_D_800fe2d0[i].fE = 0;
    }
    return 1;
}
