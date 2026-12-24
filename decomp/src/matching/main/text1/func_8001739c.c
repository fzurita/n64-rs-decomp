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
#include "f5_fpu_intrinsics.h"
#define HALF_PI_F 1.5707963705062866f
#define PI_F 3.1415927410125732f
#define TWO_PI_F 6.2831854820251465f

typedef struct F5Mat3x4 {
    f32 m[3][3];
    f32 t[3];
} F5Mat3x4;
extern u8 D_8002e7a8[4];
void func_8001739c(F5Mat3x4 *mat, f32 *q) {
    f32 tr = mat->m[0][0] + mat->m[1][1] + mat->m[2][2];
    f32 s;
    if (tr > 0.0f) {
        s = sqrtf(tr + 1.0f);
        q[0] = s * 0.5f;
        s = 0.5f / s;
        q[1] = (mat->m[2][1] - mat->m[1][2]) * s;
        q[2] = (mat->m[0][2] - mat->m[2][0]) * s;
        q[3] = (mat->m[1][0] - mat->m[0][1]) * s;
    } else {
        u8 i = 0;
        u8 j;
        u8 k;
        f32 *qv = &q[1];
        if (mat->m[0][0] < mat->m[1][1]) {
            i = 1;
        }
        if (mat->m[i][i] < mat->m[2][2]) {
            i = 2;
        }
        j = D_8002e7a8[i];
        k = D_8002e7a8[j];
        s = sqrtf((mat->m[i][i] - (mat->m[j][j] + mat->m[k][k])) + 1.0f);
        qv[i] = s * 0.5f;
        s = 0.5f / s;
        q[0] = (mat->m[k][j] - mat->m[j][k]) * s;
        qv[j] = (mat->m[j][i] + mat->m[i][j]) * s;
        qv[k] = (mat->m[k][i] + mat->m[i][k]) * s;
    }
}
