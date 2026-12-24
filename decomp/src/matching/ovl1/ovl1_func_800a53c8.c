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

extern void func_800166c8(s32);
extern void func_80058de4(s32, s32);
extern s32 D_8002e514;
extern u8 ovl1_D_800bdb90;
extern s32 ovl1_D_800bdb9c;

void ovl1_func_800a53c8(s32 arg0) {
    if (ovl1_D_800bdb9c != 0) {
        func_80058de4(arg0, (*(s32 *)((s8 *)(ovl1_D_800bdb9c) + 0xC)));
        ovl1_D_800bdb9c = 0;
        ovl1_D_800bdb90 -= 1;
        if (!(D_8002e514 & 0x80)) {
            func_800166c8(8);
        }
    }
}
