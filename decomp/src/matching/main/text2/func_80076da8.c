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

extern s32 func_800e3b5c();
extern s32 func_800e431c();
void func_80076da8(void *arg0, s32 arg1, s32 arg2) {
    void *temp_s0;

    temp_s0 = (*(s32 **)((s8 *)(arg0) + (4)));
    (*(s8 *)((s8 *)((*(s32 **)((s8 *)(temp_s0) + (0x34)))) + (0x1A7))) = 1;
    func_800e3b5c((*(s32 **)((s8 *)(temp_s0) + (0x34))), arg2 + 0x34, 0);
    func_800e431c((*(s32 **)((s8 *)(temp_s0) + (0x34))), 1);
    (*(s16 *)((s8 *)(temp_s0) + (0x7C))) = 0;
}
