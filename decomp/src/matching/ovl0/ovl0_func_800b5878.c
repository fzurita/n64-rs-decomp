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

extern s32 func_80035cac();
extern f32 ovl0_func_800b7c70();
extern u16 ovl0_D_800fdbc0;
void ovl0_func_800b5878(void) {
    func_80035cac(ovl0_D_800fdbc0, 0xC, 0);
    ovl0_func_800b7c70();
}
