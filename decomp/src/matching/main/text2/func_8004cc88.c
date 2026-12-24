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

void func_8004cc88(s32 *arg0, s32 arg1) {
    s32 *var_v1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a2;

    var_a2 = 0;
    var_v1 = arg0;
    do {
        temp_v0 = *var_v1;
        var_a2 += 1;
        if (temp_v0 != 0) {
            *var_v1 = temp_v0 + arg1;
        }
        var_v1 += 1;
    } while (var_a2 < 8);
    temp_v0_2 = (*(s32 *)((s8 *)(arg0) + (0x20)));
    if (temp_v0_2 != 0) {
        (*(s32 *)((s8 *)(arg0) + (0x20))) = (s32) (temp_v0_2 + arg1);
    }
    temp_v0_3 = (*(s32 *)((s8 *)(arg0) + (0x24)));
    if (temp_v0_3 != 0) {
        (*(s32 *)((s8 *)(arg0) + (0x24))) = (s32) (temp_v0_3 + arg1);
    }
}
