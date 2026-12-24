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

extern s32 func_80007ff0();
extern s32 func_80063c64();
extern s32 D_8012b174;
void func_800639f8(u8 arg0) {
    s32 *temp_s0;
    s32 temp_s1;

    temp_s1 = arg0;
    func_80007ff0((s32 *)((unsigned char *)&D_8012b174 + (temp_s1 * 0x14)), 0, 0x14);
    temp_s0 = &D_8012b174 - 5;
    (*(u8 *)((s8 *)(temp_s0) + (0x50))) = (u8) ((*(u8 *)((s8 *)(temp_s0) + (0x50))) & ~(1 << temp_s1));
    func_80063c64();
}
