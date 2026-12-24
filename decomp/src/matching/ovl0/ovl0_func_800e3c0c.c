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
void ovl0_func_800e3c0c(void *arg0, s32 arg1) {
    s32 *temp_v1;

    if ((*(u8 *)((s8 *)(arg0) + (0x1A7))) == 0) {
        temp_v1 = (D_801288b4 * 4) + (*(s32 *)((s8 *)(arg0) + (0x190)));
        *temp_v1 -= arg1;
        return;
    }
    (*(s32 *)((s8 *)(arg0) + (0x190))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x190))) - arg1);
}
