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

extern s32 ovl0_func_800e3b5c(s32, void *, void *);
extern void ovl0_func_800e431c(s32, s32);
extern s32 ovl0_func_800e4374(s32, s32, s32, f32, f32);
void ovl0_func_800cec6c(void *arg0) {
    u8 *s0 = *(u8 **)((u8 *)arg0 + 4);
    *(s8 *)(s0 + 0xB1) = 1;
    *(f32 *)(s0 + 0x60) = *(f32 *)(*(u8 **)(s0 + 0x34) + 0x94);
    ovl0_func_800e3b5c(*(s32 *)(s0 + 0x38), *(u8 **)(s0 + 0x34) + 0x6C, *(u8 **)(s0 + 0x34));
    ovl0_func_800e4374(*(s32 *)(s0 + 0x38), *(s32 *)(*(u8 **)(s0 + 0x34) + 0xA0), *(s32 *)(*(u8 **)(s0 + 0x34) + 0xA4), 0.0f, 0.0f);
    ovl0_func_800e431c(*(s32 *)(s0 + 0x38), *(s32 *)(*(u8 **)(s0 + 0x34) + 0x8C));
}
