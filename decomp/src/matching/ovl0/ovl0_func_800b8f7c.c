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

typedef struct { u8 pad[5]; u8 f5; } S_801216e0;
extern S_801216e0 D_801216e0;
void ovl0_func_800b8f7c(s32 arg0) {
    u32 bit = arg0 - 1;
    if (bit < 8U) {
        D_801216e0.f5 |= (1 << bit);
    }
}
