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

extern s32 func_8003750c();
void ovl0_func_800e431c(void *arg0, s16 arg1) {
    void *temp_v0;

    (*(s16 *)((s8 *)(arg0) + (0x19A))) = arg1;
    temp_v0 = func_8003750c((*(u16 *)((s8 *)(arg0) + (0x198))));
    (*(u16 *)((s8 *)(temp_v0) + (0x14))) = (u16) (((*(u16 *)((s8 *)(temp_v0) + (0x14))) & 0xFF3F) | ((3 - arg1) << 6));
}
