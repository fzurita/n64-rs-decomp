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

void func_80051224(void *arg0, s32 arg1, s32 arg2) {
    void *var_a0;

    var_a0 = arg0;
    if (var_a0 != NULL) {
        do {
            (*(s32 *)((s8 *)(var_a0) + (0xC))) = (s32) (((*(s32 *)((s8 *)(var_a0) + (0xC))) & ~arg2) | arg1);
            var_a0 = (*(s32 **)(var_a0));
        } while (var_a0 != NULL);
    }
}
