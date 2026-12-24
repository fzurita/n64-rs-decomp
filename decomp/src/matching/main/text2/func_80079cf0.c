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

void func_80079cf0(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (0x454))) == 0) {
        (*(s8 *)((s8 *)(arg0) + (0x456))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x454))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x30))) = 0;
    }
}
