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

extern s32 func_80003b60();
extern f32 ovl1_func_800b3518();
void ovl1_func_800bbb74(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    (*(s8 *)((s8 *)(arg0) + (0xC))) = (s8) (func_80003b60() & 1);
    (*(s32 *)(arg0)) = 0;
    (*(s32 *)((s8 *)(arg0) + (4))) = arg2;
    (*(s32 *)((s8 *)(arg0) + (8))) = arg3;
    (*(s32 *)((s8 *)(arg0) + (0x10))) = 0xCDCD;
    ovl1_func_800b3518(arg0);
}
