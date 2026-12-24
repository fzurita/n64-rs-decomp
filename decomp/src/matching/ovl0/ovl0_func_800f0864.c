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

typedef struct { u8 f0; u8 f1; u8 f2; u8 f3; } S_1216e0;
extern u8 ovl0_func_800ed9e0(u8, u8, u8, s32);
extern S_1216e0 D_801216e0;
extern u8 D_801216e2;
extern s32 D_8012171c;
s32 ovl0_func_800f0864(u8 arg0) {
    s32 var_a3;

    if (!arg0) {
        switch (D_801216e2) {
        case 2:
        case 3:
            var_a3 = ((u32) D_8012171c >> 0xA) & 1;
            break;
        case 5:
        case 8:
            var_a3 = ((u32) D_8012171c >> 0xC) & 1;
            break;
        case 4:
            var_a3 = ((u32) D_8012171c >> 0xF) & 1;
            break;
        default:
            var_a3 = 0;
            break;
        }
    } else {
        var_a3 = 0;
    }
    return ovl0_func_800ed9e0(arg0, D_801216e0.f2, D_801216e0.f3, var_a3);
}
