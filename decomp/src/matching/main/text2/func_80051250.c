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

void func_80051250(void *arg0, s32 arg1, s32 arg2) {
    void *temp_a0;
    void *temp_v0;
    void *var_s0;
    void *var_v1;

    var_s0 = arg0;
    if (var_s0 != NULL) {
        do {
            temp_v0 = (*(s32 **)((s8 *)(var_s0) + (0x10)));
            if (temp_v0 != NULL) {
                var_v1 = temp_v0;
                do {
                    (*(s32 *)((s8 *)(var_v1) + (0xC))) = (s32) (((*(s32 *)((s8 *)(var_v1) + (0xC))) & ~arg2) | arg1);
                    var_v1 = (*(s32 **)(var_v1));
                } while (var_v1 != NULL);
            }
            temp_a0 = (*(s32 **)((s8 *)(var_s0) + (0xC)));
            if (temp_a0 != NULL) {
                func_80051250(temp_a0, arg1, arg2);
            }
            var_s0 = (*(s32 **)(var_s0));
        } while (var_s0 != NULL);
    }
}
