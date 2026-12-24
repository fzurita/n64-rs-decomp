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
    f32 x, y, z;
} Vec3;

extern f32 ovl1_D_800bea64;
extern f32 ovl1_D_800bea68;
extern Vec3 ovl1_D_800bedc0;
extern Vec3 ovl1_D_800bedd0;

void ovl1_func_8009fb78(Vec3 *arg0, Vec3 *arg1) {
    ovl1_D_800bea64 = 0.0f;
    ovl1_D_800bea68 = 0.0f;
    ovl1_D_800bedc0 = *arg0;
    ovl1_D_800bedd0 = *arg1;
}
