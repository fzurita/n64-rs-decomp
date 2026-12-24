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

void func_80051484(void *arg0, void *arg1, void *arg2) {
    (*(f32 *)(arg0)) = (f32) ((((*(f32 *)((s8 *)(arg1) + (0x1C))) * (*(f32 *)((s8 *)(arg1) + (0x14)))) - ((*(f32 *)((s8 *)(arg1) + (0x20))) * (*(f32 *)((s8 *)(arg1) + (0x10))))) * (*(f32 *)(arg2)));
    (*(f32 *)((s8 *)(arg0) + (0xC))) = (f32) ((((*(f32 *)((s8 *)(arg1) + (0x20))) * (*(f32 *)((s8 *)(arg1) + (0xC)))) - ((*(f32 *)((s8 *)(arg1) + (0x18))) * (*(f32 *)((s8 *)(arg1) + (0x14))))) * (*(f32 *)(arg2)));
    (*(f32 *)((s8 *)(arg0) + (0x18))) = (f32) ((((*(f32 *)((s8 *)(arg1) + (0x18))) * (*(f32 *)((s8 *)(arg1) + (0x10)))) - ((*(f32 *)((s8 *)(arg1) + (0x1C))) * (*(f32 *)((s8 *)(arg1) + (0xC))))) * (*(f32 *)(arg2)));
    (*(f32 *)((s8 *)(arg0) + (4))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x18))) * (*(f32 *)((s8 *)(arg2) + (4))));
    (*(f32 *)((s8 *)(arg0) + (0x10))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x1C))) * (*(f32 *)((s8 *)(arg2) + (4))));
    (*(f32 *)((s8 *)(arg0) + (0x1C))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x20))) * (*(f32 *)((s8 *)(arg2) + (4))));
    (*(f32 *)((s8 *)(arg0) + (8))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0xC))) * (*(f32 *)((s8 *)(arg2) + (8))));
    (*(f32 *)((s8 *)(arg0) + (0x14))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x10))) * (*(f32 *)((s8 *)(arg2) + (8))));
    (*(f32 *)((s8 *)(arg0) + (0x20))) = (f32) ((*(f32 *)((s8 *)(arg1) + (0x14))) * (*(f32 *)((s8 *)(arg2) + (8))));
    (*(f32 *)((s8 *)(arg0) + (0x24))) = (f32) (*(f32 *)(arg1));
    (*(f32 *)((s8 *)(arg0) + (0x28))) = (f32) (*(f32 *)((s8 *)(arg1) + (4)));
    (*(f32 *)((s8 *)(arg0) + (0x2C))) = (f32) (*(f32 *)((s8 *)(arg1) + (8)));
}
