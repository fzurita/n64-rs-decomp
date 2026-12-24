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

extern void *func_8003750c(u16);
s16 ovl0_func_800e42dc(u16 arg0) {
    void *temp_v0;
    void *temp_v1;

    temp_v0 = func_8003750c(arg0);
    temp_v1 = *(void **)((s8 *)temp_v0 + 0x10);
    if (temp_v1 != NULL) {
        return *(s16 *)((s8 *)temp_v1 + 0x19A);
    }
    return 3 - ((u8)(*(u8 *)((s8 *)temp_v0 + 0x15)) >> 6);
}
