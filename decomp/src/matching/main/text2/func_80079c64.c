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

typedef struct { u8 pad[0x34]; s32 layers[20]; } Font_80079c64;
typedef struct { u8 f0; u8 pad[7]; u8 f8; u8 f9; } Arg_80079c64;
extern Font_80079c64 *D_80094ff0[];
s32 func_80079c64(Arg_80079c64 *arg0) {
    return D_80094ff0[arg0->f8]->layers[arg0->f0 + arg0->f9];
}
