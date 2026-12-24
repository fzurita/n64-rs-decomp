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

extern s32 D_801288b4;
s32 ovl0_func_800e3c48(void *arg0) {
    if (*(u8 *)((s8 *)arg0 + 0x1A7) != 0) {
        return *(s32 *)((s8 *)arg0 + 0x194) - *(s32 *)((s8 *)arg0 + 0x190);
    }
    return *(s32 *)((s8 *)arg0 + 0x194) - (*(s32 **)((s8 *)arg0 + 0x190))[D_801288b4];
}
