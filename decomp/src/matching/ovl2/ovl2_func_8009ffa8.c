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

typedef struct {
    u16 f0;
    u8 pad[0x2E];
} Ovl2Entry30;

extern Ovl2Entry30 ovl2_D_800a1ce0[];

void ovl2_func_8009ffa8(void) {
    Ovl2Entry30 *var_v1;
    u32 var_a0;

    var_a0 = 0;
    var_v1 = ovl2_D_800a1ce0;
    do {
        var_v1->f0 = 0;
        var_a0 += 1;
        var_v1 += 1;
    } while (var_a0 < 0x40U);
}
