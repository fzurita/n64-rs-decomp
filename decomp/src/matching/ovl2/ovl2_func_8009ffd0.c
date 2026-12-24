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

extern void c_memcpy();
extern Ovl2Entry30 ovl2_D_800a1ce0[];

void ovl2_func_8009ffd0(s32 arg0) {
    Ovl2Entry30 *var_a0;
    u32 var_v1;

    var_v1 = 0;
    var_a0 = ovl2_D_800a1ce0;
    do {
        var_v1 += 1;
        if (var_a0->f0 == 0) {
            c_memcpy(var_a0, arg0, 0x30);
            return;
        }
        var_a0 += 1;
    } while (var_v1 < 0x40U);
}
