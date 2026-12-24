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

extern u64 osGetTime(void);
extern u32 D_8002e5b0;
extern u64 D_800300a0;

u32 func_80002e0c(void) {
    u32 prev = D_8002e5b0;
    u32 now = (u32)osGetTime();
    u32 dt = now - prev;
    D_8002e5b0 = now;
    return (u32)((((u64)dt * 1000000000ULL) / D_800300a0) / 1000ULL);
}
