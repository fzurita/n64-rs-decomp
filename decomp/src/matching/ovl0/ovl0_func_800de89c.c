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
extern u16 D_8012a16c;
void ovl0_func_800de89c(void) {
    func_80035cac(D_8012a16c, 0xC, 0);
}
