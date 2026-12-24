/* @rodata_f32 0x42c80000=ovl0_D_80099c74,ovl0_D_80099c78 */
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
f32 ovl0_func_800e3c88(void *arg0) {
    if (*(u8 *)((s8 *)arg0 + 0x1A7) != 0) {
        return ((f32)(*(s32 *)((s8 *)arg0 + 0x190)) / (f32)(*(s32 *)((s8 *)arg0 + 0x194))) * 100.0f;
    }
    return ((f32)((*(s32 **)((s8 *)arg0 + 0x190))[D_801288b4]) / (f32)(*(s32 *)((s8 *)arg0 + 0x194))) * 100.0f;
}
