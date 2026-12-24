/* @rodata_f32 0x40a00000=ovl0_D_80096830 */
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

extern void func_8005b934(s32, s32, s32, s32);
extern f32 ovl0_D_800fb2a0;
extern s32 ovl0_D_800fb2a4;
void ovl0_func_800a55dc(s32 arg0, s32 arg1) {
    if ((arg0 != ovl0_D_800fb2a4) && (arg0 != 0x28C)) {
        func_8005b934(arg0, 0x73, 0, arg1 & 0xFFFF);
        ovl0_D_800fb2a4 = arg0;
        ovl0_D_800fb2a0 = 5.0f;
    }
}
