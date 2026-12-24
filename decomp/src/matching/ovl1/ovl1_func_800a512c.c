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

extern s32 func_800075f4();
extern s32 D_801294f0;
s32 ovl1_func_800a512c(u8 *arg0) {
    void *temp_v0;

    temp_v0 = func_800075f4(D_801294f0);
    if (temp_v0 != NULL) {
        *arg0 = (*(u8 *)((s8 *)(temp_v0) + (0x17)));
    }
    return temp_v0 != NULL;
}
