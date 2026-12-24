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

typedef struct { u8 pad_0[0x4]; u8 f_0x4; u8 pad_end[0x1]; } Pad_8006ea44;
extern Pad_8006ea44 D_80121758[];
s32 func_8006ea44(u32 arg0) {
    return D_80121758[arg0 & 0xFF].f_0x4 == 1;
}
