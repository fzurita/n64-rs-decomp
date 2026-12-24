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

extern s32 func_80035ba0();
extern s32 func_80036ff8();
extern s32 func_8003750c();
void ovl0_func_800e4510(s32 arg0) {
    void *temp_s0;

    temp_s0 = arg0 + 0x114;
    if (((*(u8 *)((s8 *)(temp_s0) + (0x20))) == 1) && ((*(u16 *)((s8 *)(temp_s0) + (0x1A))) != 0xFFFF)) {
        if ((func_80036ff8((*(u16 *)((s8 *)(temp_s0) + (0x1C))), 0) & 0xFFFF) != 0xFFFF) {
            func_80035ba0((*(u16 *)((s8 *)(temp_s0) + (0x1E))), func_8003750c((*(u16 *)((s8 *)(temp_s0) + (0x1E)))));
        }
        (*(u16 *)((s8 *)(temp_s0) + (0x1A))) = 0xFFFFU;
        (*(u16 *)((s8 *)(temp_s0) + (0x1E))) = 0xFFFFU;
        (*(u8 *)((s8 *)(temp_s0) + (0x20))) = 0U;
    }
}
