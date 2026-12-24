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

extern s32 func_8007cc48();
extern s32 D_8012d000;
void func_8007e170(void) {
    s32 *var_s0;
    s32 temp_a0;
    u32 var_s1;

    var_s1 = 0;
    var_s0 = &D_8012d000;
    do {
        temp_a0 = *var_s0;
        var_s0 += 0x3FE;
        var_s1 += 1;
        func_8007cc48(temp_a0);
    } while (var_s1 < 8U);
}
