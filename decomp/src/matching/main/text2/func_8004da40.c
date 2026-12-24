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

extern s32 func_8005fe50();
extern s32 func_8005fe60();
extern s32 D_80129be0;
void func_8004da40(s16 arg0, s16 arg1) {
    (*(u16 *)((s8 *)(D_80129be0) + (0x12))) = (u16) (((arg0 + 0x18) * (func_8005fe50() & 0xFFFF)) / 320);
    (*(s16 *)((s8 *)(D_80129be0) + (0x14))) = (s16) ((arg1 * (func_8005fe60() & 0xFFFF)) / 224);
    (*(s16 *)((s8 *)(D_80129be0) + (0x16))) = (s16) ((((func_8005fe50() & 0xFFFF) * 0x128) / 320) - (*(u16 *)((s8 *)(D_80129be0) + (0x12))));
}
