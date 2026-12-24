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

extern s32 func_80012854();
void func_80050e9c(void *arg0) {
    void *temp_a0;
    void *temp_a0_2;
    void *var_s0;
    void *var_s1;

    var_s1 = arg0;
    if (var_s1 != NULL) {
        do {
            temp_a0 = (*(s32 **)((s8 *)(var_s1) + (0x10)));
            if (temp_a0 != NULL) {
                var_s0 = temp_a0;
                do {
                    if ((*(s32 *)((s8 *)(var_s0) + (0xC))) & 0x10) {
                        func_80012854(var_s0);
                        (*(s32 *)((s8 *)(var_s0) + (0xC))) = (s32) ((*(s32 *)((s8 *)(var_s0) + (0xC))) | 8);
                    }
                    var_s0 = (*(s32 **)(var_s0));
                } while (var_s0 != NULL);
            }
            temp_a0_2 = (*(s32 **)((s8 *)(var_s1) + (0xC)));
            if (temp_a0_2 != NULL) {
                func_80050e9c(temp_a0_2);
            }
            var_s1 = (*(s32 **)(var_s1));
        } while (var_s1 != NULL);
    }
}
