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

extern void func_800139e8(s32, s32, void *);
void func_8005ac90(s32 arg0, void *arg1, void *arg2) {
    func_800139e8(arg0, 0, arg2);
    (*(f32 *)(arg2)) = (f32) ((*(f32 *)(arg2)) + (*(f32 *)(arg1)));
    (*(f32 *)((s8 *)(arg2) + (4))) = (f32) ((*(f32 *)((s8 *)(arg2) + (4))) + (*(f32 *)((s8 *)(arg1) + (4))));
    (*(f32 *)((s8 *)(arg2) + (8))) = (f32) ((*(f32 *)((s8 *)(arg2) + (8))) + (*(f32 *)((s8 *)(arg1) + (8))));
}
