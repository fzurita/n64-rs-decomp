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

u32 func_80077054(u32 *arg0, u8 *arg1, u32 arg2) {
    u32 var_t0 = 0xFAC5FAC5;
    u32 var_a3;
    for (var_a3 = 0; var_a3 < arg2; var_a3++) {
        var_t0 = arg0[(var_t0 ^ arg1[var_a3]) & 0xFF] ^ (var_t0 >> 8);
    }
    return var_t0;
}
