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

extern void * func_800020c0();
void func_8006f3c0(void *arg0, void *arg1) {
    void **var_t0;
    u32 var_t1;
    s32 var_a3;
    s32 var_a0;
    u16 *var_a2;
    void *temp_s0;
    void *temp_s1;
    void *var_a0_2;
    void *var_a1;

    temp_s0 = (*(s32 **)((s8 *)((*(s32 **)((s8 *)(arg1) + (0x1C)))) + (8)));
    (*(s32 **)((s8 *)(arg0) + (4))) = temp_s0;
    temp_s1 = (*(s32 **)((s8 *)((*(s32 **)((s8 *)((*(s32 **)((s8 *)(arg1) + (0x1C)))) + (8)))) + (0x20)));
    var_t0 = func_800020c0(((*(u32 *)((s8 *)(temp_s0) + (0x14))) + ((*(s32 *)((s8 *)(temp_s1) + (0xC))) * 4)) * 4, 0);
    (*(s32 ***)(arg0)) = var_t0;
    var_t1 = 0;
    if ((*(u32 *)((s8 *)(temp_s0) + (0x14))) != 0) {
        do {
            var_a3 = (*(s32 *)((s8 *)(temp_s1) + (0xC)));
            var_a1 = (*(s32 **)((s8 *)(temp_s1) + (8)));
            if (var_a3 > 0) {
                do {
                    if (((*(s32 *)(var_a1)) & 0x18) == 0x18) {
                        var_a0 = 0;
                        var_a2 = (unsigned char *)(var_a1) + ((u32) ((*(s32 *)((s8 *)(var_a1) + (4))) & 0xFC0000) >> 0x10);
                        do {
                            if (*var_a2 == var_t1) {
                                *var_t0 = (unsigned char *)(((unsigned char *)(var_a1) + ((u32) ((*(s32 *)((s8 *)(var_a1) + (4))) & 0x3F000) >> 0xA))) + (var_a0 * 4);
                                var_t0 += 1;
                            }
                            var_a0 += 1;
                            var_a2 += 1;
                        } while (var_a0 < 4);
                    }
                    var_a3 -= 1;
                    var_a1 += (u32) ((*(s32 *)((s8 *)(var_a1) + (4))) & 0x3F000000) >> 0x16;
                } while (var_a3 > 0);
            }
            *var_t0++ = NULL;
            var_t1 += 1;
        } while (var_t1 < (u32) (*(u32 *)((s8 *)(temp_s0) + (0x14))));
    }
    var_a3 = 3;
    var_a0_2 = (unsigned char *)(arg0) + 0xB4;
    do {
        (*(s16 *)((s8 *)(var_a0_2) + (0x28))) = 0;
        var_a3 -= 1;
        var_a0_2 -= 0x3C;
    } while (var_a3 >= 0);
    (*(s32 *)((s8 *)(temp_s0) + (0xC))) = (s32) ((*(s32 *)((s8 *)(temp_s0) + (0xC))) | 0x09010008);
}
