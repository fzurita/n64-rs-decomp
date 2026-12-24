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

typedef struct { u8 pad[0x34]; void *layers[20]; } Font_80079bc8;
extern Font_80079bc8 *D_80094ff0[];
void func_80079bc8(u32 arg0, u16 arg1, u8 *arg2) {
    u8 *temp_v1 = (u8 *)D_80094ff0[arg0 & 0xFFFF]->layers[arg1];
    temp_v1[0x2C] = arg2[0];
    temp_v1[0x2D] = arg2[1];
    temp_v1[0x2E] = arg2[2];
}
