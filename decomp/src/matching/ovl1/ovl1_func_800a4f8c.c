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

extern s32 func_8000227c();
extern s32 ovl1_func_800a5d98();
void ovl1_func_800a4f8c(void *arg0, void *arg1) {
    if ((*(s32 *)((s8 *)(arg0) + (0x1C))) & 6) {
        func_8000227c((*(s32 *)((s8 *)(arg1) + (0x3C))));
        ovl1_func_800a5d98((*(s32 *)((s8 *)(arg1) + (0x70))));
    }
    func_8000227c((*(s32 *)((s8 *)(arg1) + (0x38))));
    ovl1_func_800a5d98((*(s32 *)((s8 *)(arg1) + (0x6C))));
}
