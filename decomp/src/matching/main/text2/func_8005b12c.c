/* @rodata_f32 0x42160000=D_80033504 0x3f400000=D_80033508 0x42480000=D_8003350c */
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
} Vec3f;

typedef struct {
    u8 pad0[0x2C];
    f32 f2C;
    f32 f30;
    u8 pad34[4];
    f32 f38;
    f32 f3C;
    u8 pad40[4];
    f32 f44;
    f32 f48;
    Vec3f pos;
} ListenerCam;

extern f32 func_800188a4(Vec3f *);
extern u32 sndUpdateListener(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, s32);
extern ListenerCam *D_801298ec;
extern s32 D_8012a620;
extern Vec3f D_8012a6b0;
extern Vec3f D_8012a6c0;
extern Vec3f D_8012a6d0;
extern Vec3f D_8012a6e0;
extern Vec3f D_8012a6f8;

void func_8005b12c(f32 dt) {
    ListenerCam *cam = D_801298ec;
    f32 spd;
    f32 scale;

    D_8012a6f8.x = cam->pos.x;
    D_8012a6f8.y = cam->pos.y;
    D_8012a6f8.z = cam->pos.z;
    if (dt > 0.0f) {
        D_8012a6c0.x = (D_8012a6f8.x - D_8012a6b0.x) / dt;
        D_8012a6c0.y = (D_8012a6f8.y - D_8012a6b0.y) / dt;
        D_8012a6c0.z = (D_8012a6f8.z - D_8012a6b0.z) / dt;
    } else {
        D_8012a6c0.z = 0.0f;
        D_8012a6c0.y = 0.0f;
        D_8012a6c0.x = 0.0f;
    }
    spd = func_800188a4(&D_8012a6c0);
    if (spd > 37.5f) {
        spd /= 0.75f;
        scale = 50.0f / spd;
        D_8012a6c0.x *= scale;
        D_8012a6c0.y *= scale;
        D_8012a6c0.z *= scale;
    }
    D_8012a6b0 = D_8012a6f8;
    D_8012a6d0.x = cam->f30;
    D_8012a6d0.y = cam->f3C;
    D_8012a6d0.z = cam->f48;
    D_8012a6e0.x = -cam->f2C;
    D_8012a6e0.y = -cam->f38;
    D_8012a6e0.z = -cam->f44;
    sndUpdateListener(&D_8012a620, &D_8012a6f8, &D_8012a6c0, &D_8012a6d0, &D_8012a6e0, 0x7F);
}
