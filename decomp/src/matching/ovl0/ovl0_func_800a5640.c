/* HARD WIP (236B, size=236/236, dw=15): GCC strength-reduces ovl0_D_800fd330[i] to a0+=4 instead of sll v0,v1,2; addu */
/* @rodata_f32 0x40a00000=ovl0_D_80096834 */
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

extern void func_8005b934(s32, u8, f32, u16);
extern f32 ovl0_D_800fb2a0;
extern s32 ovl0_D_800fb2a4;
extern s32 ovl0_D_800fd330[];
extern u8 ovl0_D_800fd370[];
extern u8 D_80121710;
s32 ovl0_func_800a5640(s32 arg0, u16 arg1) {
    s32 i;
    s32 *p;
    u8 *q;
    if (arg0 == 0x28C) {
        return 0;
    }
    i = 0;
    do { p = ovl0_D_800fd330; } while (0);
    do { do { q = ovl0_D_800fd370; } while (0); } while (0);
    {
    s32 one = (s32)(1U | (((u32)p << 1) & 1U));
loop:
    if (p[i] == arg0) {
        if (*(u8 *)((u32)i + (u32)q) == 0) {
            *(u8 *)((u32)i + (u32)q) = one;
            goto found;
        }
        return 0;
    }
    i++;
    if (i < 0xE) {
        goto loop;
    }
    }
found:
    if ((D_80121710 != 0xF && arg0 == 0x104) || (D_80121710 == 0xF && arg0 == 0x28C)) {
        func_8005b934(arg0, 0x78, 0.0f, arg1);
    } else {
        func_8005b934(arg0, 0x73, 0.0f, arg1);
    }
    ovl0_D_800fb2a4 = arg0;
    ovl0_D_800fb2a0 = 5.0f;
    return 1;
}
