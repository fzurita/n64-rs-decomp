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

typedef struct {
    f32 m[12];
} Mat3x4;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    Mat3x4 mat;
    Vec3f pos;
    u8 pad40[0x10];
    s32 count;
} CamState;

extern CamState ovl0_D_800fd2d8;

void ovl0_func_8009f570(Mat3x4 *arg0, Vec3f *arg1, u8 *arg2) {
    CamState *cs = &ovl0_D_800fd2d8;

    if (arg1 != NULL) {
        cs->pos = *arg1;
        cs->f3 = 1;
    } else {
        cs->f3 = 0;
    }
    cs->f0 = 1;
    cs->mat = *arg0;
    cs->f1 = 0;
    cs->f2 = 0;
    arg2[0] = 0;
    arg2[1] = 0;
    cs->count++;
}
