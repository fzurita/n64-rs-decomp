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

typedef struct { u8 pad[0xC]; u32 unkC; } S_800638e0;
extern S_800638e0 D_80121710;
void func_800638e0(u8 arg0) {
    if (arg0 == 4) {
        D_80121710.unkC |= 0x1000;
    }
    if (arg0 == 9) {
        D_80121710.unkC |= 0x400;
    }
}
