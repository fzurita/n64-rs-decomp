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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern s16 D_80121840[];

s32 func_80039374(Vec3f *arg0, Vec3f *arg1, s32 arg2) {
    if (arg1->z > arg0->z) {
        f32 slope = (arg1->x - arg0->x) / (arg1->z - arg0->z);
        s32 z0 = (s32)arg0->z;
        s32 z1 = (s32)arg1->z;
        if (slope < 0.0f) {
            for (; z0 < z1; z0++) {
                D_80121840[arg2] = (s16)(arg0->x + ((f32)(z0 + 1) - arg0->z) * slope);
                arg2++;
            }
            D_80121840[arg2] = (s16)arg1->x;
        } else {
            if (arg2 == 0 || arg0->x < (f32)D_80121840[arg2]) {
                D_80121840[arg2] = (s16)arg0->x;
            }
            for (z0 = z0 + 1; z0 <= z1; z0++) {
                arg2++;
                D_80121840[arg2] = (s16)(arg0->x + ((f32)z0 - arg0->z) * slope);
            }
        }
    }
    return arg2;
}
