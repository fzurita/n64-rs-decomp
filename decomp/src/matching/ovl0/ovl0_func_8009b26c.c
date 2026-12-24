/* @rodata_f32 0x43340000=ovl0_D_80096138,ovl0_D_8009613c,ovl0_D_80096144,ovl0_D_80096148,ovl0_D_8009614c,ovl0_D_80096154,ovl0_D_80096158,ovl0_D_80096160,ovl0_D_80096164,ovl0_D_80096168,ovl0_D_80096170,ovl0_D_80096174,ovl0_D_8009617c,ovl0_D_80096180,ovl0_D_80096184 */
/* @rodata_f32 0x43b40000=ovl0_D_80096140,ovl0_D_80096150,ovl0_D_8009615c,ovl0_D_8009616c,ovl0_D_80096178,ovl0_D_80096188 */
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

extern double fabs(double);
extern f32 func_80017dc0(f32, f32);

static __inline__ f32 lerp_angle(f32 a, f32 b, f32 t) {
    f32 res;
    if ((a >= 0.0f && b >= 0.0f) || (a <= 0.0f && b <= 0.0f)) {
        a += 180.0f;
        b += 180.0f;
        res = (a + (b - a) * t) - 180.0f;
    } else {
        f32 d = (f32)(fabs(a) + fabs(b));
        f32 step;
        if (d < 180.0f) {
            step = d * t;
        } else {
            step = (360.0f - d) * t;
        }
        if (a > 0.0f) {
            if (d <= 180.0f) {
                res = a - step;
            } else {
                res = a + step;
            }
        } else {
            if (d <= 180.0f) {
                res = a + step;
            } else {
                res = a - step;
            }
        }
    }
    return func_80017dc0(res + 180.0f, 360.0f) - 180.0f;
}

void ovl0_func_8009b26c(Vec3f *arg0, Vec3f *arg1, f32 arg2, Vec3f *arg3) {
    arg3->x = lerp_angle(arg0->x, arg1->x, arg2);
    arg3->y = lerp_angle(arg0->y, arg1->y, arg2);
    arg3->z = lerp_angle(arg0->z, arg1->z, arg2);
}
