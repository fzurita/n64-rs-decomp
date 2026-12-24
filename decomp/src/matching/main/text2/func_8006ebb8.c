/* @rodata_f64 0x3f80000000000000=D_800342e0 */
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

typedef struct { u8 pad_0[0x2]; s8 f_0x2; u8 pad_end[0x3]; } Pad_8006ebb8;
extern Pad_8006ebb8 D_80121758[];
f32 func_8006ebb8(u32 arg0) {
    return (f32) ((f64) (f32) (s32) D_80121758[arg0 & 0xFF].f_0x2 * 0.0078125);
}
