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

extern s32 c_memcpy();
extern s32 func_80036ff8();
extern s32 func_8003750c();
extern s32 func_8005f6bc();
s32 ovl0_func_800e4474(void *arg0, s32 arg1) {
    void *temp_s0;

    temp_s0 = func_8003750c(func_80036ff8((*(u16 *)((s8 *)(arg0) + (0x130))), 0) & 0xFFFF);
    if ((arg1 == 0) || ((*(s32 *)((s8 *)(temp_s0) + (0xC))) == 0)) {
        return (*(s32 *)((s8 *)(temp_s0) + (8)));
    }
    c_memcpy(arg1, (*(s32 *)((s8 *)(temp_s0) + (8))), 0x30);
    func_8005f6bc((*(s32 *)((s8 *)(temp_s0) + (0xC))), arg1);
    return arg1;
}
