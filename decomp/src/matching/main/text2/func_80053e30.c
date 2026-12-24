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

extern s32 func_800359c8(s32);
extern s16 D_8012a130[];
void func_80053e30(void) {
    s16 *var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = D_8012a130;
    do {
        *var_s0 = func_800359c8(0);
        var_s1 += 1;
        var_s0 += 1;
    } while (var_s1 < 0x20);
}
