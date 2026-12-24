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

extern s32 func_800373bc(void *, void *, s32, s32);
extern void func_8006ddd0(void);
s32 func_8006e718(void *arg0, void *arg1, s32 arg2) {
    (*(u16 *)(arg0)) = (*(u16 *)((s8 *)(arg1) + 0x16));
    (*(s32 *)((s8 *)(arg0) + 4)) = arg2;
    return func_800373bc(&func_8006ddd0, arg0, 2, ((*(u8 *)((s8 *)(arg1) + 0x19)) + 1) & 0xFF) & 0xFFFF;
}
