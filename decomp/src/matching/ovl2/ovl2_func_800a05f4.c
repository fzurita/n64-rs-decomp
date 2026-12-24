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

extern void func_800166c8();
extern void func_80058de4();
extern s32 D_8002e514;
extern s32 ovl2_D_800a1914;

void ovl2_func_800a05f4(s32 arg0) {
    if (ovl2_D_800a1914 != 0) {
        func_80058de4(arg0, *(s32 *)((s8 *)ovl2_D_800a1914 + 0xC));
        ovl2_D_800a1914 = 0;
        if (!(D_8002e514 & 0x80)) {
            func_800166c8(8);
        }
    }
}
