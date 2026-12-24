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

extern s32 func_800020c0();
extern s32 func_800076a8();
extern s32 func_80007ff0();
extern s32 D_80093c60;
extern s32 D_801294f0;
void func_80063d30(void) {
    s32 temp_v0;

    temp_v0 = func_800020c0(0x14, 0);
    func_80007ff0(temp_v0, 0, 0x14);
    func_800076a8(D_801294f0, D_80093c60, temp_v0, 0);
}
