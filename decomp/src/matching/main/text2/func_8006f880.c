#include "f5_fpu_intrinsics.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct { f32 m[4][3]; } Mat43;
typedef struct { f32 x, y, z, pad; } Vec4;

typedef struct {
    u8 pad_0[16];
    f32 f_0x0;
    u8 pad_14[4];
    s16 dir[3];
    u8 pad_1e[2];
    u16 active;
    u8 pad_22[2];
    f32 rx;
    f32 ry;
    f32 rz;
    f32 t;
    f32 dt;
    f32 amp;
} Light;

typedef struct {
    u8 pad_0[8];
    Light lights[4];
} LightSet;

extern void func_80018128(Mat43 *, f32);
extern void func_80017f78(Mat43 *, f32);
extern void func_80018014(Mat43 *, f32);
extern void func_80013ef4(Mat43 *, Vec4 *, Vec4 *);
extern f32 __sinf(f32);

void func_8006f880(LightSet *arg0, f32 arg1) {
    Mat43 m;
    Vec4 in_v;
    Vec4 out_v;
    s32 i;
    Light *l = arg0->lights;

    for (i = 0; i < 4; l++, i++) {
        if (l->active != 0) {
            l->t += l->dt * arg1;
            if (l->t < 1.0f) {
                f32 norm;

                func_80018128(&m, l->rx * arg1);
                if (l->ry != 0.0f) {
                    func_80017f78(&m, l->ry * arg1);
                }
                if (l->rz != 0.0f) {
                    func_80018014(&m, l->rz * arg1);
                }
                in_v.x = (f32)l->dir[0];
                in_v.y = (f32)l->dir[1];
                in_v.z = (f32)l->dir[2];
                func_80013ef4(&m, &in_v, &out_v);
                norm = sqrtf(out_v.x * out_v.x + out_v.y * out_v.y + out_v.z * out_v.z) * (1.0f / 256.0f);
                if (norm > 0.0f) {
                    l->dir[0] = (s16)(out_v.x / norm);
                    l->dir[1] = (s16)(out_v.y / norm);
                    l->dir[2] = (s16)(out_v.z / norm);
                }
                l->f_0x0 = l->amp * __sinf(l->t * 3.1415927f);
            } else {
                l->active = 0;
            }
        }
    }
}
