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

typedef struct { u8 pad[0xA3]; u8 bits[32]; } S_8006385c;
extern S_8006385c D_8012b160;
s32 func_8006385c(u32 arg0) {
    return ((s32)D_8012b160.bits[(arg0 & 0xFF) >> 3] >> (arg0 & 7)) & 1;
}
