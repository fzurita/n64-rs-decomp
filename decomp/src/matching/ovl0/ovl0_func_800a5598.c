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

extern s32 func_800032d8();
void ovl0_func_800a5598(void *arg0) {
    s32 temp_a0;

    temp_a0 = (*(s32 *)((s8 *)(arg0) + (0x1C0)));
    if (temp_a0 != -1) {
        func_800032d8(temp_a0);
        (*(s32 *)((s8 *)(arg0) + (0x1C0))) = -1;
    }
}
