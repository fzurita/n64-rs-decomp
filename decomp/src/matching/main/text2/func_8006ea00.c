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

extern s32 D_8012b4f0;
extern s32 D_8012b500;
void func_8006ea00(void) {
    s32 temp_v1;
    s32 var_a0;

    var_a0 = 0;
    do {
        temp_v1 = var_a0 & 0xFF;
        var_a0 += 1;
        (&D_8012b500)[temp_v1] = 0;
        (&D_8012b4f0)[temp_v1] = 0;
    } while ((u32) (var_a0 & 0xFF) < 4U);
}
