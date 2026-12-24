/* @rodata_f32 0x38d1b717=ovl0_D_8009618c */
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

typedef struct { f32 x, y, z; } Vec3;
extern f32 func_800188a4(Vec3 *);
void ovl0_func_8009b62c(Vec3 *arg0) {
    f32 temp_f0;

    temp_f0 = func_800188a4(arg0);
    if (temp_f0 >= 0.0001f) {
        arg0->x /= temp_f0;
        arg0->y /= temp_f0;
        arg0->z /= temp_f0;
    }
}
