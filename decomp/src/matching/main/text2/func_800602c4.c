/* @rodata_f32 0x3f000000=D_800336f8 */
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

typedef struct {
    u8 pad00[0x08];
    f32 halfWidth;
    f32 halfLength;
    u8 pad10[0x168];
    Vec3 verts[9];
} Shadow;

typedef struct {
    Vec3 pos;
    Vec3 fwd;
    Vec3 up;
} ShadowFrame;

extern f32 func_8005c7e0(f32, f32, void *, void *);
extern s32 D_80128c28;

void func_800602c4(Vec3 *center, Shadow *sh, ShadowFrame *frame) {
    f32 side[3];
    f32 hw = sh->halfWidth;
    f32 hl = sh->halfLength;
    Vec3 *v = sh->verts;

    if (frame->up.y >= 0.0f) {
        side[0] = (frame->up.y * frame->fwd.z - frame->up.z * frame->fwd.y) * hw;
        side[1] = (frame->up.z * frame->fwd.x - frame->up.x * frame->fwd.z) * hw;
        side[2] = (frame->up.x * frame->fwd.y - frame->up.y * frame->fwd.x) * hw;
    } else {
        side[0] = -(frame->up.y * frame->fwd.z - frame->up.z * frame->fwd.y) * hw;
        side[1] = -(frame->up.z * frame->fwd.x - frame->up.x * frame->fwd.z) * hw;
        side[2] = -(frame->up.x * frame->fwd.y - frame->up.y * frame->fwd.x) * hw;
    }

    v[0].x = frame->fwd.x * hl - side[0];
    v[0].z = frame->fwd.z * hl - side[2];
    v[2].x = frame->fwd.x * hl + side[0];
    v[2].z = frame->fwd.z * hl + side[2];
    v[6].x = -frame->fwd.x * hl - side[0];
    v[6].z = -frame->fwd.z * hl - side[2];
    v[8].x = -frame->fwd.x * hl + side[0];
    v[8].z = -frame->fwd.z * hl + side[2];

    v[0].y = func_8005c7e0(center->x + v[0].x, center->z + v[0].z, &D_80128c28, NULL) - center->y;
    v[2].y = func_8005c7e0(center->x + v[2].x, center->z + v[2].z, &D_80128c28, NULL) - center->y;
    v[6].y = func_8005c7e0(center->x + v[6].x, center->z + v[6].z, &D_80128c28, NULL) - center->y;
    v[8].y = func_8005c7e0(center->x + v[8].x, center->z + v[8].z, &D_80128c28, NULL) - center->y;

    v[1].x = v[0].x + (v[2].x - v[0].x) * 0.5f;
    v[1].z = v[0].z + (v[2].z - v[0].z) * 0.5f;
    v[3].x = v[0].x + (v[6].x - v[0].x) * 0.5f;
    v[3].z = v[0].z + (v[6].z - v[0].z) * 0.5f;
    v[4].x = v[0].x + (v[8].x - v[0].x) * 0.5f;
    v[4].z = v[0].z + (v[8].z - v[0].z) * 0.5f;
    v[5].x = v[8].x + (v[2].x - v[8].x) * 0.5f;
    v[5].z = v[8].z + (v[2].z - v[8].z) * 0.5f;
    v[7].x = v[8].x + (v[6].x - v[8].x) * 0.5f;
    v[7].z = v[8].z + (v[6].z - v[8].z) * 0.5f;

    v[1].y = func_8005c7e0(center->x + v[1].x, center->z + v[1].z, &D_80128c28, NULL) - center->y;
    v[3].y = func_8005c7e0(center->x + v[3].x, center->z + v[3].z, &D_80128c28, NULL) - center->y;
    v[4].y = func_8005c7e0(center->x + v[4].x, center->z + v[4].z, &D_80128c28, NULL) - center->y;
    v[5].y = func_8005c7e0(center->x + v[5].x, center->z + v[5].z, &D_80128c28, NULL) - center->y;
    v[7].y = func_8005c7e0(center->x + v[7].x, center->z + v[7].z, &D_80128c28, NULL) - center->y;
}
